#define DT_DRV_COMPAT dt_lvgl_style

#include <stdbool.h>
#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/init.h>
#include <zephyr/sys/util_macro.h>

#include <init_priorities.h>
#include <style.h>

struct dt_lvgl_style_config {
    bool has_text_color_hex;
    uint32_t text_color_hex;
    bool has_text_opa;
    uint8_t text_opa;
    bool has_text_align;
    uint8_t text_align;
    bool has_text_letter_space;
    int32_t text_letter_space;
    bool has_text_line_space;
    int32_t text_line_space;
    bool has_text_font;
    const lv_font_t *text_font;

    bool has_bg_color_hex;
    uint32_t bg_color_hex;
    bool has_bg_opa;
    uint8_t bg_opa;
    bool has_bg_grad_color_hex;
    uint32_t bg_grad_color_hex;
    bool has_bg_grad_opa;
    uint8_t bg_grad_opa;
    bool has_bg_grad_dir;
    uint8_t bg_grad_dir;
    bool has_bg_main_stop;
    int32_t bg_main_stop;
    bool has_bg_grad_stop;
    int32_t bg_grad_stop;

    bool has_border_color_hex;
    uint32_t border_color_hex;
    bool has_border_opa;
    uint8_t border_opa;
    bool has_border_width;
    int32_t border_width;

    bool has_outline_color_hex;
    uint32_t outline_color_hex;
    bool has_outline_opa;
    uint8_t outline_opa;
    bool has_outline_width;
    int32_t outline_width;
    bool has_outline_pad;
    int32_t outline_pad;

    bool has_shadow_color_hex;
    uint32_t shadow_color_hex;
    bool has_shadow_opa;
    uint8_t shadow_opa;
    bool has_shadow_width;
    int32_t shadow_width;
    bool has_shadow_offset_x;
    int32_t shadow_offset_x;
    bool has_shadow_offset_y;
    int32_t shadow_offset_y;
    bool has_shadow_spread;
    int32_t shadow_spread;

    bool has_image_opa;
    uint8_t image_opa;
    bool has_image_recolor_hex;
    uint32_t image_recolor_hex;
    bool has_image_recolor_opa;
    uint8_t image_recolor_opa;

    bool has_line_color_hex;
    uint32_t line_color_hex;
    bool has_line_opa;
    uint8_t line_opa;
    bool has_line_width;
    int32_t line_width;
    bool has_line_dash_width;
    int32_t line_dash_width;
    bool has_line_dash_gap;
    int32_t line_dash_gap;
    bool has_line_rounded;

    bool has_arc_color_hex;
    uint32_t arc_color_hex;
    bool has_arc_opa;
    uint8_t arc_opa;
    bool has_arc_width;
    int32_t arc_width;
    bool has_arc_rounded;

    bool has_radius;
    int32_t radius;
    bool has_pad_top;
    int32_t pad_top;
    bool has_pad_bottom;
    int32_t pad_bottom;
    bool has_pad_left;
    int32_t pad_left;
    bool has_pad_right;
    int32_t pad_right;
    bool has_pad_row;
    int32_t pad_row;
    bool has_pad_column;
    int32_t pad_column;

    bool has_width;
    int32_t width;
    bool has_height;
    int32_t height;
    bool has_min_width;
    int32_t min_width;
    bool has_min_height;
    int32_t min_height;
    bool has_max_width;
    int32_t max_width;
    bool has_max_height;
    int32_t max_height;

    bool has_translate_x;
    int32_t translate_x;
    bool has_translate_y;
    int32_t translate_y;
    bool has_translate_radial;
    int32_t translate_radial;
    bool has_transform_width;
    int32_t transform_width;
    bool has_transform_height;
    int32_t transform_height;
    bool has_transform_scale_x;
    int32_t transform_scale_x;
    bool has_transform_scale_y;
    int32_t transform_scale_y;
    bool has_transform_rotation;
    int32_t transform_rotation;
    bool has_transform_pivot_x;
    int32_t transform_pivot_x;
    bool has_transform_pivot_y;
    int32_t transform_pivot_y;
    bool has_transform_skew_x;
    int32_t transform_skew_x;
    bool has_transform_skew_y;
    int32_t transform_skew_y;

    bool has_blend_mode;
    uint8_t blend_mode;

    bool has_opa;
    uint8_t opa;
};

struct dt_lvgl_style_data {
    lv_style_t style;
    uint8_t initialized;
};

static lv_text_align_t text_align_from_idx(uint8_t idx)
{
    switch (idx) {
    case 1:
        return LV_TEXT_ALIGN_LEFT;
    case 2:
        return LV_TEXT_ALIGN_CENTER;
    case 3:
        return LV_TEXT_ALIGN_RIGHT;
    case 0:
    default:
        return LV_TEXT_ALIGN_AUTO;
    }
}

static lv_grad_dir_t bg_grad_dir_from_idx(uint8_t idx)
{
    switch (idx) {
    case 1:
        return LV_GRAD_DIR_VER;
    case 2:
        return LV_GRAD_DIR_HOR;
    case 0:
    default:
        return LV_GRAD_DIR_NONE;
    }
}

static lv_blend_mode_t blend_mode_from_idx(uint8_t idx)
{
    switch (idx) {
    case 1:
        return LV_BLEND_MODE_ADDITIVE;
    case 2:
        return LV_BLEND_MODE_SUBTRACTIVE;
    case 3:
        return LV_BLEND_MODE_MULTIPLY;
    case 0:
    default:
        return LV_BLEND_MODE_NORMAL;
    }
}

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

static int dt_lvgl_style_init(const struct device *dev)
{
    struct dt_lvgl_style_data *data = (struct dt_lvgl_style_data *)dev->data;

    data->initialized = 0;
    return 0;
}

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */

const lv_style_t *dt_lvgl_style_get(const struct device *dev)
{
    if (dev == NULL) {
        return NULL;
    }

    const struct dt_lvgl_style_config *cfg = (const struct dt_lvgl_style_config *)dev->config;
    struct dt_lvgl_style_data *data = (struct dt_lvgl_style_data *)dev->data;

    if (!data->initialized) {
        lv_style_init(&data->style);

        if (cfg->has_text_color_hex) {
            lv_style_set_text_color(&data->style, lv_color_hex(cfg->text_color_hex));
        }
        if (cfg->has_text_opa) {
            lv_style_set_text_opa(&data->style, cfg->text_opa);
        }
        if (cfg->has_text_align) {
            lv_style_set_text_align(&data->style, text_align_from_idx(cfg->text_align));
        }
        if (cfg->has_text_letter_space) {
            lv_style_set_text_letter_space(&data->style, cfg->text_letter_space);
        }
        if (cfg->has_text_line_space) {
            lv_style_set_text_line_space(&data->style, cfg->text_line_space);
        }
        if (cfg->has_text_font) {
            lv_style_set_text_font(&data->style, cfg->text_font);
        }

        if (cfg->has_bg_color_hex) {
            lv_style_set_bg_color(&data->style, lv_color_hex(cfg->bg_color_hex));
        }
        if (cfg->has_bg_opa) {
            lv_style_set_bg_opa(&data->style, cfg->bg_opa);
        }
        if (cfg->has_bg_grad_color_hex) {
            lv_style_set_bg_grad_color(&data->style, lv_color_hex(cfg->bg_grad_color_hex));
        }
        if (cfg->has_bg_grad_opa) {
            lv_style_set_bg_grad_opa(&data->style, cfg->bg_grad_opa);
        }
        if (cfg->has_bg_grad_dir) {
            lv_style_set_bg_grad_dir(&data->style, bg_grad_dir_from_idx(cfg->bg_grad_dir));
        }
        if (cfg->has_bg_main_stop) {
            lv_style_set_bg_main_stop(&data->style, cfg->bg_main_stop);
        }
        if (cfg->has_bg_grad_stop) {
            lv_style_set_bg_grad_stop(&data->style, cfg->bg_grad_stop);
        }

        if (cfg->has_border_color_hex) {
            lv_style_set_border_color(&data->style, lv_color_hex(cfg->border_color_hex));
        }
        if (cfg->has_border_opa) {
            lv_style_set_border_opa(&data->style, cfg->border_opa);
        }
        if (cfg->has_border_width) {
            lv_style_set_border_width(&data->style, cfg->border_width);
        }

        if (cfg->has_outline_color_hex) {
            lv_style_set_outline_color(&data->style, lv_color_hex(cfg->outline_color_hex));
        }
        if (cfg->has_outline_opa) {
            lv_style_set_outline_opa(&data->style, cfg->outline_opa);
        }
        if (cfg->has_outline_width) {
            lv_style_set_outline_width(&data->style, cfg->outline_width);
        }
        if (cfg->has_outline_pad) {
            lv_style_set_outline_pad(&data->style, cfg->outline_pad);
        }

        if (cfg->has_shadow_color_hex) {
            lv_style_set_shadow_color(&data->style, lv_color_hex(cfg->shadow_color_hex));
        }
        if (cfg->has_shadow_opa) {
            lv_style_set_shadow_opa(&data->style, cfg->shadow_opa);
        }
        if (cfg->has_shadow_width) {
            lv_style_set_shadow_width(&data->style, cfg->shadow_width);
        }
        if (cfg->has_shadow_offset_x) {
            lv_style_set_shadow_offset_x(&data->style, cfg->shadow_offset_x);
        }
        if (cfg->has_shadow_offset_y) {
            lv_style_set_shadow_offset_y(&data->style, cfg->shadow_offset_y);
        }
        if (cfg->has_shadow_spread) {
            lv_style_set_shadow_spread(&data->style, cfg->shadow_spread);
        }

        if (cfg->has_image_opa) {
            lv_style_set_image_opa(&data->style, cfg->image_opa);
        }
        if (cfg->has_image_recolor_hex) {
            lv_style_set_image_recolor(&data->style, lv_color_hex(cfg->image_recolor_hex));
        }
        if (cfg->has_image_recolor_opa) {
            lv_style_set_image_recolor_opa(&data->style, cfg->image_recolor_opa);
        }

        if (cfg->has_line_color_hex) {
            lv_style_set_line_color(&data->style, lv_color_hex(cfg->line_color_hex));
        }
        if (cfg->has_line_opa) {
            lv_style_set_line_opa(&data->style, cfg->line_opa);
        }
        if (cfg->has_line_width) {
            lv_style_set_line_width(&data->style, cfg->line_width);
        }
        if (cfg->has_line_dash_width) {
            lv_style_set_line_dash_width(&data->style, cfg->line_dash_width);
        }
        if (cfg->has_line_dash_gap) {
            lv_style_set_line_dash_gap(&data->style, cfg->line_dash_gap);
        }
        if (cfg->has_line_rounded) {
            lv_style_set_line_rounded(&data->style, true);
        }

        if (cfg->has_arc_color_hex) {
            lv_style_set_arc_color(&data->style, lv_color_hex(cfg->arc_color_hex));
        }
        if (cfg->has_arc_opa) {
            lv_style_set_arc_opa(&data->style, cfg->arc_opa);
        }
        if (cfg->has_arc_width) {
            lv_style_set_arc_width(&data->style, cfg->arc_width);
        }
        if (cfg->has_arc_rounded) {
            lv_style_set_arc_rounded(&data->style, true);
        }

        if (cfg->has_radius) {
            lv_style_set_radius(&data->style, cfg->radius);
        }
        if (cfg->has_pad_top) {
            lv_style_set_pad_top(&data->style, cfg->pad_top);
        }
        if (cfg->has_pad_bottom) {
            lv_style_set_pad_bottom(&data->style, cfg->pad_bottom);
        }
        if (cfg->has_pad_left) {
            lv_style_set_pad_left(&data->style, cfg->pad_left);
        }
        if (cfg->has_pad_right) {
            lv_style_set_pad_right(&data->style, cfg->pad_right);
        }
        if (cfg->has_pad_row) {
            lv_style_set_pad_row(&data->style, cfg->pad_row);
        }
        if (cfg->has_pad_column) {
            lv_style_set_pad_column(&data->style, cfg->pad_column);
        }

        if (cfg->has_width) {
            lv_style_set_width(&data->style, cfg->width);
        }
        if (cfg->has_height) {
            lv_style_set_height(&data->style, cfg->height);
        }
        if (cfg->has_min_width) {
            lv_style_set_min_width(&data->style, cfg->min_width);
        }
        if (cfg->has_min_height) {
            lv_style_set_min_height(&data->style, cfg->min_height);
        }
        if (cfg->has_max_width) {
            lv_style_set_max_width(&data->style, cfg->max_width);
        }
        if (cfg->has_max_height) {
            lv_style_set_max_height(&data->style, cfg->max_height);
        }

        if (cfg->has_translate_x) {
            lv_style_set_translate_x(&data->style, cfg->translate_x);
        }
        if (cfg->has_translate_y) {
            lv_style_set_translate_y(&data->style, cfg->translate_y);
        }
        if (cfg->has_translate_radial) {
            lv_style_set_translate_radial(&data->style, cfg->translate_radial);
        }
        if (cfg->has_transform_width) {
            lv_style_set_transform_width(&data->style, cfg->transform_width);
        }
        if (cfg->has_transform_height) {
            lv_style_set_transform_height(&data->style, cfg->transform_height);
        }
        if (cfg->has_transform_scale_x) {
            lv_style_set_transform_scale_x(&data->style, cfg->transform_scale_x);
        }
        if (cfg->has_transform_scale_y) {
            lv_style_set_transform_scale_y(&data->style, cfg->transform_scale_y);
        }
        if (cfg->has_transform_rotation) {
            lv_style_set_transform_rotation(&data->style, cfg->transform_rotation);
        }
        if (cfg->has_transform_pivot_x) {
            lv_style_set_transform_pivot_x(&data->style, cfg->transform_pivot_x);
        }
        if (cfg->has_transform_pivot_y) {
            lv_style_set_transform_pivot_y(&data->style, cfg->transform_pivot_y);
        }
        if (cfg->has_transform_skew_x) {
            lv_style_set_transform_skew_x(&data->style, cfg->transform_skew_x);
        }
        if (cfg->has_transform_skew_y) {
            lv_style_set_transform_skew_y(&data->style, cfg->transform_skew_y);
        }

        if (cfg->has_blend_mode) {
            lv_style_set_blend_mode(&data->style, blend_mode_from_idx(cfg->blend_mode));
        }

        if (cfg->has_opa) {
            lv_style_set_opa(&data->style, cfg->opa);
        }

        data->initialized = 1;
    }

    return &data->style;
}

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define STYLE_HAS(n, prop) DT_NODE_HAS_PROP(DT_DRV_INST(n), prop)
#define STYLE_PROP(n, prop, default_value) DT_INST_PROP_OR(n, prop, default_value)
#define STYLE_ENUM(n, prop, default_value) DT_INST_ENUM_IDX_OR(n, prop, default_value)
#define STYLE_FONT_NODE(n) DT_PHANDLE(DT_DRV_INST(n), text_font)
#define STYLE_FONT_SYMBOL(n) DT_STRING_TOKEN(STYLE_FONT_NODE(n), c_symbol)
#define DT_LVGL_STYLE_FONT_EXTERN(n)                                                               \
    COND_CODE_1(STYLE_HAS(n, text_font), (extern const lv_font_t STYLE_FONT_SYMBOL(n);), ())

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_STYLE_FONT_EXTERN)

#define STYLE_ASSERT_RANGE(n, prop, min_value, max_value)                                           \
    BUILD_ASSERT(!STYLE_HAS(n, prop) ||                                                            \
                 (STYLE_PROP(n, prop, min_value) >= (min_value) &&                                 \
                  STYLE_PROP(n, prop, max_value) <= (max_value)),                                  \
                 "dt-lvgl style " #prop " must be in range " #min_value ".." #max_value)

#define STYLE_ASSERT_OPA(n, prop) STYLE_ASSERT_RANGE(n, prop, 0, 255)
#define STYLE_ASSERT_COLOR(n, prop) STYLE_ASSERT_RANGE(n, prop, 0, 0xffffff)

#define DT_LVGL_STYLE_VALIDATE(n)                                                                  \
    STYLE_ASSERT_COLOR(n, text_color_hex);                                                         \
    STYLE_ASSERT_OPA(n, text_opa);                                                                 \
    STYLE_ASSERT_COLOR(n, bg_color_hex);                                                           \
    STYLE_ASSERT_OPA(n, bg_opa);                                                                   \
    STYLE_ASSERT_COLOR(n, bg_grad_color_hex);                                                      \
    STYLE_ASSERT_OPA(n, bg_grad_opa);                                                              \
    STYLE_ASSERT_RANGE(n, bg_main_stop, 0, 255);                                                   \
    STYLE_ASSERT_RANGE(n, bg_grad_stop, 0, 255);                                                   \
    STYLE_ASSERT_COLOR(n, border_color_hex);                                                       \
    STYLE_ASSERT_OPA(n, border_opa);                                                               \
    STYLE_ASSERT_COLOR(n, outline_color_hex);                                                      \
    STYLE_ASSERT_OPA(n, outline_opa);                                                              \
    STYLE_ASSERT_COLOR(n, shadow_color_hex);                                                       \
    STYLE_ASSERT_OPA(n, shadow_opa);                                                               \
    STYLE_ASSERT_OPA(n, image_opa);                                                                \
    STYLE_ASSERT_COLOR(n, image_recolor_hex);                                                      \
    STYLE_ASSERT_OPA(n, image_recolor_opa);                                                        \
    STYLE_ASSERT_COLOR(n, line_color_hex);                                                         \
    STYLE_ASSERT_OPA(n, line_opa);                                                                 \
    STYLE_ASSERT_COLOR(n, arc_color_hex);                                                          \
    STYLE_ASSERT_OPA(n, arc_opa);                                                                  \
    STYLE_ASSERT_OPA(n, opa)

#define DT_LVGL_STYLE_CFG_DEFINE(n)                                                                 \
    DT_LVGL_STYLE_VALIDATE(n);                                                                      \
    static const struct dt_lvgl_style_config dt_lvgl_style_config_##n = {                           \
        .has_text_color_hex = STYLE_HAS(n, text_color_hex),                                         \
        .text_color_hex = STYLE_PROP(n, text_color_hex, 0),                                         \
        .has_text_opa = STYLE_HAS(n, text_opa),                                                     \
        .text_opa = STYLE_PROP(n, text_opa, 255),                                                   \
        .has_text_align = STYLE_HAS(n, text_align),                                                 \
        .text_align = STYLE_ENUM(n, text_align, 0),                                                 \
        .has_text_letter_space = STYLE_HAS(n, text_letter_space),                                   \
        .text_letter_space = STYLE_PROP(n, text_letter_space, 0),                                   \
        .has_text_line_space = STYLE_HAS(n, text_line_space),                                       \
        .text_line_space = STYLE_PROP(n, text_line_space, 0),                                       \
        .has_text_font = STYLE_HAS(n, text_font),                                                   \
        .text_font = COND_CODE_1(STYLE_HAS(n, text_font), (&STYLE_FONT_SYMBOL(n)), (NULL)),         \
        .has_bg_color_hex = STYLE_HAS(n, bg_color_hex),                                             \
        .bg_color_hex = STYLE_PROP(n, bg_color_hex, 0),                                             \
        .has_bg_opa = STYLE_HAS(n, bg_opa),                                                         \
        .bg_opa = STYLE_PROP(n, bg_opa, 255),                                                       \
        .has_bg_grad_color_hex = STYLE_HAS(n, bg_grad_color_hex),                                   \
        .bg_grad_color_hex = STYLE_PROP(n, bg_grad_color_hex, 0),                                   \
        .has_bg_grad_opa = STYLE_HAS(n, bg_grad_opa),                                               \
        .bg_grad_opa = STYLE_PROP(n, bg_grad_opa, 255),                                             \
        .has_bg_grad_dir = STYLE_HAS(n, bg_grad_dir),                                               \
        .bg_grad_dir = STYLE_ENUM(n, bg_grad_dir, 0),                                               \
        .has_bg_main_stop = STYLE_HAS(n, bg_main_stop),                                             \
        .bg_main_stop = STYLE_PROP(n, bg_main_stop, 0),                                             \
        .has_bg_grad_stop = STYLE_HAS(n, bg_grad_stop),                                             \
        .bg_grad_stop = STYLE_PROP(n, bg_grad_stop, 255),                                           \
        .has_border_color_hex = STYLE_HAS(n, border_color_hex),                                     \
        .border_color_hex = STYLE_PROP(n, border_color_hex, 0),                                     \
        .has_border_opa = STYLE_HAS(n, border_opa),                                                 \
        .border_opa = STYLE_PROP(n, border_opa, 255),                                               \
        .has_border_width = STYLE_HAS(n, border_width),                                             \
        .border_width = STYLE_PROP(n, border_width, 0),                                             \
        .has_outline_color_hex = STYLE_HAS(n, outline_color_hex),                                   \
        .outline_color_hex = STYLE_PROP(n, outline_color_hex, 0),                                   \
        .has_outline_opa = STYLE_HAS(n, outline_opa),                                               \
        .outline_opa = STYLE_PROP(n, outline_opa, 255),                                             \
        .has_outline_width = STYLE_HAS(n, outline_width),                                           \
        .outline_width = STYLE_PROP(n, outline_width, 0),                                           \
        .has_outline_pad = STYLE_HAS(n, outline_pad),                                               \
        .outline_pad = STYLE_PROP(n, outline_pad, 0),                                               \
        .has_shadow_color_hex = STYLE_HAS(n, shadow_color_hex),                                     \
        .shadow_color_hex = STYLE_PROP(n, shadow_color_hex, 0),                                     \
        .has_shadow_opa = STYLE_HAS(n, shadow_opa),                                                 \
        .shadow_opa = STYLE_PROP(n, shadow_opa, 255),                                               \
        .has_shadow_width = STYLE_HAS(n, shadow_width),                                             \
        .shadow_width = STYLE_PROP(n, shadow_width, 0),                                             \
        .has_shadow_offset_x = STYLE_HAS(n, shadow_offset_x),                                       \
        .shadow_offset_x = STYLE_PROP(n, shadow_offset_x, 0),                                       \
        .has_shadow_offset_y = STYLE_HAS(n, shadow_offset_y),                                       \
        .shadow_offset_y = STYLE_PROP(n, shadow_offset_y, 0),                                       \
        .has_shadow_spread = STYLE_HAS(n, shadow_spread),                                           \
        .shadow_spread = STYLE_PROP(n, shadow_spread, 0),                                           \
        .has_image_opa = STYLE_HAS(n, image_opa),                                                   \
        .image_opa = STYLE_PROP(n, image_opa, 255),                                                 \
        .has_image_recolor_hex = STYLE_HAS(n, image_recolor_hex),                                   \
        .image_recolor_hex = STYLE_PROP(n, image_recolor_hex, 0),                                   \
        .has_image_recolor_opa = STYLE_HAS(n, image_recolor_opa),                                   \
        .image_recolor_opa = STYLE_PROP(n, image_recolor_opa, 255),                                 \
        .has_line_color_hex = STYLE_HAS(n, line_color_hex),                                         \
        .line_color_hex = STYLE_PROP(n, line_color_hex, 0),                                         \
        .has_line_opa = STYLE_HAS(n, line_opa),                                                     \
        .line_opa = STYLE_PROP(n, line_opa, 255),                                                   \
        .has_line_width = STYLE_HAS(n, line_width),                                                 \
        .line_width = STYLE_PROP(n, line_width, 0),                                                 \
        .has_line_dash_width = STYLE_HAS(n, line_dash_width),                                       \
        .line_dash_width = STYLE_PROP(n, line_dash_width, 0),                                       \
        .has_line_dash_gap = STYLE_HAS(n, line_dash_gap),                                           \
        .line_dash_gap = STYLE_PROP(n, line_dash_gap, 0),                                           \
        .has_line_rounded = STYLE_HAS(n, line_rounded),                                             \
        .has_arc_color_hex = STYLE_HAS(n, arc_color_hex),                                           \
        .arc_color_hex = STYLE_PROP(n, arc_color_hex, 0),                                           \
        .has_arc_opa = STYLE_HAS(n, arc_opa),                                                       \
        .arc_opa = STYLE_PROP(n, arc_opa, 255),                                                     \
        .has_arc_width = STYLE_HAS(n, arc_width),                                                   \
        .arc_width = STYLE_PROP(n, arc_width, 0),                                                   \
        .has_arc_rounded = STYLE_HAS(n, arc_rounded),                                               \
        .has_radius = STYLE_HAS(n, radius),                                                         \
        .radius = STYLE_PROP(n, radius, 0),                                                         \
        .has_pad_top = STYLE_HAS(n, pad_top),                                                       \
        .pad_top = STYLE_PROP(n, pad_top, 0),                                                       \
        .has_pad_bottom = STYLE_HAS(n, pad_bottom),                                                 \
        .pad_bottom = STYLE_PROP(n, pad_bottom, 0),                                                 \
        .has_pad_left = STYLE_HAS(n, pad_left),                                                     \
        .pad_left = STYLE_PROP(n, pad_left, 0),                                                     \
        .has_pad_right = STYLE_HAS(n, pad_right),                                                   \
        .pad_right = STYLE_PROP(n, pad_right, 0),                                                   \
        .has_pad_row = STYLE_HAS(n, pad_row),                                                       \
        .pad_row = STYLE_PROP(n, pad_row, 0),                                                       \
        .has_pad_column = STYLE_HAS(n, pad_column),                                                 \
        .pad_column = STYLE_PROP(n, pad_column, 0),                                                 \
        .has_width = STYLE_HAS(n, width),                                                           \
        .width = STYLE_PROP(n, width, 0),                                                           \
        .has_height = STYLE_HAS(n, height),                                                         \
        .height = STYLE_PROP(n, height, 0),                                                         \
        .has_min_width = STYLE_HAS(n, min_width),                                                   \
        .min_width = STYLE_PROP(n, min_width, 0),                                                   \
        .has_min_height = STYLE_HAS(n, min_height),                                                 \
        .min_height = STYLE_PROP(n, min_height, 0),                                                 \
        .has_max_width = STYLE_HAS(n, max_width),                                                   \
        .max_width = STYLE_PROP(n, max_width, 0),                                                   \
        .has_max_height = STYLE_HAS(n, max_height),                                                 \
        .max_height = STYLE_PROP(n, max_height, 0),                                                 \
        .has_translate_x = STYLE_HAS(n, translate_x),                                               \
        .translate_x = STYLE_PROP(n, translate_x, 0),                                               \
        .has_translate_y = STYLE_HAS(n, translate_y),                                               \
        .translate_y = STYLE_PROP(n, translate_y, 0),                                               \
        .has_translate_radial = STYLE_HAS(n, translate_radial),                                     \
        .translate_radial = STYLE_PROP(n, translate_radial, 0),                                     \
        .has_transform_width = STYLE_HAS(n, transform_width),                                       \
        .transform_width = STYLE_PROP(n, transform_width, 0),                                       \
        .has_transform_height = STYLE_HAS(n, transform_height),                                     \
        .transform_height = STYLE_PROP(n, transform_height, 0),                                     \
        .has_transform_scale_x = STYLE_HAS(n, transform_scale_x),                                   \
        .transform_scale_x = STYLE_PROP(n, transform_scale_x, 256),                                 \
        .has_transform_scale_y = STYLE_HAS(n, transform_scale_y),                                   \
        .transform_scale_y = STYLE_PROP(n, transform_scale_y, 256),                                 \
        .has_transform_rotation = STYLE_HAS(n, transform_rotation),                                 \
        .transform_rotation = STYLE_PROP(n, transform_rotation, 0),                                 \
        .has_transform_pivot_x = STYLE_HAS(n, transform_pivot_x),                                   \
        .transform_pivot_x = STYLE_PROP(n, transform_pivot_x, 0),                                   \
        .has_transform_pivot_y = STYLE_HAS(n, transform_pivot_y),                                   \
        .transform_pivot_y = STYLE_PROP(n, transform_pivot_y, 0),                                   \
        .has_transform_skew_x = STYLE_HAS(n, transform_skew_x),                                     \
        .transform_skew_x = STYLE_PROP(n, transform_skew_x, 0),                                     \
        .has_transform_skew_y = STYLE_HAS(n, transform_skew_y),                                     \
        .transform_skew_y = STYLE_PROP(n, transform_skew_y, 0),                                     \
        .has_blend_mode = STYLE_HAS(n, blend_mode),                                                 \
        .blend_mode = STYLE_ENUM(n, blend_mode, 0),                                                 \
        .has_opa = STYLE_HAS(n, opa),                                                               \
        .opa = STYLE_PROP(n, opa, 255),                                                            \
    };

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_STYLE_CFG_DEFINE)

#define DT_LVGL_STYLE_DEVICE_DEFINE(n)                                                              \
    static struct dt_lvgl_style_data dt_lvgl_style_data_##n;                                        \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_style_init, NULL, &dt_lvgl_style_data_##n,                     \
                          &dt_lvgl_style_config_##n, POST_KERNEL, DT_LVGL_STYLE_INIT_PRIO, NULL);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_STYLE_DEVICE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
