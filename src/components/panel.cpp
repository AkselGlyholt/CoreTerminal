#include "components/panel.h"
#include "theme/tokens.h"

/* Styles are private to this translation unit - nothing outside
 * panel.cpp can reach in and depend on them. */
static lv_style_t s_neutral;
static lv_style_t s_deep;
static lv_style_t s_alert;
static lv_style_t s_ok;
static bool s_ready = false;

/* Panels in the reference are not flat fills - they lift very slightly
 * towards the top edge. The gradient is subtle on purpose; anything
 * stronger reads as a button rather than a housing. */
static void base_style(lv_style_t *st, uint32_t top, uint32_t bottom,
                       uint32_t border)
{
    lv_style_init(st);
    lv_style_set_bg_color(st, lv_color_hex(top));
    lv_style_set_bg_grad_color(st, lv_color_hex(bottom));
    lv_style_set_bg_grad_dir(st, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(st, LV_OPA_COVER);
    lv_style_set_border_color(st, lv_color_hex(border));
    lv_style_set_border_width(st, 1);
    lv_style_set_border_opa(st, LV_OPA_COVER);
    lv_style_set_radius(st, RAD_PANEL);
    lv_style_set_pad_all(st, PAD_PANEL);
    lv_style_set_text_color(st, lv_color_hex(COL_TEXT));
}

void init_panel_styles()
{
    if (s_ready) return;

    base_style(&s_neutral, COL_PANEL_TOP,  COL_PANEL,      COL_BORDER);
    base_style(&s_deep,    COL_PANEL_INSET, COL_PANEL_DEEP, COL_BORDER_SOFT);
    base_style(&s_alert,   0x33110B,        COL_RED_DEEP,   COL_RED_DIM);
    base_style(&s_ok,      0x102D1C,        COL_GREEN_DEEP, COL_GREEN_DIM);

    s_ready = true;
}

static lv_style_t *style_for(PanelTone tone)
{
    switch (tone) {
        case PANEL_DEEP:  return &s_deep;
        case PANEL_ALERT: return &s_alert;
        case PANEL_OK:    return &s_ok;
        default:          return &s_neutral;
    }
}


lv_obj_t *create_panel(lv_obj_t *parent, PanelConfig cfg)
{
    lv_obj_t *p = lv_obj_create(parent);

    lv_obj_remove_style_all(p);
    lv_obj_add_style(p, style_for(cfg.tone), 0);

    lv_obj_set_pos(p, cfg.x, cfg.y);
    lv_obj_set_size(p, cfg.w, cfg.h);

    if (cfg.radius >= 0) lv_obj_set_style_radius(p, cfg.radius, 0);
    if (cfg.pad    >= 0) lv_obj_set_style_pad_all(p, cfg.pad, 0);

    lv_obj_remove_flag(p, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(p, LV_OBJ_FLAG_CLICKABLE);

    return p;
}

void panel_set_tone(lv_obj_t *panel, PanelTone tone)
{
    lv_obj_remove_style(panel, &s_neutral, 0);
    lv_obj_remove_style(panel, &s_deep,    0);
    lv_obj_remove_style(panel, &s_alert,   0);
    lv_obj_remove_style(panel, &s_ok,      0);
    lv_obj_add_style(panel, style_for(tone), 0);
}

lv_obj_t *create_rect(lv_obj_t *parent, int32_t x, int32_t y,
                      int32_t w, int32_t h, uint32_t colour, int32_t radius)
{
    lv_obj_t *r = lv_obj_create(parent);
    lv_obj_remove_style_all(r);
    lv_obj_set_pos(r, x, y);
    lv_obj_set_size(r, w, h);
    lv_obj_set_style_bg_color(r, lv_color_hex(colour), 0);
    lv_obj_set_style_bg_opa(r, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(r, radius, 0);
    lv_obj_set_style_border_width(r, 0, 0);
    lv_obj_set_style_pad_all(r, 0, 0);
    lv_obj_remove_flag(r, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(r, LV_OBJ_FLAG_CLICKABLE);
    return r;
}

lv_obj_t *create_bare(lv_obj_t *parent, int32_t x, int32_t y,
                      int32_t w, int32_t h)
{
    lv_obj_t *c = lv_obj_create(parent);
    lv_obj_remove_style_all(c);
    lv_obj_set_pos(c, x, y);
    lv_obj_set_size(c, w, h);
    lv_obj_set_style_pad_all(c, 0, 0);
    lv_obj_set_style_border_width(c, 0, 0);
    lv_obj_set_style_bg_opa(c, LV_OPA_TRANSP, 0);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE);
    return c;
}

void panel_add_brackets(lv_obj_t *panel, uint32_t colour, int32_t len,
                        int32_t inset)
{
    static const lv_align_t aligns[4] = {
        LV_ALIGN_TOP_LEFT, LV_ALIGN_TOP_RIGHT,
        LV_ALIGN_BOTTOM_LEFT, LV_ALIGN_BOTTOM_RIGHT
    };

    for (int i = 0; i < 4; i++) {
        const bool right  = (i == 1 || i == 3);
        const bool bottom = (i == 2 || i == 3);
        const int32_t ox  = right  ? -inset : inset;
        const int32_t oy  = bottom ? -inset : inset;

        lv_obj_t *hb = create_rect(panel, 0, 0, len, 2, colour, 0);
        lv_obj_align(hb, aligns[i], ox, oy);

        lv_obj_t *vb = create_rect(panel, 0, 0, 2, len, colour, 0);
        lv_obj_align(vb, aligns[i], ox, oy);
    }
}

lv_obj_t *create_text(lv_obj_t *parent, const char *txt,
                      const lv_font_t *font, uint32_t colour)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_label_set_text(l, txt);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, lv_color_hex(colour), 0);
    return l;
}