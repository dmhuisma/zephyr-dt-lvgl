# ZMK Input

ZMK input integration consumes the generic Zephyr-facing `dt-lvgl-input-matrix` and exposes it as a ZMK matrix input.

<details open>
<summary><code>dt-lvgl-zmk-input-matrix</code></summary>

## Purpose

Connects a `dt-lvgl-input-matrix` to a ZMK matrix transform/physical layout path.

## Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `compatible` | string | yes | | Must be `"dt-lvgl-zmk-input-matrix"`. |
| `input` | phandle | yes | | `dt-lvgl-input-matrix` device. |
| `transform` | phandle | yes | | `zmk,matrix-transform`. |

## Example

```dts
/ {
    chosen {
        zmk,physical-layout = &touch_layout;
        zmk,matrix-input = &lvgl_zmk_input;
    };

    lvgl_matrix_input: lvgl_matrix_input {
        compatible = "dt-lvgl-input-matrix";
        rows = <1>;
        columns = <2>;

        key_a {
            widget = <&button_a>;
            row = <0>;
            column = <0>;
        };
    };

    touch_transform: touch_transform {
        compatible = "zmk,matrix-transform";
        rows = <1>;
        columns = <2>;
        map = <RC(0,0) RC(0,1)>;
    };

    touch_layout: touch_layout {
        compatible = "zmk,physical-layout";
        display-name = "LVGL Touch";
        transform = <&touch_transform>;
        input = <&lvgl_zmk_input>;
    };

    lvgl_zmk_input: lvgl_zmk_input {
        compatible = "dt-lvgl-zmk-input-matrix";
        input = <&lvgl_matrix_input>;
        transform = <&touch_transform>;
    };
};
```

</details>

## Keymap Example

```dts
keymap {
    compatible = "zmk,keymap";

    default_layer {
        bindings = <
            &kp A &kp B
        >;
    };
};
```

