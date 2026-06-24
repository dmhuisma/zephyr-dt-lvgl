# Widgets

Every widget listed here supports the [common widget properties](common-widget-properties.md) unless explicitly noted. Screen startup and root behavior are documented in [root and screens](root.md).

LVGL can compile individual widgets and layout engines out. Enable the matching `CONFIG_LV_USE_*` options for the widgets and layouts you use; see [Kconfig requirements](../kconfig.md).

<details>
<summary><code>dt-lvgl-screen</code></summary>

Top-level LVGL screen. See [root and screens](root.md) for full details.

```dts
/ {
    lvgl_ui: lvgl_ui {
        compatible = "dt-lvgl";
        display = <&display0>;

        main_screen: main_screen {
            compatible = "dt-lvgl-screen";
            id = "main";
        };
    };
};
```

</details>

<details>
<summary><code>dt-lvgl-container</code></summary>

Generic LVGL object that can contain children and manage flex or grid layout.

`layout = "flex"` requires `CONFIG_LV_USE_FLEX=y`. `layout = "grid"` requires `CONFIG_LV_USE_GRID=y`.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `layout` | string enum | no | `none` | `none`, `flex`, or `grid`. |
| `flex-flow` | string enum | no | `row` | `row`, `column`, `row-wrap`, `row-reverse`, `column-reverse`, `column-wrap`, `column-wrap-reverse`. |
| `flex-main-place` | string enum | no | `start` | `start`, `center`, `end`, `space-evenly`, `space-around`, `space-between`. |
| `flex-cross-place` | string enum | no | `start` | Same values as `flex-main-place`. |
| `flex-track-place` | string enum | no | `start` | Same values as `flex-main-place`. |
| `grid-columns` | int-array | no | | Pixel, `DT_LVGL_GRID_CONTENT`, or `DT_LVGL_GRID_FR(n)` tracks. |
| `grid-rows` | int-array | no | | Pixel, content, or fraction tracks. |
| `grid-align-x` | string enum | no | `start` | `start`, `center`, `end`, `stretch`, `space-between`, `space-around`, `space-evenly`. |
| `grid-align-y` | string enum | no | `start` | Same as `grid-align-x`. |

```dts
grid: grid {
    compatible = "dt-lvgl-container";
    layout = "grid";
    grid-columns = <DT_LVGL_GRID_FR(1) DT_LVGL_GRID_FR(1)>;
    grid-rows = <56 56>;
};
```

</details>

<details>
<summary><code>dt-lvgl-label</code></summary>

Text label.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `text` | string | yes | | Label text. |
| `long-mode` | string enum | no | LVGL default | `wrap`, `dot`, `scroll`, `scroll-circular`, or `clip`. |
| `recolor` | boolean | no | false | Enables LVGL inline recolor commands. |

```dts
label {
    compatible = "dt-lvgl-label";
    text = "Hello";
};
```

</details>

<details>
<summary><code>dt-lvgl-button</code></summary>

Clickable button. The `text` property creates a convenience child label.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `text` | string | no | | Convenience label text. |
| `checkable` | boolean | no | false | Enables checked state toggling. |
| `checked` | boolean | no | false | Starts checked. |

```dts
button {
    compatible = "dt-lvgl-button";
    text = "Press";
    checkable;
};
```

</details>

<details>
<summary><code>dt-lvgl-image</code></summary>

Image widget using a compiled image source or LVGL symbol.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `src` | phandle | conditionally | | `dt-lvgl-image-source`. Exactly one of `src` or `src-symbol` is required. |
| `src-symbol` | string | conditionally | | LVGL symbol string. Exactly one of `src` or `src-symbol` is required. |
| `offset-x` | int | no | 0 | Image offset. |
| `offset-y` | int | no | 0 | Image offset. |
| `rotation-deg10` | int | no | 0 | Rotation in tenths of a degree. |
| `scale-x` | int | no | 256 | LVGL image scale. |
| `scale-y` | int | no | 256 | LVGL image scale. |

```dts
image {
    compatible = "dt-lvgl-image";
    src-symbol = LV_SYMBOL_OK;
};
```

</details>

<details>
<summary><code>dt-lvgl-imagebutton</code></summary>

Image button with different sources for LVGL button states.

| Property group | Properties |
| --- | --- |
| Compiled images | `src-release-image`, `src-press-image`, `src-disabled-image`, `src-checked-release-image`, `src-checked-press-image`, `src-checked-disabled-image` |
| String sources | `src-release`, `src-press`, `src-disabled`, `src-checked-release`, `src-checked-press`, `src-checked-disabled` |
| Symbol sources | `symbol-release`, `symbol-press`, `symbol-disabled`, `symbol-checked-release`, `symbol-checked-press`, `symbol-checked-disabled` |
| State | `checkable`, `checked` |

An imagebutton requires one released-state source: `src-release-image`, `src-release`, or `symbol-release`. For each state, use at most one compiled-image property and one string source property; for example, do not combine `src-press-image` with `src-press`.

```dts
imagebutton {
    compatible = "dt-lvgl-imagebutton";
    symbol-release = LV_SYMBOL_PLAY;
    symbol-press = LV_SYMBOL_PAUSE;
    checkable;
};
```

</details>

<details>
<summary><code>dt-lvgl-line</code></summary>

Polyline from a flat point array.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `points` | int-array | yes | | Flat `<x0 y0 x1 y1 ...>` point list. |
| `y-invert` | boolean | no | false | Inverts Y coordinates. |

```dts
line {
    compatible = "dt-lvgl-line";
    points = <0 20 60 0 120 20>;
};
```

</details>

<details>
<summary><code>dt-lvgl-slider</code></summary>

Slider with optional range mode.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `min` | int | no | 0 | Minimum value. |
| `max` | int | no | 100 | Maximum value. |
| `value` | int | no | 0 | Current value. |
| `left-value` | int | no | | Left/range value. |
| `mode` | string enum | no | `normal` | `normal`, `symmetrical`, or `range`. |
| `orientation` | string enum | no | `horizontal` | `horizontal` or `vertical`. |

```dts
slider {
    compatible = "dt-lvgl-slider";
    min = <0>;
    max = <100>;
    value = <40>;
};
```

</details>

<details>
<summary><code>dt-lvgl-bar</code></summary>

Progress/value bar.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `min` | int | no | 0 | Minimum value. |
| `max` | int | no | 100 | Maximum value. |
| `value` | int | no | 0 | Current value. |
| `start-value` | int | no | | Range start value. |
| `mode` | string enum | no | `normal` | `normal`, `symmetrical`, or `range`. |
| `orientation` | string enum | no | `horizontal` | `horizontal` or `vertical`. |

```dts
bar {
    compatible = "dt-lvgl-bar";
    value = <70>;
};
```

</details>

<details>
<summary><code>dt-lvgl-switch</code></summary>

Toggle switch.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `checked` | boolean | no | false | Starts checked. |

```dts
switch {
    compatible = "dt-lvgl-switch";
    checked;
};
```

</details>

<details>
<summary><code>dt-lvgl-checkbox</code></summary>

Checkbox with text.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `text` | string | yes | | Checkbox label text. |
| `checked` | boolean | no | false | Starts checked. |

```dts
checkbox {
    compatible = "dt-lvgl-checkbox";
    text = "Enabled";
};
```

</details>

<details>
<summary><code>dt-lvgl-led</code></summary>

LED indicator.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `color-hex` | int | no | LVGL default | LED color. |
| `brightness` | int | no | LVGL default | Brightness. |
| `on` | boolean | no | false | Turns LED on. |

```dts
led {
    compatible = "dt-lvgl-led";
    color-hex = <0x22c55e>;
    brightness = <220>;
    on;
};
```

</details>

<details>
<summary><code>dt-lvgl-arc</code></summary>

Arc value widget.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `min` | int | no | 0 | Minimum value. |
| `max` | int | no | 100 | Maximum value. |
| `value` | int | no | 0 | Current value. |
| `start-angle` | int | no | 135 | Arc start angle. |
| `end-angle` | int | no | 45 | Arc end angle. |
| `rotation` | int | no | 0 | Arc rotation. |
| `mode` | string enum | no | `normal` | `normal`, `reverse`, or `symmetrical`. |

```dts
arc {
    compatible = "dt-lvgl-arc";
    value = <35>;
};
```

</details>

<details>
<summary><code>dt-lvgl-spinner</code></summary>

Animated spinner.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `spin-time-ms` | int | no | 1000 | Spin duration. |
| `arc-length-deg` | int | no | 200 | Spinner arc length. |

```dts
spinner {
    compatible = "dt-lvgl-spinner";
    spin-time-ms = <1200>;
};
```

</details>

<details>
<summary><code>dt-lvgl-dropdown</code></summary>

Dropdown selection widget.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `options` | string-array | yes | | Option labels. |
| `selected` | int | no | 0 | Selected index. |
| `dir` | string enum | no | `down` | `left`, `right`, `up`, or `down`. |
| `text` | string | no | | Button text. |
| `symbol` | string | no | | Dropdown symbol. |
| `selected-highlight` | boolean | no | false | Highlights selected item. |

```dts
dropdown {
    compatible = "dt-lvgl-dropdown";
    options = "One", "Two", "Three";
};
```

</details>

<details>
<summary><code>dt-lvgl-roller</code></summary>

Roller selection widget.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `options` | string-array | yes | | Option labels. |
| `selected` | int | no | 0 | Selected index. |
| `visible-row-count` | int | no | LVGL default | Number of visible rows. |
| `mode` | string enum | no | `normal` | `normal` or `infinite`. |

```dts
roller {
    compatible = "dt-lvgl-roller";
    options = "Low", "Medium", "High";
    visible-row-count = <3>;
};
```

</details>

<details>
<summary><code>dt-lvgl-textarea</code></summary>

Editable text area.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `text` | string | no | | Initial text. |
| `placeholder` | string | no | | Placeholder text. |
| `cursor-pos` | int | no | LVGL default | Cursor position. |
| `cursor-click-pos` | boolean | no | LVGL default | Move cursor on click. |
| `password-mode` | boolean | no | false | Password display mode. |
| `password-bullet` | string | no | LVGL default | Password bullet text. |
| `one-line` | boolean | no | false | One-line mode. |
| `accepted-chars` | string | no | | Allowed character set. |
| `max-length` | int | no | unlimited | Maximum text length. |
| `text-selection` | boolean | no | LVGL default | Enables text selection. |
| `password-show-time-ms` | int | no | LVGL default | Password reveal time. |
| `text-align` | string enum | no | LVGL default | `left`, `center`, `right`, or `auto`. |

```dts
textarea {
    compatible = "dt-lvgl-textarea";
    placeholder = "Type here";
    one-line;
};
```

</details>

<details>
<summary><code>dt-lvgl-keyboard</code></summary>

On-screen LVGL keyboard.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `textarea` | phandle | no | none | Textarea controlled by this keyboard. |
| `mode` | string enum | no | `text-lower` | `text-lower`, `text-upper`, `special`, `number`, `user-1`, `user-2`, `user-3`, `user-4`. |
| `popovers` | boolean | no | false | Enables key popovers. |

```dts
keyboard {
    compatible = "dt-lvgl-keyboard";
    textarea = <&textarea>;
};
```

</details>

<details>
<summary><code>dt-lvgl-spinbox</code></summary>

Numeric spinbox.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `min` | int | no | 0 | Minimum value. |
| `max` | int | no | 100 | Maximum value. |
| `value` | int | no | 0 | Current value. |
| `rollover` | boolean | no | false | Wrap when exceeding range. |
| `digit-count` | int | no | 5 | Digit count. |
| `separator-position` | int | no | 0 | Separator position. |
| `step` | int | no | 1 | Step value. |
| `cursor-pos` | int | no | LVGL default | Initial cursor position. |
| `digit-step-direction` | string enum | no | `right` | `left` or `right`. |

```dts
spinbox {
    compatible = "dt-lvgl-spinbox";
    min = <0>;
    max = <999>;
    value = <42>;
};
```

</details>

<details>
<summary><code>dt-lvgl-buttonmatrix</code></summary>

LVGL button matrix.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `map` | string-array | yes | | Labels. Use `"\n"` to break rows. |
| `selected` | int | no | LVGL default | Selected button index. |
| `one-checked` | boolean | no | false | Only one checked item. |
| `checkable` | boolean | no | false | Makes items checkable. |
| `click-trigger` | boolean | no | false | Trigger on click. |
| `no-repeat` | boolean | no | false | Disable repeat. |
| `recolor` | boolean | no | false | Enable recolor text. |

```dts
buttonmatrix {
    compatible = "dt-lvgl-buttonmatrix";
    map = "1", "2", "3", "\n", "4", "5", "6", "";
};
```

</details>

<details>
<summary><code>dt-lvgl-scale</code></summary>

Scale/tick widget.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `mode` | string enum | no | `horizontal-bottom` | `horizontal-top`, `horizontal-bottom`, `vertical-left`, `vertical-right`, `round-inner`, `round-outer`. |
| `min` | int | no | 0 | Minimum value. |
| `max` | int | no | 100 | Maximum value. |
| `total-tick-count` | int | no | 11 | Total ticks. |
| `major-tick-every` | int | no | 5 | Major tick interval. |
| `label-show` | boolean | no | true | Show labels. |
| `label-hide` | boolean | no | false | Hide labels. |
| `angle-range` | int | no | LVGL default | Round scale angle range. |
| `rotation` | int | no | LVGL default | Scale rotation. |
| `label-texts` | string-array | no | generated | Custom labels. |
| `post-draw` | boolean | no | false | Draw after children. |
| `draw-ticks-on-top` | boolean | no | false | Draw ticks above labels. |

```dts
scale {
    compatible = "dt-lvgl-scale";
    mode = "round-outer";
    min = <0>;
    max = <100>;
};
```

</details>

<details>
<summary><code>dt-lvgl-list</code></summary>

LVGL list container. It usually contains `dt-lvgl-list-text` and `dt-lvgl-list-button` children.

Widget-specific properties: none.

```dts
list {
    compatible = "dt-lvgl-list";
};
```

</details>

<details>
<summary><code>dt-lvgl-list-button</code></summary>

Clickable list item.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `text` | string | no | | Button text. |
| `symbol` | string | no | | LVGL symbol shown beside the text. |

```dts
list_button {
    compatible = "dt-lvgl-list-button";
    symbol = LV_SYMBOL_OK;
    text = "Action";
};
```

</details>

<details>
<summary><code>dt-lvgl-list-text</code></summary>

Non-clickable text item in a list.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `text` | string | yes | | Item text. |

```dts
list_text {
    compatible = "dt-lvgl-list-text";
    text = "Section";
};
```

</details>

<details>
<summary><code>dt-lvgl-table</code></summary>

Simple LVGL table.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `rows` | int | yes | | Row count. |
| `columns` | int | yes | | Column count. |
| `cells` | string-array | yes | | Row-major cell text. Must contain `rows * columns` items. |
| `column-widths` | int-array | no | LVGL default | Optional width per column. |
| `selected-row` | int | no | none | Initial selected row. |
| `selected-column` | int | no | none | Initial selected column. |

```dts
table {
    compatible = "dt-lvgl-table";
    rows = <2>;
    columns = <2>;
    cells = "A", "B", "C", "D";
};
```

</details>

<details>
<summary><code>dt-lvgl-calendar</code></summary>

LVGL calendar.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `today-year` | int | no | LVGL default | Today's year. |
| `today-month` | int | no | LVGL default | Today's month. |
| `today-day` | int | no | LVGL default | Today's day. |
| `shown-year` | int | no | LVGL default | Displayed year. |
| `shown-month` | int | no | LVGL default | Displayed month. |
| `day-names` | string-array | no | LVGL default | Exactly 7 day names. |

```dts
calendar {
    compatible = "dt-lvgl-calendar";
    today-year = <2026>;
    today-month = <6>;
    today-day = <18>;
};
```

</details>

<details>
<summary><code>dt-lvgl-tabview</code></summary>

Tabview container.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `tab-pos` | string enum | no | `top` | `top`, `bottom`, `left`, or `right`. |
| `tab-size` | int | no | LVGL default | Tab button area size. |
| `active-tab` | int | no | 0 | Initial active tab. |

```dts
tabview {
    compatible = "dt-lvgl-tabview";
    tab-pos = "top";
};
```

</details>

<details>
<summary><code>dt-lvgl-tab</code></summary>

Child tab for a `dt-lvgl-tabview`.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `title` | string | yes | | Tab title. |

```dts
tab_a {
    compatible = "dt-lvgl-tab";
    title = "A";
};
```

</details>

<details>
<summary><code>dt-lvgl-tileview</code></summary>

Tileview container.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `active-col` | int | no | 0 | Initial active tile column. |
| `active-row` | int | no | 0 | Initial active tile row. |
| `active-anim` | boolean | no | false | Animate initial active tile selection. |

```dts
tileview {
    compatible = "dt-lvgl-tileview";
};
```

</details>

<details>
<summary><code>dt-lvgl-tile</code></summary>

Child tile for a `dt-lvgl-tileview`.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `col` | int | yes | | Tile column. |
| `row` | int | yes | | Tile row. |
| `can-left` | boolean | no | false | Allow navigation left. |
| `can-right` | boolean | no | false | Allow navigation right. |
| `can-up` | boolean | no | false | Allow navigation up. |
| `can-down` | boolean | no | false | Allow navigation down. |

```dts
tile0 {
    compatible = "dt-lvgl-tile";
    col = <0>;
    row = <0>;
    can-right;
};
```

</details>

<details>
<summary><code>dt-lvgl-window</code></summary>

Window with header and content area.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `title` | string | no | | Window title. |
| `header-height` | int | no | LVGL default | Header height. |

```dts
window {
    compatible = "dt-lvgl-window";
    title = "Window";
    header-height = <44>;
};
```

</details>

<details>
<summary><code>dt-lvgl-message-box</code></summary>

Message box. It can be used as a popup-like widget when hidden/shown by actions.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `title` | string | no | | Header title. |
| `text` | string | no | | Body text. |
| `modal` | boolean | no | false | Creates modal behavior where supported. |

```dts
msgbox {
    compatible = "dt-lvgl-message-box";
    title = "Confirm";
    text = "Continue?";
    modal;
};
```

</details>

<details>
<summary><code>dt-lvgl-message-box-button</code></summary>

Footer button for a `dt-lvgl-message-box`.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `text` | string | yes | | Button text. |

```dts
ok {
    compatible = "dt-lvgl-message-box-button";
    text = "OK";
};
```

</details>

<details>
<summary><code>dt-lvgl-menu</code></summary>

LVGL menu container.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `main-page-id` | string | no | | Menu page id loaded as main page. |
| `sidebar-page-id` | string | no | | Menu page id loaded as sidebar page. |
| `header-mode` | string enum | no | `top-fixed` | `top-fixed`, `top-unfixed`, or `bottom-fixed`. |
| `root-back-button` | boolean | no | false | Show root back button. |

```dts
menu {
    compatible = "dt-lvgl-menu";
    main-page-id = "main_menu";
};
```

</details>

<details>
<summary><code>dt-lvgl-menu-page</code></summary>

Page inside a `dt-lvgl-menu`.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `title` | string | no | | Menu page title. |

```dts
menu_page {
    compatible = "dt-lvgl-menu-page";
    id = "main_menu";
    title = "Menu";
};
```

</details>

<details>
<summary><code>dt-lvgl-menu-section</code></summary>

Section inside a menu page.

Widget-specific properties: none.

```dts
section {
    compatible = "dt-lvgl-menu-section";
};
```

</details>

<details>
<summary><code>dt-lvgl-menu-cont</code></summary>

Clickable menu container that can load another menu page.

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `load-page-id` | string | no | | Page id loaded when activated. |

```dts
menu_link {
    compatible = "dt-lvgl-menu-cont";
    load-page-id = "settings_page";
};
```

</details>

<details>
<summary><code>dt-lvgl-menu-separator</code></summary>

Separator inside a menu.

Widget-specific properties: none.

```dts
separator {
    compatible = "dt-lvgl-menu-separator";
};
```

</details>
