#define DT_DRV_COMPAT dt_lvgl_menu_cont

#include <string.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <dt_lvgl_menu.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_menu_cont, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_menu_cont_config {
    struct dt_lvgl_widget_config common;
    const char *load_page_id;
};

struct dt_lvgl_menu_cont_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *find_parent_menu(lv_obj_t *obj)
{
    while (obj != NULL) {
        if (lv_obj_check_type(obj, &lv_menu_class)) {
            return obj;
        }

        obj = lv_obj_get_parent(obj);
    }

    return NULL;
}

static bool valid_menu_cont_parent(lv_obj_t *parent)
{
    return parent != NULL &&
           (lv_obj_check_type(parent, &lv_menu_page_class) ||
            lv_obj_check_type(parent, &lv_menu_section_class));
}

static lv_obj_t *find_page_by_id(lv_obj_t *parent, const char *id)
{
    if (parent == NULL || id == NULL) {
        return NULL;
    }

    const char *obj_id = (const char *)lv_obj_get_user_data(parent);
    if (obj_id != NULL && strcmp(obj_id, id) == 0 &&
        lv_obj_check_type(parent, &lv_menu_page_class)) {
        return parent;
    }

    uint32_t child_count = lv_obj_get_child_count(parent);
    for (uint32_t i = 0; i < child_count; i++) {
        lv_obj_t *match = find_page_by_id(lv_obj_get_child(parent, i), id);
        if (match != NULL) {
            return match;
        }
    }

    return NULL;
}

static lv_obj_t *dt_lvgl_menu_cont_create(const struct device *dev, lv_obj_t *parent)
{
    if (!valid_menu_cont_parent(parent)) {
        LOG_ERR("Menu cont %s must be a child of a dt-lvgl-menu-page or dt-lvgl-menu-section",
                dev->name);
        return NULL;
    }

    lv_obj_t *obj = lv_menu_cont_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);
    dt_lvgl_widget_create_children(dev, obj);

    (void)dt_lvgl_menu_cont_apply_load_page(dev, find_parent_menu(obj));

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_menu_cont_api = {
    .create = dt_lvgl_menu_cont_create,
};

#define DT_LVGL_MENU_CONT_DEFINE(n)                                                                \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_menu_cont_config dt_lvgl_menu_cont_config_##n = {                  \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .load_page_id = DT_INST_PROP_OR(n, load_page_id, NULL),                                     \
    };                                                                                              \
    static struct dt_lvgl_menu_cont_data dt_lvgl_menu_cont_data_##n;                                \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_menu_cont_data_##n,                 \
                                 &dt_lvgl_menu_cont_config_##n, &dt_lvgl_menu_cont_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_MENU_CONT_DEFINE)

int dt_lvgl_menu_cont_apply_load_page(const struct device *dev, lv_obj_t *menu)
{
    if (dev == NULL || dev->config == NULL || menu == NULL) {
        return -EINVAL;
    }

    lv_obj_t *obj = dt_lvgl_widget_get_obj(dev);
    if (obj == NULL || !lv_obj_check_type(obj, &lv_menu_cont_class)) {
        return -ENOTSUP;
    }

    const struct dt_lvgl_menu_cont_config *cfg =
        (const struct dt_lvgl_menu_cont_config *)dev->config;
    if (cfg->load_page_id == NULL) {
        return 0;
    }

    lv_obj_t *page = find_page_by_id(menu, cfg->load_page_id);
    if (page == NULL || !lv_obj_check_type(page, &lv_menu_page_class)) {
        return -ENOENT;
    }

    lv_menu_set_load_page_event(menu, obj, page);
    return 0;
}

#else

int dt_lvgl_menu_cont_apply_load_page(const struct device *dev, lv_obj_t *menu)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(menu);

    return -ENOTSUP;
}

#endif
