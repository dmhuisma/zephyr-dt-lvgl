# Kconfig Requirements

Devicetree describes what dt-lvgl should create. Kconfig decides which LVGL features are compiled into the firmware. If a devicetree node uses an LVGL widget, layout engine, font, or theme feature that is disabled by Kconfig, the build can fail or the feature can be unavailable.

The dt-lvgl module defaults `CONFIG_LVGL`, `CONFIG_DISPLAY`, and `CONFIG_INPUT` to enabled when `CONFIG_DT_LVGL` is enabled. It does not force every LVGL widget or layout engine on, because small embedded builds often need to keep unused LVGL code out.

## Common Options

| Feature | Kconfig | Notes |
| --- | --- | --- |
| dt-lvgl root support | `CONFIG_DT_LVGL=y` | Usually selected automatically when a `dt-lvgl` root node is present. |
| LVGL default theme | `CONFIG_LV_USE_THEME_DEFAULT=y` | Recommended when using `dt-lvgl-theme` or expecting normal LVGL widget styling. |
| Flex layout | `CONFIG_LV_USE_FLEX=y` | Required for `layout = "flex"` and flex child placement. |
| Grid layout | `CONFIG_LV_USE_GRID=y` | Required for `layout = "grid"`, `grid-columns`, `grid-rows`, and grid child placement. |
| LVGL heap | `CONFIG_LV_MEM_SIZE_KILOBYTES` / `CONFIG_LV_Z_MEM_POOL_SIZE` | Increase for large demos or many startup-created screens. |
| Display draw buffer | `CONFIG_LV_Z_VDB_SIZE` | Tune for the target display and RAM budget. |
| dt-lvgl thread stack | `CONFIG_DT_LVGL_STACK_SIZE` | Increase if complex creation paths or logging overflow the LVGL thread stack. |
| Low-power timer cadence | `CONFIG_DT_LVGL_TIMER_PERIOD_MS` | Larger values reduce idle wakeups. Async updates wake the LVGL thread immediately. |
| Startup screen first | `CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME` | Enabled by default: draws the startup screen and turns the display on before creating the other screens. Disable to create every screen, and run queued async work, first. See [Startup](devicetree/root.md#startup). |
| Startup refresh cadence | `CONFIG_DT_LVGL_STARTUP_TIMER_PERIOD_MS` / `CONFIG_DT_LVGL_STARTUP_TIMER_DURATION_MS` | Lets low-refresh displays get early flushes without keeping the long-term idle cadence fast. |
| Memory diagnostics | `CONFIG_DT_LVGL_MEM_MONITOR=y` | Optional debug logging for LVGL heap pressure. Disabled by default. |

## Layout Requirements

Flex and grid are separate LVGL subsystems. Enable the one your DT uses:

```conf
CONFIG_LV_USE_FLEX=y
CONFIG_LV_USE_GRID=y
```

If a container uses `layout = "flex"`, or a child uses `flex-grow`, enable `CONFIG_LV_USE_FLEX`.

If a container uses `layout = "grid"`, `grid-columns`, `grid-rows`, or a child uses `grid-cell`, `grid-col-span`, `grid-row-span`, or grid self-alignment, enable `CONFIG_LV_USE_GRID`.

## Widget Requirements

Most LVGL widget types have a matching `CONFIG_LV_USE_*` option. Enable the option for every widget compatible used by your devicetree.

| dt-lvgl compatible | Kconfig |
| --- | --- |
| `dt-lvgl-label` | `CONFIG_LV_USE_LABEL=y` |
| `dt-lvgl-button` | `CONFIG_LV_USE_BUTTON=y` |
| `dt-lvgl-image` | `CONFIG_LV_USE_IMAGE=y` |
| `dt-lvgl-imagebutton` | `CONFIG_LV_USE_IMAGEBUTTON=y` |
| `dt-lvgl-line` | `CONFIG_LV_USE_LINE=y` |
| `dt-lvgl-slider` | `CONFIG_LV_USE_SLIDER=y` |
| `dt-lvgl-bar` | `CONFIG_LV_USE_BAR=y` |
| `dt-lvgl-switch` | `CONFIG_LV_USE_SWITCH=y` |
| `dt-lvgl-checkbox` | `CONFIG_LV_USE_CHECKBOX=y` |
| `dt-lvgl-led` | `CONFIG_LV_USE_LED=y` |
| `dt-lvgl-arc` | `CONFIG_LV_USE_ARC=y` |
| `dt-lvgl-spinner` | `CONFIG_LV_USE_SPINNER=y` |
| `dt-lvgl-dropdown` | `CONFIG_LV_USE_DROPDOWN=y` |
| `dt-lvgl-roller` | `CONFIG_LV_USE_ROLLER=y` |
| `dt-lvgl-textarea` | `CONFIG_LV_USE_TEXTAREA=y` |
| `dt-lvgl-keyboard` | `CONFIG_LV_USE_KEYBOARD=y` |
| `dt-lvgl-spinbox` | `CONFIG_LV_USE_SPINBOX=y` |
| `dt-lvgl-buttonmatrix` | `CONFIG_LV_USE_BUTTONMATRIX=y` |
| `dt-lvgl-scale` | `CONFIG_LV_USE_SCALE=y` |
| `dt-lvgl-list`, `dt-lvgl-list-button`, `dt-lvgl-list-text` | `CONFIG_LV_USE_LIST=y` |
| `dt-lvgl-table` | `CONFIG_LV_USE_TABLE=y` |
| `dt-lvgl-calendar` | `CONFIG_LV_USE_CALENDAR=y` |
| `dt-lvgl-tabview`, `dt-lvgl-tab` | `CONFIG_LV_USE_TABVIEW=y` |
| `dt-lvgl-tileview`, `dt-lvgl-tile` | `CONFIG_LV_USE_TILEVIEW=y` |
| `dt-lvgl-window` | `CONFIG_LV_USE_WIN=y` |
| `dt-lvgl-message-box`, `dt-lvgl-message-box-button` | `CONFIG_LV_USE_MSGBOX=y` |
| `dt-lvgl-menu`, `dt-lvgl-menu-page`, `dt-lvgl-menu-section`, `dt-lvgl-menu-cont`, `dt-lvgl-menu-separator` | `CONFIG_LV_USE_MENU=y` |

`dt-lvgl-screen` and `dt-lvgl-container` use base LVGL objects. They do not need a widget-specific `CONFIG_LV_USE_*` option, but their flex or grid layout settings still need the layout flags above.

## Font Requirements

`dt-lvgl-font` references a linked `lv_font_t` C symbol. Built-in LVGL fonts need their corresponding Kconfig option:

```conf
CONFIG_LV_FONT_MONTSERRAT_12=y
CONFIG_LV_FONT_MONTSERRAT_20=y
```

Custom fonts need to be linked by the application or shield and referenced by `c-symbol`.

## Image Requirements

`dt-lvgl-image` needs `CONFIG_LV_USE_IMAGE=y`.

`dt-lvgl-imagebutton` needs `CONFIG_LV_USE_IMAGEBUTTON=y`.

Compiled image descriptors are linked C symbols. Filesystem image assets are intentionally not supported by dt-lvgl.

## Example Configs

The full native simulator reference demo keeps a large LVGL heap because it creates many screens at startup:

```conf
CONFIG_LV_MEM_SIZE_KILOBYTES=512
CONFIG_LV_Z_MEM_POOL_SIZE=524288
CONFIG_LV_Z_VDB_SIZE=20
```

The nice!view ZMK demo is much smaller and explicitly enables the layout/theme/font pieces it uses:

```conf
CONFIG_LV_USE_THEME_DEFAULT=y
CONFIG_LV_USE_FLEX=y
CONFIG_LV_USE_GRID=y
CONFIG_LV_FONT_MONTSERRAT_12=y
CONFIG_LV_MEM_SIZE_KILOBYTES=16
CONFIG_LV_Z_MEM_POOL_SIZE=16384
```
