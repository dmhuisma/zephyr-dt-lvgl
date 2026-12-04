#ifndef DT_LVGL_H_
#define DT_LVGL_H_

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/display.h>
#include <zephyr/sys/slist.h>
#include <zephyr/sys/atomic.h>
#include <lvgl.h>
#include <stdbool.h>
#include <stdint.h>

#include <dt-bindings/dt-lvgl/dt-lvgl.h>

// device config structure
struct dt_lvgl_config {
    const struct device *display;
    const struct device *theme;
    const char *default_screen;
    const struct device *const *screens;
    size_t screen_count;
};

// device runtime data structure
struct dt_lvgl_data {
    lv_display_t* display;
    lv_obj_t* screen;
    // Set by dt_lvgl_set_startup_screen(); overrides default-screen.
    const char *startup_screen;
};

struct dt_lvgl_event {
    const struct device *widget;
    const char *widget_id;
    lv_obj_t *obj;
    uint16_t event;
    lv_event_code_t lvgl_code;
    lv_event_t *lvgl_event;
};

typedef void (*dt_lvgl_event_callback_handler_t)(const struct dt_lvgl_event *event,
                                                 void *user_data);
typedef void (*dt_lvgl_async_handler_t)(void *user_data);

struct dt_lvgl_event_callback {
    sys_snode_t node;
    dt_lvgl_event_callback_handler_t handler;
    void *user_data;
    const struct device *widget_filter;
    uint16_t event_filter;
    bool registered;
};

struct dt_lvgl_async {
    void *fifo_reserved;
    dt_lvgl_async_handler_t handler;
    void *user_data;
    atomic_t queued;
};

enum dt_lvgl_focus_operation {
    DT_LVGL_FOCUS_PREVIOUS,
    DT_LVGL_FOCUS_NEXT,
    DT_LVGL_FOCUS_ENTER,
    DT_LVGL_FOCUS_UP,
    DT_LVGL_FOCUS_DOWN,
    DT_LVGL_FOCUS_LEFT,
    DT_LVGL_FOCUS_RIGHT,
    DT_LVGL_FOCUS_ESC,
    DT_LVGL_FOCUS_TOGGLE_EDIT,
    DT_LVGL_FOCUS_EDIT,
    DT_LVGL_FOCUS_NAVIGATE,
};

lv_obj_t *dt_lvgl_screen_get(const struct device *screen_dev);
int dt_lvgl_screen_load(const struct device *screen_dev);
int dt_lvgl_screen_load_by_id(const struct device *dev, const char *id);
int dt_lvgl_screen_load_by_id_async(const struct device *dev, const char *id);
/*
 * Choose the screen shown at startup in place of default-screen. Only before
 * the LVGL thread starts (up to the APPLICATION init level); id must stay
 * valid. Returns -ENOENT if no screen of the root has that id, -EALREADY once
 * the LVGL thread has started. See docs/devicetree/root.md for the startup
 * sequence.
 */
int dt_lvgl_set_startup_screen(const struct device *dev, const char *id);
/*
 * Stop drawing, for a display about to be put to sleep or powered off. Waits
 * until the LVGL thread is between frames, up to timeout (-EAGAIN past it; the
 * thread still pauses when it gets there). Async work queued while paused
 * still runs, so widgets keep up; nothing is drawn. -EALREADY if paused.
 * Not from the LVGL thread.
 */
int dt_lvgl_pause(k_timeout_t timeout);
/*
 * Draw again after dt_lvgl_pause(). Redraws the whole screen, as the display
 * may have lost its frame memory, then unblanks the displays, and waits for
 * that up to timeout (-EAGAIN past it). The display must be able to take
 * frames again first. -EALREADY if not paused. Not from the LVGL thread.
 */
int dt_lvgl_resume(k_timeout_t timeout);
void dt_lvgl_event_callback_init(struct dt_lvgl_event_callback *callback,
                                 dt_lvgl_event_callback_handler_t handler,
                                 void *user_data);
int dt_lvgl_event_callback_register(struct dt_lvgl_event_callback *callback);
int dt_lvgl_event_callback_unregister(struct dt_lvgl_event_callback *callback);
void dt_lvgl_event_notify(const struct dt_lvgl_event *event);
void dt_lvgl_async_init(struct dt_lvgl_async *async, dt_lvgl_async_handler_t handler,
                        void *user_data);
int dt_lvgl_async_submit(struct dt_lvgl_async *async);
void dt_lvgl_async_process_pending(void);
lv_obj_t *dt_lvgl_widget_obj_get(const struct device *widget_dev);
int dt_lvgl_widget_send_event(const struct device *widget_dev, uint16_t event, void *param);
int dt_lvgl_widget_get_checked(const struct device *widget_dev, bool *checked);
int dt_lvgl_widget_get_value(const struct device *widget_dev, int32_t *value);
int dt_lvgl_widget_get_selected(const struct device *widget_dev, uint32_t *selected);
int dt_lvgl_widget_set_text(const struct device *widget_dev, const char *text);
int dt_lvgl_widget_set_checked(const struct device *widget_dev, bool checked);
int dt_lvgl_widget_toggle_checked(const struct device *widget_dev);
int dt_lvgl_widget_set_value(const struct device *widget_dev, int32_t value, bool anim);
int dt_lvgl_widget_adjust_value(const struct device *widget_dev, int32_t delta, bool no_clamp,
                                bool anim);
int dt_lvgl_widget_set_selected(const struct device *widget_dev, uint32_t selected, bool anim);
int dt_lvgl_widget_next_selected(const struct device *widget_dev, bool previous, bool wrap,
                                 bool anim);
int dt_lvgl_widget_set_hidden(const struct device *widget_dev, bool hidden);
int dt_lvgl_widget_toggle_hidden(const struct device *widget_dev);
int dt_lvgl_widget_set_disabled(const struct device *widget_dev, bool disabled);
int dt_lvgl_widget_toggle_disabled(const struct device *widget_dev);
int dt_lvgl_widget_set_image_src_symbol(const struct device *widget_dev, const char *src_symbol);
int dt_lvgl_widget_textarea_add_text(const struct device *widget_dev, const char *text);
int dt_lvgl_widget_textarea_backspace(const struct device *widget_dev);
int dt_lvgl_widget_textarea_delete_forward(const struct device *widget_dev);
int dt_lvgl_widget_textarea_cursor_left(const struct device *widget_dev);
int dt_lvgl_widget_textarea_cursor_right(const struct device *widget_dev);
int dt_lvgl_widget_set_text_async(const struct device *widget_dev, const char *text);
int dt_lvgl_widget_set_checked_async(const struct device *widget_dev, bool checked);
int dt_lvgl_widget_toggle_checked_async(const struct device *widget_dev);
int dt_lvgl_widget_set_value_async(const struct device *widget_dev, int32_t value, bool anim);
int dt_lvgl_widget_adjust_value_async(const struct device *widget_dev, int32_t delta,
                                      bool no_clamp, bool anim);
int dt_lvgl_widget_set_selected_async(const struct device *widget_dev, uint32_t selected,
                                      bool anim);
int dt_lvgl_widget_next_selected_async(const struct device *widget_dev, bool previous, bool wrap,
                                       bool anim);
int dt_lvgl_widget_set_hidden_async(const struct device *widget_dev, bool hidden);
int dt_lvgl_widget_toggle_hidden_async(const struct device *widget_dev);
int dt_lvgl_widget_set_disabled_async(const struct device *widget_dev, bool disabled);
int dt_lvgl_widget_toggle_disabled_async(const struct device *widget_dev);
int dt_lvgl_widget_set_image_src_symbol_async(const struct device *widget_dev,
                                              const char *src_symbol);
int dt_lvgl_widget_textarea_add_text_async(const struct device *widget_dev, const char *text);
int dt_lvgl_widget_textarea_backspace_async(const struct device *widget_dev);
int dt_lvgl_widget_textarea_delete_forward_async(const struct device *widget_dev);
int dt_lvgl_widget_textarea_cursor_left_async(const struct device *widget_dev);
int dt_lvgl_widget_textarea_cursor_right_async(const struct device *widget_dev);
lv_group_t *dt_lvgl_group_get(const struct device *group_dev);
int dt_lvgl_group_add_obj(const struct device *group_dev, lv_obj_t *obj, bool focus);
int dt_lvgl_group_focus_next(const struct device *group_dev);
int dt_lvgl_group_focus_prev(const struct device *group_dev);
int dt_lvgl_group_set_editing(const struct device *group_dev, bool editing);
int dt_lvgl_group_toggle_editing(const struct device *group_dev);
int dt_lvgl_group_send_key(const struct device *group_dev, uint32_t key);
lv_obj_t *dt_lvgl_group_get_focused_obj(const struct device *group_dev);
bool dt_lvgl_group_is_editing(const struct device *group_dev);
int dt_lvgl_focus_apply(const struct device *group_dev, enum dt_lvgl_focus_operation operation,
                        bool pressed);

__subsystem struct dt_lvgl_driver_api {
    // asdc_tx send;
    // asdc_register_rx_cb register_recv_cb;
};

// #include <syscalls/dt_lvgl.h>

#endif /* DT_LVGL_H_ */
