#define DT_DRV_COMPAT dt_lvgl_message_box_button

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_message_box_button, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_message_box_button_config {
    struct dt_lvgl_widget_config common;
    const char *text;
};

struct dt_lvgl_message_box_button_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_message_box_button_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_message_box_button_config *cfg =
        (const struct dt_lvgl_message_box_button_config *)dev->config;

    if (parent == NULL || !lv_obj_check_type(parent, &lv_msgbox_class)) {
        LOG_ERR("Message box button %s must be a child of a dt-lvgl-message-box", dev->name);
        return NULL;
    }

    lv_obj_t *obj = lv_msgbox_add_footer_button(parent, cfg->text);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_message_box_button_api = {
    .create = dt_lvgl_message_box_button_create,
};

#define DT_LVGL_MESSAGE_BOX_BUTTON_DEFINE(n)                                                        \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_message_box_button_config dt_lvgl_message_box_button_config_##n = { \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .text = DT_INST_PROP(n, text),                                                              \
    };                                                                                              \
    static struct dt_lvgl_message_box_button_data dt_lvgl_message_box_button_data_##n;              \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_message_box_button_data_##n,        \
                                 &dt_lvgl_message_box_button_config_##n,                            \
                                 &dt_lvgl_message_box_button_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_MESSAGE_BOX_BUTTON_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
