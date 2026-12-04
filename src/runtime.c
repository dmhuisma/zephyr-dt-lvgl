#include <errno.h>
#include <string.h>

#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <dt_lvgl.h>
#include <init_priorities.h>

#include "dt_lvgl_internal.h"

LOG_MODULE_REGISTER(dt_lvgl_runtime, CONFIG_LOG_DEFAULT_LEVEL);

enum dt_lvgl_runtime_update_type {
    DT_LVGL_RUNTIME_UPDATE_SCREEN_LOAD,
    DT_LVGL_RUNTIME_UPDATE_TEXT,
    DT_LVGL_RUNTIME_UPDATE_CHECKED,
    DT_LVGL_RUNTIME_UPDATE_TOGGLE_CHECKED,
    DT_LVGL_RUNTIME_UPDATE_VALUE,
    DT_LVGL_RUNTIME_UPDATE_ADJUST_VALUE,
    DT_LVGL_RUNTIME_UPDATE_SELECTED,
    DT_LVGL_RUNTIME_UPDATE_NEXT_SELECTED,
    DT_LVGL_RUNTIME_UPDATE_HIDDEN,
    DT_LVGL_RUNTIME_UPDATE_TOGGLE_HIDDEN,
    DT_LVGL_RUNTIME_UPDATE_DISABLED,
    DT_LVGL_RUNTIME_UPDATE_TOGGLE_DISABLED,
    DT_LVGL_RUNTIME_UPDATE_IMAGE_SRC_SYMBOL,
    DT_LVGL_RUNTIME_UPDATE_TEXTAREA_ADD_TEXT,
    DT_LVGL_RUNTIME_UPDATE_TEXTAREA_BACKSPACE,
    DT_LVGL_RUNTIME_UPDATE_TEXTAREA_DELETE_FORWARD,
    DT_LVGL_RUNTIME_UPDATE_TEXTAREA_CURSOR_LEFT,
    DT_LVGL_RUNTIME_UPDATE_TEXTAREA_CURSOR_RIGHT,
};

struct dt_lvgl_runtime_update {
    void *fifo_reserved;
    // In held_updates, while its widget is not yet created.
    sys_snode_t held_node;
    const struct device *widget;
    enum dt_lvgl_runtime_update_type type;
    bool bool_value;
    bool anim;
    bool no_clamp;
    bool previous;
    bool wrap;
    union {
        int32_t value;
        uint32_t selected;
    };
    char text[CONFIG_DT_LVGL_ASYNC_UPDATE_TEXT_MAX_LEN + 1];
};

K_MEM_SLAB_DEFINE_STATIC(runtime_update_slab, sizeof(struct dt_lvgl_runtime_update),
                         CONFIG_DT_LVGL_ASYNC_UPDATE_QUEUE_SIZE, 4);
K_FIFO_DEFINE(runtime_updates);

// Updates taken from runtime_updates by dt_lvgl_runtime_process_created()
// before their widget was created, oldest first. Only the LVGL thread uses it.
static sys_slist_t held_updates = SYS_SLIST_STATIC_INIT(&held_updates);

static struct dt_lvgl_async runtime_update_async;
static bool runtime_initialized;

static int copy_text(char *dst, size_t dst_len, const char *src)
{
    if (src == NULL) {
        return -EINVAL;
    }

    size_t len = strlen(src);
    if (len >= dst_len) {
        return -ENAMETOOLONG;
    }

    memcpy(dst, src, len + 1);
    return 0;
}

static void apply_update(struct dt_lvgl_runtime_update *update)
{
    int err;

    switch (update->type) {
    case DT_LVGL_RUNTIME_UPDATE_SCREEN_LOAD:
        err = dt_lvgl_screen_load_by_id(update->widget, update->text);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TEXT:
        err = dt_lvgl_widget_set_text(update->widget, update->text);
        break;
    case DT_LVGL_RUNTIME_UPDATE_CHECKED:
        err = dt_lvgl_widget_set_checked(update->widget, update->bool_value);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TOGGLE_CHECKED:
        err = dt_lvgl_widget_toggle_checked(update->widget);
        break;
    case DT_LVGL_RUNTIME_UPDATE_VALUE:
        err = dt_lvgl_widget_set_value(update->widget, update->value, update->anim);
        break;
    case DT_LVGL_RUNTIME_UPDATE_ADJUST_VALUE:
        err = dt_lvgl_widget_adjust_value(update->widget, update->value, update->no_clamp,
                                          update->anim);
        break;
    case DT_LVGL_RUNTIME_UPDATE_SELECTED:
        err = dt_lvgl_widget_set_selected(update->widget, update->selected, update->anim);
        break;
    case DT_LVGL_RUNTIME_UPDATE_NEXT_SELECTED:
        err = dt_lvgl_widget_next_selected(update->widget, update->previous, update->wrap,
                                           update->anim);
        break;
    case DT_LVGL_RUNTIME_UPDATE_HIDDEN:
        err = dt_lvgl_widget_set_hidden(update->widget, update->bool_value);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TOGGLE_HIDDEN:
        err = dt_lvgl_widget_toggle_hidden(update->widget);
        break;
    case DT_LVGL_RUNTIME_UPDATE_DISABLED:
        err = dt_lvgl_widget_set_disabled(update->widget, update->bool_value);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TOGGLE_DISABLED:
        err = dt_lvgl_widget_toggle_disabled(update->widget);
        break;
    case DT_LVGL_RUNTIME_UPDATE_IMAGE_SRC_SYMBOL:
        err = dt_lvgl_widget_set_image_src_symbol(update->widget, update->text);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TEXTAREA_ADD_TEXT:
        err = dt_lvgl_widget_textarea_add_text(update->widget, update->text);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TEXTAREA_BACKSPACE:
        err = dt_lvgl_widget_textarea_backspace(update->widget);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TEXTAREA_DELETE_FORWARD:
        err = dt_lvgl_widget_textarea_delete_forward(update->widget);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TEXTAREA_CURSOR_LEFT:
        err = dt_lvgl_widget_textarea_cursor_left(update->widget);
        break;
    case DT_LVGL_RUNTIME_UPDATE_TEXTAREA_CURSOR_RIGHT:
        err = dt_lvgl_widget_textarea_cursor_right(update->widget);
        break;
    default:
        err = -EINVAL;
        break;
    }

    if (err < 0) {
        LOG_WRN("Runtime update failed for %s: %d",
                update->widget != NULL ? update->widget->name : "(null)", err);
    }
}

static void apply_and_free(struct dt_lvgl_runtime_update *update)
{
    apply_update(update);
    k_mem_slab_free(&runtime_update_slab, update);
}

static void process_updates(void *user_data)
{
    ARG_UNUSED(user_data);

    sys_snode_t *node;
    while ((node = sys_slist_get(&held_updates)) != NULL) {
        apply_and_free(CONTAINER_OF(node, struct dt_lvgl_runtime_update, held_node));
    }

    struct dt_lvgl_runtime_update *update;
    while ((update = k_fifo_get(&runtime_updates, K_NO_WAIT)) != NULL) {
        apply_and_free(update);
    }
}

void dt_lvgl_runtime_process_created(void)
{
    struct dt_lvgl_runtime_update *update;
    bool hold_all = false;

    while ((update = k_fifo_get(&runtime_updates, K_NO_WAIT)) != NULL) {
        bool apply;

        if (update->type == DT_LVGL_RUNTIME_UPDATE_SCREEN_LOAD) {
            // A screen load creates its screen, and with it widgets that
            // earlier, held updates may be for. Past one that would follow a
            // held update, everything is held, so updates still apply in
            // order.
            hold_all = hold_all || !sys_slist_is_empty(&held_updates);
            apply = !hold_all;
        } else {
            apply = !hold_all && dt_lvgl_widget_obj_get(update->widget) != NULL;
        }

        if (apply) {
            apply_and_free(update);
        } else {
            sys_slist_append(&held_updates, &update->held_node);
        }
    }

    // runtime_update_async is still queued, so the held updates are applied
    // the next time the async calls are processed.
}

static int submit_update(struct dt_lvgl_runtime_update *update)
{
    if (!runtime_initialized) {
        k_mem_slab_free(&runtime_update_slab, update);
        return -EAGAIN;
    }

    k_fifo_put(&runtime_updates, update);

    int err = dt_lvgl_async_submit(&runtime_update_async);
    if (err < 0 && err != -EALREADY) {
        return err;
    }

    return 0;
}

static int alloc_update(enum dt_lvgl_runtime_update_type type, const struct device *widget,
                        struct dt_lvgl_runtime_update **update)
{
    if (widget == NULL || update == NULL) {
        return -EINVAL;
    }

    int err = k_mem_slab_alloc(&runtime_update_slab, (void **)update, K_NO_WAIT);
    if (err < 0) {
        return err;
    }

    memset(*update, 0, sizeof(**update));
    (*update)->widget = widget;
    (*update)->type = type;
    return 0;
}

int dt_lvgl_screen_load_by_id_async(const struct device *dev, const char *id)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_SCREEN_LOAD, dev, &update);
    if (err < 0) {
        return err;
    }

    err = copy_text(update->text, sizeof(update->text), id);
    if (err < 0) {
        k_mem_slab_free(&runtime_update_slab, update);
        return err;
    }

    return submit_update(update);
}

int dt_lvgl_widget_set_text_async(const struct device *widget_dev, const char *text)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_TEXT, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    err = copy_text(update->text, sizeof(update->text), text);
    if (err < 0) {
        k_mem_slab_free(&runtime_update_slab, update);
        return err;
    }

    return submit_update(update);
}

int dt_lvgl_widget_set_checked_async(const struct device *widget_dev, bool checked)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_CHECKED, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    update->bool_value = checked;
    return submit_update(update);
}

int dt_lvgl_widget_toggle_checked_async(const struct device *widget_dev)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_TOGGLE_CHECKED, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    return submit_update(update);
}

int dt_lvgl_widget_set_value_async(const struct device *widget_dev, int32_t value, bool anim)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_VALUE, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    update->value = value;
    update->anim = anim;
    return submit_update(update);
}

int dt_lvgl_widget_adjust_value_async(const struct device *widget_dev, int32_t delta,
                                      bool no_clamp, bool anim)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_ADJUST_VALUE, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    update->value = delta;
    update->no_clamp = no_clamp;
    update->anim = anim;
    return submit_update(update);
}

int dt_lvgl_widget_set_selected_async(const struct device *widget_dev, uint32_t selected,
                                      bool anim)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_SELECTED, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    update->selected = selected;
    update->anim = anim;
    return submit_update(update);
}

int dt_lvgl_widget_next_selected_async(const struct device *widget_dev, bool previous, bool wrap,
                                       bool anim)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_NEXT_SELECTED, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    update->previous = previous;
    update->wrap = wrap;
    update->anim = anim;
    return submit_update(update);
}

int dt_lvgl_widget_set_hidden_async(const struct device *widget_dev, bool hidden)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_HIDDEN, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    update->bool_value = hidden;
    return submit_update(update);
}

int dt_lvgl_widget_toggle_hidden_async(const struct device *widget_dev)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_TOGGLE_HIDDEN, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    return submit_update(update);
}

int dt_lvgl_widget_set_disabled_async(const struct device *widget_dev, bool disabled)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_DISABLED, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    update->bool_value = disabled;
    return submit_update(update);
}

int dt_lvgl_widget_toggle_disabled_async(const struct device *widget_dev)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_TOGGLE_DISABLED, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    return submit_update(update);
}

int dt_lvgl_widget_set_image_src_symbol_async(const struct device *widget_dev,
                                              const char *src_symbol)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_IMAGE_SRC_SYMBOL, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    err = copy_text(update->text, sizeof(update->text), src_symbol);
    if (err < 0) {
        k_mem_slab_free(&runtime_update_slab, update);
        return err;
    }

    return submit_update(update);
}

int dt_lvgl_widget_textarea_add_text_async(const struct device *widget_dev, const char *text)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(DT_LVGL_RUNTIME_UPDATE_TEXTAREA_ADD_TEXT, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    err = copy_text(update->text, sizeof(update->text), text);
    if (err < 0) {
        k_mem_slab_free(&runtime_update_slab, update);
        return err;
    }

    return submit_update(update);
}

static int submit_simple_textarea_update(const struct device *widget_dev,
                                         enum dt_lvgl_runtime_update_type type)
{
    struct dt_lvgl_runtime_update *update;
    int err = alloc_update(type, widget_dev, &update);
    if (err < 0) {
        return err;
    }

    return submit_update(update);
}

int dt_lvgl_widget_textarea_backspace_async(const struct device *widget_dev)
{
    return submit_simple_textarea_update(widget_dev, DT_LVGL_RUNTIME_UPDATE_TEXTAREA_BACKSPACE);
}

int dt_lvgl_widget_textarea_delete_forward_async(const struct device *widget_dev)
{
    return submit_simple_textarea_update(widget_dev,
                                         DT_LVGL_RUNTIME_UPDATE_TEXTAREA_DELETE_FORWARD);
}

int dt_lvgl_widget_textarea_cursor_left_async(const struct device *widget_dev)
{
    return submit_simple_textarea_update(widget_dev, DT_LVGL_RUNTIME_UPDATE_TEXTAREA_CURSOR_LEFT);
}

int dt_lvgl_widget_textarea_cursor_right_async(const struct device *widget_dev)
{
    return submit_simple_textarea_update(widget_dev, DT_LVGL_RUNTIME_UPDATE_TEXTAREA_CURSOR_RIGHT);
}

static int dt_lvgl_runtime_init(void)
{
    dt_lvgl_async_init(&runtime_update_async, process_updates, NULL);
    runtime_initialized = true;
    return 0;
}

SYS_INIT(dt_lvgl_runtime_init, POST_KERNEL, DT_LVGL_APP_INIT_PRIO);
