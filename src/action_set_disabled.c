#define DT_DRV_COMPAT dt_lvgl_action_set_disabled

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <action.h>
#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_set_disabled_config {
    const struct device *target;
    uint8_t operation;
};

static int dt_lvgl_action_set_disabled_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_set_disabled_invoke(const struct device *dev,
                                              const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    const struct dt_lvgl_action_set_disabled_config *cfg =
        (const struct dt_lvgl_action_set_disabled_config *)dev->config;
    lv_obj_t *target = dt_lvgl_widget_get_obj(cfg->target);

    if (target == NULL) {
        return -EINVAL;
    }

    switch (cfg->operation) {
    case 0:
        return dt_lvgl_action_set_disabled(target, true);
    case 1:
        return dt_lvgl_action_set_disabled(target, false);
    case 2:
        return dt_lvgl_action_set_disabled(target, !lv_obj_has_state(target, LV_STATE_DISABLED));
    default:
        return -EINVAL;
    }
}

static const struct dt_lvgl_action_api dt_lvgl_action_set_disabled_api = {
    .invoke = dt_lvgl_action_set_disabled_invoke,
};

#define DT_LVGL_ACTION_SET_DISABLED_DEFINE(n)                                                      \
    static const struct dt_lvgl_action_set_disabled_config config_##n = {                          \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .operation = DT_INST_ENUM_IDX_OR(n, operation, 2),                                         \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_set_disabled_init, NULL, NULL, &config_##n,            \
                          POST_KERNEL, DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_set_disabled_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_SET_DISABLED_DEFINE)

#endif
