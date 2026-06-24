#define DT_DRV_COMPAT dt_lvgl_tileview

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_tileview_config {
    struct dt_lvgl_widget_config common;
    uint32_t active_col;
    uint32_t active_row;
    bool active_anim;
};

struct dt_lvgl_tileview_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_tileview_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_tileview_config *cfg =
        (const struct dt_lvgl_tileview_config *)dev->config;

    lv_obj_t *obj = lv_tileview_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);

    dt_lvgl_widget_create_children(dev, obj);
    lv_tileview_set_tile_by_index(obj, cfg->active_col, cfg->active_row,
                                  cfg->active_anim ? LV_ANIM_ON : LV_ANIM_OFF);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_tileview_api = {
    .create = dt_lvgl_tileview_create,
};

#define DT_LVGL_TILEVIEW_CHILD_VALIDATE(child)                                                      \
    BUILD_ASSERT(DT_NODE_HAS_COMPAT(child, dt_lvgl_tile),                                           \
                 "dt-lvgl-tileview children must be dt-lvgl-tile nodes");

#define DT_LVGL_TILEVIEW_VALIDATE(n)                                                                \
    DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_TILEVIEW_CHILD_VALIDATE)                   \
    BUILD_ASSERT(DT_INST_PROP(n, active_col) >= 0 && DT_INST_PROP(n, active_col) < 256,             \
                 "dt-lvgl tileview active-col must be between 0 and 255");                         \
    BUILD_ASSERT(DT_INST_PROP(n, active_row) >= 0 && DT_INST_PROP(n, active_row) < 256,             \
                 "dt-lvgl tileview active-row must be between 0 and 255")

#define DT_LVGL_TILEVIEW_DEFINE(n)                                                                  \
    DT_LVGL_TILEVIEW_VALIDATE(n);                                                                   \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_tileview_config dt_lvgl_tileview_config_##n = {                     \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .active_col = DT_INST_PROP(n, active_col),                                                  \
        .active_row = DT_INST_PROP(n, active_row),                                                  \
        .active_anim = DT_INST_PROP_OR(n, active_anim, 0),                                          \
    };                                                                                              \
    static struct dt_lvgl_tileview_data dt_lvgl_tileview_data_##n;                                  \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_tileview_data_##n,                  \
                                 &dt_lvgl_tileview_config_##n, &dt_lvgl_tileview_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_TILEVIEW_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
