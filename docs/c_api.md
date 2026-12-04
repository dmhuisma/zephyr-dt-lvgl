# C API

The public C API is `include/dt_lvgl.h`.

Most LVGL object operations must run on the LVGL/dt-lvgl thread. When calling from another thread or callback context, prefer the `_async` helpers or `dt_lvgl_async_submit()`.

## Device Access

Application code normally obtains devices with Zephyr device macros:

```c
#include <dt_lvgl.h>

static const struct device *const ui = DEVICE_DT_GET(DT_NODELABEL(lvgl_ui));
static const struct device *const label = DEVICE_DT_GET(DT_NODELABEL(status_label));
```

<details open>
<summary>Root and screen loading</summary>

| API | Purpose |
| --- | --- |
| `lv_obj_t *dt_lvgl_screen_get(const struct device *screen_dev)` | Returns the LVGL screen object for a screen device. |
| `int dt_lvgl_screen_load(const struct device *screen_dev)` | Loads a screen device. |
| `int dt_lvgl_screen_load_by_id(const struct device *dev, const char *id)` | Loads a screen by `id` through a dt-lvgl root device. |
| `int dt_lvgl_screen_load_by_id_async(const struct device *dev, const char *id)` | Async screen load by `id`. |
| `int dt_lvgl_set_startup_screen(const struct device *dev, const char *id)` | Chooses the screen shown at startup in place of `default-screen`. Call it before the LVGL thread starts, from a `SYS_INIT` at the `APPLICATION` level or earlier; `id` must stay valid. Returns `-ENOENT` for an unknown `id` and `-EALREADY` once the LVGL thread has started. |

```c
const struct device *ui = DEVICE_DT_GET(DT_NODELABEL(lvgl_ui));

void go_home(void)
{
    (void)dt_lvgl_screen_load_by_id_async(ui, "main");
}

/* Start on the screen saved before a reset, without drawing default-screen first. */
static int restore_screen(void)
{
    (void)dt_lvgl_set_startup_screen(ui, saved_screen_id());
    return 0;
}

SYS_INIT(restore_screen, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
```

</details>

<details>
<summary>Pausing for display power-down</summary>

| API | Purpose |
| --- | --- |
| `int dt_lvgl_pause(k_timeout_t timeout)` | Stops drawing, and waits up to `timeout` for the LVGL thread to be between frames (`-EAGAIN` past it; the thread still pauses when it gets there). Async work queued while paused still runs, so widgets keep up with updates, but nothing is drawn. Returns `-EALREADY` if already paused. |
| `int dt_lvgl_resume(k_timeout_t timeout)` | Draws again: redraws the whole screen, since the display may have lost its frame memory, unblanks the displays, and waits up to `timeout` for that. Returns `-EALREADY` if not paused. |

Pause before putting a display to sleep or cutting its power, and resume once it can take frames again. Neither may be called from the LVGL thread.

```c
(void)dt_lvgl_pause(K_MSEC(500));
display_blanking_on(display);
// ... power the display down, and later up again ...
(void)dt_lvgl_resume(K_MSEC(500));  // display shows the redrawn screen
```

</details>

<details>
<summary>Events</summary>

| API | Purpose |
| --- | --- |
| `void dt_lvgl_event_callback_init(struct dt_lvgl_event_callback *callback, dt_lvgl_event_callback_handler_t handler, void *user_data)` | Initializes an event callback object. |
| `int dt_lvgl_event_callback_register(struct dt_lvgl_event_callback *callback)` | Registers a callback. |
| `int dt_lvgl_event_callback_unregister(struct dt_lvgl_event_callback *callback)` | Unregisters a callback. |
| `void dt_lvgl_event_notify(const struct dt_lvgl_event *event)` | Notifies registered callbacks. Usually called by dt-lvgl internals. |
| `int dt_lvgl_widget_send_event(const struct device *widget_dev, uint16_t event, void *param)` | Sends a dt-lvgl event from C for the given widget. |

`struct dt_lvgl_event` fields:

| Field | Meaning |
| --- | --- |
| `widget` | Widget device that produced the event. |
| `widget_id` | Widget `id` string. |
| `obj` | LVGL object. |
| `event` | dt-lvgl event constant. |
| `lvgl_code` | Original LVGL event code. |
| `lvgl_event` | Original LVGL event pointer. |

```c
static void on_dt_lvgl_event(const struct dt_lvgl_event *event, void *user_data)
{
    if (event->event == DT_LVGL_EVENT_CLICKED) {
        printk("clicked: %s\n", event->widget_id ?: "(none)");
    }
}

static struct dt_lvgl_event_callback cb;

void init_events(void)
{
    dt_lvgl_event_callback_init(&cb, on_dt_lvgl_event, NULL);
    (void)dt_lvgl_event_callback_register(&cb);
}
```

</details>

<details>
<summary>Async work</summary>

| API | Purpose |
| --- | --- |
| `void dt_lvgl_async_init(struct dt_lvgl_async *async, dt_lvgl_async_handler_t handler, void *user_data)` | Initializes an async work item. |
| `int dt_lvgl_async_submit(struct dt_lvgl_async *async)` | Queues work for the dt-lvgl/LVGL context. |
| `void dt_lvgl_async_process_pending(void)` | Processes queued async work. Called by dt-lvgl internals. |

Work queued before the LVGL thread starts runs once every screen exists. With `CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME=y`, the default, that is after the first frame is drawn, so use `dt_lvgl_set_startup_screen()` or the `_async` setters below for anything the first frame should show. See [Startup](devicetree/root.md#startup).

```c
static struct dt_lvgl_async update_work;

static void update_on_lvgl_thread(void *user_data)
{
    const struct device *label = user_data;
    (void)dt_lvgl_widget_set_text(label, "Updated safely");
}

void init_async(const struct device *label)
{
    dt_lvgl_async_init(&update_work, update_on_lvgl_thread, (void *)label);
}

void request_update(void)
{
    (void)dt_lvgl_async_submit(&update_work);
}
```

</details>

<details>
<summary>Widget object and getters</summary>

| API | Purpose |
| --- | --- |
| `lv_obj_t *dt_lvgl_widget_obj_get(const struct device *widget_dev)` | Returns the LVGL object for a widget device. |
| `int dt_lvgl_widget_get_checked(const struct device *widget_dev, bool *checked)` | Reads checked state. |
| `int dt_lvgl_widget_get_value(const struct device *widget_dev, int32_t *value)` | Reads numeric value. |
| `int dt_lvgl_widget_get_selected(const struct device *widget_dev, uint32_t *selected)` | Reads selected index. |

```c
bool checked;

if (dt_lvgl_widget_get_checked(DEVICE_DT_GET(DT_NODELABEL(demo_switch)), &checked) == 0) {
    printk("checked=%d\n", checked);
}
```

</details>

<details>
<summary>Synchronous widget setters</summary>

Call these from the LVGL/dt-lvgl context. From other contexts, use the async variants below.

| API | Purpose |
| --- | --- |
| `dt_lvgl_widget_set_text(widget, text)` | Sets text. |
| `dt_lvgl_widget_set_checked(widget, checked)` | Sets checked state. |
| `dt_lvgl_widget_toggle_checked(widget)` | Toggles checked state. |
| `dt_lvgl_widget_set_value(widget, value, anim)` | Sets numeric value. |
| `dt_lvgl_widget_adjust_value(widget, delta, no_clamp, anim)` | Adds a numeric delta. |
| `dt_lvgl_widget_set_selected(widget, selected, anim)` | Sets selected index. |
| `dt_lvgl_widget_next_selected(widget, previous, wrap, anim)` | Moves selected index. |
| `dt_lvgl_widget_set_hidden(widget, hidden)` | Sets hidden flag. |
| `dt_lvgl_widget_toggle_hidden(widget)` | Toggles hidden flag. |
| `dt_lvgl_widget_set_disabled(widget, disabled)` | Sets disabled state. |
| `dt_lvgl_widget_toggle_disabled(widget)` | Toggles disabled state. |
| `dt_lvgl_widget_set_image_src_symbol(widget, src_symbol)` | Sets image source to an LVGL symbol. |

```c
const struct device *label = DEVICE_DT_GET(DT_NODELABEL(status_label));

void update_label_on_lvgl_thread(void)
{
    (void)dt_lvgl_widget_set_text(label, "Ready");
}
```

</details>

<details>
<summary>Asynchronous widget setters</summary>

These copy needed data and schedule the update for the dt-lvgl/LVGL context. Updates are applied in the order they were queued for each widget. At startup, updates for widgets on the startup screen are applied before the first frame, and updates for widgets on screens not yet created are held until those screens exist (see [Startup](devicetree/root.md#startup)).

| API | Purpose |
| --- | --- |
| `dt_lvgl_widget_set_text_async(widget, text)` | Async text update. |
| `dt_lvgl_widget_set_checked_async(widget, checked)` | Async checked update. |
| `dt_lvgl_widget_toggle_checked_async(widget)` | Async checked toggle. |
| `dt_lvgl_widget_set_value_async(widget, value, anim)` | Async numeric set. |
| `dt_lvgl_widget_adjust_value_async(widget, delta, no_clamp, anim)` | Async numeric adjust. |
| `dt_lvgl_widget_set_selected_async(widget, selected, anim)` | Async selection set. |
| `dt_lvgl_widget_next_selected_async(widget, previous, wrap, anim)` | Async selection step. |
| `dt_lvgl_widget_set_hidden_async(widget, hidden)` | Async hidden update. |
| `dt_lvgl_widget_toggle_hidden_async(widget)` | Async hidden toggle. |
| `dt_lvgl_widget_set_disabled_async(widget, disabled)` | Async disabled update. |
| `dt_lvgl_widget_toggle_disabled_async(widget)` | Async disabled toggle. |
| `dt_lvgl_widget_set_image_src_symbol_async(widget, src_symbol)` | Async image symbol update. |

```c
void sensor_callback(void)
{
    (void)dt_lvgl_widget_set_text_async(DEVICE_DT_GET(DT_NODELABEL(status_label)),
                                        "Sensor changed");
}
```

</details>

<details>
<summary>Textarea helpers</summary>

| API | Purpose |
| --- | --- |
| `dt_lvgl_widget_textarea_add_text(widget, text)` | Adds text at the cursor. |
| `dt_lvgl_widget_textarea_backspace(widget)` | Deletes previous character. |
| `dt_lvgl_widget_textarea_delete_forward(widget)` | Deletes next character. |
| `dt_lvgl_widget_textarea_cursor_left(widget)` | Moves cursor left. |
| `dt_lvgl_widget_textarea_cursor_right(widget)` | Moves cursor right. |
| `dt_lvgl_widget_textarea_add_text_async(widget, text)` | Async add text. |
| `dt_lvgl_widget_textarea_backspace_async(widget)` | Async backspace. |
| `dt_lvgl_widget_textarea_delete_forward_async(widget)` | Async delete forward. |
| `dt_lvgl_widget_textarea_cursor_left_async(widget)` | Async cursor left. |
| `dt_lvgl_widget_textarea_cursor_right_async(widget)` | Async cursor right. |

```c
const struct device *entry = DEVICE_DT_GET(DT_NODELABEL(name_entry));

void add_hello(void)
{
    (void)dt_lvgl_widget_textarea_add_text_async(entry, "hello");
}
```

</details>

<details>
<summary>Groups and focus</summary>

| API | Purpose |
| --- | --- |
| `lv_group_t *dt_lvgl_group_get(const struct device *group_dev)` | Returns the LVGL group. |
| `int dt_lvgl_group_add_obj(const struct device *group_dev, lv_obj_t *obj, bool focus)` | Adds an LVGL object to a group. |
| `int dt_lvgl_group_focus_next(const struct device *group_dev)` | Focuses next object. |
| `int dt_lvgl_group_focus_prev(const struct device *group_dev)` | Focuses previous object. |
| `int dt_lvgl_group_set_editing(const struct device *group_dev, bool editing)` | Sets edit mode. |
| `int dt_lvgl_group_toggle_editing(const struct device *group_dev)` | Toggles edit mode. |
| `int dt_lvgl_group_send_key(const struct device *group_dev, uint32_t key)` | Sends an LVGL key to the group. |
| `lv_obj_t *dt_lvgl_group_get_focused_obj(const struct device *group_dev)` | Returns focused object. |
| `bool dt_lvgl_group_is_editing(const struct device *group_dev)` | Returns edit-mode state. |
| `int dt_lvgl_focus_apply(const struct device *group_dev, enum dt_lvgl_focus_operation operation, bool pressed)` | Applies one high-level focus operation. |

Focus operations:

`DT_LVGL_FOCUS_PREVIOUS`, `DT_LVGL_FOCUS_NEXT`, `DT_LVGL_FOCUS_ENTER`, `DT_LVGL_FOCUS_UP`, `DT_LVGL_FOCUS_DOWN`, `DT_LVGL_FOCUS_LEFT`, `DT_LVGL_FOCUS_RIGHT`, `DT_LVGL_FOCUS_ESC`, `DT_LVGL_FOCUS_TOGGLE_EDIT`, `DT_LVGL_FOCUS_EDIT`, `DT_LVGL_FOCUS_NAVIGATE`

```c
const struct device *group = DEVICE_DT_GET(DT_NODELABEL(main_group));

void focus_next(void)
{
    (void)dt_lvgl_focus_apply(group, DT_LVGL_FOCUS_NEXT, true);
}
```

</details>

