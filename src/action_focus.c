#define DT_DRV_COMPAT dt_lvgl_action_focus

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <action.h>
#include <group.h>
#include <init_priorities.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

enum dt_lvgl_action_focus_operation {
    DT_LVGL_ACTION_FOCUS_NEXT,
    DT_LVGL_ACTION_FOCUS_PREVIOUS,
    DT_LVGL_ACTION_FOCUS_EDIT,
    DT_LVGL_ACTION_FOCUS_NAVIGATE,
    DT_LVGL_ACTION_FOCUS_TOGGLE_EDIT,
};

struct dt_lvgl_action_focus_config {
    const struct device *group;
    enum dt_lvgl_action_focus_operation operation;
};

static int dt_lvgl_action_focus_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_focus_invoke(const struct device *dev,
                                       const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    const struct dt_lvgl_action_focus_config *cfg =
        (const struct dt_lvgl_action_focus_config *)dev->config;

    switch (cfg->operation) {
    case DT_LVGL_ACTION_FOCUS_NEXT:
        return dt_lvgl_focus_apply(cfg->group, DT_LVGL_FOCUS_NEXT, true);
    case DT_LVGL_ACTION_FOCUS_PREVIOUS:
        return dt_lvgl_focus_apply(cfg->group, DT_LVGL_FOCUS_PREVIOUS, true);
    case DT_LVGL_ACTION_FOCUS_EDIT:
        return dt_lvgl_focus_apply(cfg->group, DT_LVGL_FOCUS_EDIT, true);
    case DT_LVGL_ACTION_FOCUS_NAVIGATE:
        return dt_lvgl_focus_apply(cfg->group, DT_LVGL_FOCUS_NAVIGATE, true);
    case DT_LVGL_ACTION_FOCUS_TOGGLE_EDIT:
        return dt_lvgl_focus_apply(cfg->group, DT_LVGL_FOCUS_TOGGLE_EDIT, true);
    default:
        return -EINVAL;
    }
}

static const struct dt_lvgl_action_api dt_lvgl_action_focus_api = {
    .invoke = dt_lvgl_action_focus_invoke,
};

#define DT_LVGL_ACTION_FOCUS_DEFINE(n)                                                            \
    static const struct dt_lvgl_action_focus_config config_##n = {                                 \
        .group = DEVICE_DT_GET(DT_INST_PHANDLE(n, group)),                                         \
        .operation = DT_INST_ENUM_IDX(n, operation),                                               \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_focus_init, NULL, NULL, &config_##n, POST_KERNEL,      \
                          DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_focus_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_FOCUS_DEFINE)

#endif
