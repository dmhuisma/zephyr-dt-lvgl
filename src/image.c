#define DT_DRV_COMPAT dt_lvgl_image

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/util_macro.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_image_config {
    struct dt_lvgl_widget_config common;
    const void *src;
    int32_t offset_x;
    int32_t offset_y;
    int32_t rotation_deg10;
    uint32_t scale_x;
    uint32_t scale_y;
};

struct dt_lvgl_image_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_image_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_image_config *cfg = (const struct dt_lvgl_image_config *)dev->config;

    lv_obj_t *obj = lv_image_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);
    lv_image_set_src(obj, cfg->src);
    lv_image_set_offset_x(obj, cfg->offset_x);
    lv_image_set_offset_y(obj, cfg->offset_y);
    lv_image_set_rotation(obj, cfg->rotation_deg10);
    lv_image_set_scale_x(obj, cfg->scale_x);
    lv_image_set_scale_y(obj, cfg->scale_y);
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_image_api = {
    .create = dt_lvgl_image_create,
};

#define DT_LVGL_IMAGE_HAS_DESCRIPTOR(n) DT_INST_NODE_HAS_PROP(n, src)
#define DT_LVGL_IMAGE_HAS_SYMBOL(n) DT_INST_NODE_HAS_PROP(n, src_symbol)
#define DT_LVGL_IMAGE_SOURCE_NODE(n) DT_INST_PHANDLE(n, src)
#define DT_LVGL_IMAGE_SOURCE_SYMBOL(n) DT_STRING_TOKEN(DT_LVGL_IMAGE_SOURCE_NODE(n), c_symbol)
#define DT_LVGL_IMAGE_SOURCE_EXTERN(n)                                                             \
    COND_CODE_1(DT_LVGL_IMAGE_HAS_DESCRIPTOR(n),                                                   \
                (extern const lv_image_dsc_t DT_LVGL_IMAGE_SOURCE_SYMBOL(n);), ())

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_IMAGE_SOURCE_EXTERN)

#define DT_LVGL_IMAGE_DEFINE(n)                                                                     \
    BUILD_ASSERT(DT_LVGL_IMAGE_HAS_DESCRIPTOR(n) + DT_LVGL_IMAGE_HAS_SYMBOL(n) == 1,                \
                 "dt-lvgl image requires exactly one of src or src-symbol");                       \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const struct dt_lvgl_image_config dt_lvgl_image_config_##n = {                           \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .src = COND_CODE_1(DT_LVGL_IMAGE_HAS_DESCRIPTOR(n),                                         \
                           (&DT_LVGL_IMAGE_SOURCE_SYMBOL(n)),                                       \
                           (DT_INST_PROP_OR(n, src_symbol, NULL))),                                 \
        .offset_x = DT_INST_PROP_OR(n, offset_x, 0),                                                \
        .offset_y = DT_INST_PROP_OR(n, offset_y, 0),                                                \
        .rotation_deg10 = DT_INST_PROP_OR(n, rotation_deg10, 0),                                    \
        .scale_x = DT_INST_PROP_OR(n, scale_x, 256),                                                \
        .scale_y = DT_INST_PROP_OR(n, scale_y, 256),                                                \
    };                                                                                              \
    static struct dt_lvgl_image_data dt_lvgl_image_data_##n;                                        \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_image_data_##n,                     \
                                 &dt_lvgl_image_config_##n, &dt_lvgl_image_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_IMAGE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
