#include <stdio.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/init.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/endpoint_changed.h>
#include <zmk/events/layer_state_changed.h>
#include <zmk/keymap.h>

#if IS_ENABLED(CONFIG_ZMK_BATTERY_REPORTING)
#include <zmk/battery.h>
#include <zmk/events/battery_state_changed.h>
#endif

#include <dt_lvgl.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_zmk_state_labels, CONFIG_LOG_DEFAULT_LEVEL);

#define DT_LVGL_ZMK_LAYER_LABEL_COMPAT dt_lvgl_zmk_layer_label
#define DT_LVGL_ZMK_BATTERY_LABEL_COMPAT dt_lvgl_zmk_battery_label
#define DT_LVGL_ZMK_OUTPUT_LABEL_COMPAT dt_lvgl_zmk_output_label

#define DT_LVGL_ZMK_HAS_LAYER_LABELS                                                            \
    DT_HAS_COMPAT_STATUS_OKAY(DT_LVGL_ZMK_LAYER_LABEL_COMPAT)
#define DT_LVGL_ZMK_HAS_BATTERY_LABELS                                                          \
    DT_HAS_COMPAT_STATUS_OKAY(DT_LVGL_ZMK_BATTERY_LABEL_COMPAT)
#define DT_LVGL_ZMK_HAS_OUTPUT_LABELS                                                           \
    DT_HAS_COMPAT_STATUS_OKAY(DT_LVGL_ZMK_OUTPUT_LABEL_COMPAT)
#define DT_LVGL_ZMK_BATTERY_LABELS_ENABLED                                                      \
    (DT_LVGL_ZMK_HAS_BATTERY_LABELS && IS_ENABLED(CONFIG_ZMK_BATTERY_REPORTING))

struct dt_lvgl_zmk_label_binding {
    const struct device *target;
    const char *format;
};

#define LABEL_BINDING_ENTRY(node_id)                                                               \
    {                                                                                              \
        .target = DEVICE_DT_GET(DT_PHANDLE(node_id, target)),                                      \
        .format = DT_PROP(node_id, format),                                                        \
    },

#if DT_LVGL_ZMK_HAS_LAYER_LABELS
static const struct dt_lvgl_zmk_label_binding layer_bindings[] = {
    DT_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_LAYER_LABEL_COMPAT, LABEL_BINDING_ENTRY)};
#endif

#if DT_LVGL_ZMK_BATTERY_LABELS_ENABLED
static const struct dt_lvgl_zmk_label_binding battery_bindings[] = {
    DT_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_BATTERY_LABEL_COMPAT, LABEL_BINDING_ENTRY)};
#endif

#if DT_LVGL_ZMK_HAS_OUTPUT_LABELS
static const struct dt_lvgl_zmk_label_binding output_bindings[] = {
    DT_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_OUTPUT_LABEL_COMPAT, LABEL_BINDING_ENTRY)};
#endif

#if DT_LVGL_ZMK_HAS_LAYER_LABELS || DT_LVGL_ZMK_BATTERY_LABELS_ENABLED || DT_LVGL_ZMK_HAS_OUTPUT_LABELS
static void submit_formatted_text(const struct dt_lvgl_zmk_label_binding *binding, const char *text)
{
    int err = dt_lvgl_widget_set_text_async(binding->target, text);
    if (err < 0) {
        LOG_WRN("Failed to queue ZMK state label update for %s: %d", binding->target->name, err);
    }
}
#endif

static void update_layer_labels(void)
{
#if DT_LVGL_ZMK_HAS_LAYER_LABELS
    char text[CONFIG_DT_LVGL_ASYNC_UPDATE_TEXT_MAX_LEN + 1];
    zmk_keymap_layer_index_t index = zmk_keymap_highest_layer_active();

    for (size_t i = 0; i < ARRAY_SIZE(layer_bindings); i++) {
        snprintk(text, sizeof(text), layer_bindings[i].format, index);
        submit_formatted_text(&layer_bindings[i], text);
    }
#endif
}

static void update_battery_labels(const zmk_event_t *eh)
{
#if DT_LVGL_ZMK_BATTERY_LABELS_ENABLED
    const struct zmk_battery_state_changed *ev =
        eh != NULL ? as_zmk_battery_state_changed(eh) : NULL;
    uint8_t level = ev != NULL ? ev->state_of_charge : zmk_battery_state_of_charge();
    char text[CONFIG_DT_LVGL_ASYNC_UPDATE_TEXT_MAX_LEN + 1];

    for (size_t i = 0; i < ARRAY_SIZE(battery_bindings); i++) {
        snprintk(text, sizeof(text), battery_bindings[i].format, level);
        submit_formatted_text(&battery_bindings[i], text);
    }
#endif
}

static void update_output_labels(void)
{
#if DT_LVGL_ZMK_HAS_OUTPUT_LABELS
    char output[ZMK_ENDPOINT_STR_LEN];
    char text[CONFIG_DT_LVGL_ASYNC_UPDATE_TEXT_MAX_LEN + 1];
    struct zmk_endpoint_instance endpoint = zmk_endpoint_get_selected();

    (void)zmk_endpoint_instance_to_str(endpoint, output, sizeof(output));

    for (size_t i = 0; i < ARRAY_SIZE(output_bindings); i++) {
        snprintk(text, sizeof(text), output_bindings[i].format, output);
        submit_formatted_text(&output_bindings[i], text);
    }
#endif
}

static void update_all_labels(const zmk_event_t *eh)
{
    update_layer_labels();
    update_battery_labels(eh);
    update_output_labels();
}

static int dt_lvgl_zmk_state_label_listener(const zmk_event_t *eh)
{
#if DT_LVGL_ZMK_HAS_LAYER_LABELS
    if (as_zmk_layer_state_changed(eh) != NULL) {
        update_layer_labels();
        return ZMK_EV_EVENT_BUBBLE;
    }
#endif

#if IS_ENABLED(CONFIG_ZMK_BATTERY_REPORTING)
    if (as_zmk_battery_state_changed(eh) != NULL) {
        update_battery_labels(eh);
        return ZMK_EV_EVENT_BUBBLE;
    }
#endif

#if DT_LVGL_ZMK_HAS_OUTPUT_LABELS
    if (as_zmk_endpoint_changed(eh) != NULL) {
        update_output_labels();
        return ZMK_EV_EVENT_BUBBLE;
    }
#endif

    return ZMK_EV_EVENT_BUBBLE;
}

/* Layer and endpoint events are not built on a split peripheral. */
ZMK_LISTENER(dt_lvgl_zmk_state_labels, dt_lvgl_zmk_state_label_listener);
#if DT_LVGL_ZMK_HAS_LAYER_LABELS
ZMK_SUBSCRIPTION(dt_lvgl_zmk_state_labels, zmk_layer_state_changed);
#endif
#if IS_ENABLED(CONFIG_ZMK_BATTERY_REPORTING)
ZMK_SUBSCRIPTION(dt_lvgl_zmk_state_labels, zmk_battery_state_changed);
#endif
#if DT_LVGL_ZMK_HAS_OUTPUT_LABELS
ZMK_SUBSCRIPTION(dt_lvgl_zmk_state_labels, zmk_endpoint_changed);
#endif

static int dt_lvgl_zmk_state_labels_init(void)
{
#if DT_LVGL_ZMK_HAS_BATTERY_LABELS && !IS_ENABLED(CONFIG_ZMK_BATTERY_REPORTING)
    LOG_WRN("dt-lvgl ZMK battery labels require CONFIG_ZMK_BATTERY_REPORTING");
#endif
    update_all_labels(NULL);
    return 0;
}

SYS_INIT(dt_lvgl_zmk_state_labels_init, APPLICATION, DT_LVGL_APP_INIT_PRIO);
