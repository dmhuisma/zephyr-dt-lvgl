#define DT_DRV_COMPAT dt_lvgl

#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <errno.h>
#include <string.h>

#include <dt_lvgl.h>
#include <init_priorities.h>
#include <input_matrix.h>
#include <lvgl_mem.h>
#include <theme.h>
#include <widget.h>

#include "dt_lvgl_internal.h"

LOG_MODULE_REGISTER(dt_lvgl, CONFIG_LOG_DEFAULT_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

#define DT_LVGL_SCREEN_DEVICE(child) DEVICE_DT_GET(child),
#define DT_LVGL_SCREENS_NAME(n) UTIL_CAT(dt_lvgl_screens_, n)

static int dt_lvgl_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

static const struct dt_lvgl_driver_api dt_lvgl_api = {};

#define DT_LVGL_SCREENS_DEFINE(n)                                                                  \
    static const struct device *const DT_LVGL_SCREENS_NAME(n)[] = {                                \
        DT_FOREACH_CHILD_STATUS_OKAY(DT_DRV_INST(n), DT_LVGL_SCREEN_DEVICE)                        \
    };

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_SCREENS_DEFINE)

#define DT_LVGL_PHANDLE_OR_NULL(n, prop)                                                           \
    COND_CODE_1(DT_INST_NODE_HAS_PROP(n, prop),                                                     \
        (DEVICE_DT_GET(DT_INST_PHANDLE(n, prop))),                                                  \
        (NULL))

#define DT_LVGL_CFG_DEFINE(n)                                                                       \
    static const struct dt_lvgl_config config_##n = {                                               \
        .display = DEVICE_DT_GET(DT_INST_PHANDLE(n, display)),                                      \
        .theme = DT_LVGL_PHANDLE_OR_NULL(n, theme),                                                 \
        .default_screen = DT_INST_PROP_OR(n, default_screen, NULL),                                 \
        .screens = DT_LVGL_SCREENS_NAME(n),                                                        \
        .screen_count = DT_INST_CHILD_NUM_STATUS_OKAY(n),                                           \
    };

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_CFG_DEFINE)

#define DT_LVGL_DEVICE_DEFINE(n)                                                                    \
    static struct dt_lvgl_data dt_lvgl_data_##n;                                                    \
    DEVICE_DT_INST_DEFINE(n, dt_lvgl_init, NULL, &dt_lvgl_data_##n, &config_##n, POST_KERNEL,       \
                          DT_LVGL_DEVICE_INIT_PRIO, &dt_lvgl_api);

DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_DEVICE_DEFINE)

#endif /* DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT) */

lv_obj_t *dt_lvgl_screen_get(const struct device *screen_dev)
{
    return dt_lvgl_widget_get_obj(screen_dev);
}

int dt_lvgl_screen_load(const struct device *screen_dev)
{
    if (screen_dev == NULL) {
        return -EINVAL;
    }

    lv_obj_t *screen = dt_lvgl_widget_create(screen_dev, NULL);
    if (screen == NULL) {
        return -ENODEV;
    }

    lv_screen_load(screen);
    return 0;
}

static const struct device *dt_lvgl_find_screen(const struct dt_lvgl_config *cfg, const char *id)
{
    if (id == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < cfg->screen_count; i++) {
        const char *screen_id = dt_lvgl_widget_id(cfg->screens[i]);
        if (screen_id != NULL && strcmp(id, screen_id) == 0) {
            return cfg->screens[i];
        }
    }

    return NULL;
}

int dt_lvgl_screen_load_by_id(const struct device *dev, const char *id)
{
    if (dev == NULL || id == NULL) {
        return -EINVAL;
    }

    const struct dt_lvgl_config *cfg = (const struct dt_lvgl_config *)dev->config;
    struct dt_lvgl_data *data = (struct dt_lvgl_data *)dev->data;

    const struct device *screen_dev = dt_lvgl_find_screen(cfg, id);
    if (screen_dev == NULL) {
        return -ENOENT;
    }

    lv_obj_t *screen = dt_lvgl_widget_create(screen_dev, NULL);
    if (screen == NULL) {
        return -ENODEV;
    }

    data->screen = screen;
    lv_screen_load(screen);
    return 0;
}

static atomic_t dt_lvgl_started;

int dt_lvgl_set_startup_screen(const struct device *dev, const char *id)
{
    if (dev == NULL || id == NULL) {
        return -EINVAL;
    }

    if (atomic_get(&dt_lvgl_started)) {
        return -EALREADY;
    }

    const struct dt_lvgl_config *cfg = (const struct dt_lvgl_config *)dev->config;
    struct dt_lvgl_data *data = (struct dt_lvgl_data *)dev->data;

    if (dt_lvgl_find_screen(cfg, id) == NULL) {
        return -ENOENT;
    }

    data->startup_screen = id;
    return 0;
}

// The screen shown at startup: the one set with dt_lvgl_set_startup_screen(),
// default-screen, the first screen with load, or the first screen.
static const struct device *dt_lvgl_startup_screen(const struct device *dev)
{
    const struct dt_lvgl_config *cfg = (const struct dt_lvgl_config *)dev->config;
    struct dt_lvgl_data *data = (struct dt_lvgl_data *)dev->data;

    const struct device *screen_dev = dt_lvgl_find_screen(cfg, data->startup_screen);
    if (screen_dev != NULL) {
        return screen_dev;
    }

    if (cfg->default_screen != NULL) {
        screen_dev = dt_lvgl_find_screen(cfg, cfg->default_screen);
    } else {
        for (size_t i = 0; i < cfg->screen_count && screen_dev == NULL; i++) {
            if (dt_lvgl_screen_should_load(cfg->screens[i])) {
                screen_dev = cfg->screens[i];
            }
        }
    }

    if (screen_dev == NULL && cfg->screen_count > 0) {
        screen_dev = cfg->screens[0];
    }

    return screen_dev;
}

static void dt_lvgl_app_create_remaining_device(const struct device *dev)
{
    const struct dt_lvgl_config *cfg = (const struct dt_lvgl_config *)dev->config;

    if (!device_is_ready(cfg->display) || lv_display_get_default() == NULL) {
        return;
    }

    for (size_t i = 0; i < cfg->screen_count; i++) {
        // Returns the screen if it was already created.
        (void)dt_lvgl_widget_create(cfg->screens[i], NULL);
    }
}

static void dt_lvgl_app_init_device(const struct device *dev)
{
    const struct dt_lvgl_config *cfg = (const struct dt_lvgl_config *)dev->config;
    struct dt_lvgl_data *data = (struct dt_lvgl_data *)dev->data;

    if (!device_is_ready(cfg->display)) {
        LOG_ERR("Display device %s is not ready", cfg->display->name);
        return;
    }

    // The display stays blanked until dt_lvgl_unblank_device(), after the first
    // frame is drawn: until then its frame memory holds whatever it powered up
    // with, which shows as noise.

    data->display = lv_display_get_default();
    if (!data->display) {
        LOG_WRN("No default display available");
        return;
    }

    if (cfg->theme != NULL) {
        if (!device_is_ready(cfg->theme)) {
            LOG_WRN("Theme device %s is not ready", cfg->theme->name);
        } else {
            lv_theme_t *theme = dt_lvgl_theme_get(cfg->theme, data->display);
            if (theme != NULL) {
                lv_display_set_theme(data->display, theme);
            }
        }
    }

    // With CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME, only the startup
    // screen, so it can be drawn and the display turned on sooner:
    // dt_lvgl_app_create_remaining_device() creates the rest after.
    if (!IS_ENABLED(CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME)) {
        dt_lvgl_app_create_remaining_device(dev);
    }

    const struct device *screen_dev = dt_lvgl_startup_screen(dev);
    if (screen_dev == NULL) {
        LOG_WRN("No dt-lvgl screens found");
        return;
    }

    lv_obj_t *screen = dt_lvgl_widget_create(screen_dev, NULL);
    if (screen == NULL) {
        LOG_WRN("Could not create startup screen %s", screen_dev->name);
        return;
    }

    data->screen = screen;
    lv_screen_load(screen);
}

static void dt_lvgl_unblank_device(const struct device *dev)
{
    const struct dt_lvgl_config *cfg = (const struct dt_lvgl_config *)dev->config;

    if (!device_is_ready(cfg->display)) {
        return;
    }

    int err = display_blanking_off(cfg->display);
    if (err < 0 && err != -ENOSYS) {
        LOG_WRN("Could not unblank display %s (%d)", cfg->display->name, err);
    }
}

static void dt_lvgl_unblank_all(void)
{
#define DT_LVGL_UNBLANK_ONE(n)                                                                      \
    do {                                                                                            \
        dt_lvgl_unblank_device(DEVICE_DT_GET(DT_DRV_INST(n)));                                     \
    } while (0);
    DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_UNBLANK_ONE);
}

// Draws the first frame, then turns the displays on, so they never show their
// power-up frame memory.
//
// With CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME, the frame has the
// runtime updates queued so far for widgets on the startup screen. Updates for
// widgets on other screens, and other async work, wait until every screen is
// created: async work may need any of them. Without it, every screen exists
// already, so all queued work runs first.
static void dt_lvgl_show_first_frame(void)
{
    if (IS_ENABLED(CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME)) {
        dt_lvgl_runtime_process_created();
    } else {
        dt_lvgl_async_process_pending();
    }

    lv_refr_now(NULL);
    dt_lvgl_unblank_all();
}

static void dt_lvgl_app_init_all(void)
{
#define DT_LVGL_APP_INIT_ONE(n)                                                                     \
    do {                                                                                            \
        const struct device *dev = DEVICE_DT_GET(DT_DRV_INST(n));                                  \
        dt_lvgl_app_init_device(dev);                                                               \
    } while (0);
    DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_APP_INIT_ONE);

    if (!IS_ENABLED(CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME)) {
        dt_lvgl_input_matrix_attach_all();
    }
}

// With CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME, after the first frame.
static void dt_lvgl_app_create_remaining_all(void)
{
    if (!IS_ENABLED(CONFIG_DT_LVGL_CREATE_SCREENS_AFTER_FIRST_FRAME)) {
        return;
    }

#define DT_LVGL_APP_CREATE_REMAINING_ONE(n)                                                         \
    do {                                                                                            \
        dt_lvgl_app_create_remaining_device(DEVICE_DT_GET(DT_DRV_INST(n)));                        \
    } while (0);
    DT_INST_FOREACH_STATUS_OKAY(DT_LVGL_APP_CREATE_REMAINING_ONE);
    dt_lvgl_input_matrix_attach_all();
}

static void dt_lvgl_log_mem_monitor(const char *tag)
{
    if (!IS_ENABLED(CONFIG_DT_LVGL_MEM_MONITOR)) {
        return;
    }

#if defined(CONFIG_LV_Z_MEM_POOL_SYS_HEAP)
    struct sys_memory_stats stats;
    lvgl_heap_stats(&stats);

    size_t total = stats.allocated_bytes + stats.free_bytes;
    uint32_t used_pct = total > 0 ? (stats.allocated_bytes * 100U) / total : 0U;

    LOG_INF("LVGL heap %s: used=%u%% allocated=%zu max_allocated=%zu free=%zu total=%zu",
            tag, used_pct, stats.allocated_bytes, stats.max_allocated_bytes, stats.free_bytes,
            total);
#else
    lv_mem_monitor_t mon;
    lv_mem_monitor(&mon);

    LOG_INF("LVGL memory %s: used=%u%% max_used=%zu free=%zu biggest_free=%zu frag=%u%%",
            tag, mon.used_pct, mon.max_used, mon.free_size, mon.free_biggest_size,
            mon.frag_pct);
#endif
}

static K_SEM_DEFINE(dt_lvgl_start_sem, 0, 1);
static K_SEM_DEFINE(dt_lvgl_wake_sem, 0, 1);

void dt_lvgl_wake(void)
{
    k_sem_give(&dt_lvgl_wake_sem);
}

// Pausing: the caller sets dt_lvgl_pause_requested and waits on
// dt_lvgl_paused_sem, which the LVGL thread gives once it is between frames.
// Resuming: the caller clears the request and waits on dt_lvgl_resumed_sem,
// which the LVGL thread gives once it has drawn a whole frame and unblanked.
static atomic_t dt_lvgl_pause_requested;
static K_SEM_DEFINE(dt_lvgl_paused_sem, 0, 1);
static K_SEM_DEFINE(dt_lvgl_resumed_sem, 0, 1);
static K_MUTEX_DEFINE(dt_lvgl_pause_lock);

int dt_lvgl_pause(k_timeout_t timeout)
{
    k_mutex_lock(&dt_lvgl_pause_lock, K_FOREVER);

    if (atomic_get(&dt_lvgl_pause_requested)) {
        k_mutex_unlock(&dt_lvgl_pause_lock);
        return -EALREADY;
    }

    k_sem_reset(&dt_lvgl_paused_sem);
    atomic_set(&dt_lvgl_pause_requested, 1);
    dt_lvgl_wake();
    int err = k_sem_take(&dt_lvgl_paused_sem, timeout);

    k_mutex_unlock(&dt_lvgl_pause_lock);
    return err;
}

int dt_lvgl_resume(k_timeout_t timeout)
{
    k_mutex_lock(&dt_lvgl_pause_lock, K_FOREVER);

    if (!atomic_get(&dt_lvgl_pause_requested)) {
        k_mutex_unlock(&dt_lvgl_pause_lock);
        return -EALREADY;
    }

    k_sem_reset(&dt_lvgl_resumed_sem);
    atomic_set(&dt_lvgl_pause_requested, 0);
    dt_lvgl_wake();
    int err = k_sem_take(&dt_lvgl_resumed_sem, timeout);

    k_mutex_unlock(&dt_lvgl_pause_lock);
    return err;
}

// On the LVGL thread, between frames, while a pause is requested. Queued async
// work still runs, so widgets keep up with updates from other threads and the
// update queue doesn't overflow; only drawing stops. Afterwards the whole
// screen is drawn again, as the display may have lost its frame memory.
static void dt_lvgl_paused(void)
{
    LOG_DBG("Paused");
    k_sem_give(&dt_lvgl_paused_sem);

    while (atomic_get(&dt_lvgl_pause_requested)) {
        dt_lvgl_async_process_pending();
        k_sem_take(&dt_lvgl_wake_sem, K_FOREVER);
    }

    dt_lvgl_async_process_pending();

    for (lv_display_t *disp = lv_display_get_next(NULL); disp != NULL;
         disp = lv_display_get_next(disp)) {
        lv_obj_invalidate(lv_display_get_screen_active(disp));
    }
    lv_refr_now(NULL);
    dt_lvgl_unblank_all();

    LOG_DBG("Resumed");
    k_sem_give(&dt_lvgl_resumed_sem);
}

static int dt_lvgl_app_start(void)
{
    k_sem_give(&dt_lvgl_start_sem);
    return 0;
}

SYS_INIT(dt_lvgl_app_start, APPLICATION, DT_LVGL_APP_INIT_PRIO);

#define LVGL_THREAD_PRIORITY 5

static void lvgl_thread(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);

    if (IS_ENABLED(CONFIG_THREAD_NAME)) {
        k_thread_name_set(k_current_get(), "dt_lvgl");
    }

    k_sem_take(&dt_lvgl_start_sem, K_FOREVER);
    atomic_set(&dt_lvgl_started, 1);
    dt_lvgl_app_init_all();
    dt_lvgl_show_first_frame();
    dt_lvgl_app_create_remaining_all();
    dt_lvgl_log_mem_monitor("after init");

    uint32_t startup_until = k_uptime_get_32() + CONFIG_DT_LVGL_STARTUP_TIMER_DURATION_MS;
    uint32_t next_mem_log = k_uptime_get_32() + CONFIG_DT_LVGL_MEM_MONITOR_INTERVAL_MS;

    while (1) {
        if (atomic_get(&dt_lvgl_pause_requested)) {
            dt_lvgl_paused();
            continue;
        }

        dt_lvgl_async_process_pending();
        uint32_t delay = lv_timer_handler();
        dt_lvgl_async_process_pending();

        if (IS_ENABLED(CONFIG_DT_LVGL_MEM_MONITOR) &&
            (int32_t)(k_uptime_get_32() - next_mem_log) >= 0) {
            dt_lvgl_log_mem_monitor("periodic");
            next_mem_log = k_uptime_get_32() + CONFIG_DT_LVGL_MEM_MONITOR_INTERVAL_MS;
        }

        if (delay > 0) {
            uint32_t max_sleep_ms = CONFIG_DT_LVGL_TIMER_PERIOD_MS;
            if (CONFIG_DT_LVGL_STARTUP_TIMER_DURATION_MS > 0 &&
                (int32_t)(k_uptime_get_32() - startup_until) < 0) {
                max_sleep_ms = CONFIG_DT_LVGL_STARTUP_TIMER_PERIOD_MS;
            }

            uint32_t sleep_ms = MIN(delay, max_sleep_ms);
            k_sem_take(&dt_lvgl_wake_sem, K_MSEC(sleep_ms));
        } else {
            k_yield();
        }
    }
}

K_THREAD_DEFINE(lvgl_tid, CONFIG_DT_LVGL_STACK_SIZE, lvgl_thread, NULL, NULL, NULL,
                LVGL_THREAD_PRIORITY, 0, 0);
