#define DT_DRV_COMPAT dt_lvgl_input_keypad

#include <errno.h>
#include <stdbool.h>
#include <stdint.h>

#include <lvgl.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <dt_lvgl.h>
#include <group.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_input_keypad, CONFIG_LOG_DEFAULT_LEVEL);

#define DT_LVGL_INPUT_KEYPAD_QUEUE_SIZE 8

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_input_keypad_mapping {
    uint16_t input_code;
    enum dt_lvgl_focus_operation operation;
};

struct dt_lvgl_input_keypad_config {
    const struct device *group;
    const struct dt_lvgl_input_keypad_mapping *mappings;
    size_t mapping_count;
};

struct dt_lvgl_input_keypad_queued_event {
    enum dt_lvgl_focus_operation operation;
    bool pressed;
};

struct dt_lvgl_input_keypad_data {
    const struct device *dev;
    struct dt_lvgl_async async;
    struct k_msgq queue;
    char queue_buffer[DT_LVGL_INPUT_KEYPAD_QUEUE_SIZE *
                      sizeof(struct dt_lvgl_input_keypad_queued_event)];
};

static void process_event(const struct device *dev,
                          const struct dt_lvgl_input_keypad_queued_event *event)
{
    const struct dt_lvgl_input_keypad_config *cfg =
        (const struct dt_lvgl_input_keypad_config *)dev->config;

    (void)dt_lvgl_focus_apply(cfg->group, event->operation, event->pressed);
}

static void process_pending(void *user_data)
{
    const struct device *dev = (const struct device *)user_data;
    struct dt_lvgl_input_keypad_data *data = (struct dt_lvgl_input_keypad_data *)dev->data;
    struct dt_lvgl_input_keypad_queued_event event;

    while (k_msgq_get(&data->queue, &event, K_NO_WAIT) == 0) {
        process_event(dev, &event);
    }
}

static int dt_lvgl_input_keypad_init(const struct device *dev)
{
    struct dt_lvgl_input_keypad_data *data = (struct dt_lvgl_input_keypad_data *)dev->data;

    data->dev = dev;
    k_msgq_init(&data->queue, data->queue_buffer,
                sizeof(struct dt_lvgl_input_keypad_queued_event),
                DT_LVGL_INPUT_KEYPAD_QUEUE_SIZE);
    dt_lvgl_async_init(&data->async, process_pending, (void *)dev);

    return 0;
}

static const struct dt_lvgl_input_keypad_mapping *find_mapping(const struct device *dev,
                                                               uint16_t input_code)
{
    const struct dt_lvgl_input_keypad_config *cfg =
        (const struct dt_lvgl_input_keypad_config *)dev->config;

    for (size_t i = 0; i < cfg->mapping_count; i++) {
        if (cfg->mappings[i].input_code == input_code) {
            return &cfg->mappings[i];
        }
    }

    return NULL;
}

static void dt_lvgl_input_keypad_cb(struct input_event *event, void *user_data)
{
    const struct device *dev = (const struct device *)user_data;
    struct dt_lvgl_input_keypad_data *data = (struct dt_lvgl_input_keypad_data *)dev->data;

    if (event->type != INPUT_EV_KEY) {
        return;
    }

    const struct dt_lvgl_input_keypad_mapping *mapping = find_mapping(dev, event->code);
    if (mapping == NULL) {
        return;
    }

    struct dt_lvgl_input_keypad_queued_event queued = {
        .operation = mapping->operation,
        .pressed = event->value != 0,
    };

    int err = k_msgq_put(&data->queue, &queued, K_NO_WAIT);
    if (err < 0) {
        LOG_WRN("Dropping keypad input event for %s code %u: %d", dev->name, event->code, err);
        return;
    }

    err = dt_lvgl_async_submit(&data->async);
    if (err < 0 && err != -EALREADY) {
        LOG_WRN("Failed to schedule keypad input processing for %s: %d", dev->name, err);
    }
}

#define DT_LVGL_INPUT_KEYPAD_MAPPINGS_NAME(n) UTIL_CAT(dt_lvgl_input_keypad_mappings_, n)

#define DT_LVGL_INPUT_KEYPAD_MAPPING(child)                                                        \
    {                                                                                              \
        .input_code = DT_PROP(child, input_code),                                                   \
        .operation = DT_ENUM_IDX(child, operation),                                                 \
    },

#define DT_LVGL_INPUT_KEYPAD_MAPPINGS_DEFINE(n)                                                    \
    COND_CODE_1(UTIL_BOOL(DT_INST_CHILD_NUM_STATUS_OKAY(n)),                                       \
        (static const struct dt_lvgl_input_keypad_mapping                                           \
             DT_LVGL_INPUT_KEYPAD_MAPPINGS_NAME(n)[] = {                                           \
                 DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_INPUT_KEYPAD_MAPPING)        \
             };),                                                                                  \
        ())

#define DT_LVGL_INPUT_KEYPAD_MAPPINGS_PTR(n)                                                       \
    COND_CODE_1(UTIL_BOOL(DT_INST_CHILD_NUM_STATUS_OKAY(n)),                                       \
        (DT_LVGL_INPUT_KEYPAD_MAPPINGS_NAME(n)),                                                   \
        (NULL))

#define DT_LVGL_INPUT_KEYPAD_DEFINE(n)                                                             \
    DT_LVGL_INPUT_KEYPAD_MAPPINGS_DEFINE(n)                                                        \
    static const struct dt_lvgl_input_keypad_config config_##n = {                                 \
        .group = DEVICE_DT_GET(DT_INST_PHANDLE(n, group)),                                         \
        .mappings = DT_LVGL_INPUT_KEYPAD_MAPPINGS_PTR(n),                                          \
        .mapping_count = DT_INST_CHILD_NUM_STATUS_OKAY(n),                                         \
    };                                                                                             \
    static struct dt_lvgl_input_keypad_data data_##n;                                              \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_input_keypad_init, NULL, &data_##n, &config_##n, POST_KERNEL, \
                          DT_LVGL_WIDGET_INIT_PRIO, NULL);                                         \
    INPUT_CALLBACK_DEFINE_NAMED(DEVICE_DT_GET(DT_INST_PHANDLE(n, input)),                         \
                                dt_lvgl_input_keypad_cb, (void *)DEVICE_DT_GET(DT_DRV_INST(n)),    \
                                dt_lvgl_input_keypad_cb_##n);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_INPUT_KEYPAD_DEFINE)

#endif
