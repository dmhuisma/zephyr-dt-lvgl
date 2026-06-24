#define DT_DRV_COMPAT dt_lvgl_container

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_container, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_container_config {
    struct dt_lvgl_widget_config common;
    uint8_t layout;
    uint8_t flex_flow;
    uint8_t flex_main_place;
    uint8_t flex_cross_place;
    uint8_t flex_track_place;
    const int32_t *grid_columns;
    const int32_t *grid_rows;
    uint8_t grid_align_x;
    uint8_t grid_align_y;
};

struct dt_lvgl_container_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_container_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_container_config *cfg = (const struct dt_lvgl_container_config *)dev->config;

    lv_obj_t *obj = lv_obj_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);

    if (cfg->layout == 1) {
        lv_obj_set_layout(obj, LV_LAYOUT_FLEX);
        lv_obj_set_flex_flow(obj, dt_lvgl_flex_flow_from_idx(cfg->flex_flow));
        lv_obj_set_flex_align(obj, dt_lvgl_flex_align_from_idx(cfg->flex_main_place),
                              dt_lvgl_flex_align_from_idx(cfg->flex_cross_place),
                              dt_lvgl_flex_align_from_idx(cfg->flex_track_place));
    } else if (cfg->layout == 2) {
        lv_obj_set_layout(obj, LV_LAYOUT_GRID);
        if (cfg->grid_columns == NULL || cfg->grid_rows == NULL) {
            LOG_ERR("Grid container %s requires grid-columns and grid-rows", dev->name);
        } else {
            lv_obj_set_grid_dsc_array(obj, cfg->grid_columns, cfg->grid_rows);
            lv_obj_set_grid_align(obj, dt_lvgl_grid_align_from_idx(cfg->grid_align_x),
                                  dt_lvgl_grid_align_from_idx(cfg->grid_align_y));
        }
    }

    dt_lvgl_widget_create_children(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_container_api = {
    .create = dt_lvgl_container_create,
};

#define DT_LVGL_GRID_COLS_NAME(node_id) DT_LVGL_UTIL_CAT(dt_lvgl_grid_cols_, DT_DEP_ORD(node_id))
#define DT_LVGL_GRID_ROWS_NAME(node_id) DT_LVGL_UTIL_CAT(dt_lvgl_grid_rows_, DT_DEP_ORD(node_id))
#define DT_LVGL_GRID_TRACK(node_id, prop, idx)                                                       \
    DT_LVGL_GRID_TRACK_DSC_CONST(DT_PROP_BY_IDX(node_id, prop, idx)),

#define DT_LVGL_GRID_COLS_DEFINE(node_id)                                                           \
    COND_CODE_1(DT_NODE_HAS_PROP(node_id, grid_columns),                                            \
        (static const int32_t DT_LVGL_GRID_COLS_NAME(node_id)[] = {                                 \
            DT_FOREACH_PROP_ELEM(node_id, grid_columns, DT_LVGL_GRID_TRACK)                         \
            LV_GRID_TEMPLATE_LAST,                                                                  \
        };),                                                                                        \
        ())

#define DT_LVGL_GRID_ROWS_DEFINE(node_id)                                                           \
    COND_CODE_1(DT_NODE_HAS_PROP(node_id, grid_rows),                                               \
        (static const int32_t DT_LVGL_GRID_ROWS_NAME(node_id)[] = {                                 \
            DT_FOREACH_PROP_ELEM(node_id, grid_rows, DT_LVGL_GRID_TRACK)                            \
            LV_GRID_TEMPLATE_LAST,                                                                  \
        };),                                                                                        \
        ())

#define DT_LVGL_GRID_COLS_PTR(node_id)                                                              \
    COND_CODE_1(DT_NODE_HAS_PROP(node_id, grid_columns), (DT_LVGL_GRID_COLS_NAME(node_id)), (NULL))

#define DT_LVGL_GRID_ROWS_PTR(node_id)                                                              \
    COND_CODE_1(DT_NODE_HAS_PROP(node_id, grid_rows), (DT_LVGL_GRID_ROWS_NAME(node_id)), (NULL))

#define DT_LVGL_CONTAINER_VALIDATE(node_id)                                                         \
    BUILD_ASSERT(!(DT_NODE_HAS_PROP(node_id, grid_columns) ^                                        \
                   DT_NODE_HAS_PROP(node_id, grid_rows)),                                           \
                 "dt-lvgl grid-columns and grid-rows must be provided together");                   \
    BUILD_ASSERT(DT_ENUM_IDX_OR(node_id, layout, 0) != 2 ||                                        \
                 (DT_NODE_HAS_PROP(node_id, grid_columns) &&                                       \
                  DT_NODE_HAS_PROP(node_id, grid_rows)),                                            \
                 "dt-lvgl grid containers require grid-columns and grid-rows")

#define DT_LVGL_CONTAINER_DEFINE(n)                                                                 \
    DT_LVGL_CONTAINER_VALIDATE(DT_DRV_INST(n));                                                     \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    DT_LVGL_GRID_COLS_DEFINE(DT_DRV_INST(n))                                                        \
    DT_LVGL_GRID_ROWS_DEFINE(DT_DRV_INST(n))                                                        \
    static const struct dt_lvgl_container_config dt_lvgl_container_config_##n = {                   \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .layout = DT_ENUM_IDX_OR(DT_DRV_INST(n), layout, 0),                                        \
        .flex_flow = DT_ENUM_IDX_OR(DT_DRV_INST(n), flex_flow, 0),                                  \
        .flex_main_place = DT_ENUM_IDX_OR(DT_DRV_INST(n), flex_main_place, 0),                      \
        .flex_cross_place = DT_ENUM_IDX_OR(DT_DRV_INST(n), flex_cross_place, 0),                    \
        .flex_track_place = DT_ENUM_IDX_OR(DT_DRV_INST(n), flex_track_place, 0),                    \
        .grid_columns = DT_LVGL_GRID_COLS_PTR(DT_DRV_INST(n)),                                      \
        .grid_rows = DT_LVGL_GRID_ROWS_PTR(DT_DRV_INST(n)),                                         \
        .grid_align_x = DT_ENUM_IDX_OR(DT_DRV_INST(n), grid_align_x, 0),                            \
        .grid_align_y = DT_ENUM_IDX_OR(DT_DRV_INST(n), grid_align_y, 0),                            \
    };                                                                                              \
    static struct dt_lvgl_container_data dt_lvgl_container_data_##n;                                \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_container_data_##n,                 \
                                 &dt_lvgl_container_config_##n, &dt_lvgl_container_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_CONTAINER_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
