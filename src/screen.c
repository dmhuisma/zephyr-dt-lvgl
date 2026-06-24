#define DT_DRV_COMPAT dt_lvgl_screen

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_screen_config {
    struct dt_lvgl_widget_config common;
    bool load;
};

struct dt_lvgl_screen_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_screen_create(const struct device *dev, lv_obj_t *parent)
{
    ARG_UNUSED(parent);

    lv_obj_t *obj = lv_obj_create(NULL);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);
    dt_lvgl_widget_create_children(dev, obj);

    return obj;
}

bool dt_lvgl_screen_should_load(const struct device *dev)
{
    const struct dt_lvgl_screen_config *cfg = (const struct dt_lvgl_screen_config *)dev->config;

    return cfg->load;
}

static const struct dt_lvgl_widget_api dt_lvgl_screen_api = {
    .create = dt_lvgl_screen_create,
};

#define DT_LVGL_SCREEN_DEFINE(n)                                                                    \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_screen_config dt_lvgl_screen_config_##n = {                         \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .load = DT_PROP_OR(DT_DRV_INST(n), load, 0),                                                \
    };                                                                                              \
    static struct dt_lvgl_screen_data dt_lvgl_screen_data_##n;                                      \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_screen_data_##n,                    \
                                 &dt_lvgl_screen_config_##n, &dt_lvgl_screen_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_SCREEN_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
