# Input and Focus

dt-lvgl has two input layers:

- focus groups for LVGL navigation and edit mode
- Zephyr input devices that can emit or consume standard Zephyr input events

ZMK-specific integration is documented separately under [ZMK docs](../zmk/README.md).

<details open>
<summary><code>dt-lvgl-group</code></summary>

## Purpose

Wraps an LVGL `lv_group_t`. Widgets join the group with the common `group = <&group_node>;` property.

## Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `compatible` | string | yes | | Must be `"dt-lvgl-group"`. |
| `wrap` | boolean | no | false | Focus wraps from last to first. |
| `default-group` | boolean | no | false | Sets this as the default LVGL group. |
| `editing` | boolean | no | false | Starts in edit mode. |

## Example

```dts
main_group: main_group {
    compatible = "dt-lvgl-group";
    wrap;
};

slider {
    compatible = "dt-lvgl-slider";
    group = <&main_group>;
};
```

</details>

<details>
<summary><code>dt-lvgl-input-matrix</code></summary>

## Purpose

Maps LVGL widget events to Zephyr matrix-style input events. It emits `INPUT_ABS_X`, `INPUT_ABS_Y`, and `INPUT_BTN_TOUCH`.

## Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `rows` | int | yes | | Matrix row count. |
| `columns` | int | yes | | Matrix column count. |

## Child Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `widget` | phandle | yes | | Widget that produces the input. |
| `row` | int | yes | | Matrix row. |
| `column` | int | yes | | Matrix column. |
| `event` | string enum | no | `press-release` | `press-release` holds while pressed; `active-tap` emits one tap when a checkbox/switch enters active state. |

## Example

```dts
lvgl_matrix_input: lvgl_matrix_input {
    compatible = "dt-lvgl-input-matrix";
    rows = <2>;
    columns = <2>;

    key_a {
        widget = <&button_a>;
        row = <0>;
        column = <0>;
        event = "press-release";
    };

    toggle_once {
        widget = <&demo_switch>;
        row = <1>;
        column = <0>;
        event = "active-tap";
    };
};
```

</details>

<details>
<summary><code>dt-lvgl-input-keypad</code></summary>

## Purpose

Consumes key events from a Zephyr input device and routes them to a `dt-lvgl-group`.

## Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `input` | phandle | yes | | Zephyr input device to consume. |
| `group` | phandle | yes | | Focus group that receives operations. |

## Child Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `input-code` | int | yes | | Zephyr input key code, for example `INPUT_KEY_0`. |
| `operation` | string enum | yes | | `previous`, `next`, `enter`, `up`, `down`, `left`, `right`, `esc`, or `toggle-edit`. |

## Example

```dts
#include <zephyr/dt-bindings/input/input-event-codes.h>

focus_keys: focus_keys {
    compatible = "dt-lvgl-input-keypad";
    input = <&demo_input_source>;
    group = <&main_group>;

    next {
        input-code = <INPUT_KEY_0>;
        operation = "next";
    };

    edit {
        input-code = <INPUT_KEY_1>;
        operation = "toggle-edit";
    };
};
```

</details>

<details>
<summary><code>dt-lvgl-native-sim-demo-input-source</code></summary>

This is a demo-only synthetic input source used by `boards/shields/native_sim_demo`. It is not a general application API.

</details>

