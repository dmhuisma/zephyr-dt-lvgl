#define DT_DRV_COMPAT zmk_behavior_dt_lvgl_textarea

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <dt_lvgl.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_zmk_behavior_textarea, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

enum dt_lvgl_zmk_textarea_operation {
    DT_LVGL_ZMK_TEXTAREA_SET_TEXT,
    DT_LVGL_ZMK_TEXTAREA_ADD_TEXT,
    DT_LVGL_ZMK_TEXTAREA_BACKSPACE,
    DT_LVGL_ZMK_TEXTAREA_DELETE_FORWARD,
    DT_LVGL_ZMK_TEXTAREA_CURSOR_LEFT,
    DT_LVGL_ZMK_TEXTAREA_CURSOR_RIGHT,
};

struct dt_lvgl_zmk_behavior_textarea_config {
    const struct device *textarea;
    enum dt_lvgl_zmk_textarea_operation operation;
    const char *text;
};

static int invoke_textarea_operation(const struct device *dev)
{
    const struct dt_lvgl_zmk_behavior_textarea_config *cfg =
        (const struct dt_lvgl_zmk_behavior_textarea_config *)dev->config;

    switch (cfg->operation) {
    case DT_LVGL_ZMK_TEXTAREA_SET_TEXT:
        return dt_lvgl_widget_set_text_async(cfg->textarea, cfg->text);
    case DT_LVGL_ZMK_TEXTAREA_ADD_TEXT:
        return dt_lvgl_widget_textarea_add_text_async(cfg->textarea, cfg->text);
    case DT_LVGL_ZMK_TEXTAREA_BACKSPACE:
        return dt_lvgl_widget_textarea_backspace_async(cfg->textarea);
    case DT_LVGL_ZMK_TEXTAREA_DELETE_FORWARD:
        return dt_lvgl_widget_textarea_delete_forward_async(cfg->textarea);
    case DT_LVGL_ZMK_TEXTAREA_CURSOR_LEFT:
        return dt_lvgl_widget_textarea_cursor_left_async(cfg->textarea);
    case DT_LVGL_ZMK_TEXTAREA_CURSOR_RIGHT:
        return dt_lvgl_widget_textarea_cursor_right_async(cfg->textarea);
    default:
        return -EINVAL;
    }
}

static int on_binding_pressed(struct zmk_behavior_binding *binding,
                              struct zmk_behavior_binding_event event)
{
    ARG_UNUSED(event);

    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    if (dev == NULL) {
        return -ENODEV;
    }

    int err = invoke_textarea_operation(dev);
    if (err < 0) {
        LOG_WRN("Textarea behavior %s failed: %d", dev->name, err);
        return err;
    }

    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_binding_released(struct zmk_behavior_binding *binding,
                               struct zmk_behavior_binding_event event)
{
    ARG_UNUSED(binding);
    ARG_UNUSED(event);

    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api dt_lvgl_zmk_behavior_textarea_api = {
    .binding_pressed = on_binding_pressed,
    .binding_released = on_binding_released,
};

#define DT_LVGL_ZMK_TEXTAREA_VALIDATE(n)                                                           \
    BUILD_ASSERT((DT_INST_ENUM_IDX(n, operation) != DT_LVGL_ZMK_TEXTAREA_SET_TEXT &&               \
                  DT_INST_ENUM_IDX(n, operation) != DT_LVGL_ZMK_TEXTAREA_ADD_TEXT) ||              \
                 DT_INST_NODE_HAS_PROP(n, text),                                                   \
                 "dt-lvgl ZMK textarea set-text/add-text operations require text")

#define DT_LVGL_ZMK_BEHAVIOR_TEXTAREA_DEFINE(n)                                                    \
    DT_LVGL_ZMK_TEXTAREA_VALIDATE(n);                                                              \
    static const struct dt_lvgl_zmk_behavior_textarea_config config_##n = {                        \
        .textarea = DEVICE_DT_GET(DT_INST_PHANDLE(n, textarea)),                                   \
        .operation = DT_INST_ENUM_IDX(n, operation),                                               \
        .text = DT_INST_PROP_OR(n, text, NULL),                                                    \
    };                                                                                             \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, &config_##n, POST_KERNEL,                         \
                            DT_LVGL_WIDGET_INIT_PRIO,                                              \
                            &dt_lvgl_zmk_behavior_textarea_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_BEHAVIOR_TEXTAREA_DEFINE)

#endif
