#define DT_DRV_COMPAT dt_lvgl_keyboard

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

LOG_MODULE_REGISTER(dt_lvgl_keyboard, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_keyboard_config {
    struct dt_lvgl_widget_config common;
    const struct device *textarea;
    uint8_t mode;
    bool popovers;
};

struct dt_lvgl_keyboard_data {
    struct dt_lvgl_widget_data common;
};

static lv_keyboard_mode_t keyboard_mode_from_idx(uint8_t idx)
{
    static const lv_keyboard_mode_t values[] = {
        LV_KEYBOARD_MODE_TEXT_LOWER,
        LV_KEYBOARD_MODE_TEXT_UPPER,
        LV_KEYBOARD_MODE_SPECIAL,
        LV_KEYBOARD_MODE_NUMBER,
        LV_KEYBOARD_MODE_USER_1,
        LV_KEYBOARD_MODE_USER_2,
        LV_KEYBOARD_MODE_USER_3,
        LV_KEYBOARD_MODE_USER_4,
    };

    return idx < ARRAY_SIZE(values) ? values[idx] : LV_KEYBOARD_MODE_TEXT_LOWER;
}

static lv_obj_t *dt_lvgl_keyboard_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_keyboard_config *cfg =
        (const struct dt_lvgl_keyboard_config *)dev->config;

    lv_obj_t *obj = lv_keyboard_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_keyboard_set_mode(obj, keyboard_mode_from_idx(cfg->mode));
    lv_keyboard_set_popovers(obj, cfg->popovers);

    if (cfg->textarea != NULL) {
        lv_obj_t *textarea = dt_lvgl_widget_get_obj(cfg->textarea);
        if (textarea != NULL) {
            lv_keyboard_set_textarea(obj, textarea);
        } else {
            LOG_WRN("Keyboard %s target textarea %s has not been created yet", dev->name,
                    cfg->textarea->name);
        }
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_keyboard_api = {
    .create = dt_lvgl_keyboard_create,
};

#define DT_LVGL_KEYBOARD_TEXTAREA_PTR(n)                                                           \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, textarea),                                                \
        (DEVICE_DT_GET(DT_INST_PHANDLE(n, textarea))),                                             \
        (NULL))

#define DT_LVGL_KEYBOARD_DEFINE(n)                                                                 \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_keyboard_config dt_lvgl_keyboard_config_##n = {                    \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .textarea = DT_LVGL_KEYBOARD_TEXTAREA_PTR(n),                                               \
        .mode = DT_INST_ENUM_IDX_OR(n, mode, 0),                                                    \
        .popovers = DT_INST_PROP_OR(n, popovers, 0),                                                \
    };                                                                                              \
    static struct dt_lvgl_keyboard_data dt_lvgl_keyboard_data_##n;                                  \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_keyboard_data_##n,                  \
                                 &dt_lvgl_keyboard_config_##n, &dt_lvgl_keyboard_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_KEYBOARD_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
