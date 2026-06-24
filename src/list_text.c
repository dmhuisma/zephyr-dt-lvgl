#define DT_DRV_COMPAT dt_lvgl_list_text

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_list_text, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_list_text_config {
    struct dt_lvgl_widget_config common;
    const char *text;
};

struct dt_lvgl_list_text_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_list_text_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_list_text_config *cfg =
        (const struct dt_lvgl_list_text_config *)dev->config;

    if (parent == NULL || !lv_obj_check_type(parent, &lv_list_class)) {
        LOG_ERR("List text %s must be a child of a dt-lvgl-list", dev->name);
        return NULL;
    }

    lv_obj_t *obj = lv_list_add_text(parent, cfg->text);
    dt_lvgl_widget_set_obj(dev, obj);

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_list_text_api = {
    .create = dt_lvgl_list_text_create,
};

#define DT_LVGL_LIST_TEXT_DEFINE(n)                                                                \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_list_text_config dt_lvgl_list_text_config_##n = {                  \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .text = DT_INST_PROP(n, text),                                                              \
    };                                                                                              \
    static struct dt_lvgl_list_text_data dt_lvgl_list_text_data_##n;                                \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_list_text_data_##n,                \
                                 &dt_lvgl_list_text_config_##n, &dt_lvgl_list_text_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_LIST_TEXT_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
