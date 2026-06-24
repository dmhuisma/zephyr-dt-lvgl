#define DT_DRV_COMPAT dt_lvgl_action_set_text

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <action.h>
#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_set_text_config {
    const struct device *target;
    const char *text;
};

static int dt_lvgl_action_set_text_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_set_text_invoke(const struct device *dev,
                                          const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    const struct dt_lvgl_action_set_text_config *cfg =
        (const struct dt_lvgl_action_set_text_config *)dev->config;

    return dt_lvgl_action_set_text(dt_lvgl_widget_get_obj(cfg->target), cfg->text);
}

static const struct dt_lvgl_action_api dt_lvgl_action_set_text_api = {
    .invoke = dt_lvgl_action_set_text_invoke,
};

#define DT_LVGL_ACTION_SET_TEXT_DEFINE(n)                                                          \
    static const struct dt_lvgl_action_set_text_config config_##n = {                              \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .text = DT_INST_PROP(n, text),                                                             \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_set_text_init, NULL, NULL, &config_##n, POST_KERNEL,   \
                          DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_set_text_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_SET_TEXT_DEFINE)

#endif
