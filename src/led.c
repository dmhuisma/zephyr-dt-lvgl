#define DT_DRV_COMPAT dt_lvgl_led

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_led_config {
    struct dt_lvgl_widget_config common;
    bool has_color_hex;
    uint32_t color_hex;
    bool has_brightness;
    uint8_t brightness;
    bool on;
};

struct dt_lvgl_led_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_led_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_led_config *cfg = (const struct dt_lvgl_led_config *)dev->config;

    lv_obj_t *obj = lv_led_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    if (cfg->has_color_hex) {
        lv_led_set_color(obj, lv_color_hex(cfg->color_hex));
    }
    if (cfg->has_brightness) {
        lv_led_set_brightness(obj, cfg->brightness);
    }
    if (cfg->on) {
        lv_led_on(obj);
    } else {
        lv_led_off(obj);
    }
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_led_api = {
    .create = dt_lvgl_led_create,
};

#define DT_LVGL_LED_DEFINE(n)                                                                       \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_led_config dt_lvgl_led_config_##n = {                               \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .has_color_hex = DT_INST_NODE_HAS_PROP(n, color_hex),                                       \
        .color_hex = DT_INST_PROP_OR(n, color_hex, 0),                                              \
        .has_brightness = DT_INST_NODE_HAS_PROP(n, brightness),                                     \
        .brightness = DT_INST_PROP_OR(n, brightness, 255),                                          \
        .on = DT_INST_PROP_OR(n, on, 0),                                                            \
    };                                                                                              \
    static struct dt_lvgl_led_data dt_lvgl_led_data_##n;                                            \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_led_data_##n,                       \
                                 &dt_lvgl_led_config_##n, &dt_lvgl_led_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_LED_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
