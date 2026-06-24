#define DT_DRV_COMPAT dt_lvgl_message_box

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_message_box_config {
    struct dt_lvgl_widget_config common;
    const char *title;
    const char *text;
    bool modal;
    const bool *child_is_button;
};

struct dt_lvgl_message_box_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_message_box_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_message_box_config *cfg =
        (const struct dt_lvgl_message_box_config *)dev->config;

    lv_obj_t *obj = lv_msgbox_create(cfg->modal ? NULL : parent);
    dt_lvgl_widget_set_obj(dev, obj);
    dt_lvgl_widget_apply_common(dev, obj);
    if (cfg->modal && cfg->common.hidden) {
        lv_obj_t *backdrop = lv_obj_get_parent(obj);
        if (backdrop != NULL && lv_obj_check_type(backdrop, &lv_msgbox_backdrop_class)) {
            lv_obj_add_flag(backdrop, LV_OBJ_FLAG_HIDDEN);
        }
    }

    if (cfg->title != NULL) {
        lv_msgbox_add_title(obj, cfg->title);
    }
    if (cfg->text != NULL) {
        lv_msgbox_add_text(obj, cfg->text);
    }

    lv_obj_t *content = lv_msgbox_get_content(obj);
    for (size_t i = 0; i < cfg->common.child_count; i++) {
        lv_obj_t *child_parent = cfg->child_is_button[i] ? obj : content;
        (void)dt_lvgl_widget_create(cfg->common.children[i], child_parent);
    }

    if (cfg->modal && !cfg->common.has_align && !cfg->common.has_x && !cfg->common.has_y) {
        lv_obj_center(obj);
    }

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_message_box_api = {
    .create = dt_lvgl_message_box_create,
};

#define DT_LVGL_MESSAGE_BOX_CHILD_IS_BUTTON(child)                                                  \
    DT_NODE_HAS_COMPAT(child, dt_lvgl_message_box_button),

#define DT_LVGL_MESSAGE_BOX_CHILD_BUTTONS_NAME(n)                                                   \
    UTIL_CAT(dt_lvgl_message_box_child_buttons_, n)

#define DT_LVGL_MESSAGE_BOX_CHILD_BUTTONS_DEFINE(n)                                                 \
    COND_CODE_1(UTIL_BOOL(DT_INST_CHILD_NUM_STATUS_OKAY(n)),                                       \
        (static const bool DT_LVGL_MESSAGE_BOX_CHILD_BUTTONS_NAME(n)[] = {                          \
            DT_INST_FOREACH_CHILD_STATUS_OKAY(n, DT_LVGL_MESSAGE_BOX_CHILD_IS_BUTTON)               \
        };),                                                                                        \
        ())

#define DT_LVGL_MESSAGE_BOX_CHILD_BUTTONS_PTR(n)                                                    \
    COND_CODE_1(UTIL_BOOL(DT_INST_CHILD_NUM_STATUS_OKAY(n)),                                       \
        (DT_LVGL_MESSAGE_BOX_CHILD_BUTTONS_NAME(n)),                                                \
        (NULL))

#define DT_LVGL_MESSAGE_BOX_DEFINE(n)                                                               \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    DT_LVGL_MESSAGE_BOX_CHILD_BUTTONS_DEFINE(n)                                                     \
    static const struct dt_lvgl_message_box_config dt_lvgl_message_box_config_##n = {               \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .title = DT_INST_PROP_OR(n, title, NULL),                                                   \
        .text = DT_INST_PROP_OR(n, text, NULL),                                                     \
        .modal = DT_INST_PROP(n, modal),                                                            \
        .child_is_button = DT_LVGL_MESSAGE_BOX_CHILD_BUTTONS_PTR(n),                                \
    };                                                                                              \
    static struct dt_lvgl_message_box_data dt_lvgl_message_box_data_##n;                            \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_message_box_data_##n,               \
                                 &dt_lvgl_message_box_config_##n, &dt_lvgl_message_box_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_MESSAGE_BOX_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
