#ifndef DT_LVGL_WIDGET_H_
#define DT_LVGL_WIDGET_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <lvgl.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/util.h>

#include <action.h>
#include <dt-bindings/dt-lvgl/dt-lvgl.h>

struct dt_lvgl_style_ref {
    const struct device *dev;
    lv_style_selector_t selector;
};

struct dt_lvgl_widget_config {
    const char *id;
    const struct device *const *children;
    size_t child_count;
    const struct dt_lvgl_style_ref *styles;
    size_t style_count;
    const struct dt_lvgl_action_ref *actions;
    size_t action_count;
    const struct device *group;

    bool hidden;
    bool clickable;
    bool click_focusable;
    bool not_click_focusable;
    bool scrollable;
    bool not_scrollable;
    bool scroll_on_focus;
    bool not_scroll_on_focus;
    bool gesture_bubble;
    bool not_gesture_bubble;
    bool disabled;
    bool focus_on_create;

    bool has_x;
    int32_t x;
    bool has_y;
    int32_t y;
    bool has_width;
    int32_t width;
    bool has_height;
    int32_t height;
    bool has_width_pct;
    int32_t width_pct;
    bool has_height_pct;
    int32_t height_pct;
    bool has_align;
    uint8_t align;
    int32_t align_x;
    int32_t align_y;

    bool has_grid_cell;
    int32_t grid_col;
    int32_t grid_row;
    int32_t grid_col_span;
    int32_t grid_row_span;
    uint8_t grid_align_self_x;
    uint8_t grid_align_self_y;

    bool has_flex_grow;
    uint8_t flex_grow;
};

struct dt_lvgl_widget_data {
    lv_obj_t *obj;
    uint16_t pending_gesture_event;
};

struct dt_lvgl_widget_api {
    lv_obj_t *(*create)(const struct device *dev, lv_obj_t *parent);
};

lv_obj_t *dt_lvgl_widget_create(const struct device *dev, lv_obj_t *parent);
lv_obj_t *dt_lvgl_widget_get_obj(const struct device *dev);
const char *dt_lvgl_widget_id(const struct device *dev);
void dt_lvgl_widget_set_obj(const struct device *dev, lv_obj_t *obj);
void dt_lvgl_widget_apply_common(const struct device *dev, lv_obj_t *obj);
void dt_lvgl_widget_create_children(const struct device *dev, lv_obj_t *parent);
bool dt_lvgl_screen_should_load(const struct device *dev);

lv_align_t dt_lvgl_align_from_idx(uint8_t idx);
lv_grid_align_t dt_lvgl_grid_align_from_idx(uint8_t idx);
lv_flex_flow_t dt_lvgl_flex_flow_from_idx(uint8_t idx);
lv_flex_align_t dt_lvgl_flex_align_from_idx(uint8_t idx);
int32_t dt_lvgl_grid_track_dsc(int32_t value);

/* Devicetree array cells are unsigned, so negative markers must be cast back before comparing. */
#define DT_LVGL_GRID_TRACK_DSC_CONST(value)                                                        \
    (((int32_t)(value) == DT_LVGL_GRID_CONTENT) ? LV_GRID_CONTENT :                                \
     (((int32_t)(value) <= -1001) ? LV_GRID_FR(-1000 - (int32_t)(value)) : (int32_t)(value)))

#define DT_LVGL_UTIL_CAT(a, b) UTIL_CAT(a, b)
#define DT_LVGL_WIDGET_CHILDREN_NAME(node_id) DT_LVGL_UTIL_CAT(dt_lvgl_children_, DT_DEP_ORD(node_id))
#define DT_LVGL_WIDGET_STYLES_NAME(node_id) DT_LVGL_UTIL_CAT(dt_lvgl_styles_, DT_DEP_ORD(node_id))
#define DT_LVGL_WIDGET_ACTIONS_NAME(node_id) DT_LVGL_UTIL_CAT(dt_lvgl_actions_, DT_DEP_ORD(node_id))

#define DT_LVGL_WIDGET_CHILD(child) DEVICE_DT_GET(child),

#define DT_LVGL_WIDGET_CHILDREN_DEFINE(node_id)                                                   \
    COND_CODE_1(UTIL_BOOL(DT_CHILD_NUM_STATUS_OKAY(node_id)),                                      \
        (static const struct device *const DT_LVGL_WIDGET_CHILDREN_NAME(node_id)[] = {             \
            DT_FOREACH_CHILD_STATUS_OKAY(node_id, DT_LVGL_WIDGET_CHILD)                            \
        };),                                                                                       \
        ())

#define DT_LVGL_WIDGET_CHILDREN_PTR(node_id)                                                       \
    COND_CODE_1(UTIL_BOOL(DT_CHILD_NUM_STATUS_OKAY(node_id)),                                      \
        (DT_LVGL_WIDGET_CHILDREN_NAME(node_id)),                                                   \
        (NULL))

#define DT_LVGL_WIDGET_STYLE_REF(idx, node_id)                                                     \
    {                                                                                              \
        .dev = DEVICE_DT_GET(DT_PHANDLE_BY_IDX(node_id, styles, idx)),                             \
        .selector = DT_PHA_BY_IDX(node_id, styles, idx, part) |                                    \
                    DT_PHA_BY_IDX(node_id, styles, idx, state),                                    \
    }

#define DT_LVGL_WIDGET_STYLES_DEFINE(node_id)                                                      \
    COND_CODE_1(UTIL_BOOL(DT_PROP_LEN_OR(node_id, styles, 0)),                                     \
        (static const struct dt_lvgl_style_ref DT_LVGL_WIDGET_STYLES_NAME(node_id)[] = {            \
            LISTIFY(DT_PROP_LEN(node_id, styles), DT_LVGL_WIDGET_STYLE_REF, (,), node_id)           \
        };),                                                                                       \
        ())

#define DT_LVGL_WIDGET_STYLES_PTR(node_id)                                                         \
    COND_CODE_1(UTIL_BOOL(DT_PROP_LEN_OR(node_id, styles, 0)),                                     \
        (DT_LVGL_WIDGET_STYLES_NAME(node_id)),                                                     \
        (NULL))

#define DT_LVGL_WIDGET_ACTION_REF(idx, node_id)                                                    \
    {                                                                                              \
        .dev = DEVICE_DT_GET(DT_PHANDLE_BY_IDX(node_id, events, idx)),                             \
        .event = DT_PHA_BY_IDX(node_id, events, idx, event),                                       \
    }

#define DT_LVGL_WIDGET_ACTIONS_DEFINE(node_id)                                                     \
    COND_CODE_1(UTIL_BOOL(DT_PROP_LEN_OR(node_id, events, 0)),                                     \
        (static const struct dt_lvgl_action_ref DT_LVGL_WIDGET_ACTIONS_NAME(node_id)[] = {          \
            LISTIFY(DT_PROP_LEN(node_id, events), DT_LVGL_WIDGET_ACTION_REF, (,), node_id)          \
        };),                                                                                       \
        ())

#define DT_LVGL_WIDGET_ACTIONS_PTR(node_id)                                                        \
    COND_CODE_1(UTIL_BOOL(DT_PROP_LEN_OR(node_id, events, 0)),                                     \
        (DT_LVGL_WIDGET_ACTIONS_NAME(node_id)),                                                    \
        (NULL))

#define DT_LVGL_WIDGET_GROUP_PTR(node_id)                                                          \
    COND_CODE_1(DT_NODE_HAS_PROP(node_id, group),                                                  \
        (DEVICE_DT_GET(DT_PHANDLE(node_id, group))),                                               \
        (NULL))

#define DT_LVGL_WIDGET_ACTION_EVENT_IS_VALID(event)                                                \
    ((event) == DT_LVGL_EVENT_PRESSED || (event) == DT_LVGL_EVENT_RELEASED ||                      \
     (event) == DT_LVGL_EVENT_CLICKED || (event) == DT_LVGL_EVENT_LONG_PRESSED ||                  \
     (event) == DT_LVGL_EVENT_VALUE_CHANGED || (event) == DT_LVGL_EVENT_READY ||                   \
     (event) == DT_LVGL_EVENT_CANCEL || (event) == DT_LVGL_EVENT_GESTURE_LEFT ||                   \
     (event) == DT_LVGL_EVENT_GESTURE_RIGHT || (event) == DT_LVGL_EVENT_GESTURE_UP ||              \
     (event) == DT_LVGL_EVENT_GESTURE_DOWN)

#define DT_LVGL_WIDGET_ACTION_VALIDATE(idx, node_id)                                               \
    BUILD_ASSERT(DT_LVGL_WIDGET_ACTION_EVENT_IS_VALID(DT_PHA_BY_IDX(node_id, events, idx, event)), \
                 "dt-lvgl widget event action uses an unsupported event selector")

#define DT_LVGL_WIDGET_ACTIONS_VALIDATE(node_id)                                                   \
    COND_CODE_1(UTIL_BOOL(DT_PROP_LEN_OR(node_id, events, 0)),                                     \
        (LISTIFY(DT_PROP_LEN(node_id, events), DT_LVGL_WIDGET_ACTION_VALIDATE, (;), node_id);),     \
        ())

#define DT_LVGL_WIDGET_BOOL(node_id, prop) DT_PROP_OR(node_id, prop, 0)
#define DT_LVGL_WIDGET_HAS(node_id, prop) DT_NODE_HAS_PROP(node_id, prop)
#define DT_LVGL_WIDGET_PROP(node_id, prop, default_value) DT_PROP_OR(node_id, prop, default_value)
#define DT_LVGL_WIDGET_ENUM(node_id, prop, default_value) DT_ENUM_IDX_OR(node_id, prop, default_value)
#define DT_LVGL_WIDGET_PROP_IDX_OR(node_id, prop, idx, default_value)                              \
    COND_CODE_1(DT_NODE_HAS_PROP(node_id, prop), (DT_PROP_BY_IDX(node_id, prop, idx)),             \
                (default_value))

#define DT_LVGL_WIDGET_HAS_POS(node_id) DT_NODE_HAS_PROP(node_id, pos)
#define DT_LVGL_WIDGET_HAS_SIZE(node_id) DT_NODE_HAS_PROP(node_id, size)
#define DT_LVGL_WIDGET_HAS_SIZE_PCT(node_id) DT_NODE_HAS_PROP(node_id, size_pct)
#define DT_LVGL_WIDGET_HAS_GRID_CELL_PROP(node_id) DT_NODE_HAS_PROP(node_id, grid_cell)

#define DT_LVGL_WIDGET_POS_VALUE(node_id, idx, fallback_prop)                                      \
    DT_LVGL_WIDGET_PROP_IDX_OR(node_id, pos, idx, DT_PROP_OR(node_id, fallback_prop, 0))

#define DT_LVGL_WIDGET_SIZE_VALUE(node_id, idx, fallback_prop)                                     \
    DT_LVGL_WIDGET_PROP_IDX_OR(node_id, size, idx, DT_PROP_OR(node_id, fallback_prop, 0))

#define DT_LVGL_WIDGET_SIZE_PCT_VALUE(node_id, idx, fallback_prop)                                 \
    DT_LVGL_WIDGET_PROP_IDX_OR(node_id, size_pct, idx, DT_PROP_OR(node_id, fallback_prop, 0))

#define DT_LVGL_WIDGET_GRID_CELL_VALUE(node_id, idx, fallback_prop)                                \
    DT_LVGL_WIDGET_PROP_IDX_OR(node_id, grid_cell, idx, DT_PROP_OR(node_id, fallback_prop, 0))

#define DT_LVGL_WIDGET_VALIDATE_PROP_LEN_2(node_id, prop, msg)                                     \
    COND_CODE_1(DT_NODE_HAS_PROP(node_id, prop),                                                   \
                (BUILD_ASSERT(DT_PROP_LEN(node_id, prop) == 2, msg);), ())

#define DT_LVGL_WIDGET_VALIDATE_COMMON(node_id)                                                    \
    BUILD_ASSERT(!(DT_PROP_OR(node_id, scrollable, 0) &&                                           \
                   DT_PROP_OR(node_id, not_scrollable, 0)),                                        \
                 "dt-lvgl widget cannot set both scrollable and not-scrollable");                 \
    BUILD_ASSERT(!(DT_PROP_OR(node_id, click_focusable, 0) &&                                      \
                   DT_PROP_OR(node_id, not_click_focusable, 0)),                                   \
                 "dt-lvgl widget cannot set both click-focusable and not-click-focusable");        \
    BUILD_ASSERT(!(DT_PROP_OR(node_id, scroll_on_focus, 0) &&                                      \
                   DT_PROP_OR(node_id, not_scroll_on_focus, 0)),                                   \
                 "dt-lvgl widget cannot set both scroll-on-focus and not-scroll-on-focus");       \
    BUILD_ASSERT(!(DT_PROP_OR(node_id, gesture_bubble, 0) &&                                       \
                   DT_PROP_OR(node_id, not_gesture_bubble, 0)),                                    \
                 "dt-lvgl widget cannot set both gesture-bubble and not-gesture-bubble");         \
    DT_LVGL_WIDGET_VALIDATE_PROP_LEN_2(node_id, pos,                                               \
                                       "dt-lvgl widget pos must have exactly two cells: <x y>")    \
    DT_LVGL_WIDGET_VALIDATE_PROP_LEN_2(                                                            \
        node_id, size, "dt-lvgl widget size must have exactly two cells: <width height>")          \
    DT_LVGL_WIDGET_VALIDATE_PROP_LEN_2(                                                            \
        node_id, size_pct,                                                                         \
        "dt-lvgl widget size-pct must have exactly two cells: <width-pct height-pct>")             \
    DT_LVGL_WIDGET_VALIDATE_PROP_LEN_2(                                                            \
        node_id, grid_cell,                                                                        \
        "dt-lvgl widget grid-cell must have exactly two cells: <grid-col grid-row>")               \
    BUILD_ASSERT(!(DT_NODE_HAS_PROP(node_id, pos) &&                                               \
                   (DT_NODE_HAS_PROP(node_id, x) || DT_NODE_HAS_PROP(node_id, y))),                \
                 "dt-lvgl widget pos cannot be combined with x or y");                            \
    BUILD_ASSERT(!(DT_NODE_HAS_PROP(node_id, size) &&                                              \
                   (DT_NODE_HAS_PROP(node_id, width) || DT_NODE_HAS_PROP(node_id, height) ||       \
                    DT_NODE_HAS_PROP(node_id, width_pct) ||                                        \
                    DT_NODE_HAS_PROP(node_id, height_pct) ||                                       \
                    DT_NODE_HAS_PROP(node_id, size_pct))),                                         \
                 "dt-lvgl widget size cannot be combined with width/height or percentage size");  \
    BUILD_ASSERT(!(DT_NODE_HAS_PROP(node_id, size_pct) &&                                          \
                   (DT_NODE_HAS_PROP(node_id, width) || DT_NODE_HAS_PROP(node_id, height) ||       \
                    DT_NODE_HAS_PROP(node_id, width_pct) ||                                        \
                    DT_NODE_HAS_PROP(node_id, height_pct))),                                       \
                 "dt-lvgl widget size-pct cannot be combined with width/height properties");      \
    BUILD_ASSERT(!(DT_NODE_HAS_PROP(node_id, grid_cell) &&                                         \
                   (DT_NODE_HAS_PROP(node_id, grid_col) || DT_NODE_HAS_PROP(node_id, grid_row))),  \
                 "dt-lvgl widget grid-cell cannot be combined with grid-col or grid-row");        \
    BUILD_ASSERT(DT_NODE_HAS_PROP(node_id, grid_cell) ||                                           \
                     (DT_NODE_HAS_PROP(node_id, grid_col) == DT_NODE_HAS_PROP(node_id, grid_row)), \
                 "dt-lvgl widget must set both grid-col and grid-row, or use grid-cell")

#define DT_LVGL_WIDGET_COMMON_CONFIG(node_id)                                                      \
    {                                                                                              \
        .id = DT_PROP_OR(node_id, id, NULL),                                                       \
        .children = DT_LVGL_WIDGET_CHILDREN_PTR(node_id),                                          \
        .child_count = DT_CHILD_NUM_STATUS_OKAY(node_id),                                          \
        .styles = DT_LVGL_WIDGET_STYLES_PTR(node_id),                                              \
        .style_count = DT_PROP_LEN_OR(node_id, styles, 0),                                         \
        .actions = DT_LVGL_WIDGET_ACTIONS_PTR(node_id),                                            \
        .action_count = DT_PROP_LEN_OR(node_id, events, 0),                                        \
        .group = DT_LVGL_WIDGET_GROUP_PTR(node_id),                                                \
        .hidden = DT_LVGL_WIDGET_BOOL(node_id, hidden),                                            \
        .clickable = DT_LVGL_WIDGET_BOOL(node_id, clickable),                                      \
        .click_focusable = DT_LVGL_WIDGET_BOOL(node_id, click_focusable),                          \
        .not_click_focusable = DT_LVGL_WIDGET_BOOL(node_id, not_click_focusable),                  \
        .scrollable = DT_LVGL_WIDGET_BOOL(node_id, scrollable),                                    \
        .not_scrollable = DT_LVGL_WIDGET_BOOL(node_id, not_scrollable),                            \
        .scroll_on_focus = DT_LVGL_WIDGET_BOOL(node_id, scroll_on_focus),                          \
        .not_scroll_on_focus = DT_LVGL_WIDGET_BOOL(node_id, not_scroll_on_focus),                  \
        .gesture_bubble = DT_LVGL_WIDGET_BOOL(node_id, gesture_bubble),                            \
        .not_gesture_bubble = DT_LVGL_WIDGET_BOOL(node_id, not_gesture_bubble),                    \
        .disabled = DT_LVGL_WIDGET_BOOL(node_id, disabled),                                        \
        .focus_on_create = DT_LVGL_WIDGET_BOOL(node_id, focus_on_create),                          \
        .has_x = DT_LVGL_WIDGET_HAS(node_id, x) || DT_LVGL_WIDGET_HAS_POS(node_id),                \
        .x = DT_LVGL_WIDGET_POS_VALUE(node_id, 0, x),                                              \
        .has_y = DT_LVGL_WIDGET_HAS(node_id, y) || DT_LVGL_WIDGET_HAS_POS(node_id),                \
        .y = DT_LVGL_WIDGET_POS_VALUE(node_id, 1, y),                                              \
        .has_width = DT_LVGL_WIDGET_HAS(node_id, width) || DT_LVGL_WIDGET_HAS_SIZE(node_id),       \
        .width = DT_LVGL_WIDGET_SIZE_VALUE(node_id, 0, width),                                     \
        .has_height = DT_LVGL_WIDGET_HAS(node_id, height) || DT_LVGL_WIDGET_HAS_SIZE(node_id),     \
        .height = DT_LVGL_WIDGET_SIZE_VALUE(node_id, 1, height),                                   \
        .has_width_pct = DT_LVGL_WIDGET_HAS(node_id, width_pct) ||                                 \
                         DT_LVGL_WIDGET_HAS_SIZE_PCT(node_id),                                     \
        .width_pct = DT_LVGL_WIDGET_SIZE_PCT_VALUE(node_id, 0, width_pct),                         \
        .has_height_pct = DT_LVGL_WIDGET_HAS(node_id, height_pct) ||                               \
                          DT_LVGL_WIDGET_HAS_SIZE_PCT(node_id),                                    \
        .height_pct = DT_LVGL_WIDGET_SIZE_PCT_VALUE(node_id, 1, height_pct),                       \
        .has_align = DT_LVGL_WIDGET_HAS(node_id, align),                                           \
        .align = DT_LVGL_WIDGET_ENUM(node_id, align, 0),                                           \
        .align_x = DT_LVGL_WIDGET_PROP(node_id, align_x, 0),                                       \
        .align_y = DT_LVGL_WIDGET_PROP(node_id, align_y, 0),                                       \
        .has_grid_cell = (DT_LVGL_WIDGET_HAS(node_id, grid_col) &&                                 \
                          DT_LVGL_WIDGET_HAS(node_id, grid_row)) ||                                \
                         DT_LVGL_WIDGET_HAS_GRID_CELL_PROP(node_id),                               \
        .grid_col = DT_LVGL_WIDGET_GRID_CELL_VALUE(node_id, 0, grid_col),                          \
        .grid_row = DT_LVGL_WIDGET_GRID_CELL_VALUE(node_id, 1, grid_row),                          \
        .grid_col_span = DT_LVGL_WIDGET_PROP(node_id, grid_col_span, 1),                           \
        .grid_row_span = DT_LVGL_WIDGET_PROP(node_id, grid_row_span, 1),                           \
        .grid_align_self_x = DT_LVGL_WIDGET_ENUM(node_id, grid_align_self_x, 0),                   \
        .grid_align_self_y = DT_LVGL_WIDGET_ENUM(node_id, grid_align_self_y, 0),                   \
        .has_flex_grow = DT_LVGL_WIDGET_HAS(node_id, flex_grow),                                   \
        .flex_grow = DT_LVGL_WIDGET_PROP(node_id, flex_grow, 0),                                   \
    }

#define DT_LVGL_WIDGET_DEFINE_COMMON(node_id)                                                      \
    DT_LVGL_WIDGET_VALIDATE_COMMON(node_id);                                                       \
    DT_LVGL_WIDGET_ACTIONS_VALIDATE(node_id)                                                       \
    DT_LVGL_WIDGET_CHILDREN_DEFINE(node_id)                                                        \
    DT_LVGL_WIDGET_STYLES_DEFINE(node_id)                                                          \
    DT_LVGL_WIDGET_ACTIONS_DEFINE(node_id)

#define DT_LVGL_WIDGET_DEVICE_DEFINE(node_id, init_fn, data_ptr, config_ptr, api_ptr)              \
    DEVICE_DT_DEFINE(node_id, init_fn, NULL, data_ptr, config_ptr, POST_KERNEL,                    \
                     DT_LVGL_WIDGET_INIT_PRIO, api_ptr)

#endif /* DT_LVGL_WIDGET_H_ */
