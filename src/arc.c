#define DT_DRV_COMPAT dt_lvgl_arc

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_arc_config {
    struct dt_lvgl_widget_config common;
    int32_t min;
    int32_t max;
    int32_t value;
    int32_t start_angle;
    int32_t end_angle;
    int32_t rotation;
    uint8_t mode;
};

struct dt_lvgl_arc_data {
    struct dt_lvgl_widget_data common;
};

static lv_arc_mode_t arc_mode_from_idx(uint8_t idx)
{
    switch (idx) {
    case 1:
        return LV_ARC_MODE_REVERSE;
    case 2:
        return LV_ARC_MODE_SYMMETRICAL;
    case 0:
    default:
        return LV_ARC_MODE_NORMAL;
    }
}

static lv_obj_t *dt_lvgl_arc_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_arc_config *cfg = (const struct dt_lvgl_arc_config *)dev->config;

    lv_obj_t *obj = lv_arc_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    lv_arc_set_range(obj, cfg->min, cfg->max);
    lv_arc_set_mode(obj, arc_mode_from_idx(cfg->mode));
    lv_arc_set_bg_angles(obj, cfg->start_angle, cfg->end_angle);
    lv_arc_set_rotation(obj, cfg->rotation);
    lv_arc_set_value(obj, cfg->value);
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_arc_api = {
    .create = dt_lvgl_arc_create,
};

#define DT_LVGL_ARC_VALIDATE(n)                                                                     \
    BUILD_ASSERT(DT_INST_PROP_OR(n, min, 0) <= DT_INST_PROP_OR(n, max, 100),                        \
                 "dt-lvgl arc min must be less than or equal to max");                             \
    BUILD_ASSERT(DT_INST_PROP_OR(n, value, 0) >= DT_INST_PROP_OR(n, min, 0) &&                      \
                 DT_INST_PROP_OR(n, value, 0) <= DT_INST_PROP_OR(n, max, 100),                     \
                 "dt-lvgl arc value must be within min/max")

#define DT_LVGL_ARC_DEFINE(n)                                                                       \
    DT_LVGL_ARC_VALIDATE(n);                                                                        \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_arc_config dt_lvgl_arc_config_##n = {                               \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .min = DT_INST_PROP_OR(n, min, 0),                                                          \
        .max = DT_INST_PROP_OR(n, max, 100),                                                        \
        .value = DT_INST_PROP_OR(n, value, 0),                                                      \
        .start_angle = DT_INST_PROP_OR(n, start_angle, 135),                                        \
        .end_angle = DT_INST_PROP_OR(n, end_angle, 45),                                             \
        .rotation = DT_INST_PROP_OR(n, rotation, 0),                                                \
        .mode = DT_INST_ENUM_IDX_OR(n, mode, 0),                                                    \
    };                                                                                              \
    static struct dt_lvgl_arc_data dt_lvgl_arc_data_##n;                                            \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_arc_data_##n,                       \
                                 &dt_lvgl_arc_config_##n, &dt_lvgl_arc_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ARC_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
