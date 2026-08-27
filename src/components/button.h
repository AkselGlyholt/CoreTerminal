#ifndef LVGL_BUTTON_H
#define LVGL_BUTTON_H
#include <lvgl.h>

/* ------------------------------------------------------------------
 * Usage:
 *
 *   static void on_click(lv_event_t *e)
 *   {
 *       // handle press
 *   }
 *
 *   ButtonConfig cfg;
 *   cfg.text     = "CONTINUE";
 *   cfg.width    = 150;
 *   cfg.height   = 60;
 *   cfg.variant  = BTN_PRIMARY;
 *   cfg.on_click = on_click;
 *   lv_obj_t *btn = create_button(parent, cfg);
 * ------------------------------------------------------------------ */

enum ButtonVariant {
    BTN_PRIMARY,
    BTN_SECONDARY
};

struct ButtonConfig {
    const char *text;
    int width = 150;
    int height = 60;
    ButtonVariant variant = BTN_PRIMARY;
    lv_event_cb_t on_click = nullptr;
};

void init_button_styles();

lv_obj_t *create_button(lv_obj_t *parent, ButtonConfig config);

#endif //LVGL_BUTTON_H
