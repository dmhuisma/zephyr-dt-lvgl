#ifndef DT_LVGL_INTERNAL_H_
#define DT_LVGL_INTERNAL_H_

void dt_lvgl_wake(void);

/*
 * Applies the queued runtime updates whose widget has been created, and holds
 * the rest, in order, until the next time the runtime updates are processed.
 * For the first frame, which is drawn before most widgets are created.
 */
void dt_lvgl_runtime_process_created(void);

#endif /* DT_LVGL_INTERNAL_H_ */
