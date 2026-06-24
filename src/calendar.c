#define DT_DRV_COMPAT dt_lvgl_calendar

#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#include <init_priorities.h>
#include <widget.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct dt_lvgl_calendar_config {
    struct dt_lvgl_widget_config common;
    bool has_today;
    uint32_t today_year;
    uint32_t today_month;
    uint32_t today_day;
    bool has_shown_month;
    uint32_t shown_year;
    uint32_t shown_month;
    const char **day_names;
};

struct dt_lvgl_calendar_data {
    struct dt_lvgl_widget_data common;
};

static lv_obj_t *dt_lvgl_calendar_create(const struct device *dev, lv_obj_t *parent)
{
    const struct dt_lvgl_calendar_config *cfg =
        (const struct dt_lvgl_calendar_config *)dev->config;

    lv_obj_t *obj = lv_calendar_create(parent);
    dt_lvgl_widget_set_obj(dev, obj);

    if (cfg->has_today) {
        lv_calendar_set_today_date(obj, cfg->today_year, cfg->today_month, cfg->today_day);
    }
    if (cfg->has_shown_month) {
        lv_calendar_set_month_shown(obj, cfg->shown_year, cfg->shown_month);
    }
    if (cfg->day_names != NULL) {
        lv_calendar_set_day_names(obj, cfg->day_names);
    }

    dt_lvgl_widget_apply_common(dev, obj);
    return obj;
}

static const struct dt_lvgl_widget_api dt_lvgl_calendar_api = {
    .create = dt_lvgl_calendar_create,
};

#define DT_LVGL_CALENDAR_DAY_NAMES_NAME(n) UTIL_CAT(dt_lvgl_calendar_day_names_, n)

#define DT_LVGL_CALENDAR_DAY_NAME(idx, n) DT_INST_PROP_BY_IDX(n, day_names, idx)

#define DT_LVGL_CALENDAR_DAY_NAMES_DEFINE(n)                                                       \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, day_names),                                               \
        (static const char *DT_LVGL_CALENDAR_DAY_NAMES_NAME(n)[] = {                               \
            LISTIFY(DT_INST_PROP_LEN(n, day_names), DT_LVGL_CALENDAR_DAY_NAME, (,), n), NULL};),   \
        ())

#define DT_LVGL_CALENDAR_DAY_NAMES_PTR(n)                                                          \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, day_names),                                               \
        (DT_LVGL_CALENDAR_DAY_NAMES_NAME(n)),                                                      \
        (NULL))

#define DT_LVGL_CALENDAR_VALIDATE(n)                                                               \
    BUILD_ASSERT(DT_INST_NODE_HAS_PROP(n, today_year) == DT_INST_NODE_HAS_PROP(n, today_month) &&  \
                 DT_INST_NODE_HAS_PROP(n, today_year) == DT_INST_NODE_HAS_PROP(n, today_day),      \
                 "dt-lvgl calendar today-year/today-month/today-day must be provided together");   \
    BUILD_ASSERT(DT_INST_NODE_HAS_PROP(n, shown_year) == DT_INST_NODE_HAS_PROP(n, shown_month),    \
                 "dt-lvgl calendar shown-year and shown-month must be provided together");         \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, today_month) ||                                         \
                 (DT_INST_PROP(n, today_month) >= 1 && DT_INST_PROP(n, today_month) <= 12),        \
                 "dt-lvgl calendar today-month must be between 1 and 12");                        \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, today_day) ||                                           \
                 (DT_INST_PROP(n, today_day) >= 1 && DT_INST_PROP(n, today_day) <= 31),            \
                 "dt-lvgl calendar today-day must be between 1 and 31");                          \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, shown_month) ||                                         \
                 (DT_INST_PROP(n, shown_month) >= 1 && DT_INST_PROP(n, shown_month) <= 12),        \
                 "dt-lvgl calendar shown-month must be between 1 and 12");                        \
    BUILD_ASSERT(!DT_INST_NODE_HAS_PROP(n, day_names) || DT_INST_PROP_LEN(n, day_names) == 7,      \
                 "dt-lvgl calendar day-names must contain exactly seven entries")

#define DT_LVGL_CALENDAR_DEFINE(n)                                                                 \
    DT_LVGL_CALENDAR_VALIDATE(n);                                                                  \
    DT_LVGL_WIDGET_DEFINE_COMMON(DT_DRV_INST(n))                                                    \
    DT_LVGL_CALENDAR_DAY_NAMES_DEFINE(n)                                                           \
    static const struct dt_lvgl_calendar_config dt_lvgl_calendar_config_##n = {                    \
        .common = DT_LVGL_WIDGET_COMMON_CONFIG(DT_DRV_INST(n)),                                     \
        .has_today = DT_INST_NODE_HAS_PROP(n, today_year),                                          \
        .today_year = DT_INST_PROP_OR(n, today_year, 0),                                            \
        .today_month = DT_INST_PROP_OR(n, today_month, 0),                                          \
        .today_day = DT_INST_PROP_OR(n, today_day, 0),                                              \
        .has_shown_month = DT_INST_NODE_HAS_PROP(n, shown_year),                                    \
        .shown_year = DT_INST_PROP_OR(n, shown_year, 0),                                            \
        .shown_month = DT_INST_PROP_OR(n, shown_month, 0),                                          \
        .day_names = DT_LVGL_CALENDAR_DAY_NAMES_PTR(n),                                             \
    };                                                                                              \
    static struct dt_lvgl_calendar_data dt_lvgl_calendar_data_##n;                                  \
    DT_LVGL_WIDGET_DEVICE_DEFINE(DT_DRV_INST(n), NULL, &dt_lvgl_calendar_data_##n,                  \
                                 &dt_lvgl_calendar_config_##n, &dt_lvgl_calendar_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_CALENDAR_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */
