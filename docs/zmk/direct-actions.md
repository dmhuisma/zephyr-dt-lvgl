# Direct ZMK Behavior Actions

`dt-lvgl-action-zmk-behavior` lets an LVGL widget event invoke one ZMK behavior directly.

Prefer [ZMK input matrix integration](input.md) for anything that should behave like a keyboard key. The matrix/keymap path lets ZMK process layers, hold-taps, combos, sticky keys, and other normal keymap features.

Use direct actions for UI-specific side effects such as pressing an on-screen button that runs a simple behavior immediately.

## Binding

See [actions](../devicetree/actions.md#dt-lvgl-action-zmk-behavior) for the full property reference.

## Example

```dts
#include <dt-bindings/dt-lvgl/dt-lvgl.h>
#include <dt-bindings/zmk/keys.h>

send_escape: send_escape {
    compatible = "dt-lvgl-action-zmk-behavior";
    #dt-lvgl-action-cells = <1>;
    bindings = <&kp ESC>;
    mode = "tap";
};

escape_button {
    compatible = "dt-lvgl-button";
    text = "Send ESC";
    events = <&send_escape DT_LVGL_EVENT_CLICKED>;
};
```

