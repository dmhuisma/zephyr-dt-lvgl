#include <errno.h>

#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <action.h>
#include <dt-bindings/dt-lvgl/dt-lvgl.h>
#include <dt_lvgl.h>
#include <lvgl_private.h>
#include <widget.h>

LOG_MODULE_REGISTER(dt_lvgl_action, CONFIG_LOG_DEFAULT_LEVEL);

int dt_lvgl_action_invoke(const struct device *dev, const struct dt_lvgl_action_context *ctx)
{
    if (dev == NULL || ctx == NULL) {
        return -EINVAL;
    }

    const struct dt_lvgl_action_api *api = (const struct dt_lvgl_action_api *)dev->api;
    if (api == NULL || api->invoke == NULL) {
        LOG_ERR("Device %s is not a dt-lvgl action", dev->name);
        return -ENOSYS;
    }

    return api->invoke(dev, ctx);
}

uint16_t dt_lvgl_event_from_lvgl(lv_event_code_t code)
{
    switch (code) {
    case LV_EVENT_PRESSED:
        return DT_LVGL_EVENT_PRESSED;
    case LV_EVENT_RELEASED:
        return DT_LVGL_EVENT_RELEASED;
    case LV_EVENT_CLICKED:
        return DT_LVGL_EVENT_CLICKED;
    case LV_EVENT_LONG_PRESSED:
        return DT_LVGL_EVENT_LONG_PRESSED;
    case LV_EVENT_VALUE_CHANGED:
        return DT_LVGL_EVENT_VALUE_CHANGED;
    case LV_EVENT_READY:
        return DT_LVGL_EVENT_READY;
    case LV_EVENT_CANCEL:
        return DT_LVGL_EVENT_CANCEL;
    default:
        return DT_LVGL_EVENT_NONE;
    }
}

lv_event_code_t dt_lvgl_event_to_lvgl(uint16_t event)
{
    switch (event) {
    case DT_LVGL_EVENT_PRESSED:
        return LV_EVENT_PRESSED;
    case DT_LVGL_EVENT_RELEASED:
        return LV_EVENT_RELEASED;
    case DT_LVGL_EVENT_CLICKED:
        return LV_EVENT_CLICKED;
    case DT_LVGL_EVENT_LONG_PRESSED:
        return LV_EVENT_LONG_PRESSED;
    case DT_LVGL_EVENT_VALUE_CHANGED:
        return LV_EVENT_VALUE_CHANGED;
    case DT_LVGL_EVENT_READY:
        return LV_EVENT_READY;
    case DT_LVGL_EVENT_CANCEL:
        return LV_EVENT_CANCEL;
    default:
        return LV_EVENT_ALL;
    }
}

bool dt_lvgl_event_is_supported(uint16_t event)
{
    switch (event) {
    case DT_LVGL_EVENT_PRESSED:
    case DT_LVGL_EVENT_RELEASED:
    case DT_LVGL_EVENT_CLICKED:
    case DT_LVGL_EVENT_LONG_PRESSED:
    case DT_LVGL_EVENT_VALUE_CHANGED:
    case DT_LVGL_EVENT_READY:
    case DT_LVGL_EVENT_CANCEL:
    case DT_LVGL_EVENT_GESTURE_LEFT:
    case DT_LVGL_EVENT_GESTURE_RIGHT:
    case DT_LVGL_EVENT_GESTURE_UP:
    case DT_LVGL_EVENT_GESTURE_DOWN:
        return true;
    default:
        return false;
    }
}

int dt_lvgl_action_get_checked(const struct dt_lvgl_action_context *ctx, bool *checked)
{
    if (ctx == NULL || ctx->source_obj == NULL || checked == NULL) {
        return -EINVAL;
    }

    *checked = lv_obj_has_state(ctx->source_obj, LV_STATE_CHECKED);
    return 0;
}

int dt_lvgl_action_get_value(const struct dt_lvgl_action_context *ctx, int32_t *value)
{
    if (ctx == NULL || ctx->source_obj == NULL || value == NULL) {
        return -EINVAL;
    }

    return dt_lvgl_action_get_obj_value(ctx->source_obj, value);
}

int dt_lvgl_action_get_selected(const struct dt_lvgl_action_context *ctx, uint32_t *selected)
{
    if (ctx == NULL || ctx->source_obj == NULL || selected == NULL) {
        return -EINVAL;
    }

    return dt_lvgl_action_get_obj_selected(ctx->source_obj, selected);
}

int dt_lvgl_action_get_obj_value(lv_obj_t *obj, int32_t *value)
{
    if (obj == NULL || value == NULL) {
        return -EINVAL;
    }

#if LV_USE_SLIDER
    if (lv_obj_check_type(obj, &lv_slider_class)) {
        *value = lv_slider_get_value(obj);
        return 0;
    }
#endif
#if LV_USE_BAR
    if (lv_obj_check_type(obj, &lv_bar_class)) {
        *value = lv_bar_get_value(obj);
        return 0;
    }
#endif
#if LV_USE_ARC
    if (lv_obj_check_type(obj, &lv_arc_class)) {
        *value = lv_arc_get_value(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_get_obj_value_range(lv_obj_t *obj, int32_t *min, int32_t *max)
{
    if (obj == NULL || min == NULL || max == NULL) {
        return -EINVAL;
    }

#if LV_USE_SLIDER
    if (lv_obj_check_type(obj, &lv_slider_class)) {
        *min = lv_slider_get_min_value(obj);
        *max = lv_slider_get_max_value(obj);
        return 0;
    }
#endif
#if LV_USE_BAR
    if (lv_obj_check_type(obj, &lv_bar_class)) {
        *min = lv_bar_get_min_value(obj);
        *max = lv_bar_get_max_value(obj);
        return 0;
    }
#endif
#if LV_USE_ARC
    if (lv_obj_check_type(obj, &lv_arc_class)) {
        *min = lv_arc_get_min_value(obj);
        *max = lv_arc_get_max_value(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_get_obj_selected(lv_obj_t *obj, uint32_t *selected)
{
    if (obj == NULL || selected == NULL) {
        return -EINVAL;
    }

#if LV_USE_DROPDOWN
    if (lv_obj_check_type(obj, &lv_dropdown_class)) {
        *selected = lv_dropdown_get_selected(obj);
        return 0;
    }
#endif
#if LV_USE_ROLLER
    if (lv_obj_check_type(obj, &lv_roller_class)) {
        *selected = lv_roller_get_selected(obj);
        return 0;
    }
#endif
#if LV_USE_TABVIEW
    if (lv_obj_check_type(obj, &lv_tabview_class)) {
        *selected = lv_tabview_get_tab_active(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_get_obj_selected_count(lv_obj_t *obj, uint32_t *count)
{
    if (obj == NULL || count == NULL) {
        return -EINVAL;
    }

#if LV_USE_DROPDOWN
    if (lv_obj_check_type(obj, &lv_dropdown_class)) {
        *count = lv_dropdown_get_option_count(obj);
        return 0;
    }
#endif
#if LV_USE_ROLLER
    if (lv_obj_check_type(obj, &lv_roller_class)) {
        *count = lv_roller_get_option_count(obj);
        return 0;
    }
#endif
#if LV_USE_TABVIEW
    if (lv_obj_check_type(obj, &lv_tabview_class)) {
        *count = lv_tabview_get_tab_count(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_set_checked(lv_obj_t *obj, bool checked)
{
    if (obj == NULL) {
        return -EINVAL;
    }

    if (checked) {
        lv_obj_add_state(obj, LV_STATE_CHECKED);
    } else {
        lv_obj_remove_state(obj, LV_STATE_CHECKED);
    }

    return 0;
}

int dt_lvgl_action_toggle_checked(lv_obj_t *obj)
{
    if (obj == NULL) {
        return -EINVAL;
    }

    lv_obj_has_state(obj, LV_STATE_CHECKED) ? lv_obj_remove_state(obj, LV_STATE_CHECKED)
                                            : lv_obj_add_state(obj, LV_STATE_CHECKED);
    return 0;
}

int dt_lvgl_action_set_value(lv_obj_t *obj, int32_t value, lv_anim_enable_t anim)
{
    if (obj == NULL) {
        return -EINVAL;
    }

#if LV_USE_SLIDER
    if (lv_obj_check_type(obj, &lv_slider_class)) {
        lv_slider_set_value(obj, value, anim);
        return 0;
    }
#endif
#if LV_USE_BAR
    if (lv_obj_check_type(obj, &lv_bar_class)) {
        lv_bar_set_value(obj, value, anim);
        return 0;
    }
#endif
#if LV_USE_ARC
    if (lv_obj_check_type(obj, &lv_arc_class)) {
        lv_arc_set_value(obj, value);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_set_selected(lv_obj_t *obj, uint32_t selected, lv_anim_enable_t anim)
{
    if (obj == NULL) {
        return -EINVAL;
    }

#if LV_USE_DROPDOWN
    if (lv_obj_check_type(obj, &lv_dropdown_class)) {
        lv_dropdown_set_selected(obj, selected, anim);
        return 0;
    }
#endif
#if LV_USE_ROLLER
    if (lv_obj_check_type(obj, &lv_roller_class)) {
        lv_roller_set_selected(obj, selected, anim);
        return 0;
    }
#endif
#if LV_USE_TABVIEW
    if (lv_obj_check_type(obj, &lv_tabview_class)) {
        lv_tabview_set_active(obj, selected, anim);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_set_text(lv_obj_t *obj, const char *text)
{
    if (obj == NULL || text == NULL) {
        return -EINVAL;
    }

#if LV_USE_LABEL
    if (lv_obj_check_type(obj, &lv_label_class)) {
        lv_label_set_text(obj, text);
        return 0;
    }
#endif
#if LV_USE_CHECKBOX
    if (lv_obj_check_type(obj, &lv_checkbox_class)) {
        lv_checkbox_set_text(obj, text);
        return 0;
    }
#endif
#if LV_USE_DROPDOWN
    if (lv_obj_check_type(obj, &lv_dropdown_class)) {
        lv_dropdown_set_text(obj, text);
        return 0;
    }
#endif
#if LV_USE_TEXTAREA
    if (lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_textarea_set_text(obj, text);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_set_hidden(lv_obj_t *obj, bool hidden)
{
    if (obj == NULL) {
        return -EINVAL;
    }

    if (hidden) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
    }

#if LV_USE_MSGBOX
    if (lv_obj_check_type(obj, &lv_msgbox_class)) {
        lv_obj_t *backdrop = lv_obj_get_parent(obj);
        if (backdrop != NULL && lv_obj_check_type(backdrop, &lv_msgbox_backdrop_class)) {
            if (hidden) {
                lv_obj_add_flag(backdrop, LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_remove_flag(backdrop, LV_OBJ_FLAG_HIDDEN);
            }
        }
    }
#endif

    return 0;
}

int dt_lvgl_action_toggle_hidden(lv_obj_t *obj)
{
    if (obj == NULL) {
        return -EINVAL;
    }

    return dt_lvgl_action_set_hidden(obj, !lv_obj_has_flag(obj, LV_OBJ_FLAG_HIDDEN));
}

int dt_lvgl_action_set_disabled(lv_obj_t *obj, bool disabled)
{
    if (obj == NULL) {
        return -EINVAL;
    }

    if (disabled) {
        lv_obj_add_state(obj, LV_STATE_DISABLED);
    } else {
        lv_obj_remove_state(obj, LV_STATE_DISABLED);
    }

    return 0;
}

int dt_lvgl_action_toggle_disabled(lv_obj_t *obj)
{
    if (obj == NULL) {
        return -EINVAL;
    }

    return dt_lvgl_action_set_disabled(obj, !lv_obj_has_state(obj, LV_STATE_DISABLED));
}

int dt_lvgl_action_set_image_src(lv_obj_t *obj, const void *src)
{
    if (obj == NULL || src == NULL) {
        return -EINVAL;
    }

#if LV_USE_IMAGE
    if (lv_obj_check_type(obj, &lv_image_class)) {
        lv_image_set_src(obj, src);
        return 0;
    }
#endif
#if LV_USE_IMAGEBUTTON
    if (lv_obj_check_type(obj, &lv_imagebutton_class)) {
        lv_imagebutton_set_src(obj, LV_IMAGEBUTTON_STATE_RELEASED, NULL, src, NULL);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_set_image_src_symbol(lv_obj_t *obj, const char *src_symbol)
{
    return dt_lvgl_action_set_image_src(obj, src_symbol);
}

int dt_lvgl_action_textarea_add_text(lv_obj_t *obj, const char *text)
{
    if (obj == NULL || text == NULL) {
        return -EINVAL;
    }

#if LV_USE_TEXTAREA
    if (lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_textarea_add_text(obj, text);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_textarea_backspace(lv_obj_t *obj)
{
    if (obj == NULL) {
        return -EINVAL;
    }

#if LV_USE_TEXTAREA
    if (lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_textarea_delete_char(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_textarea_delete_forward(lv_obj_t *obj)
{
    if (obj == NULL) {
        return -EINVAL;
    }

#if LV_USE_TEXTAREA
    if (lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_textarea_delete_char_forward(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_textarea_cursor_left(lv_obj_t *obj)
{
    if (obj == NULL) {
        return -EINVAL;
    }

#if LV_USE_TEXTAREA
    if (lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_textarea_cursor_left(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

int dt_lvgl_action_textarea_cursor_right(lv_obj_t *obj)
{
    if (obj == NULL) {
        return -EINVAL;
    }

#if LV_USE_TEXTAREA
    if (lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_textarea_cursor_right(obj);
        return 0;
    }
#endif

    return -ENOTSUP;
}

static lv_obj_t *obj_from_widget(const struct device *widget_dev)
{
    if (widget_dev == NULL) {
        return NULL;
    }

    return dt_lvgl_widget_get_obj(widget_dev);
}

int dt_lvgl_widget_get_checked(const struct device *widget_dev, bool *checked)
{
    if (checked == NULL) {
        return -EINVAL;
    }

    lv_obj_t *obj = obj_from_widget(widget_dev);
    if (obj == NULL) {
        return -EINVAL;
    }

    *checked = lv_obj_has_state(obj, LV_STATE_CHECKED);
    return 0;
}

int dt_lvgl_widget_get_value(const struct device *widget_dev, int32_t *value)
{
    return dt_lvgl_action_get_obj_value(obj_from_widget(widget_dev), value);
}

int dt_lvgl_widget_get_selected(const struct device *widget_dev, uint32_t *selected)
{
    return dt_lvgl_action_get_obj_selected(obj_from_widget(widget_dev), selected);
}

int dt_lvgl_widget_set_text(const struct device *widget_dev, const char *text)
{
    return dt_lvgl_action_set_text(obj_from_widget(widget_dev), text);
}

int dt_lvgl_widget_set_checked(const struct device *widget_dev, bool checked)
{
    return dt_lvgl_action_set_checked(obj_from_widget(widget_dev), checked);
}

int dt_lvgl_widget_toggle_checked(const struct device *widget_dev)
{
    return dt_lvgl_action_toggle_checked(obj_from_widget(widget_dev));
}

int dt_lvgl_widget_set_value(const struct device *widget_dev, int32_t value, bool anim)
{
    return dt_lvgl_action_set_value(obj_from_widget(widget_dev), value,
                                    anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

int dt_lvgl_widget_adjust_value(const struct device *widget_dev, int32_t delta, bool no_clamp,
                                bool anim)
{
    lv_obj_t *obj = obj_from_widget(widget_dev);
    int32_t value;
    int err = dt_lvgl_action_get_obj_value(obj, &value);
    if (err < 0) {
        return err;
    }

    value += delta;

    if (!no_clamp) {
        int32_t min;
        int32_t max;

        err = dt_lvgl_action_get_obj_value_range(obj, &min, &max);
        if (err < 0) {
            return err;
        }

        value = CLAMP(value, min, max);
    }

    return dt_lvgl_action_set_value(obj, value, anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

int dt_lvgl_widget_set_selected(const struct device *widget_dev, uint32_t selected, bool anim)
{
    return dt_lvgl_action_set_selected(obj_from_widget(widget_dev), selected,
                                       anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

int dt_lvgl_widget_next_selected(const struct device *widget_dev, bool previous, bool wrap,
                                 bool anim)
{
    lv_obj_t *obj = obj_from_widget(widget_dev);
    uint32_t selected;
    uint32_t count;
    int err = dt_lvgl_action_get_obj_selected(obj, &selected);
    if (err < 0) {
        return err;
    }

    err = dt_lvgl_action_get_obj_selected_count(obj, &count);
    if (err < 0) {
        return err;
    }

    if (count == 0) {
        return -ERANGE;
    }

    if (previous) {
        if (selected > 0) {
            selected--;
        } else if (wrap) {
            selected = count - 1;
        }
    } else {
        if (selected + 1 < count) {
            selected++;
        } else if (wrap) {
            selected = 0;
        }
    }

    return dt_lvgl_action_set_selected(obj, selected, anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

int dt_lvgl_widget_set_hidden(const struct device *widget_dev, bool hidden)
{
    return dt_lvgl_action_set_hidden(obj_from_widget(widget_dev), hidden);
}

int dt_lvgl_widget_toggle_hidden(const struct device *widget_dev)
{
    return dt_lvgl_action_toggle_hidden(obj_from_widget(widget_dev));
}

int dt_lvgl_widget_set_disabled(const struct device *widget_dev, bool disabled)
{
    return dt_lvgl_action_set_disabled(obj_from_widget(widget_dev), disabled);
}

int dt_lvgl_widget_toggle_disabled(const struct device *widget_dev)
{
    return dt_lvgl_action_toggle_disabled(obj_from_widget(widget_dev));
}

int dt_lvgl_widget_set_image_src_symbol(const struct device *widget_dev, const char *src_symbol)
{
    return dt_lvgl_action_set_image_src_symbol(obj_from_widget(widget_dev), src_symbol);
}

int dt_lvgl_widget_textarea_add_text(const struct device *widget_dev, const char *text)
{
    return dt_lvgl_action_textarea_add_text(obj_from_widget(widget_dev), text);
}

int dt_lvgl_widget_textarea_backspace(const struct device *widget_dev)
{
    return dt_lvgl_action_textarea_backspace(obj_from_widget(widget_dev));
}

int dt_lvgl_widget_textarea_delete_forward(const struct device *widget_dev)
{
    return dt_lvgl_action_textarea_delete_forward(obj_from_widget(widget_dev));
}

int dt_lvgl_widget_textarea_cursor_left(const struct device *widget_dev)
{
    return dt_lvgl_action_textarea_cursor_left(obj_from_widget(widget_dev));
}

int dt_lvgl_widget_textarea_cursor_right(const struct device *widget_dev)
{
    return dt_lvgl_action_textarea_cursor_right(obj_from_widget(widget_dev));
}
