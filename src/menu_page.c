#define DT_DRV_COMPAT dt_lvgl_menu_page

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_menu_page, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_menu_page_config {
    struct dt_lvgl_widget_config common;
    const char *title;
};

struct dt_lvgl_menu_page_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_menu_page_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_menu_page_config *cfg =
        (const struct dt_lvgl_menu_page_config *)dev->config;

    if (parent == NULL || !lv_obj_check_type(parent, &lv_menu_class)) {
        LOG_ERR("Menu page %s must be a child of a dt-lvgl-menu", dev->name);
        return NULL;
    }

    lv_obj_t *obj = lv_menu_page_create(parent, cfg->title);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);
    dt_lvgl_widget_create_children(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_menu_page_api = {
    .create = dt_lvgl_menu_page_create,
};

#define DT_LVGL_MENU_PAGE_CHILD_VALIDATE(child)                                                    \
    BUILD_ASSERT(DT_NODE_HAS_COMPAT(child, dt_lvgl_menu_section) ||                                \
                 DT_NODE_HAS_COMPAT(child, dt_lvgl_menu_cont) ||                                   \
                 DT_NODE_HAS_COMPAT(child, dt_lvgl_menu_separator),                                \
                 "dt-lvgl-menu-page children must be dt-lvgl-menu-section, "                      \
                 "dt-lvgl-menu-cont, or dt-lvgl-menu-separator nodes");

#define DT_LVGL_MENU_PAGE_VALIDATE(n)                                                              \
    DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_MENU_PAGE_CHILD_VALIDATE)

#define DT_LVGL_MENU_PAGE_DEFINE(n)                                                                \
    DT_LVGL_MENU_PAGE_VALIDATE(n);                                                                 \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_menu_page_config dt_lvgl_menu_page_config_##n = {                  \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .title = DT_INST_PROP_OR(n, title, NULL),                                                   \
    };                                                                                              \
    static struct dt_lvgl_menu_page_data dt_lvgl_menu_page_data_##n;                                \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_menu_page_data_##n,                 \
                                 &dt_lvgl_menu_page_config_##n, &dt_lvgl_menu_page_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_MENU_PAGE_DEFINE)

#endif
