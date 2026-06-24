#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/init.h>
#include <zephyr/input/input.h>
#include <zephyr/logging/log.h>

#include <dt_lvgl.h>
#include <zephyr/dt-bindings/input/input-event-codes.h>

LOG_MODULE_REGISTER(dt_lvgl_native_sim_demo_c_api, CONFIG_LOG_DEFAULT_LEVEL);

#define STATUS_NODE DT_NODELABEL(c_api_status)
#define VALUE_NODE DT_NODELABEL(c_api_value)
#define TEXTAREA_NODE DT_NODELABEL(c_api_textarea)
#define INPUT_LOG_NODE DT_NODELABEL(input_event_log)
#define KEY_SOURCE_NODE DT_NODELABEL(demo_key_source)
#define MATRIX_NODE DT_NODELABEL(demo_input_matrix)

extern int native_sim_demo_input_source_emit(const struct device *dev, uint16_t code);

static struct dt_lvgl_event_callback demo_event_callback;

static void set_status(const char *text)
{
    int err = dt_lvgl_widget_set_text(DEVICE_DT_GET(STATUS_NODE), text);
    if (err < 0) {
        LOG_WRN("Failed to update C API status: %d", err);
    }
}

static void set_status_async(const char *text)
{
    int err = dt_lvgl_widget_set_text_async(DEVICE_DT_GET(INPUT_LOG_NODE), text);
    if (err < 0) {
        LOG_WRN("Failed to update input log: %d", err);
    }
}

static void handle_c_api_button(const char *id)
{
    if (strcmp(id, "c-api-runtime-update") == 0) {
        dt_lvgl_widget_set_value(DEVICE_DT_GET(VALUE_NODE), 75, true);
        set_status("C API set the slider to 75.");
    } else if (strcmp(id, "c-api-read-value") == 0) {
        int32_t value;
        int err = dt_lvgl_widget_get_value(DEVICE_DT_GET(VALUE_NODE), &value);
        if (err < 0) {
            set_status("C API failed to read the slider.");
            return;
        }

        char text[64];
        snprintk(text, sizeof(text), "C API read slider value: %d", value);
        set_status(text);
    } else if (strcmp(id, "c-api-textarea-add") == 0) {
        dt_lvgl_widget_textarea_add_text(DEVICE_DT_GET(TEXTAREA_NODE), " +C");
        set_status("C API appended text to the textarea.");
    } else if (strcmp(id, "c-api-send-ready") == 0) {
        int err = dt_lvgl_widget_send_event(DEVICE_DT_GET(STATUS_NODE), DT_LVGL_EVENT_READY, NULL);
        set_status(err == 0 ? "C API sent READY to the status label." :
                              "C API failed to send READY.");
    }
}

static void handle_demo_key_button(const char *id)
{
    uint16_t code;

    if (strcmp(id, "demo-key-0") == 0) {
        code = INPUT_KEY_0;
    } else if (strcmp(id, "demo-key-1") == 0) {
        code = INPUT_KEY_1;
    } else if (strcmp(id, "demo-key-2") == 0) {
        code = INPUT_KEY_2;
    } else if (strcmp(id, "demo-key-3") == 0) {
        code = INPUT_KEY_3;
    } else {
        return;
    }

    int err = native_sim_demo_input_source_emit(DEVICE_DT_GET(KEY_SOURCE_NODE), code);
    if (err < 0) {
        LOG_WRN("Failed to emit synthetic input code %u: %d", code, err);
    }
}

static void demo_event_handler(const struct dt_lvgl_event *event, void *user_data)
{
    ARG_UNUSED(user_data);

    if (event->event == DT_LVGL_EVENT_READY && event->widget == DEVICE_DT_GET(STATUS_NODE)) {
        set_status("C API received READY from the status label.");
        return;
    }

    if (event->event != DT_LVGL_EVENT_CLICKED || event->widget_id == NULL) {
        return;
    }

    handle_c_api_button(event->widget_id);
    handle_demo_key_button(event->widget_id);
}

static void input_matrix_cb(struct input_event *event, void *user_data)
{
    ARG_UNUSED(user_data);

    static int32_t row;
    static int32_t col;

    if (event->type == INPUT_EV_ABS && event->code == INPUT_ABS_X) {
        col = event->value;
        return;
    }

    if (event->type == INPUT_EV_ABS && event->code == INPUT_ABS_Y) {
        row = event->value;
        return;
    }

    if (event->type != INPUT_EV_KEY || event->code != INPUT_BTN_TOUCH) {
        return;
    }

    char text[96];
    snprintk(text, sizeof(text), "Input log: row %d col %d %s", row, col,
             event->value ? "pressed" : "released");
    set_status_async(text);
}

INPUT_CALLBACK_DEFINE(DEVICE_DT_GET(MATRIX_NODE), input_matrix_cb, NULL);

static int c_api_demo_init(void)
{
    dt_lvgl_event_callback_init(&demo_event_callback, demo_event_handler, NULL);

    int err = dt_lvgl_event_callback_register(&demo_event_callback);
    if (err < 0) {
        LOG_ERR("Failed to register native_sim demo event callback: %d", err);
        return err;
    }

    return 0;
}

SYS_INIT(c_api_demo_init, APPLICATION, 90);
