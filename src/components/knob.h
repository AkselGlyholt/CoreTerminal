#ifndef COMPONENT_KNOB_H
#define COMPONENT_KNOB_H

#include <lvgl.h>

/* ------------------------------------------------------------------
 * Usage:
 *
 *   static void on_knob_change(lv_event_t *e)
 *   {
 *       Knob *k = (Knob *)lv_event_get_user_data(e);
 *       // ...recompute app state from knob_get_value(k)...
 *   }
 *
 *   KnobConfig cfg;
 *   cfg.x     = 0;
 *   cfg.y     = 0;
 *   cfg.min   = 0;
 *   cfg.max   = 100;             // dial sweeps cfg.min..cfg.max
 *   cfg.value = 75;
 *   cfg.unit  = "C";             // shown directly after the number
 *   cfg.on_change = on_knob_change;
 *   Knob *k = create_knob(parent, cfg);
 *
 *   knob_set_aligned(k, true, "JUSTERET");   // flip the dial to "in range"
 * ------------------------------------------------------------------ */

/* Knurl serrations around the disc rim. 48 reads as texture without
 * being individually countable. Drop to ~28 if the GIGA struggles -
 * each serration is one lv_obj. */
#define KNOB_KNURL_COUNT 48

struct Knob {
    lv_obj_t *panel;

    lv_obj_t *arcGlow;     /* wide, low-opacity arc behind the main one */
    lv_obj_t *arc;         /* the ring + the touch target               */
    lv_obj_t *disc;

    lv_obj_t *indicator;   /* lv_line, redrawn on every value change    */
    lv_point_precise_t indPts[2];

    lv_obj_t *readout;
    lv_obj_t *value;
    lv_obj_t *unitLabel;  /* smaller, muted suffix drawn right after the value */
    lv_obj_t *caption;

    int32_t   cx;          /* dial centre, panel-local */
    int32_t   cy;
    int32_t   vmin;        /* value at the start of the sweep */
    int32_t   vmax;        /* value at the end of the sweep   */
    char      unit[12];    /* appended directly after the value, e.g. "C", "Hz" */
    bool      aligned;     /* last state passed to knob_set_aligned(), so repeat calls are cheap no-ops */
};

struct KnobConfig {
    int32_t       x         = 0;
    int32_t       y         = 0;
    int32_t       w         = 194;
    int32_t       h         = 236;
    int32_t       min       = 0;
    int32_t       max       = 360;
    int32_t       value     = 0;      /* min..max */
    const char   *unit      = "\xC2\xB0"; /* degree sign, kept for existing dial callers */
    lv_event_cb_t on_change = nullptr;
};

void init_knob_styles();

Knob *create_knob(lv_obj_t *parent, KnobConfig cfg);

int32_t knob_get_value(Knob *k);
void    knob_set_value(Knob *k, int32_t v);

/* Switch the whole dial between the "in progress" and "aligned" look. */
void knob_set_aligned(Knob *k, bool aligned, const char *caption);

#endif /* COMPONENT_KNOB_H */