# Root and Screens

The root node owns one dt-lvgl UI tree, initializes the configured Zephyr display, applies an optional theme, and selects the startup screen. Screen nodes are ordinary dt-lvgl widget devices whose LVGL parent is `NULL`.

Screens must be child nodes of the `dt-lvgl` root. Startup screen lookup, `default-screen`, and `dt_lvgl_screen_load_by_id()` only search screens owned by that root.

## Startup

The startup screen is, in order of preference: the screen an application named with `dt_lvgl_set_startup_screen()` before the LVGL thread started, the root's `default-screen`, the first screen with `load`, or the first screen.

The display stays blanked until the first frame has been drawn, so it never shows the random contents its frame memory powers up with. The dt-lvgl thread starts after Zephyr's `APPLICATION` init level and, with `CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME=y` (the default):

1. Applies the theme, then creates and loads the startup screen only.
2. Applies the `dt_lvgl_widget_*_async()` updates and `dt_lvgl_screen_load_by_id_async()` loads queued so far whose widget exists, that is, those on the startup screen. Updates for widgets on other screens are held, in order.
3. Draws the first frame and turns the display on.
4. Creates the other screens, in devicetree order, and attaches the input matrix.
5. Runs the held updates, then everything else queued, including work queued with `dt_lvgl_async_submit()`.

The screen appears as soon as it alone is ready, which on a slow microcontroller with many screens can be much sooner than after all of them. This changes a few things during the short window between steps 3 and 5:

- Work queued with `dt_lvgl_async_submit()` at boot runs after the first frame. To change what the first frame shows, use `dt_lvgl_set_startup_screen()` or the `_async` setters, not async work.
- Only the startup screen exists, so `dt_lvgl_screen_get()` and `dt_lvgl_widget_obj_get()` return `NULL` for the others, for example in event callbacks the startup screen raises. Input is handled once step 5 is done.
- The startup screen's widgets join their focus groups before the other screens' widgets. This only matters for a group that spans several screens.

With `CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME=n`, every screen is created in devicetree order, the startup screen loaded, the input matrix attached, and all queued work run before the first frame is drawn and the display turned on.

<details open>
<summary><code>dt-lvgl</code></summary>

## Purpose

Root orchestrator for one dt-lvgl UI tree.

## Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `compatible` | string | yes | | Must be `"dt-lvgl"`. |
| `display` | phandle | yes | | Zephyr display device. dt-lvgl unblanks it once the first frame is drawn (see [Startup](#startup)). dt-lvgl currently applies theme and screen loading to LVGL's default display. |
| `theme` | phandle | no | LVGL built-in/default theme remains active | Points to a `dt-lvgl-theme` node. |
| `default-screen` | string | no | first loaded/default screen | Screen `id` to load at startup. `dt_lvgl_set_startup_screen()` overrides it. |

## Example

```dts
/ {
    lvgl_ui: lvgl_ui {
        compatible = "dt-lvgl";
        display = <&display0>;
        theme = <&demo_theme>;
        default-screen = "main";

        main_screen: main_screen {
            compatible = "dt-lvgl-screen";
            id = "main";
        };
    };
};
```

</details>

<details>
<summary><code>dt-lvgl-screen</code></summary>

## Purpose

Top-level LVGL screen. Screens may contain child widgets and can be loaded from actions or C.

## Parent and Children

Screens are direct children of a `dt-lvgl` root node. Widget children are created with the screen object as their LVGL parent.

## Properties

`dt-lvgl-screen` supports all [common widget properties](common-widget-properties.md).

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `compatible` | string | yes | | Must be `"dt-lvgl-screen"`. |
| `load` | boolean | no | false | Load this screen during initialization. Prefer `default-screen` on the root for normal startup selection. |

## Example

```dts
/ {
    lvgl_ui: lvgl_ui {
        compatible = "dt-lvgl";
        display = <&display0>;

        main_screen: main_screen {
            compatible = "dt-lvgl-screen";
            id = "main";
            load;

            title: title {
                compatible = "dt-lvgl-label";
                text = "Main";
                align = "top-mid";
            };
        };
    };
};
```

</details>
