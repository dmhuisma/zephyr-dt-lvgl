#include <errno.h>

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <dt_lvgl.h>

#include "dt_lvgl_internal.h"

LOG_MODULE_REGISTER(dt_lvgl_event, CONFIG_LOG_DEFAULT_LEVEL);

static sys_slist_t callbacks = SYS_SLIST_STATIC_INIT(&callbacks);
static K_MUTEX_DEFINE(callbacks_lock);
static K_FIFO_DEFINE(async_calls);

void dt_lvgl_event_callback_init(struct dt_lvgl_event_callback *callback,
                                 dt_lvgl_event_callback_handler_t handler,
                                 void *user_data)
{
    if (callback == NULL) {
        return;
    }

    callback->node.next = NULL;
    callback->handler = handler;
    callback->user_data = user_data;
    callback->widget_filter = NULL;
    callback->event_filter = DT_LVGL_EVENT_NONE;
    callback->registered = false;
}

int dt_lvgl_event_callback_register(struct dt_lvgl_event_callback *callback)
{
    if (callback == NULL || callback->handler == NULL) {
        return -EINVAL;
    }

    k_mutex_lock(&callbacks_lock, K_FOREVER);
    if (!callback->registered) {
        sys_slist_append(&callbacks, &callback->node);
        callback->registered = true;
    }
    k_mutex_unlock(&callbacks_lock);

    return 0;
}

int dt_lvgl_event_callback_unregister(struct dt_lvgl_event_callback *callback)
{
    if (callback == NULL) {
        return -EINVAL;
    }

    k_mutex_lock(&callbacks_lock, K_FOREVER);
    if (callback->registered) {
        bool removed = sys_slist_find_and_remove(&callbacks, &callback->node);
        callback->registered = !removed;
    }
    k_mutex_unlock(&callbacks_lock);

    return callback->registered ? -ENOENT : 0;
}

void dt_lvgl_event_notify(const struct dt_lvgl_event *event)
{
    if (event == NULL) {
        return;
    }

    k_mutex_lock(&callbacks_lock, K_FOREVER);

    struct dt_lvgl_event_callback *callback;
    SYS_SLIST_FOR_EACH_CONTAINER(&callbacks, callback, node) {
        if (callback->widget_filter != NULL && callback->widget_filter != event->widget) {
            continue;
        }

        if (callback->event_filter != DT_LVGL_EVENT_NONE &&
            callback->event_filter != event->event) {
            continue;
        }

        callback->handler(event, callback->user_data);
    }

    k_mutex_unlock(&callbacks_lock);
}

void dt_lvgl_async_init(struct dt_lvgl_async *async, dt_lvgl_async_handler_t handler,
                        void *user_data)
{
    if (async == NULL) {
        return;
    }

    async->fifo_reserved = NULL;
    async->handler = handler;
    async->user_data = user_data;
    atomic_clear(&async->queued);
}

int dt_lvgl_async_submit(struct dt_lvgl_async *async)
{
    if (async == NULL || async->handler == NULL) {
        return -EINVAL;
    }

    if (!atomic_cas(&async->queued, 0, 1)) {
        return -EALREADY;
    }

    k_fifo_put(&async_calls, async);
    dt_lvgl_wake();
    return 0;
}

void dt_lvgl_async_process_pending(void)
{
    struct dt_lvgl_async *async;

    while ((async = k_fifo_get(&async_calls, K_NO_WAIT)) != NULL) {
        atomic_clear(&async->queued);
        async->handler(async->user_data);
    }
}
