#define DT_DRV_COMPAT dt_lvgl_imagebutton

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/util_macro.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_imagebutton_config {
    struct dt_lvgl_widget_config common;
    const void *src_release;
    const void *src_press;
    const void *src_disabled;
    const void *src_checked_release;
    const void *src_checked_press;
    const void *src_checked_disabled;
    const char *symbol_release;
    const char *symbol_press;
    const char *symbol_disabled;
    const char *symbol_checked_release;
    const char *symbol_checked_press;
    const char *symbol_checked_disabled;
    bool checkable;
    bool checked;
};

struct dt_lvgl_imagebutton_data {
    struct dt_lvgl_widget_data common;
    lv_obj_t *symbol_label;
};

static void imagebutton_set_mid_src(lv_obj_t *obj, lv_imagebutton_state_t state, const void *src)
{
    if (src != NULL) {
        lv_imagebutton_set_src(obj, state, NULL, src, NULL);
    }
}

static const char *imagebutton_symbol_for_state(const struct dt_lvgl_imagebutton_config *cfg,
                                                lv_state_t state)
{
    if (state & LV_STATE_DISABLED) {
        if ((state & LV_STATE_CHECKED) && cfg->symbol_checked_disabled != NULL) {
            return cfg->symbol_checked_disabled;
        }
        if (cfg->symbol_disabled != NULL) {
            return cfg->symbol_disabled;
        }
    }

    if (state & LV_STATE_CHECKED) {
        if ((state & LV_STATE_PRESSED) && cfg->symbol_checked_press != NULL) {
            return cfg->symbol_checked_press;
        }
        if (cfg->symbol_checked_release != NULL) {
            return cfg->symbol_checked_release;
        }
    }

    if ((state & LV_STATE_PRESSED) && cfg->symbol_press != NULL) {
        return cfg->symbol_press;
    }

    return cfg->symbol_release;
}

static void imagebutton_update_symbol(const struct device *dev)
{
    const struct dt_lvgl_imagebutton_config *cfg =
        (const struct dt_lvgl_imagebutton_config *)dev->config;
    struct dt_lvgl_imagebutton_data *data = (struct dt_lvgl_imagebutton_data *)dev->data;
    lv_obj_t *obj = dt_lvgl_widget_get_obj(dev);

    if (obj == NULL || data->symbol_label == NULL) {
        return;
    }

    const char *symbol = imagebutton_symbol_for_state(cfg, lv_obj_get_state(obj));
    if (symbol != NULL) {
        lv_label_set_text(data->symbol_label, symbol);
        lv_obj_center(data->symbol_label);
    }
}

static void imagebutton_symbol_event_cb(lv_event_t *event)
{
    const struct device *dev = (const struct device *)lv_event_get_user_data(event);

    imagebutton_update_symbol(dev);
}

static lv_obj_t *dt_lvgl_imagebutton_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_imagebutton_config *cfg =
        (const struct dt_lvgl_imagebutton_config *)dev->config;
    struct dt_lvgl_imagebutton_data *data = (struct dt_lvgl_imagebutton_data *)dev->data;

    lv_obj_t *obj = lv_imagebutton_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    imagebutton_set_mid_src(obj, LV_IMAGEBUTTON_STATE_RELEASED, cfg->src_release);
    imagebutton_set_mid_src(obj, LV_IMAGEBUTTON_STATE_PRESSED, cfg->src_press);
    imagebutton_set_mid_src(obj, LV_IMAGEBUTTON_STATE_DISABLED, cfg->src_disabled);
    imagebutton_set_mid_src(obj, LV_IMAGEBUTTON_STATE_CHECKED_RELEASED, cfg->src_checked_release);
    imagebutton_set_mid_src(obj, LV_IMAGEBUTTON_STATE_CHECKED_PRESSED, cfg->src_checked_press);
    imagebutton_set_mid_src(obj, LV_IMAGEBUTTON_STATE_CHECKED_DISABLED, cfg->src_checked_disabled);

    if (cfg->checkable) {
        lv_obj_add_flag(obj, LV_OBJ_FLAG_CHECKABLE);
    }
    if (cfg->checked) {
        lv_imagebutton_set_state(obj, LV_IMAGEBUTTON_STATE_CHECKED_RELEASED);
    }

    if (cfg->symbol_release != NULL) {
        lv_obj_set_size(obj, 36, 36);
        data->symbol_label = lv_label_create(obj);
        lv_obj_add_event_cb(obj, imagebutton_symbol_event_cb, LV_EVENT_ALL, (void *)dev);
        imagebutton_update_symbol(dev);
    }

    dt_lvgl_widget_apply_common(dev, obj);
    dt_lvgl_widget_create_children(dev, obj);
    imagebutton_update_symbol(dev);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_imagebutton_api = {
    .create = dt_lvgl_imagebutton_create,
};

#define DT_LVGL_IMAGEBUTTON_SOURCE_SYMBOL(n, prop)                                                  \
    DT_STRING_TOKEN(DT_INST_PHANDLE(n, prop), c_symbol)
#define DT_LVGL_IMAGEBUTTON_SOURCE_EXTERN(n, prop)                                                  \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, prop),                                                     \
                (extern const lv_image_dsc_t DT_LVGL_IMAGEBUTTON_SOURCE_SYMBOL(n, prop);), ())
#define DT_LVGL_IMAGEBUTTON_SOURCE(n, image_prop, string_prop)                                      \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, image_prop),                                               \
                (&DT_LVGL_IMAGEBUTTON_SOURCE_SYMBOL(n, image_prop)),                                \
                (DT_INST_PROP_OR(n, string_prop, NULL)))
#define DT_LVGL_IMAGEBUTTON_ASSERT_SOURCE_PAIR(n, image_prop, string_prop)                          \
    BUILD_ASSERT(DT_INST_NODE_HAS_PROP(n, image_prop) + DT_INST_NODE_HAS_PROP(n, string_prop) <= 1, \
                 "dt-lvgl imagebutton state source accepts either image phandle or string source, " \
                 "not both")
#define DT_LVGL_IMAGEBUTTON_SOURCE_EXTERNS(n)                                                       \
    DT_LVGL_IMAGEBUTTON_SOURCE_EXTERN(n, src_release_image)                                         \
    DT_LVGL_IMAGEBUTTON_SOURCE_EXTERN(n, src_press_image)                                           \
    DT_LVGL_IMAGEBUTTON_SOURCE_EXTERN(n, src_disabled_image)                                        \
    DT_LVGL_IMAGEBUTTON_SOURCE_EXTERN(n, src_checked_release_image)                                 \
    DT_LVGL_IMAGEBUTTON_SOURCE_EXTERN(n, src_checked_press_image)                                   \
    DT_LVGL_IMAGEBUTTON_SOURCE_EXTERN(n, src_checked_disabled_image)

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_IMAGEBUTTON_SOURCE_EXTERNS)

#define DT_LVGL_IMAGEBUTTON_DEFINE(n)                                                               \
    BUILD_ASSERT(DT_INST_NODE_HAS_PROP(n, src_release) ||                                           \
                     DT_INST_NODE_HAS_PROP(n, src_release_image) ||                                 \
                 DT_INST_NODE_HAS_PROP(n, symbol_release),                                          \
                 "dt-lvgl imagebutton requires src-release, src-release-image, or symbol-release"); \
    DT_LVGL_IMAGEBUTTON_ASSERT_SOURCE_PAIR(n, src_release_image, src_release);                      \
    DT_LVGL_IMAGEBUTTON_ASSERT_SOURCE_PAIR(n, src_press_image, src_press);                          \
    DT_LVGL_IMAGEBUTTON_ASSERT_SOURCE_PAIR(n, src_disabled_image, src_disabled);                    \
    DT_LVGL_IMAGEBUTTON_ASSERT_SOURCE_PAIR(n, src_checked_release_image, src_checked_release);      \
    DT_LVGL_IMAGEBUTTON_ASSERT_SOURCE_PAIR(n, src_checked_press_image, src_checked_press);          \
    DT_LVGL_IMAGEBUTTON_ASSERT_SOURCE_PAIR(n, src_checked_disabled_image, src_checked_disabled);    \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_imagebutton_config dt_lvgl_imagebutton_config_##n = {               \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .src_release = DT_LVGL_IMAGEBUTTON_SOURCE(n, src_release_image, src_release),               \
        .src_press = DT_LVGL_IMAGEBUTTON_SOURCE(n, src_press_image, src_press),                     \
        .src_disabled = DT_LVGL_IMAGEBUTTON_SOURCE(n, src_disabled_image, src_disabled),            \
        .src_checked_release = DT_LVGL_IMAGEBUTTON_SOURCE(n, src_checked_release_image,             \
                                                          src_checked_release),                     \
        .src_checked_press = DT_LVGL_IMAGEBUTTON_SOURCE(n, src_checked_press_image,                 \
                                                        src_checked_press),                         \
        .src_checked_disabled = DT_LVGL_IMAGEBUTTON_SOURCE(n, src_checked_disabled_image,           \
                                                           src_checked_disabled),                   \
        .symbol_release = DT_INST_PROP_OR(n, symbol_release, NULL),                                 \
        .symbol_press = DT_INST_PROP_OR(n, symbol_press, NULL),                                     \
        .symbol_disabled = DT_INST_PROP_OR(n, symbol_disabled, NULL),                               \
        .symbol_checked_release = DT_INST_PROP_OR(n, symbol_checked_release, NULL),                 \
        .symbol_checked_press = DT_INST_PROP_OR(n, symbol_checked_press, NULL),                     \
        .symbol_checked_disabled = DT_INST_PROP_OR(n, symbol_checked_disabled, NULL),               \
        .checkable = DT_INST_PROP_OR(n, checkable, 0),                                              \
        .checked = DT_INST_PROP_OR(n, checked, 0),                                                  \
    };                                                                                              \
    static struct dt_lvgl_imagebutton_data dt_lvgl_imagebutton_data_##n;                            \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_imagebutton_data_##n,               \
                                 &dt_lvgl_imagebutton_config_##n, &dt_lvgl_imagebutton_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_IMAGEBUTTON_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
