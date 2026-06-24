#define DT_DRV_COMPAT dt_lvgl_menu

#include <string.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <dt_lvgl_menu.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_menu, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_menu_config {
    struct dt_lvgl_widget_config common;
    const char *main_page_id;
    const char *sidebar_page_id;
    uint8_t header_mode;
    bool root_back_button;
};

struct dt_lvgl_menu_data {
    struct dt_lvgl_widget_data common;
};

static lv_menu_mode_header_t header_mode_from_idx(uint8_t idx)
{
    static const lv_menu_mode_header_t values[] = {
        LV_MENU_HEADER_TOP_FIXED,
        LV_MENU_HEADER_TOP_UNFIXED,
        LV_MENU_HEADER_BOTTOM_FIXED,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_MENU_HEADER_TOP_FIXED;
}

static lv_obj_t *create_page_or_null(const struct device *page_dev, lv_obj_t *menu)
{
    if (page_dev == NULL) {
        return NULL;
    }

    lv_obj_t *page = dt_lvgl_widget_create(page_dev, menu);
    if (page == NULL || !lv_obj_check_type(page, &lv_menu_page_class)) {
        return NULL;
    }

    return page;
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

static lv_obj_t *first_child_page(const struct dt_lvgl_menu_config *cfg, lv_obj_t *menu)
{
    for (size_t i = 0; i < cfg->common.child_count; i++) {
        lv_obj_t *page = create_page_or_null(cfg->common.children[i], menu);
        if (page != NULL) {
            return page;
        }
    }

    return NULL;
}

static void resolve_menu_cont_links(const struct device *dev, lv_obj_t *menu)
{
    if (dev == NULL || dev->config == NULL) {
        return;
    }

    (void)dt_lvgl_menu_cont_apply_load_page(dev, menu);

    const struct dt_lvgl_widget_config *cfg = (const struct dt_lvgl_widget_config *)dev->config;
    for (size_t i = 0; i < cfg->child_count; i++) {
        resolve_menu_cont_links(cfg->children[i], menu);
    }
}

static lv_obj_t *dt_lvgl_menu_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_menu_config *cfg = (const struct dt_lvgl_menu_config *)dev->config;

    lv_obj_t *obj = lv_menu_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);

    lv_menu_set_mode_header(obj, header_mode_from_idx(cfg->header_mode));
    lv_menu_set_mode_root_back_button(obj, cfg->root_back_button ?
                                           LV_MENU_ROOT_BACK_BUTTON_ENABLED :
                                           LV_MENU_ROOT_BACK_BUTTON_DISABLED);

    dt_lvgl_widget_create_children(dev, obj);
    resolve_menu_cont_links(dev, obj);

    lv_obj_t *sidebar_page = find_page_by_id(obj, cfg->sidebar_page_id);
    if (sidebar_page != NULL) {
        lv_menu_set_sidebar_page(obj, sidebar_page);
    }

    lv_obj_t *main_page = find_page_by_id(obj, cfg->main_page_id);
    if (main_page == NULL) {
        main_page = first_child_page(cfg, obj);
    }
    if (main_page != NULL) {
        lv_menu_set_page(obj, main_page);
    }

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_menu_api = {
    .create = dt_lvgl_menu_create,
};

#define DT_LVGL_MENU_CHILD_VALIDATE(child)                                                         \
    BUILD_ASSERT(DT_NODE_HAS_COMPAT(child, dt_lvgl_menu_page),                                     \
                 "dt-lvgl-menu children must be dt-lvgl-menu-page nodes");

#define DT_LVGL_MENU_VALIDATE(n)                                                                   \
    DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_MENU_CHILD_VALIDATE)

#define DT_LVGL_MENU_DEFINE(n)                                                                     \
    DT_LVGL_MENU_VALIDATE(n);                                                                      \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_menu_config dt_lvgl_menu_config_##n = {                            \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .main_page_id = DT_INST_PROP_OR(n, main_page_id, NULL),                                     \
        .sidebar_page_id = DT_INST_PROP_OR(n, sidebar_page_id, NULL),                               \
        .header_mode = DT_INST_ENUM_IDX_OR(n, header_mode, 0),                                      \
        .root_back_button = DT_INST_PROP_OR(n, root_back_button, 0),                                \
    };                                                                                              \
    static struct dt_lvgl_menu_data dt_lvgl_menu_data_##n;                                          \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_menu_data_##n,                      \
                                 &dt_lvgl_menu_config_##n, &dt_lvgl_menu_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_MENU_DEFINE)

#endif
