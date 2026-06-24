#ifndef DT_LVGL_ACTION_H_
#define DT_LVGL_ACTION_H_

#include <stdbool.h>
#include <stdint.h>

#include <lvgl.h>
#include <zephyr/device.h>

struct dt_lvgl_action_context {
    const struct device *source;
    lv_obj_t *source_obj;
    lv_event_code_t lvgl_code;
    lv_event_t *event;
};

struct dt_lvgl_action_ref {
    const struct device *dev;
    uint16_t event;
};

struct dt_lvgl_action_api {
    int (*invoke)(const struct device *dev, const struct dt_lvgl_action_context *ctx);
};

int dt_lvgl_action_invoke(const struct device *dev, const struct dt_lvgl_action_context *ctx);
uint16_t dt_lvgl_event_from_lvgl(lv_event_code_t code);
lv_event_code_t dt_lvgl_event_to_lvgl(uint16_t event);
bool dt_lvgl_event_is_supported(uint16_t event);

int dt_lvgl_action_get_checked(const struct dt_lvgl_action_context *ctx, bool *checked);
int dt_lvgl_action_get_value(const struct dt_lvgl_action_context *ctx, int32_t *value);
int dt_lvgl_action_get_selected(const struct dt_lvgl_action_context *ctx, uint32_t *selected);
int dt_lvgl_action_get_obj_value(lv_obj_t *obj, int32_t *value);
int dt_lvgl_action_get_obj_value_range(lv_obj_t *obj, int32_t *min, int32_t *max);
int dt_lvgl_action_get_obj_selected(lv_obj_t *obj, uint32_t *selected);
int dt_lvgl_action_get_obj_selected_count(lv_obj_t *obj, uint32_t *count);

int dt_lvgl_action_set_checked(lv_obj_t *obj, bool checked);
int dt_lvgl_action_toggle_checked(lv_obj_t *obj);
int dt_lvgl_action_set_value(lv_obj_t *obj, int32_t value, lv_anim_enable_t anim);
int dt_lvgl_action_set_selected(lv_obj_t *obj, uint32_t selected, lv_anim_enable_t anim);
int dt_lvgl_action_set_text(lv_obj_t *obj, const char *text);
int dt_lvgl_action_set_hidden(lv_obj_t *obj, bool hidden);
int dt_lvgl_action_toggle_hidden(lv_obj_t *obj);
int dt_lvgl_action_set_disabled(lv_obj_t *obj, bool disabled);
int dt_lvgl_action_toggle_disabled(lv_obj_t *obj);
int dt_lvgl_action_set_image_src(lv_obj_t *obj, const void *src);
int dt_lvgl_action_set_image_src_symbol(lv_obj_t *obj, const char *src_symbol);
int dt_lvgl_action_textarea_add_text(lv_obj_t *obj, const char *text);
int dt_lvgl_action_textarea_backspace(lv_obj_t *obj);
int dt_lvgl_action_textarea_delete_forward(lv_obj_t *obj);
int dt_lvgl_action_textarea_cursor_left(lv_obj_t *obj);
int dt_lvgl_action_textarea_cursor_right(lv_obj_t *obj);

#endif /* DT_LVGL_ACTION_H_ */
