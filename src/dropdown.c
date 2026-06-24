#define DT_DRV_COMPAT dt_lvgl_dropdown

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_dropdown_config {
    struct dt_lvgl_widget_config common;
    const char *options;
    uint32_t option_count;
    uint32_t selected;
    uint8_t dir;
    const char *text;
    const char *symbol;
    bool selected_highlight;
};

struct dt_lvgl_dropdown_data {
    struct dt_lvgl_widget_data common;
};

static lv_dir_t dropdown_dir_from_idx(uint8_t idx)
{
    static const lv_dir_t values[] = {
        LV_DIR_LEFT,
        LV_DIR_RIGHT,
        LV_DIR_TOP,
        LV_DIR_BOTTOM,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_DIR_BOTTOM;
}

static lv_obj_t *dt_lvgl_dropdown_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_dropdown_config *cfg =
        (const struct dt_lvgl_dropdown_config *)dev->config;

    lv_obj_t *obj = lv_dropdown_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_dropdown_set_options_static(obj, cfg->options);
    lv_dropdown_set_selected(obj, cfg->selected, LV_ANIM_OFF);
    lv_dropdown_set_dir(obj, dropdown_dir_from_idx(cfg->dir));
    lv_dropdown_set_selected_highlight(obj, cfg->selected_highlight);

    if (cfg->text != NULL) {
        lv_dropdown_set_text(obj, cfg->text);
    }
    if (cfg->symbol != NULL) {
        lv_dropdown_set_symbol(obj, cfg->symbol);
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_dropdown_api = {
    .create = dt_lvgl_dropdown_create,
};

#define DT_LVGL_DROPDOWN_OPTIONS_NAME(n) UTIL_CAT(dt_lvgl_dropdown_options_, n)

#define DT_LVGL_DROPDOWN_OPTION(idx, n)                                                            \
    COND_CODE_1(IS_EQ(idx, 0),                                                                      \
        (DT_INST_PROP_BY_IDX(n, options, idx)),                                                     \
        ("\n" DT_INST_PROP_BY_IDX(n, options, idx)))

#define DT_LVGL_DROPDOWN_VALIDATE(n)                                                               \
    BUILD_ASSERT(DT_INST_PROP_LEN(n, options) > 0,                                                  \
                 "dt-lvgl dropdown options must contain at least one option");                      \
    BUILD_ASSERT(DT_INST_PROP_OR(n, selected, 0) < DT_INST_PROP_LEN(n, options),                    \
                 "dt-lvgl dropdown selected must be less than option count")

#define DT_LVGL_DROPDOWN_DEFINE(n)                                                                 \
    DT_LVGL_DROPDOWN_VALIDATE(n);                                                                  \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const char DT_LVGL_DROPDOWN_OPTIONS_NAME(n)[] =                                          \
        LISTIFY(DT_INST_PROP_LEN(n, options), DT_LVGL_DROPDOWN_OPTION, (), n);                      \
    static const struct dt_lvgl_dropdown_config dt_lvgl_dropdown_config_##n = {                     \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .options = DT_LVGL_DROPDOWN_OPTIONS_NAME(n),                                                \
        .option_count = DT_INST_PROP_LEN(n, options),                                               \
        .selected = DT_INST_PROP_OR(n, selected, 0),                                                \
        .dir = DT_INST_ENUM_IDX_OR(n, dir, 3),                                                      \
        .text = DT_INST_PROP_OR(n, text, NULL),                                                     \
        .symbol = DT_INST_PROP_OR(n, symbol, NULL),                                                 \
        .selected_highlight = DT_INST_PROP_OR(n, selected_highlight, 0),                            \
    };                                                                                              \
    static struct dt_lvgl_dropdown_data dt_lvgl_dropdown_data_##n;                                  \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_dropdown_data_##n,                  \
                                 &dt_lvgl_dropdown_config_##n, &dt_lvgl_dropdown_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_DROPDOWN_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
