# dt-lvgl Documentation

`dt-lvgl` lets Zephyr applications describe LVGL user interfaces in devicetree while still exposing a small C runtime API for application-driven updates.

This documentation covers the current implemented API. Deferred ideas such as filesystem-backed assets and generic runtime provider bindings are intentionally not documented as supported features.

## Recommended Reading Order

1. [Root and screens](devicetree/root.md)
2. [Kconfig requirements](kconfig.md)
3. [Common widget properties](devicetree/common-widget-properties.md)
4. [Widgets](devicetree/widgets.md)
5. [Actions](devicetree/actions.md)
6. [Styles, themes, and assets](devicetree/styles-themes-assets.md)
7. [Input and focus](devicetree/input-focus.md)
8. [C API](c_api.md)

ZMK users should also read:

1. [ZMK integration overview](zmk/README.md)
2. [ZMK input matrix integration](zmk/input.md)
3. [ZMK behaviors](zmk/behaviors.md)
4. [ZMK state labels](zmk/state-labels.md)
5. [Direct ZMK behavior actions](zmk/direct-actions.md)

## Example Shield

The canonical broad example is `boards/shields/native_sim_demo`.

It is organized as a reference application:

- one main navigation screen
- one devicetree file per screen
- grouped demos for widgets, actions, focus, input, styles, assets, layout, C API, and ZMK integration
- compiled-in assets only

## Public API Boundary

The stable public C API is `include/dt_lvgl.h`.

Lower-level headers such as `action.h`, `widget.h`, `group.h`, and `theme.h` are implementation-facing module APIs. They are useful when working on dt-lvgl itself, but are not documented as stable application APIs yet.
