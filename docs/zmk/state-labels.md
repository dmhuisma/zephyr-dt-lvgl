# ZMK State Labels

State label nodes update dt-lvgl label widgets from ZMK state.

<details open>
<summary><code>dt-lvgl-zmk-layer-label</code></summary>

Displays the active ZMK layer.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | `dt-lvgl-label` to update. |
| `format` | string | no | `Layer %d` | `printf`-style format with layer number. |

```dts
layer_status {
    compatible = "dt-lvgl-zmk-layer-label";
    target = <&layer_label>;
    format = "Layer %d";
};
```

</details>

<details>
<summary><code>dt-lvgl-zmk-output-label</code></summary>

Displays selected ZMK output/endpoint state.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | `dt-lvgl-label` to update. |
| `format` | string | no | `%s` | `printf`-style format with output string. |

```dts
output_status {
    compatible = "dt-lvgl-zmk-output-label";
    target = <&output_label>;
    format = "Output: %s";
};
```

</details>

<details>
<summary><code>dt-lvgl-zmk-battery-label</code></summary>

Displays ZMK battery percentage.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `target` | phandle | yes | | `dt-lvgl-label` to update. |
| `format` | string | no | `%d%%` | `printf`-style format with battery percent. |

Requires ZMK battery reporting support in the application configuration.

```dts
battery_status {
    compatible = "dt-lvgl-zmk-battery-label";
    target = <&battery_label>;
    format = "Battery: %d%%";
};
```

</details>

