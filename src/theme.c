#define DT_DRV_COMPAT dt_lvgl_theme

#include <stdbool.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/init.h>
#include <zephyr/sys/util.h>

#include <init_priorities.h>
#include <style.h>
#include <theme.h>

#include <lvgl_private.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_theme_style_ref {
    const struct device *dev;
    lv_style_selector_t selector;
};

struct dt_lvgl_theme_style_hook {
    const struct device *legacy_dev;
    const struct dt_lvgl_theme_style_ref *styles;
    size_t style_count;
};

struct dt_lvgl_theme_config {
    uint32_t primary_color_hex;
    uint32_t secondary_color_hex;
    bool dark;
    struct dt_lvgl_theme_style_hook screen_style;
    struct dt_lvgl_theme_style_hook container_style;
    struct dt_lvgl_theme_style_hook label_style;
    struct dt_lvgl_theme_style_hook button_style;
    struct dt_lvgl_theme_style_hook image_style;
    struct dt_lvgl_theme_style_hook line_style;
    struct dt_lvgl_theme_style_hook slider_style;
    struct dt_lvgl_theme_style_hook bar_style;
    struct dt_lvgl_theme_style_hook switch_style;
    struct dt_lvgl_theme_style_hook checkbox_style;
    struct dt_lvgl_theme_style_hook led_style;
    struct dt_lvgl_theme_style_hook arc_style;
    struct dt_lvgl_theme_style_hook spinner_style;
    struct dt_lvgl_theme_style_hook dropdown_style;
    struct dt_lvgl_theme_style_hook roller_style;
    struct dt_lvgl_theme_style_hook tabview_style;
    struct dt_lvgl_theme_style_hook tab_style;
    struct dt_lvgl_theme_style_hook tileview_style;
    struct dt_lvgl_theme_style_hook tile_style;
    struct dt_lvgl_theme_style_hook window_style;
    struct dt_lvgl_theme_style_hook message_box_style;
    struct dt_lvgl_theme_style_hook message_box_button_style;
    struct dt_lvgl_theme_style_hook menu_style;
    struct dt_lvgl_theme_style_hook menu_page_style;
    struct dt_lvgl_theme_style_hook menu_section_style;
    struct dt_lvgl_theme_style_hook menu_cont_style;
    struct dt_lvgl_theme_style_hook menu_separator_style;
    struct dt_lvgl_theme_style_hook imagebutton_style;
    struct dt_lvgl_theme_style_hook textarea_style;
    struct dt_lvgl_theme_style_hook spinbox_style;
    struct dt_lvgl_theme_style_hook buttonmatrix_style;
    struct dt_lvgl_theme_style_hook scale_style;
    struct dt_lvgl_theme_style_hook keyboard_style;
    struct dt_lvgl_theme_style_hook list_style;
    struct dt_lvgl_theme_style_hook list_button_style;
    struct dt_lvgl_theme_style_hook list_text_style;
    struct dt_lvgl_theme_style_hook table_style;
    struct dt_lvgl_theme_style_hook calendar_style;
};

struct dt_lvgl_theme_data {
    lv_theme_t *parent;
    lv_theme_t theme;
    uint8_t initialized;
};

struct theme_map {
    lv_theme_t *theme;
    const struct device *dev;
};

#define THEME_MAP_ENTRY(n) [n] = { .dev = DEVICE_DT_INST_GET(n) },

static struct theme_map theme_maps[] = {
    DT_INST_FOREACH_STATUS_OKAY(THEME_MAP_ENTRY)
};

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

static int dt_lvgl_theme_init(const struct device *dev)
{
    struct dt_lvgl_theme_data *data = (struct dt_lvgl_theme_data *)dev->data;

    data->parent = NULL;
    data->initialized = 0;
    return 0;
}

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */

static const struct device *theme_to_dev(lv_theme_t *th)
{
    for (size_t i = 0; i < ARRAY_SIZE(theme_maps); i++) {
        if (theme_maps[i].theme == th) {
            return theme_maps[i].dev;
        }
    }

    return NULL;
}

static void add_style_ref(lv_obj_t *obj, const struct dt_lvgl_theme_style_ref *style_ref)
{
    if (style_ref == NULL || style_ref->dev == NULL) {
        return;
    }

    const lv_style_t *style = dt_lvgl_style_get(style_ref->dev);
    if (style != NULL) {
        lv_obj_add_style(obj, style, style_ref->selector);
    }
}

static void add_style_if_present(lv_obj_t *obj, const struct dt_lvgl_theme_style_hook *hook)
{
    if (hook == NULL) {
        return;
    }

    if (hook->style_count > 0) {
        for (size_t i = 0; i < hook->style_count; i++) {
            add_style_ref(obj, &hook->styles[i]);
        }
        return;
    }

    const struct dt_lvgl_theme_style_ref legacy_ref = {
        .dev = hook->legacy_dev,
        .selector = LV_PART_MAIN | LV_STATE_DEFAULT,
    };

    add_style_ref(obj, &legacy_ref);
}

#if LV_USE_TABVIEW
static bool is_child_at(lv_obj_t *obj, lv_obj_t *parent, const lv_obj_class_t *parent_class,
                        int32_t index)
{
    return parent != NULL && lv_obj_check_type(parent, parent_class) &&
           lv_obj_get_child(parent, index) == obj;
}

static bool is_tabview_bar(lv_obj_t *obj, lv_obj_t *parent)
{
    return is_child_at(obj, parent, &lv_tabview_class, 0);
}

static bool is_tabview_content(lv_obj_t *obj, lv_obj_t *parent)
{
    return is_child_at(obj, parent, &lv_tabview_class, 1);
}

static bool is_tabview_page(lv_obj_t *obj, lv_obj_t *parent)
{
    lv_obj_t *tabview = parent != NULL ? lv_obj_get_parent(parent) : NULL;

    return is_tabview_content(parent, tabview) && lv_obj_check_type(obj, &lv_obj_class);
}

static bool is_tabview_button(lv_obj_t *obj, lv_obj_t *parent)
{
    lv_obj_t *tabview = parent != NULL ? lv_obj_get_parent(parent) : NULL;

    return is_tabview_bar(parent, tabview) && lv_obj_check_type(obj, &lv_button_class);
}

static bool is_tabview_button_label(lv_obj_t *obj, lv_obj_t *parent)
{
    lv_obj_t *tab_bar = parent != NULL ? lv_obj_get_parent(parent) : NULL;

    return is_tabview_button(parent, tab_bar) && lv_obj_check_type(obj, &lv_label_class);
}
#endif

static void dt_lvgl_theme_apply_cb(lv_theme_t *th, lv_obj_t *obj)
{
    const struct device *dev = theme_to_dev(th);
    if (dev == NULL) {
        return;
    }

    const struct dt_lvgl_theme_config *cfg = (const struct dt_lvgl_theme_config *)dev->config;

    lv_obj_t *parent = lv_obj_get_parent(obj);

    if (parent == NULL) {
        add_style_if_present(obj, &cfg->screen_style);
#if LV_USE_TABVIEW
    } else if (is_tabview_bar(obj, parent) || is_tabview_content(obj, parent)) {
        return;
    } else if (is_tabview_page(obj, parent) || is_tabview_button_label(obj, parent)) {
        add_style_if_present(obj, &cfg->tab_style);
#endif
#if LV_USE_IMAGEBUTTON
    } else if (lv_obj_check_type(obj, &lv_label_class) &&
               lv_obj_check_type(parent, &lv_imagebutton_class)) {
        add_style_if_present(obj, &cfg->imagebutton_style);
#endif
#if LV_USE_LIST
    } else if (lv_obj_check_type(obj, &lv_list_text_class)) {
        add_style_if_present(obj, &cfg->list_text_style);
#endif
    } else if (lv_obj_check_type(obj, &lv_label_class)) {
        add_style_if_present(obj, &cfg->label_style);
#if LV_USE_TABVIEW
    } else if (is_tabview_button(obj, parent)) {
        add_style_if_present(obj, &cfg->tab_style);
#endif
#if LV_USE_LIST
    } else if (lv_obj_check_type(obj, &lv_list_button_class)) {
        add_style_if_present(obj, &cfg->list_button_style);
#endif
    } else if (lv_obj_check_type(obj, &lv_button_class)) {
        add_style_if_present(obj, &cfg->button_style);
#if LV_USE_IMAGEBUTTON
    } else if (lv_obj_check_type(obj, &lv_imagebutton_class)) {
        add_style_if_present(obj, &cfg->imagebutton_style);
#endif
#if LV_USE_SPINBOX
    } else if (lv_obj_check_type(obj, &lv_spinbox_class)) {
        add_style_if_present(obj, &cfg->spinbox_style);
#endif
#if LV_USE_TEXTAREA
    } else if (lv_obj_check_type(obj, &lv_textarea_class)) {
        add_style_if_present(obj, &cfg->textarea_style);
#endif
#if LV_USE_KEYBOARD
    } else if (lv_obj_check_type(obj, &lv_keyboard_class)) {
        add_style_if_present(obj, &cfg->keyboard_style);
#endif
#if LV_USE_BUTTONMATRIX
    } else if (lv_obj_check_type(obj, &lv_buttonmatrix_class)) {
        add_style_if_present(obj, &cfg->buttonmatrix_style);
#endif
#if LV_USE_SCALE
    } else if (lv_obj_check_type(obj, &lv_scale_class)) {
        add_style_if_present(obj, &cfg->scale_style);
#endif
#if LV_USE_TABLE
    } else if (lv_obj_check_type(obj, &lv_table_class)) {
        add_style_if_present(obj, &cfg->table_style);
#endif
#if LV_USE_CALENDAR
    } else if (lv_obj_check_type(obj, &lv_calendar_class)) {
        add_style_if_present(obj, &cfg->calendar_style);
#endif
#if LV_USE_LIST
    } else if (lv_obj_check_type(obj, &lv_list_class)) {
        add_style_if_present(obj, &cfg->list_style);
#endif
    } else if (lv_obj_check_type(obj, &lv_spinner_class)) {
        add_style_if_present(obj, &cfg->spinner_style);
#if LV_USE_DROPDOWN
    } else if (lv_obj_check_type(obj, &lv_dropdown_class)) {
        add_style_if_present(obj, &cfg->dropdown_style);
    } else if (lv_obj_check_type(obj, &lv_dropdownlist_class)) {
        add_style_if_present(obj, &cfg->dropdown_style);
#endif
#if LV_USE_ROLLER
    } else if (lv_obj_check_type(obj, &lv_roller_class)) {
        add_style_if_present(obj, &cfg->roller_style);
#endif
#if LV_USE_TABVIEW
    } else if (lv_obj_check_type(obj, &lv_tabview_class)) {
        add_style_if_present(obj, &cfg->tabview_style);
#endif
#if LV_USE_TILEVIEW
    } else if (lv_obj_check_type(obj, &lv_tileview_class)) {
        add_style_if_present(obj, &cfg->tileview_style);
    } else if (lv_obj_check_type(obj, &lv_tileview_tile_class)) {
        add_style_if_present(obj, &cfg->tile_style);
#endif
#if LV_USE_WIN
    } else if (lv_obj_check_type(obj, &lv_win_class)) {
        add_style_if_present(obj, &cfg->window_style);
#endif
#if LV_USE_MSGBOX
    } else if (lv_obj_check_type(obj, &lv_msgbox_class)) {
        add_style_if_present(obj, &cfg->message_box_style);
    } else if (lv_obj_check_type(obj, &lv_msgbox_header_button_class) ||
               lv_obj_check_type(obj, &lv_msgbox_footer_button_class)) {
        add_style_if_present(obj, &cfg->message_box_button_style);
#endif
#if LV_USE_MENU
    } else if (lv_obj_check_type(obj, &lv_menu_class)) {
        add_style_if_present(obj, &cfg->menu_style);
    } else if (lv_obj_check_type(obj, &lv_menu_page_class)) {
        add_style_if_present(obj, &cfg->menu_page_style);
    } else if (lv_obj_check_type(obj, &lv_menu_section_class)) {
        add_style_if_present(obj, &cfg->menu_section_style);
    } else if (lv_obj_check_type(obj, &lv_menu_cont_class)) {
        add_style_if_present(obj, &cfg->menu_cont_style);
    } else if (lv_obj_check_type(obj, &lv_menu_separator_class)) {
        add_style_if_present(obj, &cfg->menu_separator_style);
#endif
    } else if (lv_obj_check_type(obj, &lv_image_class)) {
        add_style_if_present(obj, &cfg->image_style);
    } else if (lv_obj_check_type(obj, &lv_line_class)) {
        add_style_if_present(obj, &cfg->line_style);
    } else if (lv_obj_check_type(obj, &lv_slider_class)) {
        add_style_if_present(obj, &cfg->slider_style);
    } else if (lv_obj_check_type(obj, &lv_bar_class)) {
        add_style_if_present(obj, &cfg->bar_style);
    } else if (lv_obj_check_type(obj, &lv_switch_class)) {
        add_style_if_present(obj, &cfg->switch_style);
    } else if (lv_obj_check_type(obj, &lv_checkbox_class)) {
        add_style_if_present(obj, &cfg->checkbox_style);
    } else if (lv_obj_check_type(obj, &lv_led_class)) {
        add_style_if_present(obj, &cfg->led_style);
    } else if (lv_obj_check_type(obj, &lv_arc_class)) {
        add_style_if_present(obj, &cfg->arc_style);
    } else {
#if LV_USE_TABVIEW
        if (parent != NULL && lv_obj_check_type(parent, &lv_tabview_class)) {
            add_style_if_present(obj, &cfg->tab_style);
        } else {
            add_style_if_present(obj, &cfg->container_style);
        }
#else
        add_style_if_present(obj, &cfg->container_style);
#endif
    }
}

lv_theme_t *dt_lvgl_theme_get(const struct device *dev, lv_display_t *display)
{
    const struct dt_lvgl_theme_config *cfg = (const struct dt_lvgl_theme_config *)dev->config;
    struct dt_lvgl_theme_data *data = (struct dt_lvgl_theme_data *)dev->data;

    if (!data->initialized && display != NULL) {
        data->parent = lv_theme_default_init(display,
                                             lv_color_hex(cfg->primary_color_hex),
                                             lv_color_hex(cfg->secondary_color_hex),
                                             cfg->dark,
                                             LV_FONT_DEFAULT);
        data->theme = *data->parent;

        for (size_t i = 0; i < ARRAY_SIZE(theme_maps); i++) {
            if (theme_maps[i].dev == dev) {
                theme_maps[i].theme = &data->theme;
                break;
            }
        }

        lv_theme_set_parent(&data->theme, data->parent);
        lv_theme_set_apply_cb(&data->theme, dt_lvgl_theme_apply_cb);
        data->initialized = 1;
    }

    return data->initialized ? &data->theme : NULL;
}

#define THEME_STYLE_SELECTOR_DEFAULT (LV_PART_MAIN | LV_STATE_DEFAULT)

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define THEME_STYLE_REFS_NAME(n, prop) UTIL_CAT(UTIL_CAT(dt_lvgl_theme_style_refs_##n, _), prop)

#define THEME_STYLE_REF_SELECTED(idx, n, prop)                                                     \
    {                                                                                              \
        .dev = DEVICE_DT_GET(DT_PHANDLE_BY_IDX(DT_DRV_INST(n), prop, idx)),                        \
        .selector = DT_PHA_BY_IDX(DT_DRV_INST(n), prop, idx, part) |                               \
                    DT_PHA_BY_IDX(DT_DRV_INST(n), prop, idx, state),                               \
    }

#define THEME_STYLE_REFS_DEFINE(n, prop)                                                           \
    COND_CODE_1(UTIL_BOOL(DT_PROP_LEN_OR(DT_DRV_INST(n), prop, 0)),                                \
        (static const struct dt_lvgl_theme_style_ref THEME_STYLE_REFS_NAME(n, prop)[] = {           \
            LISTIFY(DT_PROP_LEN(DT_DRV_INST(n), prop), THEME_STYLE_REF_SELECTED, (,), n, prop)      \
        };),                                                                                       \
        ())

#define THEME_STYLE_HOOK_OR_EMPTY(n, legacy_prop, selected_prop)                                   \
    {                                                                                              \
        .legacy_dev = COND_CODE_1(DT_INST_NODE_HAS_PROP(n, legacy_prop),                           \
            (DEVICE_DT_GET(DT_INST_PHANDLE(n, legacy_prop))),                                      \
            (NULL)),                                                                               \
        .styles = COND_CODE_1(UTIL_BOOL(DT_PROP_LEN_OR(DT_DRV_INST(n), selected_prop, 0)),         \
            (THEME_STYLE_REFS_NAME(n, selected_prop)),                                             \
            (NULL)),                                                                               \
        .style_count = DT_PROP_LEN_OR(DT_DRV_INST(n), selected_prop, 0),                            \
    }

#define THEME_STYLE_REFS_DEFINE_ALL(n)                                                             \
    THEME_STYLE_REFS_DEFINE(n, screen_styles)                                                      \
    THEME_STYLE_REFS_DEFINE(n, container_styles)                                                   \
    THEME_STYLE_REFS_DEFINE(n, label_styles)                                                       \
    THEME_STYLE_REFS_DEFINE(n, button_styles)                                                      \
    THEME_STYLE_REFS_DEFINE(n, image_styles)                                                       \
    THEME_STYLE_REFS_DEFINE(n, line_styles)                                                        \
    THEME_STYLE_REFS_DEFINE(n, slider_styles)                                                      \
    THEME_STYLE_REFS_DEFINE(n, bar_styles)                                                         \
    THEME_STYLE_REFS_DEFINE(n, switch_styles)                                                      \
    THEME_STYLE_REFS_DEFINE(n, checkbox_styles)                                                    \
    THEME_STYLE_REFS_DEFINE(n, led_styles)                                                         \
    THEME_STYLE_REFS_DEFINE(n, arc_styles)                                                         \
    THEME_STYLE_REFS_DEFINE(n, spinner_styles)                                                     \
    THEME_STYLE_REFS_DEFINE(n, dropdown_styles)                                                    \
    THEME_STYLE_REFS_DEFINE(n, roller_styles)                                                      \
    THEME_STYLE_REFS_DEFINE(n, tabview_styles)                                                     \
    THEME_STYLE_REFS_DEFINE(n, tab_styles)                                                         \
    THEME_STYLE_REFS_DEFINE(n, tileview_styles)                                                    \
    THEME_STYLE_REFS_DEFINE(n, tile_styles)                                                        \
    THEME_STYLE_REFS_DEFINE(n, window_styles)                                                      \
    THEME_STYLE_REFS_DEFINE(n, message_box_styles)                                                  \
    THEME_STYLE_REFS_DEFINE(n, message_box_button_styles)                                           \
    THEME_STYLE_REFS_DEFINE(n, menu_styles)                                                        \
    THEME_STYLE_REFS_DEFINE(n, menu_page_styles)                                                   \
    THEME_STYLE_REFS_DEFINE(n, menu_section_styles)                                                \
    THEME_STYLE_REFS_DEFINE(n, menu_cont_styles)                                                   \
    THEME_STYLE_REFS_DEFINE(n, menu_separator_styles)                                              \
    THEME_STYLE_REFS_DEFINE(n, imagebutton_styles)                                                 \
    THEME_STYLE_REFS_DEFINE(n, textarea_styles)                                                    \
    THEME_STYLE_REFS_DEFINE(n, spinbox_styles)                                                     \
    THEME_STYLE_REFS_DEFINE(n, buttonmatrix_styles)                                                \
    THEME_STYLE_REFS_DEFINE(n, scale_styles)                                                       \
    THEME_STYLE_REFS_DEFINE(n, keyboard_styles)                                                    \
    THEME_STYLE_REFS_DEFINE(n, list_styles)                                                        \
    THEME_STYLE_REFS_DEFINE(n, list_button_styles)                                                 \
    THEME_STYLE_REFS_DEFINE(n, list_text_styles)                                                   \
    THEME_STYLE_REFS_DEFINE(n, table_styles)                                                       \
    THEME_STYLE_REFS_DEFINE(n, calendar_styles)

DT_INST_FOREACH_STATUS_OKAY(THEME_STYLE_REFS_DEFINE_ALL)

#define DT_LVGL_THEME_CFG_DEFINE(n)                                                                 \
    static const struct dt_lvgl_theme_config dt_lvgl_theme_config_##n = {                           \
        .primary_color_hex = DT_INST_PROP(n, primary_color_hex),                                    \
        .secondary_color_hex = DT_INST_PROP(n, secondary_color_hex),                                \
        .dark = DT_INST_PROP_OR(n, dark, 0),                                                        \
        .screen_style = THEME_STYLE_HOOK_OR_EMPTY(n, screen_style, screen_styles),                  \
        .container_style = THEME_STYLE_HOOK_OR_EMPTY(n, container_style, container_styles),          \
        .label_style = THEME_STYLE_HOOK_OR_EMPTY(n, label_style, label_styles),                     \
        .button_style = THEME_STYLE_HOOK_OR_EMPTY(n, button_style, button_styles),                  \
        .image_style = THEME_STYLE_HOOK_OR_EMPTY(n, image_style, image_styles),                     \
        .line_style = THEME_STYLE_HOOK_OR_EMPTY(n, line_style, line_styles),                        \
        .slider_style = THEME_STYLE_HOOK_OR_EMPTY(n, slider_style, slider_styles),                  \
        .bar_style = THEME_STYLE_HOOK_OR_EMPTY(n, bar_style, bar_styles),                           \
        .switch_style = THEME_STYLE_HOOK_OR_EMPTY(n, switch_style, switch_styles),                  \
        .checkbox_style = THEME_STYLE_HOOK_OR_EMPTY(n, checkbox_style, checkbox_styles),            \
        .led_style = THEME_STYLE_HOOK_OR_EMPTY(n, led_style, led_styles),                           \
        .arc_style = THEME_STYLE_HOOK_OR_EMPTY(n, arc_style, arc_styles),                           \
        .spinner_style = THEME_STYLE_HOOK_OR_EMPTY(n, spinner_style, spinner_styles),               \
        .dropdown_style = THEME_STYLE_HOOK_OR_EMPTY(n, dropdown_style, dropdown_styles),            \
        .roller_style = THEME_STYLE_HOOK_OR_EMPTY(n, roller_style, roller_styles),                  \
        .tabview_style = THEME_STYLE_HOOK_OR_EMPTY(n, tabview_style, tabview_styles),               \
        .tab_style = THEME_STYLE_HOOK_OR_EMPTY(n, tab_style, tab_styles),                           \
        .tileview_style = THEME_STYLE_HOOK_OR_EMPTY(n, tileview_style, tileview_styles),             \
        .tile_style = THEME_STYLE_HOOK_OR_EMPTY(n, tile_style, tile_styles),                         \
        .window_style = THEME_STYLE_HOOK_OR_EMPTY(n, window_style, window_styles),                   \
        .message_box_style = THEME_STYLE_HOOK_OR_EMPTY(n, message_box_style, message_box_styles),    \
        .message_box_button_style =                                                                  \
            THEME_STYLE_HOOK_OR_EMPTY(n, message_box_button_style, message_box_button_styles),       \
        .menu_style = THEME_STYLE_HOOK_OR_EMPTY(n, menu_style, menu_styles),                        \
        .menu_page_style = THEME_STYLE_HOOK_OR_EMPTY(n, menu_page_style, menu_page_styles),         \
        .menu_section_style =                                                                        \
            THEME_STYLE_HOOK_OR_EMPTY(n, menu_section_style, menu_section_styles),                  \
        .menu_cont_style = THEME_STYLE_HOOK_OR_EMPTY(n, menu_cont_style, menu_cont_styles),         \
        .menu_separator_style =                                                                      \
            THEME_STYLE_HOOK_OR_EMPTY(n, menu_separator_style, menu_separator_styles),              \
        .imagebutton_style = THEME_STYLE_HOOK_OR_EMPTY(n, imagebutton_style, imagebutton_styles),   \
        .textarea_style = THEME_STYLE_HOOK_OR_EMPTY(n, textarea_style, textarea_styles),            \
        .spinbox_style = THEME_STYLE_HOOK_OR_EMPTY(n, spinbox_style, spinbox_styles),               \
        .buttonmatrix_style = THEME_STYLE_HOOK_OR_EMPTY(n, buttonmatrix_style, buttonmatrix_styles),\
        .scale_style = THEME_STYLE_HOOK_OR_EMPTY(n, scale_style, scale_styles),                     \
        .keyboard_style = THEME_STYLE_HOOK_OR_EMPTY(n, keyboard_style, keyboard_styles),            \
        .list_style = THEME_STYLE_HOOK_OR_EMPTY(n, list_style, list_styles),                        \
        .list_button_style = THEME_STYLE_HOOK_OR_EMPTY(n, list_button_style, list_button_styles),   \
        .list_text_style = THEME_STYLE_HOOK_OR_EMPTY(n, list_text_style, list_text_styles),         \
        .table_style = THEME_STYLE_HOOK_OR_EMPTY(n, table_style, table_styles),                     \
        .calendar_style = THEME_STYLE_HOOK_OR_EMPTY(n, calendar_style, calendar_styles),            \
    };

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_THEME_CFG_DEFINE)

#define DT_LVGL_THEME_DEVICE_DEFINE(n)                                                              \
    static struct dt_lvgl_theme_data dt_lvgl_theme_data_##n;                                        \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_theme_init, NULL, &dt_lvgl_theme_data_##n,                     \
                          &dt_lvgl_theme_config_##n, POST_KERNEL, DT_LVGL_THEME_INIT_PRIO, NULL);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_THEME_DEVICE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */

#else

lv_theme_t *dt_lvgl_theme_get(const struct device *dev, lv_display_t *display)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(display);
    return NULL;
}

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
