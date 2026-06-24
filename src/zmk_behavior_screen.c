#define DT_DRV_COMPAT zmk_behavior_dt_lvgl_screen

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <dt_lvgl.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_zmk_behavior_screen, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_zmk_behavior_screen_config {
    const struct device *root;
    const char *screen_id;
};

static int on_binding_pressed(struct zmk_behavior_binding *binding,
                              struct zmk_behavior_binding_event event)
{
    ARG_UNUSED(event);

    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    if (dev == NULL) {
        return -ENODEV;
    }

    const struct dt_lvgl_zmk_behavior_screen_config *cfg =
        (const struct dt_lvgl_zmk_behavior_screen_config *)dev->config;

    int err = dt_lvgl_screen_load_by_id_async(cfg->root, cfg->screen_id);
    if (err < 0) {
        LOG_WRN("Screen behavior %s failed: %d", dev->name, err);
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

static const struct behavior_driver_api dt_lvgl_zmk_behavior_screen_api = {
    .binding_pressed = on_binding_pressed,
    .binding_released = on_binding_released,
};

#define DT_LVGL_ZMK_SCREEN_ROOT(n)                                                                 \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, root), (DEVICE_DT_GET(DT_INST_PHANDLE(n, root))),         \
                (DEVICE_DT_GET(DT_COMPAT_GET_ANY_STATUS_OKAY(dt_lvgl))))

#define DT_LVGL_ZMK_BEHAVIOR_SCREEN_DEFINE(n)                                                      \
    static const struct dt_lvgl_zmk_behavior_screen_config config_##n = {                          \
        .root = DT_LVGL_ZMK_SCREEN_ROOT(n),                                                        \
        .screen_id = DT_INST_PROP(n, screen_id),                                                   \
    };                                                                                             \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, &config_##n, POST_KERNEL,                         \
                            DT_LVGL_WIDGET_INIT_PRIO,                                              \
                            &dt_lvgl_zmk_behavior_screen_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_BEHAVIOR_SCREEN_DEFINE)

#endif
