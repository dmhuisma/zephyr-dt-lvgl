#define DT_DRV_COMPAT dt_lvgl_slider

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_slider_config {
    struct dt_lvgl_widget_config common;
    int32_t min;
    int32_t max;
    int32_t value;
    bool has_left_value;
    int32_t left_value;
    uint8_t mode;
    uint8_t orientation;
};

struct dt_lvgl_slider_data {
    struct dt_lvgl_widget_data common;
};

static lv_slider_orientation_t slider_orientation_from_idx(uint8_t idx)
{
    return idx == 1 ? LV_SLIDER_ORIENTATION_VERTICAL : LV_SLIDER_ORIENTATION_HORIZONTAL;
}

static lv_obj_t *dt_lvgl_slider_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_slider_config *cfg = (const struct dt_lvgl_slider_config *)dev->config;

    lv_obj_t *obj = lv_slider_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    lv_slider_set_range(obj, cfg->min, cfg->max);
    lv_slider_set_mode(obj, (lv_slider_mode_t)cfg->mode);
    lv_slider_set_orientation(obj, slider_orientation_from_idx(cfg->orientation));
    if (cfg->has_left_value) {
        lv_slider_set_left_value(obj, cfg->left_value, LV_ANIM_OFF);
    }
    lv_slider_set_value(obj, cfg->value, LV_ANIM_OFF);
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_slider_api = {
    .create = dt_lvgl_slider_create,
};

#define DT_LVGL_SLIDER_VALIDATE(n)                                                                  \
    BUILD_ASSERT(DT_INST_PROP_OR(n, min, 0) <= DT_INST_PROP_OR(n, max, 100),                        \
                 "dt-lvgl slider min must be less than or equal to max");                          \
    BUILD_ASSERT(DT_INST_PROP_OR(n, value, 0) >= DT_INST_PROP_OR(n, min, 0) &&                      \
                 DT_INST_PROP_OR(n, value, 0) <= DT_INST_PROP_OR(n, max, 100),                     \
                 "dt-lvgl slider value must be within min/max");                                  \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, left_value) ||                                          \
                 DT_INST_ENUM_IDX_OR(n, mode, 0) == 2,                                             \
                 "dt-lvgl slider left-value requires mode = \"range\"");                         \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, left_value) ||                                          \
                 (DT_INST_PROP_OR(n, left_value, 0) >= DT_INST_PROP_OR(n, min, 0) &&               \
                  DT_INST_PROP_OR(n, left_value, 0) <= DT_INST_PROP_OR(n, max, 100)),              \
                 "dt-lvgl slider left-value must be within min/max")

#define DT_LVGL_SLIDER_DEFINE(n)                                                                    \
    DT_LVGL_SLIDER_VALIDATE(n);                                                                     \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_slider_config dt_lvgl_slider_config_##n = {                         \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .min = DT_INST_PROP_OR(n, min, 0),                                                          \
        .max = DT_INST_PROP_OR(n, max, 100),                                                        \
        .value = DT_INST_PROP_OR(n, value, 0),                                                      \
        .has_left_value = DT_INST_NODE_HAS_PROP(n, left_value),                                     \
        .left_value = DT_INST_PROP_OR(n, left_value, 0),                                            \
        .mode = DT_INST_ENUM_IDX_OR(n, mode, 0),                                                    \
        .orientation = DT_INST_ENUM_IDX_OR(n, orientation, 0),                                      \
    };                                                                                              \
    static struct dt_lvgl_slider_data dt_lvgl_slider_data_##n;                                      \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_slider_data_##n,                    \
                                 &dt_lvgl_slider_config_##n, &dt_lvgl_slider_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_SLIDER_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
