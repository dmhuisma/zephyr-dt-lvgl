#define DT_DRV_COMPAT zmk_behavior_dt_lvgl_widget

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include <dt_lvgl.h>
#include <init_priorities.h>

LOG_MODULE_REGISTER(dt_lvgl_zmk_behavior_widget, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

enum dt_lvgl_zmk_widget_operation {
    DT_LVGL_ZMK_WIDGET_SET_TEXT,
    DT_LVGL_ZMK_WIDGET_SET_CHECKED,
    DT_LVGL_ZMK_WIDGET_CLEAR_CHECKED,
    DT_LVGL_ZMK_WIDGET_TOGGLE_CHECKED,
    DT_LVGL_ZMK_WIDGET_SET_VALUE,
    DT_LVGL_ZMK_WIDGET_ADJUST_VALUE,
    DT_LVGL_ZMK_WIDGET_SET_SELECTED,
    DT_LVGL_ZMK_WIDGET_NEXT_SELECTED,
    DT_LVGL_ZMK_WIDGET_PREVIOUS_SELECTED,
    DT_LVGL_ZMK_WIDGET_HIDE,
    DT_LVGL_ZMK_WIDGET_SHOW,
    DT_LVGL_ZMK_WIDGET_TOGGLE_HIDDEN,
    DT_LVGL_ZMK_WIDGET_DISABLE,
    DT_LVGL_ZMK_WIDGET_ENABLE,
    DT_LVGL_ZMK_WIDGET_TOGGLE_DISABLED,
    DT_LVGL_ZMK_WIDGET_SET_IMAGE_SRC_SYMBOL,
};

struct dt_lvgl_zmk_behavior_widget_config {
    const struct device *target;
    enum dt_lvgl_zmk_widget_operation operation;
    const char *text;
    int32_t value;
    int32_t delta;
    bool no_clamp;
    uint32_t selected;
    bool wrap;
    bool anim;
    const char *src_symbol;
};

static int invoke_widget_operation(const struct device *dev)
{
    const struct dt_lvgl_zmk_behavior_widget_config *cfg =
        (const struct dt_lvgl_zmk_behavior_widget_config *)dev->config;

    switch (cfg->operation) {
    case DT_LVGL_ZMK_WIDGET_SET_TEXT:
        return dt_lvgl_widget_set_text_async(cfg->target, cfg->text);
    case DT_LVGL_ZMK_WIDGET_SET_CHECKED:
        return dt_lvgl_widget_set_checked_async(cfg->target, true);
    case DT_LVGL_ZMK_WIDGET_CLEAR_CHECKED:
        return dt_lvgl_widget_set_checked_async(cfg->target, false);
    case DT_LVGL_ZMK_WIDGET_TOGGLE_CHECKED:
        return dt_lvgl_widget_toggle_checked_async(cfg->target);
    case DT_LVGL_ZMK_WIDGET_SET_VALUE:
        return dt_lvgl_widget_set_value_async(cfg->target, cfg->value, cfg->anim);
    case DT_LVGL_ZMK_WIDGET_ADJUST_VALUE:
        return dt_lvgl_widget_adjust_value_async(cfg->target, cfg->delta, cfg->no_clamp,
                                                 cfg->anim);
    case DT_LVGL_ZMK_WIDGET_SET_SELECTED:
        return dt_lvgl_widget_set_selected_async(cfg->target, cfg->selected, cfg->anim);
    case DT_LVGL_ZMK_WIDGET_NEXT_SELECTED:
        return dt_lvgl_widget_next_selected_async(cfg->target, false, cfg->wrap, cfg->anim);
    case DT_LVGL_ZMK_WIDGET_PREVIOUS_SELECTED:
        return dt_lvgl_widget_next_selected_async(cfg->target, true, cfg->wrap, cfg->anim);
    case DT_LVGL_ZMK_WIDGET_HIDE:
        return dt_lvgl_widget_set_hidden_async(cfg->target, true);
    case DT_LVGL_ZMK_WIDGET_SHOW:
        return dt_lvgl_widget_set_hidden_async(cfg->target, false);
    case DT_LVGL_ZMK_WIDGET_TOGGLE_HIDDEN:
        return dt_lvgl_widget_toggle_hidden_async(cfg->target);
    case DT_LVGL_ZMK_WIDGET_DISABLE:
        return dt_lvgl_widget_set_disabled_async(cfg->target, true);
    case DT_LVGL_ZMK_WIDGET_ENABLE:
        return dt_lvgl_widget_set_disabled_async(cfg->target, false);
    case DT_LVGL_ZMK_WIDGET_TOGGLE_DISABLED:
        return dt_lvgl_widget_toggle_disabled_async(cfg->target);
    case DT_LVGL_ZMK_WIDGET_SET_IMAGE_SRC_SYMBOL:
        return dt_lvgl_widget_set_image_src_symbol_async(cfg->target, cfg->src_symbol);
    default:
        return -EINVAL;
    }
}

static int on_binding_pressed(struct zmk_behavior_binding *binding,
                              struct zmk_behavior_binding_event event)
{
    ARG_UNUSED(event);

    const struct device *dev = zmk_behavior_get_binding(binding->behavior_dev);
    if (dev == NULL) {
        return -ENODEV;
    }

    int err = invoke_widget_operation(dev);
    if (err < 0) {
        LOG_WRN("Widget behavior %s failed: %d", dev->name, err);
        return err;
    }

    return ZMK_BEHAVIOR_OPAQUE;
}

static int on_binding_released(struct zmk_behavior_binding *binding,
                               struct zmk_behavior_binding_event event)
{
    ARG_UNUSED(binding);
    ARG_UNUSED(event);

    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api dt_lvgl_zmk_behavior_widget_api = {
    .binding_pressed = on_binding_pressed,
    .binding_released = on_binding_released,
};

#define DT_LVGL_ZMK_WIDGET_VALIDATE_TEXT(n)                                                        \
    BUILD_ASSERT(DT_INST_ENUM_IDX(n, operation) != DT_LVGL_ZMK_WIDGET_SET_TEXT ||                  \
                 DT_INST_NODE_HAS_PROP(n, text),                                                   \
                 "dt-lvgl ZMK widget set-text operation requires text")

#define DT_LVGL_ZMK_WIDGET_VALIDATE_VALUE(n)                                                       \
    BUILD_ASSERT(DT_INST_ENUM_IDX(n, operation) != DT_LVGL_ZMK_WIDGET_SET_VALUE ||                 \
                 DT_INST_NODE_HAS_PROP(n, value),                                                  \
                 "dt-lvgl ZMK widget set-value operation requires value")

#define DT_LVGL_ZMK_WIDGET_VALIDATE_DELTA(n)                                                       \
    BUILD_ASSERT(DT_INST_ENUM_IDX(n, operation) != DT_LVGL_ZMK_WIDGET_ADJUST_VALUE ||              \
                 DT_INST_NODE_HAS_PROP(n, delta),                                                  \
                 "dt-lvgl ZMK widget adjust-value operation requires delta")

#define DT_LVGL_ZMK_WIDGET_VALIDATE_SELECTED(n)                                                    \
    BUILD_ASSERT(DT_INST_ENUM_IDX(n, operation) != DT_LVGL_ZMK_WIDGET_SET_SELECTED ||              \
                 DT_INST_NODE_HAS_PROP(n, selected),                                               \
                 "dt-lvgl ZMK widget set-selected operation requires selected")

#define DT_LVGL_ZMK_WIDGET_VALIDATE_SRC_SYMBOL(n)                                                  \
    BUILD_ASSERT(DT_INST_ENUM_IDX(n, operation) != DT_LVGL_ZMK_WIDGET_SET_IMAGE_SRC_SYMBOL ||      \
                 DT_INST_NODE_HAS_PROP(n, src_symbol),                                             \
                 "dt-lvgl ZMK widget set-image-src-symbol operation requires src-symbol")

#define DT_LVGL_ZMK_BEHAVIOR_WIDGET_DEFINE(n)                                                      \
    DT_LVGL_ZMK_WIDGET_VALIDATE_TEXT(n);                                                           \
    DT_LVGL_ZMK_WIDGET_VALIDATE_VALUE(n);                                                          \
    DT_LVGL_ZMK_WIDGET_VALIDATE_DELTA(n);                                                          \
    DT_LVGL_ZMK_WIDGET_VALIDATE_SELECTED(n);                                                       \
    DT_LVGL_ZMK_WIDGET_VALIDATE_SRC_SYMBOL(n);                                                     \
    static const struct dt_lvgl_zmk_behavior_widget_config config_##n = {                          \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .operation = DT_INST_ENUM_IDX(n, operation),                                               \
        .text = DT_INST_PROP_OR(n, text, NULL),                                                    \
        .value = DT_INST_PROP_OR(n, value, 0),                                                     \
        .delta = DT_INST_PROP_OR(n, delta, 0),                                                     \
        .no_clamp = DT_INST_PROP(n, no_clamp),                                                     \
        .selected = DT_INST_PROP_OR(n, selected, 0),                                               \
        .wrap = DT_INST_PROP(n, wrap),                                                             \
        .anim = DT_INST_PROP(n, anim),                                                             \
        .src_symbol = DT_INST_PROP_OR(n, src_symbol, NULL),                                        \
    };                                                                                             \
    BEHAVIOR_DT_INST_DEFINE(n, NULL, NULL, NULL, &config_##n, POST_KERNEL,                         \
                            DT_LVGL_WIDGET_INIT_PRIO,                                              \
                            &dt_lvgl_zmk_behavior_widget_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ZMK_BEHAVIOR_WIDGET_DEFINE)

#endif
