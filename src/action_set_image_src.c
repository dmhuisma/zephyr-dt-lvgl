#define DT_DRV_COMPAT dt_lvgl_action_set_image_src

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/util_macro.h>

#include <action.h>
#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_set_image_src_config {
    const struct device *target;
    const void *src;
};

static int dt_lvgl_action_set_image_src_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_set_image_src_invoke(const struct device *dev,
                                               const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    const struct dt_lvgl_action_set_image_src_config *cfg =
        (const struct dt_lvgl_action_set_image_src_config *)dev->config;

    return dt_lvgl_action_set_image_src(dt_lvgl_widget_get_obj(cfg->target), cfg->src);
}

static const struct dt_lvgl_action_api dt_lvgl_action_set_image_src_api = {
    .invoke = dt_lvgl_action_set_image_src_invoke,
};

#define DT_LVGL_ACTION_SET_IMAGE_SRC_HAS_DESCRIPTOR(n) DT_INST_NODE_HAS_PROP(n, src)
#define DT_LVGL_ACTION_SET_IMAGE_SRC_HAS_SYMBOL(n) DT_INST_NODE_HAS_PROP(n, src_symbol)
#define DT_LVGL_ACTION_SET_IMAGE_SRC_NODE(n) DT_INST_PHANDLE(n, src)
#define DT_LVGL_ACTION_SET_IMAGE_SRC_SYMBOL(n)                                                       \
    DT_STRING_TOKEN(DT_LVGL_ACTION_SET_IMAGE_SRC_NODE(n), c_symbol)
#define DT_LVGL_ACTION_SET_IMAGE_SRC_EXTERN(n)                                                       \
    COND_CODE_1(DT_LVGL_ACTION_SET_IMAGE_SRC_HAS_DESCRIPTOR(n),                                      \
                (extern const lv_image_dsc_t DT_LVGL_ACTION_SET_IMAGE_SRC_SYMBOL(n);), ())

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_SET_IMAGE_SRC_EXTERN)

#define DT_LVGL_ACTION_SET_IMAGE_SRC_DEFINE(n)                                                     \
    BUILD_ASSERT(DT_LVGL_ACTION_SET_IMAGE_SRC_HAS_DESCRIPTOR(n) +                                   \
                         DT_LVGL_ACTION_SET_IMAGE_SRC_HAS_SYMBOL(n) ==                              \
                     1,                                                                             \
                 "dt-lvgl action set-image-src requires exactly one of src or src-symbol");        \
    static const struct dt_lvgl_action_set_image_src_config config_##n = {                         \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .src = COND_CODE_1(DT_LVGL_ACTION_SET_IMAGE_SRC_HAS_DESCRIPTOR(n),                         \
                           (&DT_LVGL_ACTION_SET_IMAGE_SRC_SYMBOL(n)),                              \
                           (DT_INST_PROP_OR(n, src_symbol, NULL))),                                \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_set_image_src_init, NULL, NULL, &config_##n,           \
                          POST_KERNEL, DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_set_image_src_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_SET_IMAGE_SRC_DEFINE)

#endif
