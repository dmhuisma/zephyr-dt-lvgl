#define DT_DRV_COMPAT dt_lvgl_group

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <group.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_group, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_group_config {
    bool wrap;
    bool default_group;
    bool editing;
};

struct dt_lvgl_group_data {
    lv_group_t *group;
};

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

static int dt_lvgl_group_init(const struct device *dev)
{
    struct dt_lvgl_group_data *data = (struct dt_lvgl_group_data *)dev->data;

    data->group = NULL;
    return 0;
}

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */

lv_group_t *dt_lvgl_group_get(const struct device *dev)
{
    if (dev == NULL) {
        return NULL;
    }

    const struct dt_lvgl_group_config *cfg = (const struct dt_lvgl_group_config *)dev->config;
    struct dt_lvgl_group_data *data = (struct dt_lvgl_group_data *)dev->data;

    if (data->group == NULL) {
        data->group = lv_group_create();
        if (data->group == NULL) {
            return NULL;
        }

        lv_group_set_wrap(data->group, cfg->wrap);
        lv_group_set_editing(data->group, cfg->editing);

        if (cfg->default_group) {
            lv_group_set_default(data->group);
        }
    }

    return data->group;
}

int dt_lvgl_group_add_obj(const struct device *dev, lv_obj_t *obj, bool focus)
{
    if (obj == NULL) {
        return -EINVAL;
    }

    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return -ENOMEM;
    }

    lv_group_add_obj(group, obj);

    if (focus) {
        lv_group_focus_obj(obj);
    }

    return 0;
}

int dt_lvgl_group_focus_next(const struct device *dev)
{
    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return -ENOMEM;
    }

    lv_group_focus_next(group);
    return 0;
}

int dt_lvgl_group_focus_prev(const struct device *dev)
{
    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return -ENOMEM;
    }

    lv_group_focus_prev(group);
    return 0;
}

int dt_lvgl_group_set_editing(const struct device *dev, bool editing)
{
    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return -ENOMEM;
    }

    lv_group_set_editing(group, editing);
    return 0;
}

int dt_lvgl_group_toggle_editing(const struct device *dev)
{
    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return -ENOMEM;
    }

    lv_group_set_editing(group, !lv_group_get_editing(group));
    return 0;
}

int dt_lvgl_group_send_key(const struct device *dev, uint32_t key)
{
    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return -ENOMEM;
    }

    return lv_group_send_data(group, key) == LV_RESULT_OK ? 0 : -EIO;
}

lv_obj_t *dt_lvgl_group_get_focused_obj(const struct device *dev)
{
    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return NULL;
    }

    return lv_group_get_focused(group);
}

bool dt_lvgl_group_is_editing(const struct device *dev)
{
    lv_group_t *group = dt_lvgl_group_get(dev);
    if (group == NULL) {
        return false;
    }

    return lv_group_get_editing(group);
}

static uint32_t lvgl_key_from_focus_operation(enum dt_lvgl_focus_operation operation)
{
    switch (operation) {
    case DT_LVGL_FOCUS_UP:
        return LV_KEY_UP;
    case DT_LVGL_FOCUS_DOWN:
        return LV_KEY_DOWN;
    case DT_LVGL_FOCUS_LEFT:
        return LV_KEY_LEFT;
    case DT_LVGL_FOCUS_RIGHT:
        return LV_KEY_RIGHT;
    case DT_LVGL_FOCUS_ESC:
        return LV_KEY_ESC;
    case DT_LVGL_FOCUS_ENTER:
        return LV_KEY_ENTER;
    default:
        return 0;
    }
}

static int send_enter(const struct device *dev, bool pressed)
{
    lv_obj_t *focused = dt_lvgl_group_get_focused_obj(dev);
    if (focused == NULL || lv_obj_has_state(focused, LV_STATE_DISABLED)) {
        return 0;
    }

    if (pressed) {
        int err = dt_lvgl_group_send_key(dev, LV_KEY_ENTER);
        if (err < 0) {
            return err;
        }

        lv_obj_add_state(focused, LV_STATE_PRESSED);
        (void)lv_obj_send_event(focused, LV_EVENT_PRESSED, NULL);
        return 0;
    }

    lv_obj_remove_state(focused, LV_STATE_PRESSED);
    (void)lv_obj_send_event(focused, LV_EVENT_RELEASED, NULL);
    (void)lv_obj_send_event(focused, LV_EVENT_CLICKED, NULL);
    return 0;
}

int dt_lvgl_focus_apply(const struct device *dev, enum dt_lvgl_focus_operation operation, bool pressed)
{
    switch (operation) {
    case DT_LVGL_FOCUS_PREVIOUS:
        if (!pressed) {
            return 0;
        }

        (void)dt_lvgl_group_set_editing(dev, false);
        return dt_lvgl_group_focus_prev(dev);
    case DT_LVGL_FOCUS_NEXT:
        if (!pressed) {
            return 0;
        }

        (void)dt_lvgl_group_set_editing(dev, false);
        return dt_lvgl_group_focus_next(dev);
    case DT_LVGL_FOCUS_EDIT:
        return pressed ? dt_lvgl_group_set_editing(dev, true) : 0;
    case DT_LVGL_FOCUS_NAVIGATE:
        return pressed ? dt_lvgl_group_set_editing(dev, false) : 0;
    case DT_LVGL_FOCUS_TOGGLE_EDIT:
        return pressed ? dt_lvgl_group_toggle_editing(dev) : 0;
    case DT_LVGL_FOCUS_ENTER:
        return send_enter(dev, pressed);
    case DT_LVGL_FOCUS_UP:
    case DT_LVGL_FOCUS_LEFT:
        if (!pressed) {
            return 0;
        }

        if (dt_lvgl_group_is_editing(dev)) {
            return dt_lvgl_group_send_key(dev, lvgl_key_from_focus_operation(operation));
        }

        return dt_lvgl_group_focus_prev(dev);
    case DT_LVGL_FOCUS_DOWN:
    case DT_LVGL_FOCUS_RIGHT:
        if (!pressed) {
            return 0;
        }

        if (dt_lvgl_group_is_editing(dev)) {
            return dt_lvgl_group_send_key(dev, lvgl_key_from_focus_operation(operation));
        }

        return dt_lvgl_group_focus_next(dev);
    case DT_LVGL_FOCUS_ESC:
        return pressed ? dt_lvgl_group_send_key(dev, LV_KEY_ESC) : 0;
    default:
        return -EINVAL;
    }
}

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define DT_LVGL_GROUP_DEFINE(n)                                                                    \
    static const struct dt_lvgl_group_config config_##n = {                                        \
        .wrap = DT_INST_PROP(n, wrap),                                                             \
        .default_group = DT_INST_PROP(n, default_group),                                           \
        .editing = DT_INST_PROP(n, editing),                                                       \
    };                                                                                             \
    static struct dt_lvgl_group_data data_##n;                                                     \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_group_init, NULL, &data_##n, &config_##n, POST_KERNEL,        \
                          DT_LVGL_WIDGET_INIT_PRIO, NULL);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_GROUP_DEFINE)

#endif
