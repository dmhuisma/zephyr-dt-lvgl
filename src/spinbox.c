#define DT_DRV_COMPAT dt_lvgl_spinbox

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_spinbox_config {
    struct dt_lvgl_widget_config common;
    int32_t min;
    int32_t max;
    int32_t value;
    bool rollover;
    uint32_t digit_count;
    uint32_t separator_position;
    uint32_t step;
    bool has_cursor_pos;
    uint32_t cursor_pos;
    uint8_t digit_step_direction;
};

struct dt_lvgl_spinbox_data {
    struct dt_lvgl_widget_data common;
};

static lv_dir_t spinbox_digit_step_direction_from_idx(uint8_t idx)
{
    return idx == 0 ? LV_DIR_LEFT : LV_DIR_RIGHT;
}

static lv_obj_t *dt_lvgl_spinbox_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_spinbox_config *cfg =
        (const struct dt_lvgl_spinbox_config *)dev->config;

    lv_obj_t *obj = lv_spinbox_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_spinbox_set_range(obj, cfg->min, cfg->max);
    lv_spinbox_set_digit_format(obj, cfg->digit_count, cfg->separator_position);
    lv_spinbox_set_step(obj, cfg->step);
    lv_spinbox_set_rollover(obj, cfg->rollover);
    lv_spinbox_set_digit_step_direction(
        obj, spinbox_digit_step_direction_from_idx(cfg->digit_step_direction));
    lv_spinbox_set_value(obj, cfg->value);
    if (cfg->has_cursor_pos) {
        lv_spinbox_set_cursor_pos(obj, cfg->cursor_pos);
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_spinbox_api = {
    .create = dt_lvgl_spinbox_create,
};

#define DT_LVGL_SPINBOX_VALIDATE(n)                                                                \
    BUILD_ASSERT(DT_INST_PROP_OR(n, min, 0) <= DT_INST_PROP_OR(n, max, 100),                       \
                 "dt-lvgl spinbox min must be less than or equal to max");                        \
    BUILD_ASSERT(DT_INST_PROP_OR(n, value, 0) >= DT_INST_PROP_OR(n, min, 0) &&                     \
                 DT_INST_PROP_OR(n, value, 0) <= DT_INST_PROP_OR(n, max, 100),                    \
                 "dt-lvgl spinbox value must be within min/max");                                \
    BUILD_ASSERT(DT_INST_PROP_OR(n, digit_count, 5) > 0 &&                                         \
                 DT_INST_PROP_OR(n, digit_count, 5) <= LV_SPINBOX_MAX_DIGIT_COUNT,                \
                 "dt-lvgl spinbox digit-count must be between 1 and 10");                         \
    BUILD_ASSERT(DT_INST_PROP_OR(n, separator_position, 0) <=                                      \
                 DT_INST_PROP_OR(n, digit_count, 5),                                               \
                 "dt-lvgl spinbox separator-position must be less than or equal to digit-count"); \
    BUILD_ASSERT(DT_INST_PROP_OR(n, step, 1) > 0,                                                  \
                 "dt-lvgl spinbox step must be greater than zero");                               \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, cursor_pos) ||                                          \
                 DT_INST_PROP(n, cursor_pos) < DT_INST_PROP_OR(n, digit_count, 5),                 \
                 "dt-lvgl spinbox cursor-pos must be less than digit-count")

#define DT_LVGL_SPINBOX_DEFINE(n)                                                                  \
    DT_LVGL_SPINBOX_VALIDATE(n);                                                                   \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_spinbox_config dt_lvgl_spinbox_config_##n = {                      \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .min = DT_INST_PROP_OR(n, min, 0),                                                          \
        .max = DT_INST_PROP_OR(n, max, 100),                                                        \
        .value = DT_INST_PROP_OR(n, value, 0),                                                      \
        .rollover = DT_INST_PROP_OR(n, rollover, 0),                                                \
        .digit_count = DT_INST_PROP_OR(n, digit_count, 5),                                          \
        .separator_position = DT_INST_PROP_OR(n, separator_position, 0),                            \
        .step = DT_INST_PROP_OR(n, step, 1),                                                        \
        .has_cursor_pos = DT_INST_NODE_HAS_PROP(n, cursor_pos),                                     \
        .cursor_pos = DT_INST_PROP_OR(n, cursor_pos, 0),                                            \
        .digit_step_direction = DT_INST_ENUM_IDX_OR(n, digit_step_direction, 1),                    \
    };                                                                                              \
    static struct dt_lvgl_spinbox_data dt_lvgl_spinbox_data_##n;                                    \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_spinbox_data_##n,                  \
                                 &dt_lvgl_spinbox_config_##n, &dt_lvgl_spinbox_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_SPINBOX_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
