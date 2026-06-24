#define DT_DRV_COMPAT dt_lvgl_native_sim_demo_input_source

#include <errno.h>

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

static int demo_input_source_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}

#define DEMO_INPUT_SOURCE_DEFINE(n)                                                               \
    DEVICE_DT_INST_DEFINE(n, demo_input_source_init, NULL, NULL, NULL, POST_KERNEL,               \
                          CONFIG_INPUT_INIT_PRIORITY, NULL);

DT_INST_FOREACH_STATUS_OKAY(DEMO_INPUT_SOURCE_DEFINE)

#endif

int native_sim_demo_input_source_emit(const struct device *dev, uint16_t code)
{
    if (dev == NULL) {
        return -EINVAL;
    }

    int err = input_report_key(dev, code, 1, true, K_NO_WAIT);
    if (err < 0) {
        return err;
    }

    return input_report_key(dev, code, 0, true, K_NO_WAIT);
}
