#define DT_DRV_COMPAT dt_lvgl_action_set_selected

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <action.h>
#include <init_priorities.h>
#include <widget.h>

LOG_MODULE_REGISTER(dt_lvgl_action_set_selected, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_set_selected_config {
    const struct device *target;
    bool source_selected;
    uint32_t selected;
    bool anim;
};

static int dt_lvgl_action_set_selected_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_set_selected_invoke(const struct device *dev,
                                              const struct dt_lvgl_action_context *ctx)
{
    const struct dt_lvgl_action_set_selected_config *cfg =
        (const struct dt_lvgl_action_set_selected_config *)dev->config;
    uint32_t selected = cfg->selected;

    if (cfg->source_selected) {
        int err = dt_lvgl_action_get_selected(ctx, &selected);
        if (err < 0) {
            return err;
        }
    }

    return dt_lvgl_action_set_selected(dt_lvgl_widget_get_obj(cfg->target), selected,
                                       cfg->anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

static const struct dt_lvgl_action_api dt_lvgl_action_set_selected_api = {
    .invoke = dt_lvgl_action_set_selected_invoke,
};

#define DT_LVGL_ACTION_SET_SELECTED_VALIDATE(n)                                                    \
    BUILD_ASSERT(DT_INST_NODE_HAS_PROP(n, selected) != DT_INST_PROP_OR(n, source_selected, 0),     \
                 "dt-lvgl action-set-selected requires exactly one of selected or source-selected")

#define DT_LVGL_ACTION_SET_SELECTED_DEFINE(n)                                                      \
    DT_LVGL_ACTION_SET_SELECTED_VALIDATE(n);                                                       \
    static const struct dt_lvgl_action_set_selected_config config_##n = {                          \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .source_selected = DT_INST_PROP_OR(n, source_selected, 0),                                 \
        .selected = DT_INST_PROP_OR(n, selected, 0),                                               \
        .anim = DT_INST_PROP_OR(n, anim, 0),                                                       \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_set_selected_init, NULL, NULL, &config_##n,            \
                          POST_KERNEL, DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_set_selected_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_SET_SELECTED_DEFINE)

#endif
