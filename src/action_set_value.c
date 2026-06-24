#define DT_DRV_COMPAT dt_lvgl_action_set_value

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <action.h>
#include <init_priorities.h>
#include <widget.h>

LOG_MODULE_REGISTER(dt_lvgl_action_set_value, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_set_value_config {
    const struct device *target;
    bool source_value;
    int32_t value;
    bool anim;
};

static int dt_lvgl_action_set_value_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_set_value_invoke(const struct device *dev,
                                           const struct dt_lvgl_action_context *ctx)
{
    const struct dt_lvgl_action_set_value_config *cfg =
        (const struct dt_lvgl_action_set_value_config *)dev->config;
    int32_t value = cfg->value;

    if (cfg->source_value) {
        int err = dt_lvgl_action_get_value(ctx, &value);
        if (err < 0) {
            return err;
        }
    }

    return dt_lvgl_action_set_value(dt_lvgl_widget_get_obj(cfg->target), value,
                                    cfg->anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

static const struct dt_lvgl_action_api dt_lvgl_action_set_value_api = {
    .invoke = dt_lvgl_action_set_value_invoke,
};

#define DT_LVGL_ACTION_SET_VALUE_VALIDATE(n)                                                       \
    BUILD_ASSERT(DT_INST_NODE_HAS_PROP(n, value) != DT_INST_PROP_OR(n, source_value, 0),           \
                 "dt-lvgl action-set-value requires exactly one of value or source-value")

#define DT_LVGL_ACTION_SET_VALUE_DEFINE(n)                                                         \
    DT_LVGL_ACTION_SET_VALUE_VALIDATE(n);                                                          \
    static const struct dt_lvgl_action_set_value_config config_##n = {                             \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .source_value = DT_INST_PROP_OR(n, source_value, 0),                                       \
        .value = DT_INST_PROP_OR(n, value, 0),                                                     \
        .anim = DT_INST_PROP_OR(n, anim, 0),                                                       \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_set_value_init, NULL, NULL, &config_##n, POST_KERNEL,  \
                          DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_set_value_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_SET_VALUE_DEFINE)

#endif
