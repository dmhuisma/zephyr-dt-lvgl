# Common Widget Properties

These properties are shared by widgets that include `dt-lvgl-widget-base.yaml`. Widget reference pages list only widget-specific properties and refer back here for the common surface.

## Identity, Styles, Events, and Focus

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `id` | string | no | device name | Runtime lookup id used by C APIs and screen/action references. |
| `styles` | phandle-array | no | none | Entries are `<&style PART STATE>`. See [styles](styles-themes-assets.md). |
| `events` | phandle-array | no | none | Entries are `<&action EVENT>`. |
| `group` | phandle | no | none | Adds the widget object to a `dt-lvgl-group`. |
| `focus-on-create` | boolean | no | false | Focus this widget after creation. |

## Event Constants

Use constants from `include/dt-bindings/dt-lvgl/dt-lvgl.h`.

| Constant | LVGL event intent |
| --- | --- |
| `DT_LVGL_EVENT_PRESSED` | Press started. |
| `DT_LVGL_EVENT_RELEASED` | Press released. |
| `DT_LVGL_EVENT_CLICKED` | Click/tap. |
| `DT_LVGL_EVENT_LONG_PRESSED` | Long press. |
| `DT_LVGL_EVENT_VALUE_CHANGED` | Widget value changed. |
| `DT_LVGL_EVENT_READY` | Ready/accept. |
| `DT_LVGL_EVENT_CANCEL` | Cancel. |
| `DT_LVGL_EVENT_GESTURE_LEFT` | Left swipe, dispatched after release. |
| `DT_LVGL_EVENT_GESTURE_RIGHT` | Right swipe, dispatched after release. |
| `DT_LVGL_EVENT_GESTURE_UP` | Up swipe, dispatched after release. |
| `DT_LVGL_EVENT_GESTURE_DOWN` | Down swipe, dispatched after release. |

## Flags

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `hidden` | boolean | no | false | Adds hidden flag at creation. |
| `clickable` | boolean | no | widget/LVGL default | Makes the object clickable. |
| `click-focusable` | boolean | no | widget/LVGL default | Enables click-to-focus. |
| `not-click-focusable` | boolean | no | widget/LVGL default | Disables click-to-focus. |
| `scrollable` | boolean | no | widget/LVGL default | Enables scrolling. |
| `not-scrollable` | boolean | no | widget/LVGL default | Disables scrolling. |
| `scroll-on-focus` | boolean | no | widget/LVGL default | Scrolls object into view when focused. |
| `not-scroll-on-focus` | boolean | no | widget/LVGL default | Disables scroll-on-focus. |
| `gesture-bubble` | boolean | no | widget/LVGL default | Lets gestures bubble to a parent. |
| `not-gesture-bubble` | boolean | no | widget/LVGL default | Prevents gesture bubbling. |
| `disabled` | boolean | no | false | Adds disabled state at creation. |

## Position and Size

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `x` | int | no | LVGL default | X coordinate or alignment offset. |
| `y` | int | no | LVGL default | Y coordinate or alignment offset. |
| `pos` | int-array, 2 items | no | | Shorthand for `x`, `y`. |
| `width` | int | no | LVGL default | Width in pixels. |
| `height` | int | no | LVGL default | Height in pixels. |
| `size` | int-array, 2 items | no | | Shorthand for `width`, `height`. |
| `width-pct` | int | no | | Width as percent of parent. |
| `height-pct` | int | no | | Height as percent of parent. |
| `size-pct` | int-array, 2 items | no | | Shorthand for `width-pct`, `height-pct`. |
| `align` | string enum | no | LVGL default | Alignment anchor. |
| `align-x` | int | no | 0 | X offset used with `align`. |
| `align-y` | int | no | 0 | Y offset used with `align`. |

Supported `align` values: `center`, `top-left`, `top-mid`, `top-right`, `left-mid`, `right-mid`, `bottom-left`, `bottom-mid`, `bottom-right`, `out-top-left`, `out-top-mid`, `out-top-right`, `out-left-top`, `out-left-mid`, `out-left-bottom`, `out-right-top`, `out-right-mid`, `out-right-bottom`, `out-bottom-left`, `out-bottom-mid`, `out-bottom-right`.

## Layout Child Placement

These properties are applied to a widget as a child of a grid or flex container.

Flex placement requires `CONFIG_LV_USE_FLEX=y`. Grid placement requires `CONFIG_LV_USE_GRID=y`. See [Kconfig requirements](../kconfig.md).

| Property | Type | Required | Default | Notes |
| --- | --- | --- | --- | --- |
| `grid-col` | int | no | 0 | Grid column. |
| `grid-row` | int | no | 0 | Grid row. |
| `grid-cell` | int-array, 2 items | no | | Shorthand for `grid-col`, `grid-row`. |
| `grid-col-span` | int | no | 1 | Number of columns to span. |
| `grid-row-span` | int | no | 1 | Number of rows to span. |
| `grid-align-self-x` | string enum | no | `start` | `start`, `center`, `end`, or `stretch`. |
| `grid-align-self-y` | string enum | no | `start` | `start`, `center`, `end`, or `stretch`. |
| `flex-grow` | int | no | 0 | Flex grow factor. |

## Example

```dts
#include <dt-bindings/dt-lvgl/dt-lvgl.h>

next_button: next_button {
    compatible = "dt-lvgl-button";
    text = "Next";
    id = "next";
    size = <160 56>;
    grid-cell = <1 0>;
    grid-align-self-x = "stretch";
    events = <&load_next DT_LVGL_EVENT_CLICKED>;
    styles = <&accent_button DT_LVGL_PART_MAIN DT_LVGL_STATE_DEFAULT>;
};
```
