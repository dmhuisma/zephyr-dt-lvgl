#define DT_DRV_COMPAT dt_lvgl_button

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_button_config {
    struct dt_lvgl_widget_config common;
    const char *text;
    bool checkable;
    bool checked;
};

struct dt_lvgl_button_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_button_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_button_config *cfg = (const struct dt_lvgl_button_config *)dev->config;

    lv_obj_t *obj = lv_button_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    if (cfg->checkable) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
    }
    if (cfg->checked) {
        lv_obj_add_state(obj, LV_STATE_CHECKED);
    }
    dt_lvgl_widget_apply_common(dev, obj);
    if (cfg->text != NULL) {
        lv_obj_t *label = lv_label_create(obj);
        lv_label_set_text(label, cfg->text);
        lv_obj_center(label);
    }
    dt_lvgl_widget_create_children(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_button_api = {
    .create = dt_lvgl_button_create,
};

#define DT_LVGL_BUTTON_DEFINE(n)                                                                    \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_button_config dt_lvgl_button_config_##n = {                         \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .text = DT_INST_PROP_OR(n, text, NULL),                                                     \
        .checkable = DT_INST_PROP_OR(n, checkable, 0),                                              \
        .checked = DT_INST_PROP_OR(n, checked, 0),                                                  \
    };                                                                                              \
    static struct dt_lvgl_button_data dt_lvgl_button_data_##n;                                      \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_button_data_##n,                    \
                                 &dt_lvgl_button_config_##n, &dt_lvgl_button_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_BUTTON_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
