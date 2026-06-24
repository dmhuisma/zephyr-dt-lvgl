#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <dt_lvgl.h>
#include <group.h>
#include <style.h>
#include <widget.h>

LOG_MODULE_REGISTER(dt_lvgl_widget, CONFIG_LOG_DEFAULT_LEVEL);

static uint16_t dt_lvgl_widget_gesture_event_id(lv_event_t *event)
{
    const lv_indev_t *indev = (const lv_indev_t *)lv_event_get_param(event);

    if (indev == NULL) {
        indev = lv_indev_active();
    }
    if (indev == NULL) {
        return DT_LVGL_EVENT_NONE;
    }

    switch (lv_indev_get_gesture_dir(indev)) {
    case LV_DIR_LEFT:
        return DT_LVGL_EVENT_GESTURE_LEFT;
    case LV_DIR_RIGHT:
        return DT_LVGL_EVENT_GESTURE_RIGHT;
    case LV_DIR_TOP:
        return DT_LVGL_EVENT_GESTURE_UP;
    case LV_DIR_BOTTOM:
        return DT_LVGL_EVENT_GESTURE_DOWN;
    default:
        return DT_LVGL_EVENT_NONE;
    }
}

static uint16_t dt_lvgl_widget_event_id(lv_event_t *event)
{
    lv_event_code_t code = lv_event_get_code(event);

    if (code == LV_EVENT_GESTURE) {
        return dt_lvgl_widget_gesture_event_id(event);
    }

    return dt_lvgl_event_from_lvgl(code);
}

static bool dt_lvgl_widget_event_is_gesture(uint16_t event_id)
{
    return event_id == DT_LVGL_EVENT_GESTURE_LEFT ||
           event_id == DT_LVGL_EVENT_GESTURE_RIGHT ||
           event_id == DT_LVGL_EVENT_GESTURE_UP ||
           event_id == DT_LVGL_EVENT_GESTURE_DOWN;
}

static void dt_lvgl_widget_dispatch_event(const struct device *dev, lv_event_t *event,
                                          uint16_t event_id, lv_event_code_t lvgl_code)
{
    const struct dt_lvgl_widget_config *cfg = (const struct dt_lvgl_widget_config *)dev->config;

    struct dt_lvgl_action_context ctx = {
        .source = dev,
        .source_obj = lv_event_get_target(event),
        .lvgl_code = lvgl_code,
        .event = event,
    };

    const struct dt_lvgl_event dt_event = {
        .widget = dev,
        .widget_id = dt_lvgl_widget_id(dev),
        .obj = ctx.source_obj,
        .event = event_id,
        .lvgl_code = lvgl_code,
        .lvgl_event = event,
    };

    dt_lvgl_event_notify(&dt_event);

    for (size_t i = 0; i < cfg->action_count; i++) {
        if (cfg->actions[i].event != event_id) {
            continue;
        }

        int err = dt_lvgl_action_invoke(cfg->actions[i].dev, &ctx);
        if (err < 0) {
            LOG_WRN("Action %s failed for widget %s event %u: %d", cfg->actions[i].dev->name,
                    dev->name, event_id, err);
        }
    }
}

static void dt_lvgl_widget_event_cb(lv_event_t *event)
{
    const struct device *dev = (const struct device *)lv_event_get_user_data(event);
    struct dt_lvgl_widget_data *data = (struct dt_lvgl_widget_data *)dev->data;
    lv_event_code_t code = lv_event_get_code(event);
    uint16_t event_id = dt_lvgl_widget_event_id(event);

    if (dt_lvgl_widget_event_is_gesture(event_id)) {
        data->pending_gesture_event = event_id;
        return;
    }

    if (code == LV_EVENT_RELEASED && data->pending_gesture_event != DT_LVGL_EVENT_NONE) {
        event_id = data->pending_gesture_event;
        data->pending_gesture_event = DT_LVGL_EVENT_NONE;
        dt_lvgl_widget_dispatch_event(dev, event, event_id, LV_EVENT_GESTURE);
        return;
    }

    if (code == LV_EVENT_PRESS_LOST || code == LV_EVENT_CANCEL || code == LV_EVENT_DELETE) {
        data->pending_gesture_event = DT_LVGL_EVENT_NONE;
    }

    if (event_id == DT_LVGL_EVENT_NONE) {
        return;
    }

    dt_lvgl_widget_dispatch_event(dev, event, event_id, code);
}

lv_obj_t *dt_lvgl_widget_get_obj(const struct device *dev)
{
    struct dt_lvgl_widget_data *data = (struct dt_lvgl_widget_data *)dev->data;

    return data->obj;
}

lv_obj_t *dt_lvgl_widget_obj_get(const struct device *widget_dev)
{
    if (widget_dev == NULL) {
        return NULL;
    }

    return dt_lvgl_widget_get_obj(widget_dev);
}

int dt_lvgl_widget_send_event(const struct device *widget_dev, uint16_t event, void *param)
{
    if (widget_dev == NULL) {
        return -EINVAL;
    }

    lv_obj_t *obj = dt_lvgl_widget_get_obj(widget_dev);
    if (obj == NULL) {
        return -ENODEV;
    }

    lv_event_code_t code = dt_lvgl_event_to_lvgl(event);
    if (code == LV_EVENT_ALL) {
        return -ENOTSUP;
    }

    return lv_obj_send_event(obj, code, param) == LV_RESULT_OK ? 0 : -EIO;
}

const char *dt_lvgl_widget_id(const struct device *dev)
{
    const struct dt_lvgl_widget_config *cfg = (const struct dt_lvgl_widget_config *)dev->config;

    return cfg->id;
}

void dt_lvgl_widget_set_obj(const struct device *dev, lv_obj_t *obj)
{
    struct dt_lvgl_widget_data *data = (struct dt_lvgl_widget_data *)dev->data;

    data->obj = obj;
}

lv_obj_t *dt_lvgl_widget_create(const struct device *dev, lv_obj_t *parent)
{
    if (dev == NULL) {
        return NULL;
    }

    lv_obj_t *obj = dt_lvgl_widget_get_obj(dev);
    if (obj != NULL) {
        return obj;
    }

    const struct dt_lvgl_widget_api *api = (const struct dt_lvgl_widget_api *)dev->api;
    if (api == NULL || api->create == NULL) {
        LOG_ERR("Device %s is not a dt-lvgl widget", dev->name);
        return NULL;
    }

    return api->create(dev, parent);
}

void dt_lvgl_widget_apply_common(const struct device *dev, lv_obj_t *obj)
{
    const struct dt_lvgl_widget_config *cfg = (const struct dt_lvgl_widget_config *)dev->config;

    if (cfg->id != NULL) {
        lv_obj_set_user_data(obj, (void *)cfg->id);
    }

    if (cfg->hidden) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    }
    if (cfg->clickable) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICKABLE);
    }
    if (cfg->click_focusable) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    }
    if (cfg->not_click_focusable) {
        lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    }
    if (cfg->scrollable) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    }
    if (cfg->not_scrollable) {
        lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
    }
    if (cfg->scroll_on_focus) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
    }
    if (cfg->not_scroll_on_focus) {
        lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
    }
    if (cfg->gesture_bubble) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_GESTURE_BUBBLE);
    }
    if (cfg->not_gesture_bubble) {
        lv_obj_remove_flag(obj, LV_OBJ_FLAG_GESTURE_BUBBLE);
    }
    if (cfg->disabled) {
        lv_obj_add_state(obj, LV_STATE_DISABLED);
    }

    lv_obj_add_event_cb(obj, dt_lvgl_widget_event_cb, LV_EVENT_ALL, (void *)dev);

    for (size_t i = 0; i < cfg->style_count; i++) {
        const lv_style_t *style = dt_lvgl_style_get(cfg->styles[i].dev);
        if (style != NULL) {
            lv_obj_add_style(obj, style, cfg->styles[i].selector);
        }
    }

    int32_t width = cfg->has_width_pct ? lv_pct(cfg->width_pct) : cfg->width;
    int32_t height = cfg->has_height_pct ? lv_pct(cfg->height_pct) : cfg->height;

    if (cfg->has_width || cfg->has_width_pct) {
        lv_obj_set_width(obj, width);
    }
    if (cfg->has_height || cfg->has_height_pct) {
        lv_obj_set_height(obj, height);
    }

    if (cfg->has_align) {
        lv_obj_align(obj, dt_lvgl_align_from_idx(cfg->align), cfg->align_x, cfg->align_y);
    } else if (cfg->has_x || cfg->has_y) {
        lv_obj_set_pos(obj, cfg->has_x ? cfg->x : 0, cfg->has_y ? cfg->y : 0);
    }

    if (cfg->has_grid_cell) {
        lv_obj_set_grid_cell(obj, dt_lvgl_grid_align_from_idx(cfg->grid_align_self_x),
                             cfg->grid_col, cfg->grid_col_span,
                             dt_lvgl_grid_align_from_idx(cfg->grid_align_self_y),
                             cfg->grid_row, cfg->grid_row_span);
    }

    if (cfg->has_flex_grow) {
        lv_obj_set_flex_grow(obj, cfg->flex_grow);
    }

    if (cfg->group != NULL) {
        int err = dt_lvgl_group_add_obj(cfg->group, obj, cfg->focus_on_create);
        if (err < 0) {
            LOG_WRN("Failed to add widget %s to group %s: %d", dev->name, cfg->group->name, err);
        }
    }
}

void dt_lvgl_widget_create_children(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_widget_config *cfg = (const struct dt_lvgl_widget_config *)dev->config;

    for (size_t i = 0; i < cfg->child_count; i++) {
        (void)dt_lvgl_widget_create(cfg->children[i], parent);
    }
}

lv_align_t dt_lvgl_align_from_idx(uint8_t idx)
{
    static const lv_align_t values[] = {
        LV_ALIGN_CENTER,
        LV_ALIGN_TOP_LEFT,
        LV_ALIGN_TOP_MID,
        LV_ALIGN_TOP_RIGHT,
        LV_ALIGN_LEFT_MID,
        LV_ALIGN_RIGHT_MID,
        LV_ALIGN_BOTTOM_LEFT,
        LV_ALIGN_BOTTOM_MID,
        LV_ALIGN_BOTTOM_RIGHT,
        LV_ALIGN_OUT_TOP_LEFT,
        LV_ALIGN_OUT_TOP_MID,
        LV_ALIGN_OUT_TOP_RIGHT,
        LV_ALIGN_OUT_LEFT_TOP,
        LV_ALIGN_OUT_LEFT_MID,
        LV_ALIGN_OUT_LEFT_BOTTOM,
        LV_ALIGN_OUT_RIGHT_TOP,
        LV_ALIGN_OUT_RIGHT_MID,
        LV_ALIGN_OUT_RIGHT_BOTTOM,
        LV_ALIGN_OUT_BOTTOM_LEFT,
        LV_ALIGN_OUT_BOTTOM_MID,
        LV_ALIGN_OUT_BOTTOM_RIGHT,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_ALIGN_CENTER;
}

lv_grid_align_t dt_lvgl_grid_align_from_idx(uint8_t idx)
{
    static const lv_grid_align_t values[] = {
        LV_GRID_ALIGN_START,
        LV_GRID_ALIGN_CENTER,
        LV_GRID_ALIGN_END,
        LV_GRID_ALIGN_STRETCH,
        LV_GRID_ALIGN_SPACE_BETWEEN,
        LV_GRID_ALIGN_SPACE_AROUND,
        LV_GRID_ALIGN_SPACE_EVENLY,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_GRID_ALIGN_START;
}

lv_flex_flow_t dt_lvgl_flex_flow_from_idx(uint8_t idx)
{
    static const lv_flex_flow_t values[] = {
        LV_FLEX_FLOW_ROW,
        LV_FLEX_FLOW_COLUMN,
        LV_FLEX_FLOW_ROW_WRAP,
        LV_FLEX_FLOW_ROW_REVERSE,
        LV_FLEX_FLOW_COLUMN_REVERSE,
        LV_FLEX_FLOW_COLUMN_WRAP,
        LV_FLEX_FLOW_COLUMN_WRAP_REVERSE,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_FLEX_FLOW_ROW;
}

lv_flex_align_t dt_lvgl_flex_align_from_idx(uint8_t idx)
{
    static const lv_flex_align_t values[] = {
        LV_FLEX_ALIGN_START,
        LV_FLEX_ALIGN_CENTER,
        LV_FLEX_ALIGN_END,
        LV_FLEX_ALIGN_SPACE_EVENLY,
        LV_FLEX_ALIGN_SPACE_AROUND,
        LV_FLEX_ALIGN_SPACE_BETWEEN,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_FLEX_ALIGN_START;
}

int32_t dt_lvgl_grid_track_dsc(int32_t value)
{
    if (value == DT_LVGL_GRID_CONTENT) {
        return LV_GRID_CONTENT;
    }

    if (value <= -1001) {
        return LV_GRID_FR(-1000 - value);
    }

    return value;
}
