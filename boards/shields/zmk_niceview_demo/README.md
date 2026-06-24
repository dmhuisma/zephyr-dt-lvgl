# zmk_niceview_demo

This shield is a small ZMK-only dt-lvgl example for nice!view.

It mirrors the central-side default ZMK display status screen using dt-lvgl:

- output status at the top left
- battery percentage at the top right
- active layer at the bottom left

The nice!view display itself is provided by ZMK's `nice_view` shield. On a
nice!nano v2, include ZMK's `nice_view_adapter` shield as well so the display
SPI bus is defined.

Example target:

```sh
west build -b nice_nano/nrf52840/zmk -- \
  -DBOARD_REVISION=2.0.0 \
  -DSHIELD="nice_view_adapter;nice_view;zmk_niceview_demo"
```

No demo C source is used. The dynamic fields come from dt-lvgl's ZMK state label
bindings.
