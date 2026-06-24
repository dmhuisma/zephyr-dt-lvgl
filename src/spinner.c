#define DT_DRV_COMPAT dt_lvgl_spinner

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_spinner_config {
    struct dt_lvgl_widget_config common;
    uint32_t spin_time_ms;
    uint32_t arc_length_deg;
};

struct dt_lvgl_spinner_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_spinner_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_spinner_config *cfg = (const struct dt_lvgl_spinner_config *)dev->config;

    lv_obj_t *obj = lv_spinner_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    lv_spinner_set_anim_params(obj, cfg->spin_time_ms, cfg->arc_length_deg);
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_spinner_api = {
    .create = dt_lvgl_spinner_create,
};

#define DT_LVGL_SPINNER_DEFINE(n)                                                                   \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_spinner_config dt_lvgl_spinner_config_##n = {                       \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .spin_time_ms = DT_INST_PROP_OR(n, spin_time_ms, 1000),                                     \
        .arc_length_deg = DT_INST_PROP_OR(n, arc_length_deg, 200),                                  \
    };                                                                                              \
    static struct dt_lvgl_spinner_data dt_lvgl_spinner_data_##n;                                    \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_spinner_data_##n,                   \
                                 &dt_lvgl_spinner_config_##n, &dt_lvgl_spinner_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_SPINNER_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
