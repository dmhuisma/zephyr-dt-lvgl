#define DT_DRV_COMPAT dt_lvgl_tabview

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_tabview_config {
    struct dt_lvgl_widget_config common;
    uint8_t tab_pos;
    bool has_tab_size;
    int32_t tab_size;
    uint32_t active_tab;
};

struct dt_lvgl_tabview_data {
    struct dt_lvgl_widget_data common;
};

static lv_dir_t tabview_dir_from_idx(uint8_t idx)
{
    static const lv_dir_t values[] = {
        LV_DIR_TOP,
        LV_DIR_BOTTOM,
        LV_DIR_LEFT,
        LV_DIR_RIGHT,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_DIR_TOP;
}

static lv_obj_t *dt_lvgl_tabview_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_tabview_config *cfg =
        (const struct dt_lvgl_tabview_config *)dev->config;

    lv_obj_t *obj = lv_tabview_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);

    lv_tabview_set_tab_bar_position(obj, tabview_dir_from_idx(cfg->tab_pos));
    if (cfg->has_tab_size) {
        lv_tabview_set_tab_bar_size(obj, cfg->tab_size);
    }

    dt_lvgl_widget_create_children(dev, obj);
    if (cfg->active_tab > 0) {
        lv_tabview_set_active(obj, cfg->active_tab, LV_ANIM_OFF);
    }

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_tabview_api = {
    .create = dt_lvgl_tabview_create,
};

#define DT_LVGL_TABVIEW_CHILD_VALIDATE(child)                                                       \
    BUILD_ASSERT(DT_NODE_HAS_COMPAT(child, dt_lvgl_tab),                                            \
                 "dt-lvgl-tabview children must be dt-lvgl-tab nodes");

#define DT_LVGL_TABVIEW_VALIDATE(n)                                                                 \
    DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_TABVIEW_CHILD_VALIDATE)                    \
    BUILD_ASSERT(DT_INST_PROP_OR(n, active_tab, 0) < DT_INST_CHILD_NUM_STATUS_OKAY(n),              \
                 "dt-lvgl tabview active-tab must be less than tab count")

#define DT_LVGL_TABVIEW_DEFINE(n)                                                                   \
    DT_LVGL_TABVIEW_VALIDATE(n);                                                                    \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_tabview_config dt_lvgl_tabview_config_##n = {                       \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .tab_pos = DT_INST_ENUM_IDX_OR(n, tab_pos, 0),                                              \
        .has_tab_size = DT_INST_NODE_HAS_PROP(n, tab_size),                                         \
        .tab_size = DT_INST_PROP_OR(n, tab_size, 0),                                                \
        .active_tab = DT_INST_PROP_OR(n, active_tab, 0),                                            \
    };                                                                                              \
    static struct dt_lvgl_tabview_data dt_lvgl_tabview_data_##n;                                    \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_tabview_data_##n,                   \
                                 &dt_lvgl_tabview_config_##n, &dt_lvgl_tabview_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_TABVIEW_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
