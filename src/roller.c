#define DT_DRV_COMPAT dt_lvgl_roller

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_roller_config {
    struct dt_lvgl_widget_config common;
    const char *options;
    uint32_t option_count;
    uint32_t selected;
    bool has_visible_row_count;
    uint32_t visible_row_count;
    uint8_t mode;
};

struct dt_lvgl_roller_data {
    struct dt_lvgl_widget_data common;
};

static lv_roller_mode_t roller_mode_from_idx(uint8_t idx)
{
    return idx == 1 ? LV_ROLLER_MODE_INFINITE : LV_ROLLER_MODE_NORMAL;
}

static lv_obj_t *dt_lvgl_roller_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_roller_config *cfg = (const struct dt_lvgl_roller_config *)dev->config;

    lv_obj_t *obj = lv_roller_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_roller_set_options(obj, cfg->options, roller_mode_from_idx(cfg->mode));
    lv_roller_set_selected(obj, cfg->selected, LV_ANIM_OFF);
    if (cfg->has_visible_row_count) {
        lv_roller_set_visible_row_count(obj, cfg->visible_row_count);
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_roller_api = {
    .create = dt_lvgl_roller_create,
};

#define DT_LVGL_ROLLER_OPTIONS_NAME(n) UTIL_CAT(dt_lvgl_roller_options_, n)

#define DT_LVGL_ROLLER_OPTION(idx, n)                                                              \
    COND_CODE_1(IS_EQ(idx, 0),                                                                      \
        (DT_INST_PROP_BY_IDX(n, options, idx)),                                                     \
        ("\n" DT_INST_PROP_BY_IDX(n, options, idx)))

#define DT_LVGL_ROLLER_VALIDATE(n)                                                                 \
    BUILD_ASSERT(DT_INST_PROP_LEN(n, options) > 0,                                                  \
                 "dt-lvgl roller options must contain at least one option");                        \
    BUILD_ASSERT(DT_INST_PROP_OR(n, selected, 0) < DT_INST_PROP_LEN(n, options),                    \
                 "dt-lvgl roller selected must be less than option count");                         \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, visible_row_count) ||                                    \
                 DT_INST_PROP_OR(n, visible_row_count, 0) > 0,                                      \
                 "dt-lvgl roller visible-row-count must be greater than zero")

#define DT_LVGL_ROLLER_DEFINE(n)                                                                   \
    DT_LVGL_ROLLER_VALIDATE(n);                                                                    \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const char DT_LVGL_ROLLER_OPTIONS_NAME(n)[] =                                            \
        LISTIFY(DT_INST_PROP_LEN(n, options), DT_LVGL_ROLLER_OPTION, (), n);                        \
    static const struct dt_lvgl_roller_config dt_lvgl_roller_config_##n = {                         \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .options = DT_LVGL_ROLLER_OPTIONS_NAME(n),                                                  \
        .option_count = DT_INST_PROP_LEN(n, options),                                               \
        .selected = DT_INST_PROP_OR(n, selected, 0),                                                \
        .has_visible_row_count = DT_INST_NODE_HAS_PROP(n, visible_row_count),                       \
        .visible_row_count = DT_INST_PROP_OR(n, visible_row_count, 0),                              \
        .mode = DT_INST_ENUM_IDX_OR(n, mode, 0),                                                    \
    };                                                                                              \
    static struct dt_lvgl_roller_data dt_lvgl_roller_data_##n;                                      \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_roller_data_##n,                    \
                                 &dt_lvgl_roller_config_##n, &dt_lvgl_roller_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ROLLER_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
