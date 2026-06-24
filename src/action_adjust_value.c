#define DT_DRV_COMPAT dt_lvgl_action_adjust_value

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/util.h>

#include <action.h>
#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_adjust_value_config {
    const struct device *target;
    int32_t delta;
    bool no_clamp;
    bool anim;
};

static int dt_lvgl_action_adjust_value_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_adjust_value_invoke(const struct device *dev,
                                              const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    const struct dt_lvgl_action_adjust_value_config *cfg =
        (const struct dt_lvgl_action_adjust_value_config *)dev->config;
    lv_obj_t *target = dt_lvgl_widget_get_obj(cfg->target);
    int32_t value;
    int err = dt_lvgl_action_get_obj_value(target, &value);

    if (err < 0) {
        return err;
    }

    value += cfg->delta;

    if (!cfg->no_clamp) {
        int32_t min;
        int32_t max;

        err = dt_lvgl_action_get_obj_value_range(target, &min, &max);
        if (err < 0) {
            return err;
        }

        value = CLAMP(value, min, max);
    }

    return dt_lvgl_action_set_value(target, value, cfg->anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

static const struct dt_lvgl_action_api dt_lvgl_action_adjust_value_api = {
    .invoke = dt_lvgl_action_adjust_value_invoke,
};

#define DT_LVGL_ACTION_ADJUST_VALUE_DEFINE(n)                                                      \
    static const struct dt_lvgl_action_adjust_value_config config_##n = {                          \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .delta = DT_INST_PROP(n, delta),                                                           \
        .no_clamp = DT_INST_PROP_OR(n, no_clamp, 0),                                               \
        .anim = DT_INST_PROP_OR(n, anim, 0),                                                       \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_adjust_value_init, NULL, NULL, &config_##n,            \
                          POST_KERNEL, DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_adjust_value_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_ADJUST_VALUE_DEFINE)

#endif
