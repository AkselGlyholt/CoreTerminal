#ifndef COMPONENT_PANEL_H
#define COMPONENT_PANEL_H

#include <lvgl.h>

/* ------------------------------------------------------------------
 * Usage:
 *
 *   PanelConfig cfg;
 *   cfg.x    = 10;
 *   cfg.y    = 10;
 *   cfg.w    = 200;
 *   cfg.h    = 100;
 *   cfg.tone = PANEL_ALERT;
 *   lv_obj_t *p = create_panel(parent, cfg);
 *
 *   lv_obj_t *label = create_text(p, "STATUS", FONT_SM, COL_TEXT);
 *   lv_obj_align(label, LV_ALIGN_TOP_LEFT, 0, 0);
 *
 *   panel_add_brackets(p, COL_CYAN_DIM, 14, 4);
 *
 *   // Re-tone later, e.g. once a condition clears:
 *   panel_set_tone(p, PANEL_OK);
 * ------------------------------------------------------------------ */

enum PanelTone {
    PANEL_NEUTRAL,   /* dark panel, teal hairline, vertical gradient */
    PANEL_DEEP,      /* darker inset, used for readouts              */
    PANEL_ALERT,     /* red-bordered, for critical status            */
    PANEL_OK         /* green-bordered, for success states           */
};

struct PanelConfig {
    int32_t   x      = 0;
    int32_t   y      = 0;
    int32_t   w      = 100;
    int32_t   h      = 100;
    PanelTone tone   = PANEL_NEUTRAL;
    int32_t   radius = -1;    /* -1 => RAD_PANEL */
    int32_t   pad    = -1;    /* -1 => PAD_PANEL */
};

void init_panel_styles();

lv_obj_t *create_panel(lv_obj_t *parent, PanelConfig cfg);

/* Re-tone an existing panel at runtime (e.g. critical -> ok). */
void panel_set_tone(lv_obj_t *panel, PanelTone tone);

/* Corner bracket marks, as seen framing the reactor diagram. */
void panel_add_brackets(lv_obj_t *panel, uint32_t colour, int32_t len,
                        int32_t inset);

/* Small helper: a text label with an explicit font + colour. */
lv_obj_t *create_text(lv_obj_t *parent, const char *txt,
                      const lv_font_t *font, uint32_t colour);

/* A plain unstyled, non-scrolling, non-clickable container. */
lv_obj_t *create_bare(lv_obj_t *parent, int32_t x, int32_t y,
                      int32_t w, int32_t h);

/* A solid rectangle - the workhorse for decorative detail. */
lv_obj_t *create_rect(lv_obj_t *parent, int32_t x, int32_t y,
                      int32_t w, int32_t h, uint32_t colour,
                      int32_t radius);

#endif /* COMPONENT_PANEL_H */