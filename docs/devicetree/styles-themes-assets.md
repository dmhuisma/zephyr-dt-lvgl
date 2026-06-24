# Styles, Themes, and Assets

Styles are LVGL style objects described in devicetree. Widgets apply them with `styles = <&style PART STATE>;`.

Some style and asset references depend on LVGL Kconfig. For example, built-in fonts need their `CONFIG_LV_FONT_*` option, images need `CONFIG_LV_USE_IMAGE`, and the default LVGL theme needs `CONFIG_LV_USE_THEME_DEFAULT`. See [Kconfig requirements](../kconfig.md).

Include constants from:

```dts
#include <dt-bindings/dt-lvgl/dt-lvgl.h>
```

## Parts and States

Common part constants:

`DT_LVGL_PART_MAIN`, `DT_LVGL_PART_SCROLLBAR`, `DT_LVGL_PART_INDICATOR`, `DT_LVGL_PART_KNOB`, `DT_LVGL_PART_SELECTED`, `DT_LVGL_PART_ITEMS`, `DT_LVGL_PART_CURSOR`, `DT_LVGL_PART_CUSTOM_FIRST`

Common state constants:

`DT_LVGL_STATE_DEFAULT`, `DT_LVGL_STATE_CHECKED`, `DT_LVGL_STATE_FOCUSED`, `DT_LVGL_STATE_FOCUS_KEY`, `DT_LVGL_STATE_EDITED`, `DT_LVGL_STATE_HOVERED`, `DT_LVGL_STATE_PRESSED`, `DT_LVGL_STATE_SCROLLED`, `DT_LVGL_STATE_DISABLED`, `DT_LVGL_STATE_USER_1`, `DT_LVGL_STATE_USER_2`, `DT_LVGL_STATE_USER_3`, `DT_LVGL_STATE_USER_4`

<details open>
<summary><code>dt-lvgl-style</code></summary>

## Purpose

Defines a reusable LVGL style object.

## Selector Cells

| Cell | Meaning |
| --- | --- |
| `part` | LVGL part constant. |
| `state` | LVGL state constant. |

## Properties

All properties are optional except `#dt-lvgl-style-cells`.

| Property | Type | Notes |
| --- | --- | --- |
| `#dt-lvgl-style-cells` | int | Must be `<2>`. |
| `text-color-hex` | int | Text color as `0xRRGGBB`. |
| `text-opa` | int | Text opacity, 0 to 255. |
| `text-align` | string enum | `auto`, `left`, `center`, or `right`. |
| `text-letter-space` | int | Letter spacing. |
| `text-line-space` | int | Line spacing. |
| `text-font` | phandle | `dt-lvgl-font`. |
| `bg-color-hex` | int | Background color. |
| `bg-opa` | int | Background opacity, 0 to 255. |
| `bg-grad-color-hex` | int | Gradient end color. |
| `bg-grad-opa` | int | Gradient opacity, 0 to 255. |
| `bg-grad-dir` | string enum | `none`, `vertical`, or `horizontal`. |
| `bg-main-stop` | int | Main gradient stop. |
| `bg-grad-stop` | int | Gradient stop. |
| `border-color-hex` | int | Border color. |
| `border-opa` | int | Border opacity, 0 to 255. |
| `border-width` | int | Border width. |
| `outline-color-hex` | int | Outline color. |
| `outline-opa` | int | Outline opacity, 0 to 255. |
| `outline-width` | int | Outline width. |
| `outline-pad` | int | Outline padding. |
| `shadow-color-hex` | int | Shadow color. |
| `shadow-opa` | int | Shadow opacity, 0 to 255. |
| `shadow-width` | int | Shadow width. |
| `shadow-offset-x` | int | Shadow X offset. |
| `shadow-offset-y` | int | Shadow Y offset. |
| `shadow-spread` | int | Shadow spread. |
| `image-opa` | int | Image opacity, 0 to 255. |
| `image-recolor-hex` | int | Image recolor color. |
| `image-recolor-opa` | int | Image recolor opacity, 0 to 255. |
| `line-color-hex` | int | Line color. |
| `line-opa` | int | Line opacity, 0 to 255. |
| `line-width` | int | Line width. |
| `line-dash-width` | int | Dash width. |
| `line-dash-gap` | int | Dash gap. |
| `line-rounded` | boolean | Rounded line ends. |
| `arc-color-hex` | int | Arc color. |
| `arc-opa` | int | Arc opacity, 0 to 255. |
| `arc-width` | int | Arc width. |
| `arc-rounded` | boolean | Rounded arc ends. |
| `radius` | int | Corner radius. |
| `pad-top` | int | Top padding. |
| `pad-bottom` | int | Bottom padding. |
| `pad-left` | int | Left padding. |
| `pad-right` | int | Right padding. |
| `pad-row` | int | Row padding. |
| `pad-column` | int | Column padding. |
| `width` | int | Style width hint. |
| `height` | int | Style height hint. |
| `min-width` | int | Minimum width. |
| `min-height` | int | Minimum height. |
| `max-width` | int | Maximum width. |
| `max-height` | int | Maximum height. |
| `translate-x` | int | X translation. |
| `translate-y` | int | Y translation. |
| `translate-radial` | int | Radial translation. |
| `transform-width` | int | Transform width delta. |
| `transform-height` | int | Transform height delta. |
| `transform-scale-x` | int | X scale transform. |
| `transform-scale-y` | int | Y scale transform. |
| `transform-rotation` | int | Rotation transform. |
| `transform-pivot-x` | int | Transform pivot X. |
| `transform-pivot-y` | int | Transform pivot Y. |
| `transform-skew-x` | int | X skew. |
| `transform-skew-y` | int | Y skew. |
| `blend-mode` | string enum | `normal`, `additive`, `subtractive`, or `multiply`. |
| `opa` | int | Overall opacity, 0 to 255. |

`text-align` values: `auto`, `left`, `center`, `right`.

`bg-grad-dir` values: `none`, `vertical`, `horizontal`.

`blend-mode` values: `normal`, `additive`, `subtractive`, `multiply`.

## Example

```dts
accent_button: accent_button {
    compatible = "dt-lvgl-style";
    #dt-lvgl-style-cells = <2>;
    bg-color-hex = <0x3b82f6>;
    bg-opa = <255>;
    text-color-hex = <0xffffff>;
    radius = <10>;
    pad-left = <18>;
    pad-right = <18>;
};

button {
    compatible = "dt-lvgl-button";
    text = "Styled";
    styles = <&accent_button DT_LVGL_PART_MAIN DT_LVGL_STATE_DEFAULT>;
};
```

</details>

<details>
<summary><code>dt-lvgl-theme</code></summary>

## Purpose

Installs a dt-lvgl theme that can apply default styles by widget class while preserving LVGL's parent theme behavior.

## Properties

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `primary-color-hex` | int | yes | | Main theme color. |
| `secondary-color-hex` | int | yes | | Secondary theme color. |
| `dark` | boolean | no | false | Use dark-mode theme base. |
| `<class>-style` | phandle | no | none | Legacy single style for a widget class. |
| `<class>-styles` | phandle-array | no | none | Selector-aware styles using `<&style PART STATE>`. Preferred. |

Supported hook classes: `screen`, `container`, `label`, `button`, `image`, `line`, `slider`, `bar`, `switch`, `checkbox`, `led`, `arc`, `spinner`, `dropdown`, `roller`, `tabview`, `tab`, `tileview`, `tile`, `window`, `message-box`, `message-box-button`, `menu`, `menu-page`, `menu-section`, `menu-cont`, `menu-separator`, `imagebutton`, `textarea`, `spinbox`, `buttonmatrix`, `scale`, `keyboard`, `list`, `list-button`, `list-text`, `table`, `calendar`.

If both `<class>-style` and `<class>-styles` are provided for the same class, prefer `<class>-styles` in new code.

## Example

```dts
demo_theme: demo_theme {
    compatible = "dt-lvgl-theme";
    primary-color-hex = <0x3b82f6>;
    secondary-color-hex = <0x22c55e>;
    dark;
    button-styles = <&theme_button DT_LVGL_PART_MAIN DT_LVGL_STATE_DEFAULT>;
    label-styles = <&theme_label DT_LVGL_PART_MAIN DT_LVGL_STATE_DEFAULT>;
};
```

</details>

<details>
<summary><code>dt-lvgl-font</code></summary>

## Purpose

References a compiled `lv_font_t` symbol.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `c-symbol` | string | yes | | Name of a linked `lv_font_t` object. |

```dts
font_20: font_20 {
    compatible = "dt-lvgl-font";
    c-symbol = "lv_font_montserrat_20";
};
```

</details>

<details>
<summary><code>dt-lvgl-image-source</code></summary>

## Purpose

References a compiled `lv_image_dsc_t` image descriptor.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `c-symbol` | string | yes | | Name of a linked `lv_image_dsc_t` object. |

```dts
logo_image: logo_image {
    compatible = "dt-lvgl-image-source";
    c-symbol = "demo_logo";
};

image {
    compatible = "dt-lvgl-image";
    src = <&logo_image>;
};
```

</details>

## Filesystem Assets

Filesystem image assets are intentionally not supported by dt-lvgl. Use compiled C image descriptors through `dt-lvgl-image-source`, or LVGL symbols through `src-symbol`/`src-symbol` actions.

## Grid Track Constants

For `grid-columns` and `grid-rows`:

| Constant | Meaning |
| --- | --- |
| non-negative integer | Fixed pixel track. |
| `DT_LVGL_GRID_CONTENT` | `LV_GRID_CONTENT`. |
| `DT_LVGL_GRID_FR(n)` | Fraction track for `n` from 1 to 16. |
