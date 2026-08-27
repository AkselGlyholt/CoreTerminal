#include "components/knob.h"
#include "components/panel.h"
#include "theme/tokens.h"
#include "util/math.h"

#include <cmath>
#include <cstdio>

/* ------------------------------------------------------------------
 * Dial geometry, outermost first. Radii are from the dial centre.
 *
 *   84  scale labels          0 / 90 / 180 / 270 / 360
 *   68  tick marks            13 radial ticks, majors longer
 *   62  cyan arc ring         + a wider glow arc behind it
 *   50  knurled rim           KNOB_KNURL_COUNT serrations
 *   46  disc edge             gradient metal body
 *   32..44  indicator         the cyan mark that tracks the value
 * ------------------------------------------------------------------ */
#define ARC_START_DEG   135
#define ARC_SWEEP_DEG   270

#define ARC_SIZE        124
#define ARC_GLOW_SIZE   124
#define BEZEL_SIZE      100
#define DISC_SIZE        92
#define DISC_INNER_SIZE  78
#define KNURL_RADIUS     43
#define TICK_COUNT       13
#define TICK_RADIUS      68
#define LABEL_RADIUS     84

#define IND_R_INNER      30
#define IND_R_OUTER      43

static lv_style_t s_arc_main;
static lv_style_t s_arc_glow;
static lv_style_t s_arc_knob;
static lv_style_t s_indicator;
static bool s_ready = false;

void init_knob_styles()
{
    if (s_ready) return;

    lv_style_init(&s_arc_main);
    lv_style_set_arc_width(&s_arc_main, 3);
    lv_style_set_arc_color(&s_arc_main, lv_color_hex(COL_CYAN));
    lv_style_set_arc_rounded(&s_arc_main, true);

    /* Fake bloom: a fat, faint arc sitting exactly behind the crisp one.
     * LVGL shadows don't follow an arc path, so this is the cheap way
     * to get the glow in the reference. */
    lv_style_init(&s_arc_glow);
    lv_style_set_arc_width(&s_arc_glow, 9);
    lv_style_set_arc_color(&s_arc_glow, lv_color_hex(COL_CYAN_GLOW));
    lv_style_set_arc_opa(&s_arc_glow, LV_OPA_30);
    lv_style_set_arc_rounded(&s_arc_glow, true);

    lv_style_init(&s_arc_knob);
    lv_style_set_bg_opa(&s_arc_knob, LV_OPA_TRANSP);
    lv_style_set_pad_all(&s_arc_knob, 0);

    lv_style_init(&s_indicator);
    lv_style_set_line_width(&s_indicator, 3);
    lv_style_set_line_rounded(&s_indicator, true);
    lv_style_set_line_color(&s_indicator, lv_color_hex(COL_CYAN_BRIGHT));

    s_ready = true;
}

/* Map a 0.0..1.0 sweep fraction onto its screen angle in radians. */
static float knob_angle_rad(float frac)
{
    const float deg = (float)ARC_START_DEG + frac * (float)ARC_SWEEP_DEG;
    return deg * (float)M_PI / 180.0f;
}

/* A point at `radius` from (cx, cy) along `angle` - shared by every ring
 * of objects scattered around the dial (ticks, knurling, scale labels). */
static void polar_point(int32_t cx, int32_t cy, float angle, float radius,
                        int32_t *x, int32_t *y)
{
    *x = cx + (int32_t)(cosf(angle) * radius);
    *y = cy + (int32_t)(sinf(angle) * radius);
}

/* ---- Decoration -------------------------------------------------- */

static void add_tick_ring(lv_obj_t *parent, int32_t cx, int32_t cy)
{
    for (int i = 0; i < TICK_COUNT; i++) {
        const float frac = (float)i / (float)(TICK_COUNT - 1);
        const float a = knob_angle_rad(frac);
        const bool  major = (i % 3 == 0);

        const int32_t len = major ? 9 : 5;
        const int32_t thk = major ? 2 : 1;

        int32_t w, h;
        oriented_wh(a, thk, len, &w, &h);

        int32_t px, py;
        polar_point(cx, cy, a, (float)TICK_RADIUS, &px, &py);

        create_rect(parent, px - w / 2, py - h / 2, w, h,
                    major ? COL_CYAN_DIM : COL_CYAN_DEEP, 0);
    }
}

static void add_knurl_ring(lv_obj_t *parent, int32_t cx, int32_t cy)
{
    for (int i = 0; i < KNOB_KNURL_COUNT; i++) {
        const float a = (float)i / (float)KNOB_KNURL_COUNT * 2.0f * (float)M_PI;

        /* Alternate light/dark so the rim reads as machined serrations
         * rather than a dotted ring. */
        const uint32_t col = (i % 2 == 0) ? COL_KNURL_HI : COL_KNURL_LO;

        int32_t w, h;
        oriented_wh(a, 2, 5, &w, &h);

        int32_t px, py;
        polar_point(cx, cy, a, (float)KNURL_RADIUS, &px, &py);

        create_rect(parent, px - w / 2, py - h / 2, w, h, col, 0);
    }
}

static void add_scale_labels(lv_obj_t *parent, int32_t cx, int32_t cy,
                             int32_t vmin, int32_t vmax)
{
    for (int i = 0; i < 5; i++) {
        const float frac = (float)i / 4.0f;
        const float a = knob_angle_rad(frac);
        const int32_t mark = vmin + (int32_t)lroundf(frac * (float)(vmax - vmin));

        char buf[12];
        snprintf(buf, sizeof(buf), "%d", (int)mark);

        lv_obj_t *l = create_text(parent, buf, FONT_XS, COL_TEXT_MUTED);
        lv_obj_update_layout(l);

        const int32_t lw = lv_obj_get_width(l);
        const int32_t lh = lv_obj_get_height(l);

        int32_t px, py;
        polar_point(cx, cy, a, (float)LABEL_RADIUS, &px, &py);

        lv_obj_set_pos(l, px - lw / 2, py - lh / 2);
    }
}

/* ---- Indicator --------------------------------------------------- */

static void knob_update_indicator(Knob *k, int32_t value)
{
    const float a = knob_angle_rad(value_frac(value, k->vmin, k->vmax));

    k->indPts[0].x = (lv_value_precise_t)(k->cx + cosf(a) * (float)IND_R_INNER);
    k->indPts[0].y = (lv_value_precise_t)(k->cy + sinf(a) * (float)IND_R_INNER);
    k->indPts[1].x = (lv_value_precise_t)(k->cx + cosf(a) * (float)IND_R_OUTER);
    k->indPts[1].y = (lv_value_precise_t)(k->cy + sinf(a) * (float)IND_R_OUTER);

    lv_line_set_points(k->indicator, k->indPts, 2);
}

/* Re-centre the value + unit pair as a group inside the readout panel,
 * with the unit's baseline sitting flush against the value's. Called on
 * creation and whenever the value text changes length. */
static void knob_layout_readout(Knob *k)
{
    lv_obj_update_layout(k->value);
    lv_obj_update_layout(k->unitLabel);

    const int32_t contentW = lv_obj_get_content_width(k->readout);
    const int32_t gap = 2;
    const int32_t vw = lv_obj_get_width(k->value);
    const int32_t vh = lv_obj_get_height(k->value);
    const int32_t uw = lv_obj_get_width(k->unitLabel);
    const int32_t uh = lv_obj_get_height(k->unitLabel);

    const bool hasUnit = uw > 0;
    const int32_t totalW = vw + (hasUnit ? gap + uw : 0);
    const int32_t x0 = (contentW - totalW) / 2;

    lv_obj_set_pos(k->value, x0, -3);
    if (hasUnit) lv_obj_set_pos(k->unitLabel, x0 + vw + gap, -3 + (vh - uh));
}

/* ---- Construction ------------------------------------------------ */

Knob *create_knob(lv_obj_t *parent, KnobConfig cfg)
{
    Knob *k = new Knob();
    k->aligned = false;
    k->vmin    = cfg.min;
    k->vmax    = cfg.max;
    snprintf(k->unit, sizeof(k->unit), "%s", cfg.unit ? cfg.unit : "");

    PanelConfig pc;
    pc.x = cfg.x; pc.y = cfg.y; pc.w = cfg.w; pc.h = cfg.h;
    pc.tone = PANEL_NEUTRAL;
    pc.pad  = 0;
    k->panel = create_panel(parent, pc);

    const int32_t cx = cfg.w / 2;
    const int32_t cy = 28 + ARC_SIZE / 2;
    k->cx = cx;
    k->cy = cy;

    /* Order here is z-order: everything is drawn in creation sequence. */
    add_tick_ring(k->panel, cx, cy);
    add_scale_labels(k->panel, cx, cy, cfg.min, cfg.max);

    /* Glow arc, then the crisp arc on top of it. */
    k->arcGlow = lv_arc_create(k->panel);
    lv_obj_remove_style_all(k->arcGlow);
    lv_obj_add_style(k->arcGlow, &s_arc_glow, LV_PART_MAIN);
    lv_obj_set_size(k->arcGlow, ARC_GLOW_SIZE, ARC_GLOW_SIZE);
    lv_obj_set_pos(k->arcGlow, cx - ARC_GLOW_SIZE / 2, cy - ARC_GLOW_SIZE / 2);
    lv_arc_set_bg_angles(k->arcGlow, ARC_START_DEG,
                         (ARC_START_DEG + ARC_SWEEP_DEG) % 360);
    lv_obj_set_style_arc_opa(k->arcGlow, LV_OPA_TRANSP, LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(k->arcGlow, LV_OPA_TRANSP, LV_PART_KNOB);
    lv_obj_remove_flag(k->arcGlow, LV_OBJ_FLAG_CLICKABLE);

    k->arc = lv_arc_create(k->panel);
    lv_obj_remove_style_all(k->arc);
    lv_obj_add_style(k->arc, &s_arc_main, LV_PART_MAIN);
    lv_obj_add_style(k->arc, &s_arc_knob, LV_PART_KNOB);
    lv_obj_set_size(k->arc, ARC_SIZE, ARC_SIZE);
    lv_obj_set_pos(k->arc, cx - ARC_SIZE / 2, cy - ARC_SIZE / 2);
    lv_arc_set_bg_angles(k->arc, ARC_START_DEG,
                         (ARC_START_DEG + ARC_SWEEP_DEG) % 360);
    lv_arc_set_range(k->arc, cfg.min, cfg.max);
    lv_arc_set_value(k->arc, cfg.value);
    lv_obj_set_style_arc_opa(k->arc, LV_OPA_TRANSP, LV_PART_INDICATOR);

    /* Dials are hardware-driven (see alignmentScreen_setKnobFromPot) rather
     * than touch-dragged. Without this the arc's default drag handling
     * would still move its internal value on a touch, desyncing it from
     * the indicator/readout, which only update via knob_set_value(). */
    lv_obj_remove_flag(k->arc, LV_OBJ_FLAG_CLICKABLE);

    if (cfg.on_change) {
        lv_obj_add_event_cb(k->arc, cfg.on_change, LV_EVENT_VALUE_CHANGED, k);
    }

    /* Disc body: lit at the top, falling into shadow at the bottom. */
    k->disc = create_rect(k->panel, cx - DISC_SIZE / 2, cy - DISC_SIZE / 2,
                          DISC_SIZE, DISC_SIZE, COL_METAL_HI, LV_RADIUS_CIRCLE);
    lv_obj_set_style_border_color(k->disc, lv_color_hex(COL_KNOB_DISC_BORDER), 0);
    lv_obj_set_style_border_width(k->disc, 1, 0);
    lv_obj_set_style_border_opa(k->disc, LV_OPA_60, 0);

    /* Indicator line, drawn last so it sits above the disc. */
    k->indicator = lv_line_create(k->panel);
    lv_obj_remove_style_all(k->indicator);
    lv_obj_add_style(k->indicator, &s_indicator, 0);
    lv_obj_set_pos(k->indicator, 0, 0);
    lv_obj_set_size(k->indicator, cfg.w, cy + ARC_SIZE / 2 + 4);
    lv_obj_remove_flag(k->indicator, LV_OBJ_FLAG_CLICKABLE);
    knob_update_indicator(k, cfg.value);

    /* Value readout */
    PanelConfig rc;
    rc.w = 130; rc.h = 44;
    rc.x = cx - 65;
    rc.y = cfg.h - 44 - 8;
    rc.tone   = PANEL_DEEP;
    rc.radius = RAD_INSET;
    rc.pad    = 2;
    k->readout = create_panel(k->panel, rc);

    char vbuf[16];
    snprintf(vbuf, sizeof(vbuf), "%d", (int)cfg.value);
    k->value = create_text(k->readout, vbuf, FONT_VALUE, COL_CYAN);

    k->unitLabel = create_text(k->readout, k->unit, FONT_XS, COL_TEXT_MUTED);

    knob_layout_readout(k);

    k->caption = create_text(k->readout, "NUVAERENDE", FONT_XS, COL_CYAN_DIM);
    lv_obj_align(k->caption, LV_ALIGN_BOTTOM_MID, 0, 0);

    return k;
}

/* ---- API --------------------------------------------------------- */

int32_t knob_get_value(Knob *k)
{
    return lv_arc_get_value(k->arc);
}

void knob_set_value(Knob *k, int32_t v)
{
    lv_arc_set_value(k->arc, v);
    knob_update_indicator(k, v);

    char buf[16];
    snprintf(buf, sizeof(buf), "%d", (int)v);
    lv_label_set_text(k->value, buf);

    knob_layout_readout(k);
}

void knob_set_aligned(Knob *k, bool aligned, const char *caption)
{
    /* Same tight/loose state as last call - the caller derives `caption`
     * from that same state, so there's nothing left to update. */
    if (aligned == k->aligned) return;
    k->aligned = aligned;

    const uint32_t accent = aligned ? COL_GREEN        : COL_CYAN;
    const uint32_t bright = aligned ? COL_GREEN_BRIGHT : COL_CYAN_BRIGHT;
    const uint32_t glow   = aligned ? COL_GREEN_DIM    : COL_CYAN_GLOW;

    lv_obj_set_style_text_color(k->value, lv_color_hex(accent), 0);
    lv_obj_set_style_text_color(k->caption,
        lv_color_hex(aligned ? COL_GREEN_DIM : COL_CYAN_DIM), 0);

    panel_set_tone(k->readout, aligned ? PANEL_OK : PANEL_DEEP);

    lv_obj_set_style_arc_color(k->arc,     lv_color_hex(accent), LV_PART_MAIN);
    lv_obj_set_style_arc_color(k->arcGlow, lv_color_hex(glow),   LV_PART_MAIN);
    lv_obj_set_style_arc_opa(k->arcGlow,
        aligned ? LV_OPA_50 : LV_OPA_30, LV_PART_MAIN);

    lv_obj_set_style_line_color(k->indicator, lv_color_hex(bright), 0);

    if (caption) lv_label_set_text(k->caption, caption);
}