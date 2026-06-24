#define DT_DRV_COMPAT dt_lvgl_action_next_selected

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <action.h>
#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_action_next_selected_config {
    const struct device *target;
    uint8_t direction;
    bool wrap;
    bool anim;
};

static int dt_lvgl_action_next_selected_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static int dt_lvgl_action_next_selected_invoke(const struct device *dev,
                                               const struct dt_lvgl_action_context *ctx)
{
    ARG_UNUSED(ctx);

    const struct dt_lvgl_action_next_selected_config *cfg =
        (const struct dt_lvgl_action_next_selected_config *)dev->config;
    lv_obj_t *target = dt_lvgl_widget_get_obj(cfg->target);
    uint32_t selected;
    uint32_t count;
    int err = dt_lvgl_action_get_obj_selected(target, &selected);

    if (err < 0) {
        return err;
    }

    err = dt_lvgl_action_get_obj_selected_count(target, &count);
    if (err < 0) {
        return err;
    }

    if (count == 0) {
        return -ERANGE;
    }

    if (cfg->direction == 0) {
        if (selected + 1 < count) {
            selected++;
        } else if (cfg->wrap) {
            selected = 0;
        }
    } else {
        if (selected > 0) {
            selected--;
        } else if (cfg->wrap) {
            selected = count - 1;
        }
    }

    return dt_lvgl_action_set_selected(target, selected, cfg->anim ? LV_ANIM_ON : LV_ANIM_OFF);
}

static const struct dt_lvgl_action_api dt_lvgl_action_next_selected_api = {
    .invoke = dt_lvgl_action_next_selected_invoke,
};

#define DT_LVGL_ACTION_NEXT_SELECTED_DEFINE(n)                                                     \
    static const struct dt_lvgl_action_next_selected_config config_##n = {                         \
        .target = DEVICE_DT_GET(DT_INST_PHANDLE(n, target)),                                       \
        .direction = DT_INST_ENUM_IDX_OR(n, direction, 0),                                         \
        .wrap = DT_INST_PROP_OR(n, wrap, 0),                                                       \
        .anim = DT_INST_PROP_OR(n, anim, 0),                                                       \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_action_next_selected_init, NULL, NULL, &config_##n,           \
                          POST_KERNEL, DT_LVGL_WIDGET_INIT_PRIO, &dt_lvgl_action_next_selected_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_ACTION_NEXT_SELECTED_DEFINE)

#endif
