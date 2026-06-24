#define DT_DRV_COMPAT zmk_behavior_dt_lvgl_focus

#include <errno.h>
#include <stdbool.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <dt_lvgl.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_zmk_behavior_focus, CONFIG_LOG_DEFAULT_LEVEL);

#define DT_LVGL_ZMK_FOCUS_QUEUE_SIZE 8

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_zmk_behavior_focus_config {
    const struct device *group;
    enum dt_lvgl_focus_operation operation;
};

struct dt_lvgl_zmk_behavior_focus_event {
    bool pressed;
};

struct dt_lvgl_zmk_behavior_focus_data {
    const struct device *dev;
    struct dt_lvgl_async async;
    struct k_msgq queue;
    char queue_buffer[DT_LVGL_ZMK_FOCUS_QUEUE_SIZE *
                      sizeof(struct dt_lvgl_zmk_behavior_focus_event)];
};

static void process_pending(void *user_data)
{
    const struct device *dev = (const struct device *)user_data;
    const struct dt_lvgl_zmk_behavior_focus_config *cfg =
        (const struct dt_lvgl_zmk_behavior_focus_config *)dev->config;
    struct dt_lvgl_zmk_behavior_focus_data *data =
        (struct dt_lvgl_zmk_behavior_focus_data *)dev->data;
    struct dt_lvgl_zmk_behavior_focus_event event;

    while (k_msgq_get(&data->queue, &event, K_NO_WAIT) == 0) {
        (void)dt_lvgl_focus_apply(cfg->group, cfg->operation, event.pressed);
    }
}

static int dt_lvgl_zmk_behavior_focus_init(const struct device *dev)
{
    struct dt_lvgl_zmk_behavior_focus_data *data =
        (struct dt_lvgl_zmk_behavior_focus_data *)dev->data;

    data->dev = dev;
    k_msgq_init(&data->queue, data->queue_buffer,
                sizeof(struct dt_lvgl_zmk_behavior_focus_event),
                DT_LVGL_ZMK_FOCUS_QUEUE_SIZE);
    dt_lvgl_async_init(&data->async, process_pending, (void *)dev);

    return 0;
}

static int enqueue(const struct device *dev, bool pressed)
{
    struct dt_lvgl_zmk_behavior_focus_data *data =
        (struct dt_lvgl_zmk_behavior_focus_data *)dev->data;
    struct dt_lvgl_zmk_behavior_focus_event event = {
        .pressed = pressed,
    };

    int err = k_msgq_put(&data->queue, &event, K_NO_WAIT);
    if (err < 0) {
        LOG_WRN("Dropping ZMK focus behavior event for %s: %d", dev->name, err);
        return err;
    }

    err = dt_lvgl_async_submit(&data->async);
    if (err < 0 && err != -EALREADY) {
        LOG_WRN("Failed to schedule ZMK focus behavior for %s: %d", dev->name, err);
        return err;
    }

    return 0;
}

static int on_binding_pressed(struct zmk_behavior_binding *binding,
                              struct zmk_behavior_binding_event event)
{
    ARG_UNUSED(event);

    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    if (dev == NULL) {
        return -ENODEV;
    }

    int err = enqueue(dev, true);
    return err < 0 ? err : ZMK_BEHAVIOR_OPAQUE;
}

static int on_binding_released(struct zmk_behavior_binding *binding,
                               struct zmk_behavior_binding_event event)
{
    ARG_UNUSED(event);

    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    if (dev == NULL) {
        return -ENODEV;
    }

    int err = enqueue(dev, false);
    return err < 0 ? err : ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api dt_lvgl_zmk_behavior_focus_api = {
    .binding_pressed = on_binding_pressed,
    .binding_released = on_binding_released,
};

#define DT_LVGL_ZMK_BEHAVIOR_FOCUS_DEFINE(n)                                                       \
    static const struct dt_lvgl_zmk_behavior_focus_config config_##n = {                           \
        .group = DEVICE_DT_GET(DT_INST_PHANDLE(n, group)),                                         \
        .operation = DT_INST_ENUM_IDX(n, operation),                                               \
    };                                                                                             \
    static struct dt_lvgl_zmk_behavior_focus_data data_##n;                                        \
    BEHAVIOR_DT_INST_DEFINE(n, dt_lvgl_zmk_behavior_focus_init, NULL, &data_##n, &config_##n,      \
                            POST_KERNEL, DT_LVGL_WIDGET_INIT_PRIO,                                 \
                            &dt_lvgl_zmk_behavior_focus_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_BEHAVIOR_FOCUS_DEFINE)

#endif
