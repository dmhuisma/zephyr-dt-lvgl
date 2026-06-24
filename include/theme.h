#ifndef DT_LVGL_THEME_H_
#define DT_LVGL_THEME_H_

#include <zephyr/device.h>
#include <lvgl.h>

lv_theme_t *dt_lvgl_theme_get(const struct device *dev, lv_display_t *display);

#endif /* DT_LVGL_THEME_H_ */
