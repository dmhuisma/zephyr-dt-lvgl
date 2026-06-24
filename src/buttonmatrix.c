#define DT_DRV_COMPAT dt_lvgl_buttonmatrix

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_buttonmatrix_config {
    struct dt_lvgl_widget_config common;
    const char *const *map;
    bool has_selected;
    uint32_t selected;
    bool one_checked;
    bool checkable;
    bool click_trigger;
    bool no_repeat;
    bool recolor;
};

struct dt_lvgl_buttonmatrix_data {
    struct dt_lvgl_widget_data common;
};

static lv_buttonmatrix_ctrl_t buttonmatrix_all_ctrl(const struct dt_lvgl_buttonmatrix_config *cfg)
{
    lv_buttonmatrix_ctrl_t ctrl = 0;

    if (cfg->checkable) {
        ctrl |= LV_BUTTONMATRIX_CTRL_CHECKABLE;
    }
    if (cfg->click_trigger) {
        ctrl |= LV_BUTTONMATRIX_CTRL_CLICK_TRIG;
    }
    if (cfg->no_repeat) {
        ctrl |= LV_BUTTONMATRIX_CTRL_NO_REPEAT;
    }
    if (cfg->recolor) {
        ctrl |= LV_BUTTONMATRIX_CTRL_RECOLOR;
    }

    return ctrl;
}

static lv_obj_t *dt_lvgl_buttonmatrix_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_buttonmatrix_config *cfg =
        (const struct dt_lvgl_buttonmatrix_config *)dev->config;

    lv_obj_t *obj = lv_buttonmatrix_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_buttonmatrix_set_map(obj, cfg->map);

    lv_buttonmatrix_ctrl_t ctrl = buttonmatrix_all_ctrl(cfg);
    if (ctrl != 0) {
        lv_buttonmatrix_set_button_ctrl_all(obj, ctrl);
    }
    lv_buttonmatrix_set_one_checked(obj, cfg->one_checked);
    if (cfg->has_selected) {
        lv_buttonmatrix_set_selected_button(obj, cfg->selected);
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_buttonmatrix_api = {
    .create = dt_lvgl_buttonmatrix_create,
};

#define DT_LVGL_BUTTONMATRIX_MAP_NAME(n) UTIL_CAT(dt_lvgl_buttonmatrix_map_, n)

#define DT_LVGL_BUTTONMATRIX_MAP_ITEM(idx, n) DT_INST_PROP_BY_IDX(n, map, idx)

#define DT_LVGL_BUTTONMATRIX_VALIDATE(n)                                                           \
    BUILD_ASSERT(DT_INST_PROP_LEN(n, map) > 0,                                                     \
                 "dt-lvgl buttonmatrix map must contain at least one item");                       \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, selected) ||                                            \
                 DT_INST_PROP(n, selected) < DT_INST_PROP_LEN(n, map),                             \
                 "dt-lvgl buttonmatrix selected must be less than map item count")

#define DT_LVGL_BUTTONMATRIX_DEFINE(n)                                                             \
    DT_LVGL_BUTTONMATRIX_VALIDATE(n);                                                              \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const char *const DT_LVGL_BUTTONMATRIX_MAP_NAME(n)[] = {                                \
        LISTIFY(DT_INST_PROP_LEN(n, map), DT_LVGL_BUTTONMATRIX_MAP_ITEM, (,), n), ""};             \
    static const struct dt_lvgl_buttonmatrix_config dt_lvgl_buttonmatrix_config_##n = {            \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .map = DT_LVGL_BUTTONMATRIX_MAP_NAME(n),                                                    \
        .has_selected = DT_INST_NODE_HAS_PROP(n, selected),                                         \
        .selected = DT_INST_PROP_OR(n, selected, 0),                                                \
        .one_checked = DT_INST_PROP_OR(n, one_checked, 0),                                          \
        .checkable = DT_INST_PROP_OR(n, checkable, 0),                                              \
        .click_trigger = DT_INST_PROP_OR(n, click_trigger, 0),                                      \
        .no_repeat = DT_INST_PROP_OR(n, no_repeat, 0),                                              \
        .recolor = DT_INST_PROP_OR(n, recolor, 0),                                                  \
    };                                                                                              \
    static struct dt_lvgl_buttonmatrix_data dt_lvgl_buttonmatrix_data_##n;                          \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_buttonmatrix_data_##n,             \
                                 &dt_lvgl_buttonmatrix_config_##n, &dt_lvgl_buttonmatrix_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_BUTTONMATRIX_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
