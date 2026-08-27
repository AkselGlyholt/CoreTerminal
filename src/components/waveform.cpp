#include "components/waveform.h"
#include "theme/tokens.h"

#include <cmath>

/* --- Tuning -------------------------------------------------------
 * These map pitch (0..1) onto what you actually see. The whole point
 * of this screen is that pitch is legible without a numeric readout,
 * so all channels move together.
 * ------------------------------------------------------------------ */
#define WAVE_FREQ_LOW    1.4f
#define WAVE_FREQ_HIGH   7.5f
#define WAVE_AMP_LOW     0.28f
#define WAVE_AMP_HIGH    0.86f
#define WAVE_SCROLL      0.22f
#define WAVE_TICK_MS     40

static lv_style_t s_line;
static lv_style_t s_glow;
static bool s_ready = false;

void init_waveform_styles()
{
    if (s_ready) return;

    lv_style_init(&s_line);
    lv_style_set_line_width(&s_line, 2);
    lv_style_set_line_rounded(&s_line, true);
    lv_style_set_line_color(&s_line, lv_color_hex(COL_CYAN_DIM));

    /* Same path, fatter and faint, drawn underneath - gives the trace
     * the soft bloom the reference has without a real blur pass. */
    lv_style_init(&s_glow);
    lv_style_set_line_width(&s_glow, 6);
    lv_style_set_line_rounded(&s_glow, true);
    lv_style_set_line_color(&s_glow, lv_color_hex(COL_CYAN_GLOW));
    lv_style_set_line_opa(&s_glow, LV_OPA_20);

    s_ready = true;
}

static float lerpf(float a, float b, float t) { return a + (b - a) * t; }

static void waveform_recompute(Waveform *wf)
{
    const float freq = lerpf(WAVE_FREQ_LOW, WAVE_FREQ_HIGH, wf->pitch);
    const float amp  = lerpf(WAVE_AMP_LOW,  WAVE_AMP_HIGH,  wf->pitch)
                       * (float)(wf->h) * 0.5f;
    const float mid  = (float)(wf->h) * 0.5f;

    for (int i = 0; i < WAVE_POINTS; i++) {
        const float t = (float)i / (float)(WAVE_POINTS - 1);
        const float y = mid + amp * sinf(2.0f * (float)M_PI * freq * t + wf->phase);

        wf->pts[i].x = (lv_value_precise_t)(t * (float)(wf->w));
        wf->pts[i].y = (lv_value_precise_t)y;
    }

    lv_line_set_points(wf->line, wf->pts, WAVE_POINTS);
    lv_line_set_points(wf->glow, wf->pts, WAVE_POINTS);
}

static void waveform_apply_colour(Waveform *wf)
{
    const lv_color_t cold = lv_color_hex(COL_CYAN_DIM);
    const lv_color_t hot  = lv_color_hex(COL_GREEN);
    const uint8_t    mix  = (uint8_t)(wf->pitch * 255.0f);

    lv_obj_set_style_line_color(wf->line, lv_color_mix(hot, cold, mix), 0);

    const lv_color_t gcold = lv_color_hex(COL_CYAN_GLOW);
    const lv_color_t ghot  = lv_color_hex(COL_GREEN_DIM);
    lv_obj_set_style_line_color(wf->glow, lv_color_mix(ghot, gcold, mix), 0);

    /* Bloom intensifies as the tone climbs. */
    lv_obj_set_style_line_opa(wf->glow,
        (lv_opa_t)(LV_OPA_10 + (uint8_t)(wf->pitch * 60.0f)), 0);
}

static void waveform_tick(lv_timer_t *t)
{
    Waveform *wf = (Waveform *)lv_timer_get_user_data(t);

    wf->phase += WAVE_SCROLL * lerpf(0.6f, 2.2f, wf->pitch);
    if (wf->phase > 2.0f * (float)M_PI) wf->phase -= 2.0f * (float)M_PI;

    waveform_recompute(wf);
}

Waveform *create_waveform(lv_obj_t *parent, WaveformConfig cfg)
{
    Waveform *wf = new Waveform();

    wf->w     = cfg.w;
    wf->h     = cfg.h;
    wf->pitch = 0.0f;
    wf->phase = 0.0f;

    wf->glow = lv_line_create(parent);
    lv_obj_remove_style_all(wf->glow);
    lv_obj_add_style(wf->glow, &s_glow, 0);
    lv_obj_set_pos(wf->glow, cfg.x, cfg.y);
    lv_obj_set_size(wf->glow, cfg.w, cfg.h);
    lv_obj_remove_flag(wf->glow, LV_OBJ_FLAG_CLICKABLE);

    wf->line = lv_line_create(parent);
    lv_obj_remove_style_all(wf->line);
    lv_obj_add_style(wf->line, &s_line, 0);
    lv_obj_set_pos(wf->line, cfg.x, cfg.y);
    lv_obj_set_size(wf->line, cfg.w, cfg.h);
    lv_obj_remove_flag(wf->line, LV_OBJ_FLAG_CLICKABLE);

    waveform_recompute(wf);
    waveform_apply_colour(wf);

    wf->timer = lv_timer_create(waveform_tick, WAVE_TICK_MS, wf);

    return wf;
}

void waveform_set_pitch(Waveform *wf, float pitch)
{
    if (pitch < 0.0f) pitch = 0.0f;
    if (pitch > 1.0f) pitch = 1.0f;

    wf->pitch = pitch;
    waveform_apply_colour(wf);
    waveform_recompute(wf);
}

void waveform_destroy(Waveform *wf)
{
    if (!wf) return;
    if (wf->timer) lv_timer_delete(wf->timer);
    delete wf;
}