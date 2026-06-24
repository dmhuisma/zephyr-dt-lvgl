# ZMK Integration

dt-lvgl keeps its core implementation Zephyr-native. ZMK support is compiled only when ZMK is detected and should not be required by ordinary Zephyr applications.

## What ZMK Adds

- `dt-lvgl-zmk-input-matrix`: bridges a generic `dt-lvgl-input-matrix` into ZMK physical layout processing.
- ZMK behavior bindings for screen loading, focus control, widget updates, hidden state, and textarea editing.
- ZMK state label helpers for layer, output, and battery display.
- `dt-lvgl-action-zmk-behavior`: lets an LVGL widget event directly invoke one ZMK behavior.

## Recommended Model

For key-like UI input, use:

`LVGL widget -> dt-lvgl-input-matrix -> dt-lvgl-zmk-input-matrix -> ZMK keymap`

That path lets ZMK handle layers, hold-taps, combos, sticky keys, and other normal keymap behavior.

Use direct ZMK behavior actions only for UI-specific actions where normal keymap position processing is not the goal.

## Files in the Demo

The `boards/shields/native_sim_demo/zmk/` files show ZMK-only devicetree additions and keymap examples.

