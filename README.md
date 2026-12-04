# zephyr-dt-lvgl

`dt-lvgl` is a Zephyr module for building LVGL user interfaces from
devicetree. It lets small embedded projects describe screens, widgets, styling,
input, and common UI actions declaratively, while still leaving room for C code
when the application needs to update the interface at runtime.

The module is Zephyr-first. When it is built inside ZMK, optional integration
code is compiled so LVGL widgets can feed ZMK keymaps and ZMK behaviors can
update dt-lvgl widgets. It currently targets LVGL 9.3, matching ZMK's current
LVGL baseline.

## Features

- Devicetree bindings for LVGL screens, containers, labels, controls, menus,
  tables, tab views, tile views, message boxes, and other common widgets.
- Reusable styles, theme hooks, compiled fonts, and compiled image descriptors.
- Declarative widget events and actions for screen loading, focus movement,
  widget state changes, text updates, and value changes.
- LVGL focus groups and generic Zephyr input mapping for widget-driven input.
- A public C runtime API for application-driven updates, including async helpers
  for updates from non-LVGL threads.
- Fast, clean startup: the display stays blanked until the first frame is
  drawn, and the startup screen is drawn before the other screens are created
  (see [Startup](docs/devicetree/root.md#startup)).
- Optional ZMK support for matrix input, behaviors, state labels, and direct
  behavior actions.

The full API reference is in [docs/README.md](docs/README.md).

## Getting Started

Add this project to your application's `west.yml`:

```yaml
manifest:
  remotes:
    - name: dmhuisma
      url-base: https://github.com/dmhuisma
  projects:
    - name: zephyr-dt-lvgl
      remote: dmhuisma
      revision: main
      path: modules/lib/zephyr-dt-lvgl
```

If your manifest already has `remotes` and `projects` sections, merge these
entries into the existing lists instead of replacing the file. Then fetch the
module:

```sh
west update zephyr-dt-lvgl
```

For a local checkout that is not listed in your manifest, pass it as an extra
Zephyr module:

```sh
west build -b <board> -- \
  -DZEPHYR_EXTRA_MODULES="/path/to/zephyr-dt-lvgl"
```

For ZMK builds, use `ZMK_EXTRA_MODULES` instead:

```sh
west build -b <board> -- \
  -DZMK_EXTRA_MODULES="/path/to/zephyr-dt-lvgl"
```

Then add a `dt-lvgl` root node to your devicetree overlay:

```dts
/ {
    app_ui: app_ui {
        compatible = "dt-lvgl";
        display = <&display0>;
        default-screen = "main";

        main_screen: main_screen {
            compatible = "dt-lvgl-screen";
            id = "main";

            hello_label: hello_label {
                compatible = "dt-lvgl-label";
                text = "hello";
                align = "center";
            };
        };
    };
};
```

Devicetree describes what dt-lvgl should create. Kconfig still controls which
LVGL features are compiled into the firmware. See
[docs/kconfig.md](docs/kconfig.md) for the common options.

## Documentation

- [Root nodes and screens](docs/devicetree/root.md)
- [Common widget properties](docs/devicetree/common-widget-properties.md)
- [Widgets](docs/devicetree/widgets.md)
- [Actions](docs/devicetree/actions.md)
- [Styles, themes, and assets](docs/devicetree/styles-themes-assets.md)
- [Input and focus](docs/devicetree/input-focus.md)
- [Runtime C API](docs/c_api.md)
- [ZMK integration](docs/zmk/README.md)

The public C API is declared in [include/dt_lvgl.h](include/dt_lvgl.h).

## Examples

[boards/shields/native_sim_demo](boards/shields/native_sim_demo) is the broad
reference demo. It runs in native simulation and includes examples for widgets,
actions, input, focus, styles, assets, layout, the C API, and ZMK integration.
It intentionally creates all demo screens at startup, so its LVGL heap settings
are larger than a typical application.

![dt-lvgl native simulator demo main menu](assets/native_sim_demo.png)

[boards/shields/zmk_niceview_demo](boards/shields/zmk_niceview_demo) is a small
ZMK example for nice!view. It recreates a basic keyboard status screen using
dt-lvgl labels and ZMK state label bindings.

![dt-lvgl ZMK nice!view status screen](assets/niceview_demo.png)

## Contributing

Issues and pull requests are welcome.

## AI Disclosure

This project was built with AI assistance after the initial implementation made
it clear that covering the LVGL widget surface would involve a large amount of
repetitive binding and boilerplate work. The generated work was guided by the
existing module patterns, reviewed, and integrated as part of normal development.

## License

This project is licensed under the [MIT License](LICENSE).
