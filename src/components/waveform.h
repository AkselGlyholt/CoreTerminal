#ifndef COMPONENT_WAVEFORM_H
#define COMPONENT_WAVEFORM_H

#include <lvgl.h>

/* ------------------------------------------------------------------
 * Usage:
 *
 *   WaveformConfig cfg;
 *   cfg.x = 0;
 *   cfg.y = 20;
 *   cfg.w = 400;
 *   cfg.h = 68;
 *   Waveform *wf = create_waveform(parent, cfg);
 *
 *   waveform_set_pitch(wf, 0.75f);   // 0..1, drives frequency/amplitude/colour
 *
 *   // On teardown (e.g. leaving the screen):
 *   waveform_destroy(wf);
 * ------------------------------------------------------------------ */

/* Number of sampled points along the wave. Higher = smoother but more
 * work per frame; 96 is a good balance at ~550px wide. */
#define WAVE_POINTS 96

struct Waveform {
    lv_obj_t            *line;    /* crisp trace                     */
    lv_obj_t            *glow;    /* fatter, faint trace behind it   */
    lv_point_precise_t   pts[WAVE_POINTS];
    int32_t              w;
    int32_t              h;
    float                pitch;   /* 0.0 = flat/low, 1.0 = aligned   */
    float                phase;   /* animation phase, radians        */
    lv_timer_t          *timer;
};

struct WaveformConfig {
    int32_t x = 0;
    int32_t y = 0;
    int32_t w = 400;
    int32_t h = 44;
};

void init_waveform_styles();

Waveform *create_waveform(lv_obj_t *parent, WaveformConfig cfg);

/* pitch is clamped to 0..1. Drives frequency, amplitude and colour. */
void waveform_set_pitch(Waveform *wf, float pitch);

void waveform_destroy(Waveform *wf);

#endif /* COMPONENT_WAVEFORM_H */