#define DT_DRV_COMPAT dt_lvgl_menu_section

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_menu_section, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_menu_section_config {
    struct dt_lvgl_widget_config common;
};

struct dt_lvgl_menu_section_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_menu_section_create(const struct device *dev, lv_obj_t *parent)
{
    if (parent == NULL || !lv_obj_check_type(parent, &lv_menu_page_class)) {
        LOG_ERR("Menu section %s must be a child of a dt-lvgl-menu-page", dev->name);
        return NULL;
    }

    lv_obj_t *obj = lv_menu_section_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);
    dt_lvgl_widget_create_children(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_menu_section_api = {
    .create = dt_lvgl_menu_section_create,
};

#define DT_LVGL_MENU_SECTION_CHILD_VALIDATE(child)                                                 \
    BUILD_ASSERT(DT_NODE_HAS_COMPAT(child, dt_lvgl_menu_cont) ||                                   \
                 DT_NODE_HAS_COMPAT(child, dt_lvgl_menu_separator),                                \
                 "dt-lvgl-menu-section children must be dt-lvgl-menu-cont or "                    \
                 "dt-lvgl-menu-separator nodes");

#define DT_LVGL_MENU_SECTION_VALIDATE(n)                                                           \
    DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_MENU_SECTION_CHILD_VALIDATE)

#define DT_LVGL_MENU_SECTION_DEFINE(n)                                                             \
    DT_LVGL_MENU_SECTION_VALIDATE(n);                                                              \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_menu_section_config dt_lvgl_menu_section_config_##n = {            \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
    };                                                                                              \
    static struct dt_lvgl_menu_section_data dt_lvgl_menu_section_data_##n;                          \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_menu_section_data_##n,              \
                                 &dt_lvgl_menu_section_config_##n, &dt_lvgl_menu_section_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_MENU_SECTION_DEFINE)

#endif
