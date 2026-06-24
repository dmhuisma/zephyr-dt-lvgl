#ifndef DT_LVGL_GROUP_H_
#define DT_LVGL_GROUP_H_

#include <stdbool.h>

#include <lvgl.h>
#include <zephyr/device.h>

#include <dt_lvgl.h>

lv_group_t *dt_lvgl_group_get(const struct device *dev);
int dt_lvgl_group_add_obj(const struct device *dev, lv_obj_t *obj, bool focus);
int dt_lvgl_group_focus_next(const struct device *dev);
int dt_lvgl_group_focus_prev(const struct device *dev);
int dt_lvgl_group_set_editing(const struct device *dev, bool editing);
int dt_lvgl_group_toggle_editing(const struct device *dev);
int dt_lvgl_group_send_key(const struct device *dev, uint32_t key);
lv_obj_t *dt_lvgl_group_get_focused_obj(const struct device *dev);
bool dt_lvgl_group_is_editing(const struct device *dev);
int dt_lvgl_focus_apply(const struct device *dev, enum dt_lvgl_focus_operation operation,
                        bool pressed);

#endif /* DT_LVGL_GROUP_H_ */
