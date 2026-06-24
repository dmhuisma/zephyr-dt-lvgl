#define DT_DRV_COMPAT zmk_behavior_dt_lvgl_hidden

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <dt_lvgl.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_zmk_behavior_hidden, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

enum dt_lvgl_zmk_hidden_operation {
    DT_LVGL_ZMK_HIDDEN_HIDE,
    DT_LVGL_ZMK_HIDDEN_SHOW,
    DT_LVGL_ZMK_HIDDEN_TOGGLE,
};

struct dt_lvgl_zmk_behavior_hidden_config {
    const struct device *target;
    enum dt_lvgl_zmk_hidden_operation operation;
};

static int invoke_hidden_operation(const struct device *dev)
{
    const struct dt_lvgl_zmk_behavior_hidden_config *cfg =
        (const struct dt_lvgl_zmk_behavior_hidden_config *)dev->config;

    switch (cfg->operation) {
    case DT_LVGL_ZMK_HIDDEN_HIDE:
        return dt_lvgl_widget_set_hidden_async(cfg->target, true);
    case DT_LVGL_ZMK_HIDDEN_SHOW:
        return dt_lvgl_widget_set_hidden_async(cfg->target, false);
    case DT_LVGL_ZMK_HIDDEN_TOGGLE:
        return dt_lvgl_widget_toggle_hidden_async(cfg->target);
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

    int err = invoke_hidden_operation(dev);
    if (err < 0) {
        LOG_WRN("Hidden behavior %s failed: %d", dev->name, err);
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

static const struct behavior_driver_api dt_lvgl_zmk_behavior_hidden_api = {
    .binding_pressed = on_binding_pressed,
    .binding_released = on_binding_released,
};

#define DT_LVGL_ZMK_BEHAVIOR_HIDDEN_DEFINE(n)                                                      \
    static const struct dt_lvgl_zmk_behavior_hidden_config config_##n = {                          \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .operation = DT_INST_ENUM_IDX(n, operation),                                               \
    };                                                                                             \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, &config_##n, POST_KERNEL,                         \
                            DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_zmk_behavior_hidden_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_BEHAVIOR_HIDDEN_DEFINE)

#endif
