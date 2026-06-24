#define DT_DRV_COMPAT dt_lvgl_window

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_window_config {
    struct dt_lvgl_widget_config common;
    const char *title;
    bool has_header_height;
    int32_t header_height;
};

struct dt_lvgl_window_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_window_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_window_config *cfg =
        (const struct dt_lvgl_window_config *)dev->config;

    lv_obj_t *obj = lv_win_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);

    if (cfg->has_header_height) {
        lv_obj_set_height(lv_win_get_header(obj), cfg->header_height);
    }

    if (cfg->title != NULL) {
        lv_win_add_title(obj, cfg->title);
    }

    dt_lvgl_widget_create_children(dev, lv_win_get_content(obj));
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_window_api = {
    .create = dt_lvgl_window_create,
};

#define DT_LVGL_WINDOW_VALIDATE(n)                                                                  \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, header_height) || DT_INST_PROP(n, header_height) > 0,   \
                 "dt-lvgl window header-height must be greater than zero")

#define DT_LVGL_WINDOW_DEFINE(n)                                                                    \
    DT_LVGL_WINDOW_VALIDATE(n);                                                                     \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_window_config dt_lvgl_window_config_##n = {                         \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .title = DT_INST_PROP_OR(n, title, NULL),                                                   \
        .has_header_height = DT_INST_NODE_HAS_PROP(n, header_height),                               \
        .header_height = DT_INST_PROP_OR(n, header_height, 0),                                      \
    };                                                                                              \
    static struct dt_lvgl_window_data dt_lvgl_window_data_##n;                                      \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_window_data_##n,                    \
                                 &dt_lvgl_window_config_##n, &dt_lvgl_window_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_WINDOW_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
