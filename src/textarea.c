#define DT_DRV_COMPAT dt_lvgl_textarea

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_textarea_config {
    struct dt_lvgl_widget_config common;
    const char *text;
    const char *placeholder;
    bool has_cursor_pos;
    int32_t cursor_pos;
    bool cursor_click_pos;
    bool password_mode;
    const char *password_bullet;
    bool one_line;
    const char *accepted_chars;
    bool has_max_length;
    uint32_t max_length;
    bool text_selection;
    bool has_password_show_time_ms;
    uint32_t password_show_time_ms;
    bool has_text_align;
    uint8_t text_align;
};

struct dt_lvgl_textarea_data {
    struct dt_lvgl_widget_data common;
};

static lv_text_align_t textarea_text_align_from_idx(uint8_t idx)
{
    static const lv_text_align_t values[] = {
        LV_TEXT_ALIGN_LEFT,
        LV_TEXT_ALIGN_CENTER,
        LV_TEXT_ALIGN_RIGHT,
        LV_TEXT_ALIGN_AUTO,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_TEXT_ALIGN_AUTO;
}

static lv_obj_t *dt_lvgl_textarea_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_textarea_config *cfg =
        (const struct dt_lvgl_textarea_config *)dev->config;

    lv_obj_t *obj = lv_textarea_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    if (cfg->text != NULL) {
        lv_textarea_set_text(obj, cfg->text);
    }
    if (cfg->placeholder != NULL) {
        lv_textarea_set_placeholder_text(obj, cfg->placeholder);
    }
    if (cfg->has_cursor_pos) {
        lv_textarea_set_cursor_pos(obj, cfg->cursor_pos);
    }

    lv_textarea_set_cursor_click_pos(obj, cfg->cursor_click_pos);
    lv_textarea_set_password_mode(obj, cfg->password_mode);
    if (cfg->password_bullet != NULL) {
        lv_textarea_set_password_bullet(obj, cfg->password_bullet);
    }
    lv_textarea_set_one_line(obj, cfg->one_line);
    if (cfg->accepted_chars != NULL) {
        lv_textarea_set_accepted_chars(obj, cfg->accepted_chars);
    }
    if (cfg->has_max_length) {
        lv_textarea_set_max_length(obj, cfg->max_length);
    }
    lv_textarea_set_text_selection(obj, cfg->text_selection);
    if (cfg->has_password_show_time_ms) {
        lv_textarea_set_password_show_time(obj, cfg->password_show_time_ms);
    }
    if (cfg->has_text_align) {
        lv_textarea_set_align(obj, textarea_text_align_from_idx(cfg->text_align));
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_textarea_api = {
    .create = dt_lvgl_textarea_create,
};

#define DT_LVGL_TEXTAREA_VALIDATE(n)                                                               \
    BUILD_ASSERT(DT_INST_PROP_OR(n, max_length, 1) > 0,                                            \
                 "dt-lvgl textarea max-length must be greater than zero")

#define DT_LVGL_TEXTAREA_DEFINE(n)                                                                 \
    DT_LVGL_TEXTAREA_VALIDATE(n);                                                                  \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_textarea_config dt_lvgl_textarea_config_##n = {                    \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .text = DT_INST_PROP_OR(n, text, NULL),                                                     \
        .placeholder = DT_INST_PROP_OR(n, placeholder, NULL),                                       \
        .has_cursor_pos = DT_INST_NODE_HAS_PROP(n, cursor_pos),                                     \
        .cursor_pos = DT_INST_PROP_OR(n, cursor_pos, 0),                                            \
        .cursor_click_pos = DT_INST_PROP_OR(n, cursor_click_pos, 0),                                \
        .password_mode = DT_INST_PROP_OR(n, password_mode, 0),                                      \
        .password_bullet = DT_INST_PROP_OR(n, password_bullet, NULL),                               \
        .one_line = DT_INST_PROP_OR(n, one_line, 0),                                                \
        .accepted_chars = DT_INST_PROP_OR(n, accepted_chars, NULL),                                 \
        .has_max_length = DT_INST_NODE_HAS_PROP(n, max_length),                                     \
        .max_length = DT_INST_PROP_OR(n, max_length, 0),                                            \
        .text_selection = DT_INST_PROP_OR(n, text_selection, 0),                                    \
        .has_password_show_time_ms = DT_INST_NODE_HAS_PROP(n, password_show_time_ms),               \
        .password_show_time_ms = DT_INST_PROP_OR(n, password_show_time_ms, 0),                      \
        .has_text_align = DT_INST_NODE_HAS_PROP(n, text_align),                                     \
        .text_align = DT_INST_ENUM_IDX_OR(n, text_align, 3),                                        \
    };                                                                                              \
    static struct dt_lvgl_textarea_data dt_lvgl_textarea_data_##n;                                  \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_textarea_data_##n,                  \
                                 &dt_lvgl_textarea_config_##n, &dt_lvgl_textarea_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_TEXTAREA_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
