#define DT_DRV_COMPAT dt_lvgl_scale

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_scale_config {
    struct dt_lvgl_widget_config common;
    uint8_t mode;
    int32_t min;
    int32_t max;
    uint32_t total_tick_count;
    uint32_t major_tick_every;
    bool label_show;
    bool label_hide;
    bool has_angle_range;
    uint32_t angle_range;
    bool has_rotation;
    int32_t rotation;
    const char **label_texts;
    bool post_draw;
    bool draw_ticks_on_top;
};

struct dt_lvgl_scale_data {
    struct dt_lvgl_widget_data common;
};

static lv_scale_mode_t scale_mode_from_idx(uint8_t idx)
{
    static const lv_scale_mode_t values[] = {
        LV_SCALE_MODE_HORIZONTAL_TOP,
        LV_SCALE_MODE_HORIZONTAL_BOTTOM,
        LV_SCALE_MODE_VERTICAL_LEFT,
        LV_SCALE_MODE_VERTICAL_RIGHT,
        LV_SCALE_MODE_ROUND_INNER,
        LV_SCALE_MODE_ROUND_OUTER,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_SCALE_MODE_HORIZONTAL_BOTTOM;
}

static lv_obj_t *dt_lvgl_scale_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_scale_config *cfg = (const struct dt_lvgl_scale_config *)dev->config;

    lv_obj_t *obj = lv_scale_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_scale_set_mode(obj, scale_mode_from_idx(cfg->mode));
    lv_scale_set_range(obj, cfg->min, cfg->max);
    lv_scale_set_total_tick_count(obj, cfg->total_tick_count);
    lv_scale_set_major_tick_every(obj, cfg->major_tick_every);
    if (cfg->label_hide) {
        lv_scale_set_label_show(obj, false);
    } else if (cfg->label_show) {
        lv_scale_set_label_show(obj, true);
    }
    if (cfg->has_angle_range) {
        lv_scale_set_angle_range(obj, cfg->angle_range);
    }
    if (cfg->has_rotation) {
        lv_scale_set_rotation(obj, cfg->rotation);
    }
    if (cfg->label_texts != NULL) {
        lv_scale_set_text_src(obj, cfg->label_texts);
    }
    lv_scale_set_post_draw(obj, cfg->post_draw);
    lv_scale_set_draw_ticks_on_top(obj, cfg->draw_ticks_on_top);

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_scale_api = {
    .create = dt_lvgl_scale_create,
};

#define DT_LVGL_SCALE_LABEL_TEXTS_NAME(n) UTIL_CAT(dt_lvgl_scale_label_texts_, n)

#define DT_LVGL_SCALE_LABEL_TEXT(idx, n) DT_INST_PROP_BY_IDX(n, label_texts, idx)

#define DT_LVGL_SCALE_LABEL_TEXTS_DEFINE(n)                                                        \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, label_texts),                                             \
        (static const char *DT_LVGL_SCALE_LABEL_TEXTS_NAME(n)[] = {                                \
            LISTIFY(DT_INST_PROP_LEN(n, label_texts), DT_LVGL_SCALE_LABEL_TEXT, (,), n), NULL};),  \
        ())

#define DT_LVGL_SCALE_LABEL_TEXTS_PTR(n)                                                           \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, label_texts),                                             \
        (DT_LVGL_SCALE_LABEL_TEXTS_NAME(n)),                                                       \
        (NULL))

#define DT_LVGL_SCALE_VALIDATE(n)                                                                  \
    BUILD_ASSERT(DT_INST_PROP_OR(n, min, 0) <= DT_INST_PROP_OR(n, max, 100),                       \
                 "dt-lvgl scale min must be less than or equal to max");                          \
    BUILD_ASSERT(DT_INST_PROP_OR(n, total_tick_count, 11) > 0,                                     \
                 "dt-lvgl scale total-tick-count must be greater than zero");                     \
    BUILD_ASSERT(DT_INST_PROP_OR(n, major_tick_every, 5) > 0,                                      \
                 "dt-lvgl scale major-tick-every must be greater than zero");                     \
    BUILD_ASSERT(!(DT_INST_PROP_OR(n, label_show, 0) && DT_INST_PROP_OR(n, label_hide, 0)),        \
                 "dt-lvgl scale cannot set both label-show and label-hide")

#define DT_LVGL_SCALE_DEFINE(n)                                                                    \
    DT_LVGL_SCALE_VALIDATE(n);                                                                     \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    DT_LVGL_SCALE_LABEL_TEXTS_DEFINE(n)                                                            \
    static const struct dt_lvgl_scale_config dt_lvgl_scale_config_##n = {                          \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .mode = DT_INST_ENUM_IDX_OR(n, mode, 1),                                                    \
        .min = DT_INST_PROP_OR(n, min, 0),                                                          \
        .max = DT_INST_PROP_OR(n, max, 100),                                                        \
        .total_tick_count = DT_INST_PROP_OR(n, total_tick_count, 11),                               \
        .major_tick_every = DT_INST_PROP_OR(n, major_tick_every, 5),                                \
        .label_show = DT_INST_PROP_OR(n, label_show, 0),                                            \
        .label_hide = DT_INST_PROP_OR(n, label_hide, 0),                                            \
        .has_angle_range = DT_INST_NODE_HAS_PROP(n, angle_range),                                   \
        .angle_range = DT_INST_PROP_OR(n, angle_range, 0),                                          \
        .has_rotation = DT_INST_NODE_HAS_PROP(n, rotation),                                         \
        .rotation = DT_INST_PROP_OR(n, rotation, 0),                                                \
        .label_texts = DT_LVGL_SCALE_LABEL_TEXTS_PTR(n),                                            \
        .post_draw = DT_INST_PROP_OR(n, post_draw, 0),                                              \
        .draw_ticks_on_top = DT_INST_PROP_OR(n, draw_ticks_on_top, 0),                              \
    };                                                                                              \
    static struct dt_lvgl_scale_data dt_lvgl_scale_data_##n;                                        \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_scale_data_##n,                    \
                                 &dt_lvgl_scale_config_##n, &dt_lvgl_scale_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_SCALE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
