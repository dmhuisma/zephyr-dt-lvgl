#define DT_DRV_COMPAT dt_lvgl_list

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_list_config {
    struct dt_lvgl_widget_config common;
};

struct dt_lvgl_list_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_list_create(const struct device *dev, lv_obj_t *parent)
{
    lv_obj_t *obj = lv_list_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    dt_lvgl_widget_apply_common(dev, obj);
    dt_lvgl_widget_create_children(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_list_api = {
    .create = dt_lvgl_list_create,
};

#define DT_LVGL_LIST_DEFINE(n)                                                                     \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_list_config dt_lvgl_list_config_##n = {                            \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
    };                                                                                              \
    static struct dt_lvgl_list_data dt_lvgl_list_data_##n;                                          \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_list_data_##n,                      \
                                 &dt_lvgl_list_config_##n, &dt_lvgl_list_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_LIST_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
