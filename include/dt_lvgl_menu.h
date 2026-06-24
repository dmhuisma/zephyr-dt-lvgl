#ifndef DT_LVGL_MENU_H_
#define DT_LVGL_MENU_H_

#include <lvgl.h>
#include <zephyr/device.h>

int dt_lvgl_menu_cont_apply_load_page(const struct device *dev, lv_obj_t *menu);

#endif /* DT_LVGL_MENU_H_ */
