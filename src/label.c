#define DT_DRV_COMPAT dt_lvgl_label

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_label_config {
    struct dt_lvgl_widget_config common;
    const char *text;
    bool has_long_mode;
    uint8_t long_mode;
    bool recolor;
};

struct dt_lvgl_label_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_label_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_label_config *cfg = (const struct dt_lvgl_label_config *)dev->config;

    lv_obj_t *obj = lv_label_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    lv_label_set_text(obj, cfg->text);
    if (cfg->has_long_mode) {
        lv_label_set_long_mode(obj, (lv_label_long_mode_t)cfg->long_mode);
    }
    lv_label_set_recolor(obj, cfg->recolor);
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_label_api = {
    .create = dt_lvgl_label_create,
};

#define DT_LVGL_LABEL_DEFINE(n)                                                                     \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_label_config dt_lvgl_label_config_##n = {                           \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .text = DT_INST_PROP(n, text),                                                              \
        .has_long_mode = DT_INST_NODE_HAS_PROP(n, long_mode),                                       \
        .long_mode = DT_INST_ENUM_IDX_OR(n, long_mode, 0),                                          \
        .recolor = DT_INST_PROP_OR(n, recolor, 0),                                                  \
    };                                                                                              \
    static struct dt_lvgl_label_data dt_lvgl_label_data_##n;                                        \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_label_data_##n,                     \
                                 &dt_lvgl_label_config_##n, &dt_lvgl_label_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_LABEL_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
