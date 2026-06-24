#define DT_DRV_COMPAT dt_lvgl_tile

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_tile, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_tile_config {
    struct dt_lvgl_widget_config common;
    uint32_t col;
    uint32_t row;
    lv_dir_t dir;
};

struct dt_lvgl_tile_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_tile_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_tile_config *cfg = (const struct dt_lvgl_tile_config *)dev->config;

    if (parent == NULL || !lv_obj_check_type(parent, &lv_tileview_class)) {
        LOG_ERR("Tile %s must be a child of a dt-lvgl-tileview", dev->name);
        return NULL;
    }

    lv_obj_t *obj = lv_tileview_add_tile(parent, cfg->col, cfg->row, cfg->dir);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);
    dt_lvgl_widget_create_children(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_tile_api = {
    .create = dt_lvgl_tile_create,
};

#define DT_LVGL_TILE_DIR(n)                                                                         \
    ((DT_INST_PROP_OR(n, can_left, 0) ? LV_DIR_LEFT : 0) |                                         \
     (DT_INST_PROP_OR(n, can_right, 0) ? LV_DIR_RIGHT : 0) |                                       \
     (DT_INST_PROP_OR(n, can_up, 0) ? LV_DIR_TOP : 0) |                                            \
     (DT_INST_PROP_OR(n, can_down, 0) ? LV_DIR_BOTTOM : 0))

#define DT_LVGL_TILE_VALIDATE(n)                                                                    \
    BUILD_ASSERT(DT_INST_PROP(n, col) >= 0 && DT_INST_PROP(n, col) < 256,                          \
                 "dt-lvgl tile col must be between 0 and 255");                                   \
    BUILD_ASSERT(DT_INST_PROP(n, row) >= 0 && DT_INST_PROP(n, row) < 256,                          \
                 "dt-lvgl tile row must be between 0 and 255")

#define DT_LVGL_TILE_DEFINE(n)                                                                      \
    DT_LVGL_TILE_VALIDATE(n);                                                                       \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_tile_config dt_lvgl_tile_config_##n = {                            \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .col = DT_INST_PROP(n, col),                                                                \
        .row = DT_INST_PROP(n, row),                                                                \
        .dir = DT_LVGL_TILE_DIR(n),                                                                 \
    };                                                                                              \
    static struct dt_lvgl_tile_data dt_lvgl_tile_data_##n;                                          \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_tile_data_##n,                     \
                                 &dt_lvgl_tile_config_##n, &dt_lvgl_tile_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_TILE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
