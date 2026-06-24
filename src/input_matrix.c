#define DT_DRV_COMPAT dt_lvgl_input_matrix

#include <lvgl.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/dt-bindings/input/input-event-codes.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <init_priorities.h>
#include <input_matrix.h>
#include <widget.h>

LOG_MODULE_REGISTER(dt_lvgl_input_matrix, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

enum dt_lvgl_input_matrix_event_mode {
    DT_LVGL_INPUT_MATRIX_PRESS_RELEASE,
    DT_LVGL_INPUT_MATRIX_ACTIVE_TAP,
};

struct dt_lvgl_input_matrix_mapping {
    const struct device *matrix;
    const struct device *widget;
    uint16_t row;
    uint16_t column;
    uint8_t event;
};

struct dt_lvgl_input_matrix_config {
    uint16_t rows;
    uint16_t columns;
    const struct dt_lvgl_input_matrix_mapping *mappings;
    size_t mapping_count;
};

struct dt_lvgl_input_matrix_data {
    bool attached;
};

static int dt_lvgl_input_matrix_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static void dt_lvgl_input_matrix_report(const struct dt_lvgl_input_matrix_mapping *mapping,
                                        bool pressed)
{
    int err;

    err = input_report_abs(mapping->matrix, INPUT_ABS_X, mapping->column, false, K_NO_WAIT);
    if (err < 0) {
        LOG_WRN("Failed to report matrix column %u: %d", mapping->column, err);
        return;
    }

    err = input_report_abs(mapping->matrix, INPUT_ABS_Y, mapping->row, false, K_NO_WAIT);
    if (err < 0) {
        LOG_WRN("Failed to report matrix row %u: %d", mapping->row, err);
        return;
    }

    err = input_report_key(mapping->matrix, INPUT_BTN_TOUCH, pressed, true, K_NO_WAIT);
    if (err < 0) {
        LOG_WRN("Failed to report matrix touch state %d: %d", pressed, err);
    }
}

static void dt_lvgl_input_matrix_tap(const struct dt_lvgl_input_matrix_mapping *mapping)
{
    dt_lvgl_input_matrix_report(mapping, true);
    dt_lvgl_input_matrix_report(mapping, false);
}

static void dt_lvgl_input_matrix_event_cb(lv_event_t *event)
{
    const struct dt_lvgl_input_matrix_mapping *mapping =
        (const struct dt_lvgl_input_matrix_mapping *)lv_event_get_user_data(event);
    lv_event_code_t code = lv_event_get_code(event);
    lv_obj_t *target = lv_event_get_target(event);

    if (mapping == NULL) {
        return;
    }

    switch (mapping->event) {
    case DT_LVGL_INPUT_MATRIX_PRESS_RELEASE:
        if (code == LV_EVENT_PRESSED) {
            dt_lvgl_input_matrix_report(mapping, true);
        } else if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) {
            dt_lvgl_input_matrix_report(mapping, false);
        }
        break;
    case DT_LVGL_INPUT_MATRIX_ACTIVE_TAP:
        if (code == LV_EVENT_VALUE_CHANGED && lv_obj_has_state(target, LV_STATE_CHECKED)) {
            dt_lvgl_input_matrix_tap(mapping);
        }
        break;
    default:
        break;
    }
}

static void dt_lvgl_input_matrix_attach(const struct device *dev)
{
    const struct dt_lvgl_input_matrix_config *cfg =
        (const struct dt_lvgl_input_matrix_config *)dev->config;
    struct dt_lvgl_input_matrix_data *data = (struct dt_lvgl_input_matrix_data *)dev->data;

    if (data->attached) {
        return;
    }

    for (size_t i = 0; i < cfg->mapping_count; i++) {
        const struct dt_lvgl_input_matrix_mapping *mapping = &cfg->mappings[i];
        lv_obj_t *obj = dt_lvgl_widget_get_obj(mapping->widget);

        if (obj == NULL) {
            LOG_ERR("Input mapping %s[%u,%u] references widget %s before it was created",
                    dev->name, mapping->row, mapping->column, mapping->widget->name);
            continue;
        }

        lv_obj_add_event_cb(obj, dt_lvgl_input_matrix_event_cb, LV_EVENT_PRESSED,
                            (void *)mapping);
        lv_obj_add_event_cb(obj, dt_lvgl_input_matrix_event_cb, LV_EVENT_RELEASED,
                            (void *)mapping);
        lv_obj_add_event_cb(obj, dt_lvgl_input_matrix_event_cb, LV_EVENT_PRESS_LOST,
                            (void *)mapping);
        lv_obj_add_event_cb(obj, dt_lvgl_input_matrix_event_cb, LV_EVENT_VALUE_CHANGED,
                            (void *)mapping);

    }

    data->attached = true;
}

#define DT_LVGL_INPUT_MATRIX_MAPPINGS_NAME(n) UTIL_CAT(dt_lvgl_input_matrix_mappings_, n)

#define DT_LVGL_INPUT_MATRIX_MAPPING(child)                                                        \
    {                                                                                              \
        .matrix = DEVICE_DT_GET(DT_PARENT(child)),                                                 \
        .widget = DEVICE_DT_GET(DT_PHANDLE(child, widget)),                                        \
        .row = DT_PROP(child, row),                                                                \
        .column = DT_PROP(child, column),                                                          \
        .event = DT_ENUM_IDX_OR(child, event, DT_LVGL_INPUT_MATRIX_PRESS_RELEASE),                 \
    },

#define DT_LVGL_INPUT_MATRIX_MAPPINGS_DEFINE(n)                                                    \
    COND_CODE_1(UTIL_BOOL(DT_INST_CHILD_NUM_STATUS_OKAY(n)),                                       \
        (static const struct dt_lvgl_input_matrix_mapping                                          \
             DT_LVGL_INPUT_MATRIX_MAPPINGS_NAME(n)[] = {                                          \
                 DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_INPUT_MATRIX_MAPPING)       \
             };),                                                                                  \
        ())

#define DT_LVGL_INPUT_MATRIX_MAPPINGS_PTR(n)                                                       \
    COND_CODE_1(UTIL_BOOL(DT_INST_CHILD_NUM_STATUS_OKAY(n)),                                       \
        (DT_LVGL_INPUT_MATRIX_MAPPINGS_NAME(n)),                                                   \
        (NULL))

#define DT_LVGL_INPUT_MATRIX_VALIDATE_CHILD(child)                                                 \
    BUILD_ASSERT(DT_PROP(child, row) >= 0,                                                         \
                 "dt-lvgl input matrix mapping row must be non-negative");                         \
    BUILD_ASSERT(DT_PROP(child, column) >= 0,                                                      \
                 "dt-lvgl input matrix mapping column must be non-negative");                      \
    BUILD_ASSERT(DT_PROP(child, row) < DT_PROP(DT_PARENT(child), rows),                            \
                 "dt-lvgl input matrix mapping row exceeds matrix rows");                         \
    BUILD_ASSERT(DT_PROP(child, column) < DT_PROP(DT_PARENT(child), columns),                      \
                 "dt-lvgl input matrix mapping column exceeds matrix columns");

#define DT_LVGL_INPUT_MATRIX_VALIDATE(n)                                                           \
    BUILD_ASSERT(DT_INST_PROP(n, rows) > 0, "dt-lvgl input matrix rows must be greater than zero"); \
    BUILD_ASSERT(DT_INST_PROP(n, columns) > 0,                                                     \
                 "dt-lvgl input matrix columns must be greater than zero");                        \
    DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_INPUT_MATRIX_VALIDATE_CHILD)

#define DT_LVGL_INPUT_MATRIX_DEFINE(n)                                                             \
    DT_LVGL_INPUT_MATRIX_VALIDATE(n);                                                              \
    DT_LVGL_INPUT_MATRIX_MAPPINGS_DEFINE(n)                                                        \
    static const struct dt_lvgl_input_matrix_config config_##n = {                                 \
        .rows = DT_INST_PROP(n, rows),                                                             \
        .columns = DT_INST_PROP(n, columns),                                                       \
        .mappings = DT_LVGL_INPUT_MATRIX_MAPPINGS_PTR(n),                                          \
        .mapping_count = DT_INST_CHILD_NUM_STATUS_OKAY(n),                                         \
    };                                                                                             \
    static struct dt_lvgl_input_matrix_data data_##n;                                              \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_input_matrix_init, NULL, &data_##n, &config_##n, POST_KERNEL, \
                          DT_LVGL_WIDGET_INIT_PRIO, NULL);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_INPUT_MATRIX_DEFINE)

#define DT_LVGL_INPUT_MATRIX_ATTACH_ONE(n)                                                         \
    do {                                                                                            \
        dt_lvgl_input_matrix_attach(DEVICE_DT_GET(DT_DRV_INST(n)));                                \
    } while (0);

void dt_lvgl_input_matrix_attach_all(void)
{
    DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_INPUT_MATRIX_ATTACH_ONE)
}

#else

void dt_lvgl_input_matrix_attach_all(void)
{
}

#endif
