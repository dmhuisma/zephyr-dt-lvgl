# Actions

Actions are devicetree devices that run in response to widget events. A widget binds an action with `events = <&action EVENT>;`.

Every action includes `dt-lvgl-action-base.yaml`:

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `#dt-lvgl-action-cells` | int | yes | | Must be `<1>`. The single cell is `event`. |

```dts
#include <dt-bindings/dt-lvgl/dt-lvgl.h>

go_home: go_home {
    compatible = "dt-lvgl-action-screen-load";
    #dt-lvgl-action-cells = <1>;
    screen-id = "main";
};

button {
    compatible = "dt-lvgl-button";
    text = "Home";
    events = <&go_home DT_LVGL_EVENT_CLICKED>;
};
```

<details>
<summary><code>dt-lvgl-action-screen-load</code></summary>

Loads another dt-lvgl screen by screen `id`.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `screen-id` | string | yes | | Target `dt-lvgl-screen` id. |

```dts
load_settings: load_settings {
    compatible = "dt-lvgl-action-screen-load";
    #dt-lvgl-action-cells = <1>;
    screen-id = "settings";
};
```

</details>

<details>
<summary><code>dt-lvgl-action-focus</code></summary>

Applies a focus operation to a `dt-lvgl-group`.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `group` | phandle | yes | | Target `dt-lvgl-group`. |
| `operation` | string enum | yes | | `next`, `previous`, `edit`, `navigate`, or `toggle-edit`. |

```dts
focus_next: focus_next {
    compatible = "dt-lvgl-action-focus";
    #dt-lvgl-action-cells = <1>;
    group = <&main_group>;
    operation = "next";
};
```

</details>

<details>
<summary><code>dt-lvgl-action-set-checked</code></summary>

Sets, clears, toggles, or copies checked state.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Switch, checkbox, button, imagebutton, or another checkable object. |
| `operation` | string enum | no | `toggle` | `set`, `clear`, `toggle`, or `source`. |

```dts
toggle_check: toggle_check {
    compatible = "dt-lvgl-action-set-checked";
    #dt-lvgl-action-cells = <1>;
    target = <&demo_switch>;
    operation = "toggle";
};
```

</details>

<details>
<summary><code>dt-lvgl-action-set-value</code></summary>

Sets a numeric value directly or copies it from the source widget.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Slider, bar, arc, or compatible numeric widget. |
| `value` | int | conditionally | | Direct value to set. Exactly one of `value` or `source-value` is required. |
| `source-value` | boolean | conditionally | false | Copy value from the event source. Exactly one of `value` or `source-value` is required. |
| `anim` | boolean | no | false | Animate the LVGL value change. |

```dts
set_slider_mid: set_slider_mid {
    compatible = "dt-lvgl-action-set-value";
    #dt-lvgl-action-cells = <1>;
    target = <&demo_slider>;
    value = <50>;
    anim;
};
```

</details>

<details>
<summary><code>dt-lvgl-action-adjust-value</code></summary>

Adds a delta to a numeric widget value.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Slider, bar, arc, or compatible numeric widget. |
| `delta` | int | yes | | Amount to add. Can be negative. |
| `no-clamp` | boolean | no | false | Do not clamp to the widget range before applying. |
| `anim` | boolean | no | false | Animate the LVGL value change. |

```dts
slider_plus: slider_plus {
    compatible = "dt-lvgl-action-adjust-value";
    #dt-lvgl-action-cells = <1>;
    target = <&demo_slider>;
    delta = <5>;
};
```

</details>

<details>
<summary><code>dt-lvgl-action-set-selected</code></summary>

Sets the selected item of a selection widget.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Dropdown, roller, tabview, or compatible selection widget. |
| `selected` | int | conditionally | | Index to select. Exactly one of `selected` or `source-selected` is required. |
| `source-selected` | boolean | conditionally | false | Copy selected index from event source. Exactly one of `selected` or `source-selected` is required. |
| `anim` | boolean | no | false | Animate where supported. |

```dts
select_second: select_second {
    compatible = "dt-lvgl-action-set-selected";
    #dt-lvgl-action-cells = <1>;
    target = <&demo_dropdown>;
    selected = <1>;
};
```

</details>

<details>
<summary><code>dt-lvgl-action-next-selected</code></summary>

Moves a selection widget to the next or previous item.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Dropdown, roller, tabview, or compatible selection widget. |
| `direction` | string enum | no | `next` | `next` or `previous`. |
| `wrap` | boolean | no | false | Wrap at the end or beginning. |
| `anim` | boolean | no | false | Animate where supported. |

```dts
dropdown_next: dropdown_next {
    compatible = "dt-lvgl-action-next-selected";
    #dt-lvgl-action-cells = <1>;
    target = <&demo_dropdown>;
    direction = "next";
    wrap;
};
```

</details>

<details>
<summary><code>dt-lvgl-action-set-text</code></summary>

Sets text on a label, checkbox, dropdown, textarea, or compatible text widget. A `dt-lvgl-button` convenience label is not addressable through the button device; use an explicit child `dt-lvgl-label` if button text must be changed later.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Text-capable widget. |
| `text` | string | yes | | New text. |

```dts
set_label_text: set_label_text {
    compatible = "dt-lvgl-action-set-text";
    #dt-lvgl-action-cells = <1>;
    target = <&status_label>;
    text = "Updated";
};
```

</details>

<details>
<summary><code>dt-lvgl-action-set-hidden</code></summary>

Hides, shows, or toggles a widget's hidden flag.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Widget to change. |
| `operation` | string enum | no | `toggle` | `hide`, `show`, or `toggle`. |

```dts
toggle_details: toggle_details {
    compatible = "dt-lvgl-action-set-hidden";
    #dt-lvgl-action-cells = <1>;
    target = <&details_label>;
    operation = "toggle";
};
```

</details>

<details>
<summary><code>dt-lvgl-action-set-disabled</code></summary>

Disables, enables, or toggles a widget's disabled state.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | Widget to change. |
| `operation` | string enum | no | `toggle` | `disable`, `enable`, or `toggle`. |

```dts
disable_submit: disable_submit {
    compatible = "dt-lvgl-action-set-disabled";
    #dt-lvgl-action-cells = <1>;
    target = <&submit_button>;
    operation = "disable";
};
```

</details>

<details>
<summary><code>dt-lvgl-action-set-image-src</code></summary>

Changes an image-like widget source. Compiled image sources and LVGL symbols are supported. Filesystem paths are intentionally not supported.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | `dt-lvgl-image` or compatible image source widget. |
| `src` | phandle | conditionally | | `dt-lvgl-image-source` compiled image descriptor. Exactly one of `src` or `src-symbol` is required. |
| `src-symbol` | string | conditionally | | LVGL symbol string, for example `LV_SYMBOL_OK`. Exactly one of `src` or `src-symbol` is required. |

```dts
set_ok_symbol: set_ok_symbol {
    compatible = "dt-lvgl-action-set-image-src";
    #dt-lvgl-action-cells = <1>;
    target = <&status_image>;
    src-symbol = LV_SYMBOL_OK;
};
```

</details>

<details>
<summary><code>dt-lvgl-action-zmk-behavior</code></summary>

Runs one ZMK behavior from an LVGL event. Prefer matrix/keymap integration for key-like input so hold-taps, combos, layers, and other keymap features remain normal ZMK behavior.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `bindings` | phandle-array | yes | | Exactly one ZMK behavior binding. |
| `mode` | string enum | no | `tap` | `tap`, `press`, or `release`. |
| `position` | int | no | `2147483647` | Position passed to ZMK behavior processing. |

```dts
zmk_escape: zmk_escape {
    compatible = "dt-lvgl-action-zmk-behavior";
    #dt-lvgl-action-cells = <1>;
    bindings = <&kp ESC>;
    mode = "tap";
};
```

</details>
