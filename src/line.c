#define DT_DRV_COMPAT dt_lvgl_line

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

LOG_MODULE_REGISTER(dt_lvgl_line, CONFIG_LOG_DEFAULT_LEVEL);

struct dt_lvgl_line_config {
    struct dt_lvgl_widget_config common;
    const lv_point_precise_t *points;
    size_t point_count;
    bool y_invert;
};

struct dt_lvgl_line_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_line_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_line_config *cfg = (const struct dt_lvgl_line_config *)dev->config;

    lv_obj_t *obj = lv_line_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    lv_line_set_points(obj, cfg->points, cfg->point_count);
    lv_line_set_y_invert(obj, cfg->y_invert);
    dt_lvgl_widget_apply_common(dev, obj);

    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_line_api = {
    .create = dt_lvgl_line_create,
};

#define DT_LVGL_LINE_POINTS_NAME(n) UTIL_CAT(dt_lvgl_line_points_, n)

#define DT_LVGL_LINE_POINT_X_IDX_0 0
#define DT_LVGL_LINE_POINT_X_IDX_1 2
#define DT_LVGL_LINE_POINT_X_IDX_2 4
#define DT_LVGL_LINE_POINT_X_IDX_3 6
#define DT_LVGL_LINE_POINT_X_IDX_4 8
#define DT_LVGL_LINE_POINT_X_IDX_5 10
#define DT_LVGL_LINE_POINT_X_IDX_6 12
#define DT_LVGL_LINE_POINT_X_IDX_7 14
#define DT_LVGL_LINE_POINT_X_IDX_8 16
#define DT_LVGL_LINE_POINT_X_IDX_9 18
#define DT_LVGL_LINE_POINT_X_IDX_10 20
#define DT_LVGL_LINE_POINT_X_IDX_11 22
#define DT_LVGL_LINE_POINT_X_IDX_12 24
#define DT_LVGL_LINE_POINT_X_IDX_13 26
#define DT_LVGL_LINE_POINT_X_IDX_14 28
#define DT_LVGL_LINE_POINT_X_IDX_15 30
#define DT_LVGL_LINE_POINT_X_IDX_16 32
#define DT_LVGL_LINE_POINT_X_IDX_17 34
#define DT_LVGL_LINE_POINT_X_IDX_18 36
#define DT_LVGL_LINE_POINT_X_IDX_19 38
#define DT_LVGL_LINE_POINT_X_IDX_20 40
#define DT_LVGL_LINE_POINT_X_IDX_21 42
#define DT_LVGL_LINE_POINT_X_IDX_22 44
#define DT_LVGL_LINE_POINT_X_IDX_23 46
#define DT_LVGL_LINE_POINT_X_IDX_24 48
#define DT_LVGL_LINE_POINT_X_IDX_25 50
#define DT_LVGL_LINE_POINT_X_IDX_26 52
#define DT_LVGL_LINE_POINT_X_IDX_27 54
#define DT_LVGL_LINE_POINT_X_IDX_28 56
#define DT_LVGL_LINE_POINT_X_IDX_29 58
#define DT_LVGL_LINE_POINT_X_IDX_30 60
#define DT_LVGL_LINE_POINT_X_IDX_31 62

#define DT_LVGL_LINE_POINT_Y_IDX_0 1
#define DT_LVGL_LINE_POINT_Y_IDX_1 3
#define DT_LVGL_LINE_POINT_Y_IDX_2 5
#define DT_LVGL_LINE_POINT_Y_IDX_3 7
#define DT_LVGL_LINE_POINT_Y_IDX_4 9
#define DT_LVGL_LINE_POINT_Y_IDX_5 11
#define DT_LVGL_LINE_POINT_Y_IDX_6 13
#define DT_LVGL_LINE_POINT_Y_IDX_7 15
#define DT_LVGL_LINE_POINT_Y_IDX_8 17
#define DT_LVGL_LINE_POINT_Y_IDX_9 19
#define DT_LVGL_LINE_POINT_Y_IDX_10 21
#define DT_LVGL_LINE_POINT_Y_IDX_11 23
#define DT_LVGL_LINE_POINT_Y_IDX_12 25
#define DT_LVGL_LINE_POINT_Y_IDX_13 27
#define DT_LVGL_LINE_POINT_Y_IDX_14 29
#define DT_LVGL_LINE_POINT_Y_IDX_15 31
#define DT_LVGL_LINE_POINT_Y_IDX_16 33
#define DT_LVGL_LINE_POINT_Y_IDX_17 35
#define DT_LVGL_LINE_POINT_Y_IDX_18 37
#define DT_LVGL_LINE_POINT_Y_IDX_19 39
#define DT_LVGL_LINE_POINT_Y_IDX_20 41
#define DT_LVGL_LINE_POINT_Y_IDX_21 43
#define DT_LVGL_LINE_POINT_Y_IDX_22 45
#define DT_LVGL_LINE_POINT_Y_IDX_23 47
#define DT_LVGL_LINE_POINT_Y_IDX_24 49
#define DT_LVGL_LINE_POINT_Y_IDX_25 51
#define DT_LVGL_LINE_POINT_Y_IDX_26 53
#define DT_LVGL_LINE_POINT_Y_IDX_27 55
#define DT_LVGL_LINE_POINT_Y_IDX_28 57
#define DT_LVGL_LINE_POINT_Y_IDX_29 59
#define DT_LVGL_LINE_POINT_Y_IDX_30 61
#define DT_LVGL_LINE_POINT_Y_IDX_31 63

#define DT_LVGL_LINE_POINT_X_IDX(i) UTIL_CAT(DT_LVGL_LINE_POINT_X_IDX_, i)
#define DT_LVGL_LINE_POINT_Y_IDX(i) UTIL_CAT(DT_LVGL_LINE_POINT_Y_IDX_, i)

#define DT_LVGL_LINE_POINT_COUNT_2 1
#define DT_LVGL_LINE_POINT_COUNT_4 2
#define DT_LVGL_LINE_POINT_COUNT_6 3
#define DT_LVGL_LINE_POINT_COUNT_8 4
#define DT_LVGL_LINE_POINT_COUNT_10 5
#define DT_LVGL_LINE_POINT_COUNT_12 6
#define DT_LVGL_LINE_POINT_COUNT_14 7
#define DT_LVGL_LINE_POINT_COUNT_16 8
#define DT_LVGL_LINE_POINT_COUNT_18 9
#define DT_LVGL_LINE_POINT_COUNT_20 10
#define DT_LVGL_LINE_POINT_COUNT_22 11
#define DT_LVGL_LINE_POINT_COUNT_24 12
#define DT_LVGL_LINE_POINT_COUNT_26 13
#define DT_LVGL_LINE_POINT_COUNT_28 14
#define DT_LVGL_LINE_POINT_COUNT_30 15
#define DT_LVGL_LINE_POINT_COUNT_32 16
#define DT_LVGL_LINE_POINT_COUNT_34 17
#define DT_LVGL_LINE_POINT_COUNT_36 18
#define DT_LVGL_LINE_POINT_COUNT_38 19
#define DT_LVGL_LINE_POINT_COUNT_40 20
#define DT_LVGL_LINE_POINT_COUNT_42 21
#define DT_LVGL_LINE_POINT_COUNT_44 22
#define DT_LVGL_LINE_POINT_COUNT_46 23
#define DT_LVGL_LINE_POINT_COUNT_48 24
#define DT_LVGL_LINE_POINT_COUNT_50 25
#define DT_LVGL_LINE_POINT_COUNT_52 26
#define DT_LVGL_LINE_POINT_COUNT_54 27
#define DT_LVGL_LINE_POINT_COUNT_56 28
#define DT_LVGL_LINE_POINT_COUNT_58 29
#define DT_LVGL_LINE_POINT_COUNT_60 30
#define DT_LVGL_LINE_POINT_COUNT_62 31
#define DT_LVGL_LINE_POINT_COUNT_64 32
#define DT_LVGL_LINE_POINT_COUNT(n) UTIL_CAT(DT_LVGL_LINE_POINT_COUNT_, DT_INST_PROP_LEN(n, points))

#define DT_LVGL_LINE_POINT(idx, n)                                                                 \
    {                                                                                              \
        .x = DT_INST_PROP_BY_IDX(n, points, DT_LVGL_LINE_POINT_X_IDX(idx)),                        \
        .y = DT_INST_PROP_BY_IDX(n, points, DT_LVGL_LINE_POINT_Y_IDX(idx)),                        \
    }

#define DT_LVGL_LINE_VALIDATE(n)                                                                    \
    BUILD_ASSERT(DT_INST_PROP_LEN(n, points) >= 4,                                                  \
                 "dt-lvgl line points must contain at least two x/y pairs");                       \
    BUILD_ASSERT((DT_INST_PROP_LEN(n, points) % 2) == 0,                                           \
                 "dt-lvgl line points must contain an even number of values");                     \
    BUILD_ASSERT(DT_INST_PROP_LEN(n, points) <= 64,                                                 \
                 "dt-lvgl line points currently support up to 32 x/y pairs")

#define DT_LVGL_LINE_DEFINE(n)                                                                      \
    DT_LVGL_LINE_VALIDATE(n);                                                                       \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    static const lv_point_precise_t DT_LVGL_LINE_POINTS_NAME(n)[] = {                               \
        LISTIFY(DT_LVGL_LINE_POINT_COUNT(n), DT_LVGL_LINE_POINT, (,), n)                            \
    };                                                                                              \
    static const struct dt_lvgl_line_config dt_lvgl_line_config_##n = {                             \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .points = DT_LVGL_LINE_POINTS_NAME(n),                                                      \
        .point_count = DT_LVGL_LINE_POINT_COUNT(n),                                                 \
        .y_invert = DT_INST_PROP_OR(n, y_invert, 0),                                                \
    };                                                                                              \
    static struct dt_lvgl_line_data dt_lvgl_line_data_##n;                                          \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_line_data_##n,                      \
                                 &dt_lvgl_line_config_##n, &dt_lvgl_line_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_LINE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
