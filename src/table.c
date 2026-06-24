#define DT_DRV_COMPAT dt_lvgl_table

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_table_config {
    struct dt_lvgl_widget_config common;
    uint32_t rows;
    uint32_t columns;
    const char *const *cells;
    const int32_t *column_widths;
    size_t column_width_count;
    bool has_selected;
    uint32_t selected_row;
    uint32_t selected_column;
};

struct dt_lvgl_table_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_table_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_table_config *cfg =
        (const struct dt_lvgl_table_config *)dev->config;

    lv_obj_t *obj = lv_table_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_table_set_row_count(obj, cfg->rows);
    lv_table_set_column_count(obj, cfg->columns);

    for (uint32_t row = 0; row < cfg->rows; row++) {
        for (uint32_t column = 0; column < cfg->columns; column++) {
            uint32_t idx = row * cfg->columns + column;
            lv_table_set_cell_value(obj, row, column, cfg->cells[idx]);
        }
    }

    for (size_t i = 0; i < cfg->column_width_count; i++) {
        lv_table_set_column_width(obj, i, cfg->column_widths[i]);
    }

    if (cfg->has_selected) {
        lv_table_set_selected_cell(obj, cfg->selected_row, cfg->selected_column);
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_table_api = {
    .create = dt_lvgl_table_create,
};

#define DT_LVGL_TABLE_CELLS_NAME(n) UTIL_CAT(dt_lvgl_table_cells_, n)
#define DT_LVGL_TABLE_COLUMN_WIDTHS_NAME(n) UTIL_CAT(dt_lvgl_table_column_widths_, n)

#define DT_LVGL_TABLE_CELL(idx, n) DT_INST_PROP_BY_IDX(n, cells, idx)
#define DT_LVGL_TABLE_COLUMN_WIDTH(idx, n) DT_INST_PROP_BY_IDX(n, column_widths, idx)

#define DT_LVGL_TABLE_COLUMN_WIDTHS_DEFINE(n)                                                       \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, column_widths),                                            \
        (static const int32_t DT_LVGL_TABLE_COLUMN_WIDTHS_NAME(n)[] = {                             \
            LISTIFY(DT_INST_PROP_LEN(n, column_widths), DT_LVGL_TABLE_COLUMN_WIDTH, (,), n)};),     \
        ())

#define DT_LVGL_TABLE_COLUMN_WIDTHS_PTR(n)                                                          \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, column_widths),                                            \
        (DT_LVGL_TABLE_COLUMN_WIDTHS_NAME(n)),                                                      \
        (NULL))

#define DT_LVGL_TABLE_VALIDATE(n)                                                                  \
    BUILD_ASSERT(DT_INST_PROP(n, rows) > 0, "dt-lvgl table rows must be greater than zero");       \
    BUILD_ASSERT(DT_INST_PROP(n, columns) > 0,                                                     \
                 "dt-lvgl table columns must be greater than zero");                              \
    BUILD_ASSERT(DT_INST_PROP_LEN(n, cells) == DT_INST_PROP(n, rows) * DT_INST_PROP(n, columns),   \
                 "dt-lvgl table cells length must equal rows * columns");                         \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, column_widths) ||                                       \
                 DT_INST_PROP_LEN(n, column_widths) == DT_INST_PROP(n, columns),                   \
                 "dt-lvgl table column-widths length must equal columns");                        \
    BUILD_ASSERT(DT_INST_NODE_HAS_PROP(n, selected_row) ==                                         \
                 DT_INST_NODE_HAS_PROP(n, selected_column),                                        \
                 "dt-lvgl table selected-row and selected-column must be provided together");      \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, selected_row) ||                                        \
                 DT_INST_PROP(n, selected_row) < DT_INST_PROP(n, rows),                            \
                 "dt-lvgl table selected-row must be less than rows");                            \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, selected_column) ||                                     \
                 DT_INST_PROP(n, selected_column) < DT_INST_PROP(n, columns),                      \
                 "dt-lvgl table selected-column must be less than columns")

#define DT_LVGL_TABLE_DEFINE(n)                                                                    \
    DT_LVGL_TABLE_VALIDATE(n);                                                                     \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const char *const DT_LVGL_TABLE_CELLS_NAME(n)[] = {                                     \
        LISTIFY(DT_INST_PROP_LEN(n, cells), DT_LVGL_TABLE_CELL, (,), n)};                          \
    DT_LVGL_TABLE_COLUMN_WIDTHS_DEFINE(n)                                                          \
    static const struct dt_lvgl_table_config dt_lvgl_table_config_##n = {                          \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .rows = DT_INST_PROP(n, rows),                                                              \
        .columns = DT_INST_PROP(n, columns),                                                        \
        .cells = DT_LVGL_TABLE_CELLS_NAME(n),                                                       \
        .column_widths = DT_LVGL_TABLE_COLUMN_WIDTHS_PTR(n),                                        \
        .column_width_count = DT_INST_PROP_LEN_OR(n, column_widths, 0),                             \
        .has_selected = DT_INST_NODE_HAS_PROP(n, selected_row),                                     \
        .selected_row = DT_INST_PROP_OR(n, selected_row, 0),                                        \
        .selected_column = DT_INST_PROP_OR(n, selected_column, 0),                                  \
    };                                                                                              \
    static struct dt_lvgl_table_data dt_lvgl_table_data_##n;                                        \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_table_data_##n,                    \
                                 &dt_lvgl_table_config_##n, &dt_lvgl_table_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_TABLE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
