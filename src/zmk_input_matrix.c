#define DT_DRV_COMPAT dt_lvgl_zmk_input_matrix

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/dt-bindings/input/input-event-codes.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zmk/events/position_state_changed.h>
#include <zmk/matrix_transform.h>

LOG_MODULE_REGISTER(dt_lvgl_zmk_input_matrix, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_zmk_input_matrix_data {
    zmk_matrix_transform_t transform;
    uint32_t row;
    uint32_t column;
    bool pressed;
};

static void dt_lvgl_zmk_input_matrix_raise(struct dt_lvgl_zmk_input_matrix_data *data)
{
    int32_t position =
        zmk_matrix_transform_row_column_to_position(data->transform, data->row, data->column);

    if (position < 0) {
        LOG_WRN("No ZMK position for row %u column %u", data->row, data->column);
        return;
    }

    LOG_DBG("row %u column %u position %d %s", data->row, data->column, position,
            data->pressed ? "pressed" : "released");

    raise_zmk_position_state_changed(
        (struct zmk_position_state_changed){.source = ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL,
                                            .position = position,
                                            .state = data->pressed,
                                            .timestamp = k_uptime_get()});
}

static void dt_lvgl_zmk_input_matrix_event_cb(struct input_event *event, void *user_data)
{
    struct dt_lvgl_zmk_input_matrix_data *data =
        (struct dt_lvgl_zmk_input_matrix_data *)user_data;

    switch (event->type) {
    case INPUT_EV_ABS:
        switch (event->code) {
        case INPUT_ABS_X:
            data->column = event->value;
            break;
        case INPUT_ABS_Y:
            data->row = event->value;
            break;
        default:
            return;
        }
        break;
    case INPUT_EV_KEY:
        if (event->code != INPUT_BTN_TOUCH) {
            return;
        }

        data->pressed = event->value != 0;
        break;
    default:
        return;
    }

    if (event->sync) {
        dt_lvgl_zmk_input_matrix_raise(data);
    }
}

#define DT_LVGL_ZMK_INPUT_MATRIX_VALIDATE(n)                                                       \
    BUILD_ASSERT(DT_NODE_HAS_COMPAT(DT_INST_PHANDLE(n, input), dt_lvgl_input_matrix),              \
                 "dt-lvgl ZMK input matrix shim input must reference a dt-lvgl-input-matrix")

#define DT_LVGL_ZMK_INPUT_MATRIX_DEFINE(n)                                                         \
    DT_LVGL_ZMK_INPUT_MATRIX_VALIDATE(n);                                                          \
    ZMK_MATRIX_TRANSFORM_EXTERN(DT_INST_PHANDLE(n, transform));                                    \
    static struct dt_lvgl_zmk_input_matrix_data data_##n = {                                       \
        .transform = ZMK_MATRIX_TRANSFORM_T_FOR_NODE(DT_INST_PHANDLE(n, transform)),               \
    };                                                                                             \
    INPUT_CALLBACK_DEFINE(DEVICE_DT_GET(DT_INST_PHANDLE(n, input)),                                \
                          dt_lvgl_zmk_input_matrix_event_cb, &data_##n)

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_INPUT_MATRIX_DEFINE);

#endif
