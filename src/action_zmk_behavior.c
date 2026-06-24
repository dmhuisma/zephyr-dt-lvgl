#define DT_DRV_COMPAT dt_lvgl_action_zmk_behavior

#include <limits.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zmk/behavior.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/keymap.h>

#include <action.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_action_zmk_behavior, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

enum dt_lvgl_zmk_behavior_mode {
    DT_LVGL_ZMK_BEHAVIOR_TAP,
    DT_LVGL_ZMK_BEHAVIOR_PRESS,
    DT_LVGL_ZMK_BEHAVIOR_RELEASE,
};

struct dt_lvgl_action_zmk_behavior_config {
    struct zmk_behavior_binding binding;
    enum dt_lvgl_zmk_behavior_mode mode;
    uint32_t position;
};

static int dt_lvgl_action_zmk_behavior_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int invoke(const struct dt_lvgl_action_zmk_behavior_config *cfg,
                  struct zmk_behavior_binding_event event, bool pressed)
{
    return zmk_behavior_invoke_binding(&cfg->binding, event, pressed);
}

static int dt_lvgl_action_zmk_behavior_invoke(const struct device *dev,
                                              const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    const struct dt_lvgl_action_zmk_behavior_config *cfg =
        (const struct dt_lvgl_action_zmk_behavior_config *)dev->config;

    struct zmk_behavior_binding_event event = {
        .layer = zmk_keymap_highest_layer_active(),
        .position = cfg->position,
        .timestamp = k_uptime_get(),
#if IS_ENABLED(CONFIG_ZMK_SPLIT)
        .source = ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL,
#endif
    };

    switch (cfg->mode) {
    case DT_LVGL_ZMK_BEHAVIOR_TAP: {
        int err = invoke(cfg, event, true);
        if (err < 0) {
            return err;
        }

        return invoke(cfg, event, false);
    }
    case DT_LVGL_ZMK_BEHAVIOR_PRESS:
        return invoke(cfg, event, true);
    case DT_LVGL_ZMK_BEHAVIOR_RELEASE:
        return invoke(cfg, event, false);
    default:
        return -EINVAL;
    }
}

static const struct dt_lvgl_action_api dt_lvgl_action_zmk_behavior_api = {
    .invoke = dt_lvgl_action_zmk_behavior_invoke,
};

#define DT_LVGL_ACTION_ZMK_BEHAVIOR_VALIDATE(n)                                                    \
    BUILD_ASSERT(DT_INST_PROP_LEN(n, bindings) == 1,                                               \
                 "dt-lvgl-action-zmk-behavior requires exactly one behavior binding")

#define DT_LVGL_ACTION_ZMK_BEHAVIOR_DEFINE(n)                                                      \
    DT_LVGL_ACTION_ZMK_BEHAVIOR_VALIDATE(n);                                                       \
    static const struct dt_lvgl_action_zmk_behavior_config config_##n = {                          \
        .binding = ZMK_KEYMAP_EXTRACT_BINDING(0, DT_DRV_INST(n)),                                  \
        .mode = DT_INST_ENUM_IDX_OR(n, mode, DT_LVGL_ZMK_BEHAVIOR_TAP),                            \
        .position = DT_INST_PROP_OR(n, position, INT32_MAX),                                       \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_zmk_behavior_init, NULL, NULL, &config_##n,            \
                          POST_KERNEL, DT_LVGL_WIDGET_INIT_PRIO,                                   \
                          &dt_lvgl_action_zmk_behavior_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_ZMK_BEHAVIOR_DEFINE)

#endif
