#define DT_DRV_COMPAT dt_lvgl_action_screen_load

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <action.h>
#include <dt_lvgl.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_action_screen_load, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_screen_load_config {
    const char *screen_id;
};

#define DT_LVGL_ROOT_DEVICE(node_id) DEVICE_DT_GET(node_id),

static const struct device *const dt_lvgl_roots[] = {
    DT_FOREACH_STATUS_OKAY(dt_lvgl, DT_LVGL_ROOT_DEVICE)
};

static int dt_lvgl_action_screen_load_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_screen_load_now(const struct device *dev)
{
    const struct dt_lvgl_action_screen_load_config *cfg =
        (const struct dt_lvgl_action_screen_load_config *)dev->config;
    int last_err = -ENOENT;

    for (size_t i = 0; i < ARRAY_SIZE(dt_lvgl_roots); i++) {
        int err = dt_lvgl_screen_load_by_id(dt_lvgl_roots[i], cfg->screen_id);
        if (err == 0) {
            return 0;
        }

        if (err != -ENOENT) {
            last_err = err;
        }
    }

    LOG_WRN("Screen id %s not found", cfg->screen_id);
    return last_err;
}

static int dt_lvgl_action_screen_load_invoke(const struct device *dev,
                                             const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    return dt_lvgl_action_screen_load_now(dev);
}

static const struct dt_lvgl_action_api dt_lvgl_action_screen_load_api = {
    .invoke = dt_lvgl_action_screen_load_invoke,
};

#define DT_LVGL_ACTION_SCREEN_LOAD_DEFINE(n)                                                       \
    static const struct dt_lvgl_action_screen_load_config config_##n = {                           \
        .screen_id = DT_INST_PROP(n, screen_id),                                                   \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_screen_load_init, NULL, NULL, &config_##n, POST_KERNEL,\
                          DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_screen_load_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_SCREEN_LOAD_DEFINE)

#endif
