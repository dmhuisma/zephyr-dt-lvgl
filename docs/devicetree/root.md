# Root and Screens

The root node owns one dt-lvgl UI tree, initializes the configured Zephyr display, applies an optional theme, and selects the startup screen. Screen nodes are ordinary dt-lvgl widget devices whose LVGL parent is `NULL`.

Screens must be child nodes of the `dt-lvgl` root. Startup screen lookup, `default-screen`, and `dt_lvgl_screen_load_by_id()` only search screens owned by that root.

<details open>
<summary><code>dt-lvgl</code></summary>

## Purpose

Root orchestrator for one dt-lvgl UI tree.

## Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `compatible` | string | yes | | Must be `"dt-lvgl"`. |
| `display` | phandle | yes | | Zephyr display device to ready/unblank before the UI is created. dt-lvgl currently applies theme and screen loading to LVGL's default display. |
| `theme` | phandle | no | LVGL built-in/default theme remains active | Points to a `dt-lvgl-theme` node. |
| `default-screen` | string | no | first loaded/default screen | Screen `id` to load at startup. |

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
