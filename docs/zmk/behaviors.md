# ZMK Behaviors

These bindings are available only in ZMK builds. They expose dt-lvgl operations as ordinary ZMK behaviors.

<details open>
<summary><code>zmk,behavior-dt-lvgl-screen</code></summary>

Loads a dt-lvgl screen by id.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `#binding-cells` | int | yes | 0 | No runtime parameters. |
| `root` | phandle | no | default/root dt-lvgl device | dt-lvgl root device. |
| `screen-id` | string | yes | | Screen id to load. |

```dts
to_main: to_main {
    compatible = "zmk,behavior-dt-lvgl-screen";
    #binding-cells = <0>;
    screen-id = "main";
};
```

</details>

<details>
<summary><code>zmk,behavior-dt-lvgl-focus</code></summary>

Applies a focus operation to a dt-lvgl group.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `#binding-cells` | int | yes | 0 | No runtime parameters. |
| `group` | phandle | yes | | Target `dt-lvgl-group`. |
| `operation` | string enum | yes | | `previous`, `next`, `enter`, `up`, `down`, `left`, `right`, `esc`, `toggle-edit`, `edit`, or `navigate`. |

```dts
focus_next: focus_next {
    compatible = "zmk,behavior-dt-lvgl-focus";
    #binding-cells = <0>;
    group = <&main_group>;
    operation = "next";
};
```

</details>

<details>
<summary><code>zmk,behavior-dt-lvgl-widget</code></summary>

Updates a widget from a ZMK behavior.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `#binding-cells` | int | yes | 0 | No runtime parameters. |
| `target` | phandle | yes | | Widget to update. |
| `operation` | string enum | yes | | See operation list below. |
| `text` | string | by operation | | Required by `set-text`. |
| `value` | int | by operation | | Required by `set-value`. |
| `delta` | int | by operation | | Required by `adjust-value`. |
| `no-clamp` | boolean | no | false | Used by `adjust-value`. |
| `selected` | int | by operation | | Required by `set-selected`. |
| `wrap` | boolean | no | false | Used by next/previous selection. |
| `anim` | boolean | no | false | Animate where supported. |
| `src-symbol` | string | by operation | | Required by `set-image-src-symbol`. |

Operations: `set-text`, `set-checked`, `clear-checked`, `toggle-checked`, `set-value`, `adjust-value`, `set-selected`, `next-selected`, `previous-selected`, `hide`, `show`, `toggle-hidden`, `disable`, `enable`, `toggle-disabled`, `set-image-src-symbol`.

Operation-specific build requirements:

- `set-text` requires `text`.
- `set-value` requires `value`.
- `adjust-value` requires `delta`.
- `set-selected` requires `selected`.
- `set-image-src-symbol` requires `src-symbol`.

```dts
status_ok: status_ok {
    compatible = "zmk,behavior-dt-lvgl-widget";
    #binding-cells = <0>;
    target = <&status_label>;
    operation = "set-text";
    text = "OK";
};
```

</details>

<details>
<summary><code>zmk,behavior-dt-lvgl-hidden</code></summary>

Convenience behavior for hiding, showing, or toggling one widget.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `#binding-cells` | int | yes | 0 | No runtime parameters. |
| `target` | phandle | yes | | Widget to update. |
| `operation` | string enum | yes | | `hide`, `show`, or `toggle`. |

```dts
toggle_panel: toggle_panel {
    compatible = "zmk,behavior-dt-lvgl-hidden";
    #binding-cells = <0>;
    target = <&details_panel>;
    operation = "toggle";
};
```

</details>

<details>
<summary><code>zmk,behavior-dt-lvgl-textarea</code></summary>

Edits a textarea from a ZMK behavior.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `#binding-cells` | int | yes | 0 | No runtime parameters. |
| `textarea` | phandle | yes | | Target `dt-lvgl-textarea`. |
| `operation` | string enum | yes | | `set-text`, `add-text`, `backspace`, `delete-forward`, `cursor-left`, or `cursor-right`. |
| `text` | string | by operation | | Required by `set-text` and `add-text`. |

`set-text` and `add-text` require `text`; the other operations ignore it.

```dts
type_hello: type_hello {
    compatible = "zmk,behavior-dt-lvgl-textarea";
    #binding-cells = <0>;
    textarea = <&entry>;
    operation = "add-text";
    text = "hello";
};
```

</details>

## Keymap Use

```dts
default_layer {
    bindings = <
        &focus_next &type_hello &to_main
    >;
};
```
