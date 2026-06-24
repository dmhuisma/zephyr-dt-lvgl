#define DT_DRV_COMPAT dt_lvgl_switch

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_switch_config {
    struct dt_lvgl_widget_config common;
    bool checked;
};

struct dt_lvgl_switch_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_switch_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_switch_config *cfg = (const struct dt_lvgl_switch_config *)dev->config;

    lv_obj_t *obj = lv_switch_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    if (cfg->checked) {
        lv_obj_add_state(obj, LV_STATE_CHECKED);
    }
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_switch_api = {
    .create = dt_lvgl_switch_create,
};

#define DT_LVGL_SWITCH_DEFINE(n)                                                                    \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_switch_config dt_lvgl_switch_config_##n = {                         \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .checked = DT_INST_PROP_OR(n, checked, 0),                                                  \
    };                                                                                              \
    static struct dt_lvgl_switch_data dt_lvgl_switch_data_##n;                                      \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_switch_data_##n,                    \
                                 &dt_lvgl_switch_config_##n, &dt_lvgl_switch_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_SWITCH_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
