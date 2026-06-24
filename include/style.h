#ifndef DT_LVGL_STYLE_H_
#define DT_LVGL_STYLE_H_

#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <lvgl.h>

const lv_style_t *dt_lvgl_style_get(const struct device *dev);

#endif /* DT_LVGL_STYLE_H_ */
