#include "components/button.h"
#include "theme/tokens.h"

static lv_style_t s_primary;
static lv_style_t s_secondary;
static lv_style_t s_pressed;
static bool s_ready = false;

void init_button_styles()
{
    if (s_ready) return;

    lv_style_init(&s_primary);
    lv_style_set_bg_color(&s_primary, lv_color_hex(COL_CYAN_DEEP));
    lv_style_set_bg_opa(&s_primary, LV_OPA_COVER);
    lv_style_set_border_color(&s_primary, lv_color_hex(COL_CYAN_DIM));
    lv_style_set_border_width(&s_primary, 1);
    lv_style_set_radius(&s_primary, RAD_PANEL);
    lv_style_set_text_color(&s_primary, lv_color_hex(COL_CYAN_BRIGHT));

    lv_style_init(&s_secondary);
    lv_style_set_bg_color(&s_secondary, lv_color_hex(COL_PANEL));
    lv_style_set_bg_opa(&s_secondary, LV_OPA_COVER);
    lv_style_set_border_color(&s_secondary, lv_color_hex(COL_BORDER));
    lv_style_set_border_width(&s_secondary, 1);
    lv_style_set_radius(&s_secondary, RAD_PANEL);
    lv_style_set_text_color(&s_secondary, lv_color_hex(COL_TEXT));

    /* Shared pressed-state overlay, added on top of whichever base
     * style the button uses. */
    lv_style_init(&s_pressed);
    lv_style_set_bg_color(&s_pressed, lv_color_hex(COL_CYAN_GLOW));

    s_ready = true;
}

static lv_style_t *style_for(ButtonVariant variant)
{
    return variant == BTN_PRIMARY ? &s_primary : &s_secondary;
}

lv_obj_t *create_button(lv_obj_t *parent, ButtonConfig cfg)
{
    lv_obj_t *btn = lv_btn_create(parent);
    lv_obj_remove_style_all(btn);
    lv_obj_add_style(btn, style_for(cfg.variant), 0);
    lv_obj_add_style(btn, &s_pressed, LV_STATE_PRESSED);
    lv_obj_set_size(btn, cfg.width, cfg.height);

    lv_obj_t *label = lv_label_create(btn);
    lv_label_set_text(label, cfg.text);
    lv_obj_center(label);

    if (cfg.on_click) {
        lv_obj_add_event_cb(btn, cfg.on_click, LV_EVENT_CLICKED, nullptr);
    }

    return btn;
}
