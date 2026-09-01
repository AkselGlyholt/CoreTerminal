#include "screens/alignment/alignmentScreen.h"
#include "shell/shell.h"

#include "components/panel.h"
#include "components/knob.h"
#include "components/waveform.h"
#include "theme/tokens.h"
#include "util/math.h"
#include "audio/tone.h"

#include <cmath>

lv_obj_t* alignmentScreen = nullptr;

/* --- Puzzle definition --------------------------------------------
 * Each coil resonates over its own realistic band, so ranges and
 * targets differ per coil rather than sharing one 0..360 scale. */
struct Coil
{
    int32_t min, max, target, start;
};

static const Coil COILS[] = {
    {20, 80, 50, 35},
    {100, 400, 250, 340},
    {300, 900, 600, 480},
};
static const int COIL_COUNT = sizeof(COILS) / sizeof(COILS[0]);

#define ALIGN_TOLERANCE_FRAC   (4.0f / 360.0f)   /* fraction of a coil's own sweep */

/* The "in range" window in value units, computed once per coil (see
 * buildAlignmentScreen) since it depends only on the constants above. */
static int32_t COIL_TOL[COIL_COUNT];

/* Audible feedback on pin 2: the further off, the lower the hum; dead-on
 * target rings out three octaves higher (220 Hz -> 1760 Hz, both A). */
#define TONE_FREQ_MIN  220.0f
#define TONE_FREQ_MAX  1260.0f

/* --- Screen state -------------------------------------------------- */
static Shell* shell = nullptr;
static Knob* knobs[COIL_COUNT];
static Waveform* resonance = nullptr;

static lv_obj_t* statusStrip = nullptr;
static lv_obj_t* successModal = nullptr;

static bool solved = false;

/* Latches true the first time the puzzle is solved and never reverts -
 * `solved` above flips back to false the moment a coil drifts out of
 * tolerance again, which would otherwise let a stray A press silently do
 * nothing while the modal is still on screen telling the user to press it. */
static bool succeeded = false;

/* 0.0 (opposite ends of the sweep) .. 1.0 (exact) for one coil. */
static float coil_alignment(int32_t current, int32_t target, int32_t lo, int32_t hi)
{
    const float d = fabsf(value_frac(current, lo, hi) - value_frac(target, lo, hi));
    return 1.0f - d;
}

/* The "in range" window in value units, never narrower than one step of the
 * dial. The arc reports whole numbers, and coil 0 only spans 60, so applying
 * the fraction alone rounds to less than 1 and demands an exact hit that no
 * amount of dragging reliably lands. Coils 1 and 2 are wide enough that the
 * fraction already exceeds a step, so this only rescues the narrow one. */
static int32_t coil_tolerance(int32_t lo, int32_t hi)
{
    const int32_t t = (int32_t)lroundf(ALIGN_TOLERANCE_FRAC * (float)(hi - lo));
    return t < 1 ? 1 : t;
}

static void enter_success_state();

bool alignmentScreen_isSucceeded()
{
    return succeeded;
}

static void recalculate()
{
    float sum = 0.0f;
    bool allTight = true;

    for (int i = 0; i < COIL_COUNT; i++)
    {
        const int32_t v = knob_get_value(knobs[i]);
        const float alignment = coil_alignment(v, COILS[i].target, COILS[i].min, COILS[i].max);
        sum += alignment;

        const int32_t off = v > COILS[i].target
                                ? v - COILS[i].target
                                : COILS[i].target - v;
        const bool tight = off <= COIL_TOL[i];
        if (!tight) allTight = false;

        knob_set_aligned(knobs[i], tight, tight ? "JUSTERET" : "NUVÆRENDE");
    }

    float pitch = sum / (float)COIL_COUNT;

    /* Sharpen the response so the last few degrees are audible/visible.
     * Without this the wave barely changes over the final stretch. */
    pitch = powf(pitch, 2.2f);

    waveform_set_pitch(resonance, pitch);

    const unsigned int toneFreq = (unsigned int)lroundf(
        TONE_FREQ_MIN + (TONE_FREQ_MAX - TONE_FREQ_MIN) * pitch);

    /* Once succeeded latches, leave the tone off for good - without this
     * guard, pot jitter that nudges the (already tight) coils to a
     * slightly different pitch would round to a new toneFreq and re-arm
     * the ticker, undoing the tone_stop() in enter_success_state(). */
    static unsigned int lastToneFreq = 0; /* 0 never occurs: TONE_FREQ_MIN > 0 */
    if (!succeeded && toneFreq != lastToneFreq)
    {
        tone_set(toneFreq);
        lastToneFreq = toneFreq;
    }

    /* Core stability tracks the tone: 18% floor, 42% once resonant. */
    const int stabPct = 18 + (int)(pitch * 24.0f);

    if (allTight && !solved)
    {
        enter_success_state();
    }
    else if (!allTight)
    {
        solved = false;
        shell_set_stability(shell, stabPct, false,
                            "KERNEOVERBELASTNING", nullptr);
    }
}

static void on_knob_change(lv_event_t* e)
{
    /* Only fires if the arc ever becomes touch-draggable again (it's
     * non-clickable today, see create_knob): re-syncs the indicator and
     * readout, which knob_set_value keeps in step separately from the
     * arc's own internal value, to whatever a touch just left in the arc. */
    Knob* k = (Knob*)lv_event_get_user_data(e);
    knob_set_value(k, knob_get_value(k));
    recalculate();
}

/* A pot's physical end-stops rarely land exactly on 0/1023 - wiring and
 * component tolerance eat a few counts off each end. A fixed deadband at
 * each raw extreme absorbs that: anything inside it snaps to the coil's
 * min/max instead of requiring an exact hit on 0/1023.
 *
 * This used to be learned live (each coil's raw range widened as the knob
 * visited its true extremes), but that made every sample that set a new
 * min/max snap the mapping to that min/max right then - since the
 * guard margin was a percentage of the learned span, and the current
 * sample is by construction at the edge of that span right after it
 * updates it. In practice the knob banged between its two ends and only
 * settled into a smooth 1:1 mapping once the pot had been turned through
 * its full physical travel at least once. A fixed range has no such
 * ritual: it's correct from the very first sample. */
#define POT_RAW_MAX  1023  /* analogRead() default resolution is 10-bit */
#define POT_DEADBAND 40    /* ~4% of full scale, absorbed at each end */

void alignmentScreen_setKnobFromPot(int idx, int32_t rawAdc)
{
    if (idx < 0 || idx >= COIL_COUNT) return;

    const int32_t loGuard = POT_DEADBAND;
    const int32_t hiGuard = POT_RAW_MAX - POT_DEADBAND;

    int32_t v;
    if (rawAdc <= loGuard)
    {
        v = COILS[idx].min;
    }
    else if (rawAdc >= hiGuard)
    {
        v = COILS[idx].max;
    }
    else
    {
        v = COILS[idx].min +
            ((rawAdc - loGuard) * (COILS[idx].max - COILS[idx].min)) / (hiGuard - loGuard);
    }

    /* Skip redundant redraws when ADC noise doesn't move the mapped value. */
    if (v == knob_get_value(knobs[idx])) return;

    knob_set_value(knobs[idx], v);
    recalculate();
}

/* Full-screen success overlay telling the user to press A on the numpad
 * to continue. Guarded on successModal since enter_success_state() can
 * run again after a later dropout (see `solved` vs `succeeded` above) -
 * without the guard each re-entry would stack another backdrop+panel. */
static void build_success_modal()
{
    if (successModal) return;

    lv_obj_t* backdrop = create_rect(alignmentScreen, 0, 0, SCREEN_W, SCREEN_H,
                                     COL_BG, 0);
    lv_obj_set_style_bg_opa(backdrop, LV_OPA_70, 0);

    PanelConfig mc;
    mc.w = 360;
    mc.h = 150;
    mc.x = (SCREEN_W - mc.w) / 2;
    mc.y = (SCREEN_H - mc.h) / 2;
    mc.tone = PANEL_OK;
    lv_obj_t* modal = create_panel(backdrop, mc);

    lv_obj_t* icon = create_text(modal, LV_SYMBOL_OK, FONT_XL, COL_GREEN);
    lv_obj_align(icon, LV_ALIGN_TOP_MID, 0, 4);

    lv_obj_t* title = create_text(modal, "JUSTERING FULDFØRT", FONT_LG, COL_GREEN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 40);

    lv_obj_t* body = create_text(modal,
                                 "TRYK A PÅ TALTASTATURET FOR AT FORTSÆTTE",
                                 FONT_SM, COL_TEXT);
    lv_obj_set_width(body, mc.w - 40);
    lv_obj_set_style_text_align(body, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(body, LV_ALIGN_BOTTOM_MID, 0, -16);

    lv_obj_move_foreground(backdrop);
    successModal = backdrop;
}

static void enter_success_state()
{
    solved = true;
    succeeded = true;

    /* This tick's tone_set() call above already fired (it runs before this
     * check), so stop it here rather than just skipping future calls. */
    tone_stop();

    shell_set_phase(shell, "FASE 1 FULDFØRT", "EFFEKTJUSTERING OPNÅET", true);
    shell_set_core_status(shell, "KERNESTATUS: KRITISK",
                          "GENOPRETNING I GANG", true);
    shell_set_stability(shell, 42, true, "KERNESTABILITET",
                        "STABILISERING I GANG");
    shell_set_phase_lock(shell, true, "FASE 2 LÅST OP",
                         "FORTSÆT TIL KERNEPARAMETRE");

    /* With the instruction header gone, the strip is the only in-body
     * success cue left - everything else now reads from the shell. */
    lv_obj_remove_flag(statusStrip, LV_OBJ_FLAG_HIDDEN);

    build_success_modal();
}

void buildAlignmentScreen()
{
    for (int i = 0; i < COIL_COUNT; i++)
    {
        COIL_TOL[i] = coil_tolerance(COILS[i].min, COILS[i].max);
    }

    alignmentScreen = lv_obj_create(NULL);

    ShellConfig sc;
    sc.phaseTitle = "FASE 1: EFFEKTJUSTERING";
    sc.phaseSub = nullptr;
    sc.lockTitle = "FASE 2 LÅST";
    sc.lockSub = "JUSTERING PÅKRÆVET";
    shell = shell_create(alignmentScreen, sc);

    lv_obj_t* body = shell->content;

    /* --- Three coil knobs ---
     * knobY is 0 now: the instruction header used to occupy the top 38px,
     * and leaving that reserved just pushed a dead band above the dials. */
    const int32_t knobW = (CONTENT_W - (2 * GAP)) / COIL_COUNT;
    const int32_t knobY = 0;
    const int32_t knobH = 216;

    for (int i = 0; i < COIL_COUNT; i++)
    {
        KnobConfig kc;
        kc.x = i * (knobW + GAP);
        kc.y = knobY;
        kc.w = knobW;
        kc.h = knobH;
        kc.min = COILS[i].min;
        kc.max = COILS[i].max;
        kc.value = COILS[i].start;
        kc.unit = "Hz";
        kc.on_change = on_knob_change;

        knobs[i] = create_knob(body, kc);
    }

    /* --- Resonance / tone panel ---
     * Absorbs everything the knobs don't use: 132px tall instead of 94.
     * The trace is the only feedback channel left, so it gets the room. */
    const int32_t resY = knobY + knobH + GAP;
    const int32_t resH = CONTENT_H - resY;

    PanelConfig rc;
    rc.x = 0;
    rc.y = resY;
    rc.w = CONTENT_W;
    rc.h = resH;
    rc.pad = 8;
    lv_obj_t* res = create_panel(body, rc);

    lv_obj_t* resTitle = create_text(res, "RESONANS / TONE", FONT_SM, COL_CYAN);
    lv_obj_align(resTitle, LV_ALIGN_TOP_LEFT, 0, 0);

    /* Panel inner height is 114 (132 - border - 2*pad):
     *   title  0..14
     *   wave  20..88
     *   strip 94..114  (bottom aligned, only visible once solved) */
    WaveformConfig wc;
    wc.x = 0;
    wc.y = 20;
    wc.w = CONTENT_W - 18;
    wc.h = 68;
    resonance = create_waveform(res, wc);

    /* Success strip - hidden until every coil is inside tolerance. */
    statusStrip = create_rect(res, 0, 0, CONTENT_W - 18, 20, COL_GREEN_DEEP, RAD_INSET);
    lv_obj_align(statusStrip, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_set_style_border_color(statusStrip, lv_color_hex(COL_GREEN_DIM), 0);
    lv_obj_set_style_border_width(statusStrip, 1, 0);
    lv_obj_add_flag(statusStrip, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t* stripIcon = create_text(statusStrip, LV_SYMBOL_OK, FONT_SM, COL_GREEN);
    lv_obj_align(stripIcon, LV_ALIGN_LEFT_MID, 6, 0);

    lv_obj_t* stripLeft = create_text(statusStrip, "RESONANS STABIL", FONT_XS, COL_GREEN);
    lv_obj_align(stripLeft, LV_ALIGN_LEFT_MID, 24, 0);

    lv_obj_t* stripRight = create_text(statusStrip,
                                       "ALLE SPOLER JUSTERET INDEN FOR OPTIMALT OMRÅDE",
                                       FONT_XS, COL_GREEN_DIM);
    lv_obj_align(stripRight, LV_ALIGN_RIGHT_MID, -8, 0);

    /* Seed the initial tone and stability from the starting knob values. */
    recalculate();
}
