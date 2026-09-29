#include "shell/shell.h"
#include "shell/shellInternal.h"
#include "components/panel.h"
#include "state/reactor.h"
#include "theme/tokens.h"

#include <cstdio>

/* ------------------------------------------------------------------- API */

Shell* shell_create(lv_obj_t* screen, ShellConfig cfg)
{
    Shell* sh = new Shell();
    sh->screen = screen;

    lv_obj_set_style_bg_color(screen, lv_color_hex(COL_BG), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(screen, 0, 0);
    lv_obj_set_style_border_width(screen, 0, 0);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    /* Outer chrome: a hairline frame just inside the bezel, as in the
     * reference. Drawn first so every panel sits on top of it. */
    lv_obj_t* frame = create_bare(screen, 1, 1, SCREEN_W - 2, SCREEN_H - 2);
    lv_obj_set_style_border_color(frame, lv_color_hex(COL_FRAME), 0);
    lv_obj_set_style_border_width(frame, 1, 0);
    lv_obj_set_style_radius(frame, 3, 0);

    build_top_bar(sh, cfg);
    build_sidebar(sh);
    build_bottom_bar(sh, cfg);

    /* Seed this Shell's sidebar from the shared reactor state rather than
     * leaving build_sidebar()'s hardcoded default on screen. */
    ReactorState& reactor = reactor_state();
    shell_set_stability(sh, reactor.pct, reactor.ok, reactor.title, reactor.foot);

    sh->content = create_bare(screen, EDGE, CONTENT_Y, CONTENT_W, CONTENT_H);

    return sh;
}

void shell_set_phase(Shell* sh, const char* title, const char* sub, bool success)
{
    lv_label_set_text(sh->phaseTitle, title);

    if (sub)
    {
        lv_label_set_text(sh->phaseSub, sub);
        lv_obj_remove_flag(sh->phaseSub, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_text_color(sh->phaseSub,
                                    lv_color_hex(success ? COL_GREEN_DIM : COL_TEXT_MUTED), 0);
    }
    else
    {
        lv_obj_add_flag(sh->phaseSub, LV_OBJ_FLAG_HIDDEN);
    }

    if (success)
    {
        lv_obj_remove_flag(sh->phaseIcon, LV_OBJ_FLAG_HIDDEN);
        lv_obj_align(sh->phaseTitle, LV_ALIGN_TOP_MID, 14, 6);
    }
    else
    {
        lv_obj_add_flag(sh->phaseIcon, LV_OBJ_FLAG_HIDDEN);
        lv_obj_align(sh->phaseTitle, LV_ALIGN_TOP_MID, 0, 6);
    }
}

void shell_set_core_status(Shell* sh, const char* title, const char* sub, bool critical)
{
    lv_label_set_text(sh->statusTitle, title);
    lv_label_set_text(sh->statusSub, sub);

    lv_obj_set_style_text_color(sh->statusTitle,
                                lv_color_hex(critical ? COL_RED : COL_GREEN), 0);
    lv_obj_set_style_text_color(sh->statusSub,
                                lv_color_hex(critical ? COL_RED_DIM : COL_GREEN_DIM), 0);
}

void shell_set_stability(Shell* sh, int pct, bool ok,
                         const char* title, const char* foot)
{
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;

    /* Every screen shares one reactor - persist so the next Shell built
     * (a new screen) starts from here instead of resetting. */
    ReactorState& reactor = reactor_state();
    reactor.pct   = pct;
    reactor.ok    = ok;
    reactor.title = title;
    reactor.foot  = foot;

    panel_set_tone(sh->stabPanel, ok ? PANEL_OK : PANEL_ALERT);

    lv_label_set_text(sh->stabTitle, title);
    lv_obj_set_style_text_color(sh->stabTitle,
                                lv_color_hex(ok ? COL_GREEN : COL_RED), 0);

    char buf[32];
    snprintf(buf, sizeof(buf), "STABILITET %d%%", pct);
    lv_label_set_text(sh->stabValue, buf);
    lv_obj_set_style_text_color(sh->stabValue,
                                lv_color_hex(ok ? COL_GREEN_DIM : COL_RED_DIM), 0);

    /* Percent of the track rather than a pixel width read off it: on a
     * freshly built Shell (see shell_create) the track hasn't been laid out
     * yet, so its width reads as 0 and the bar would collapse to nothing. */
    lv_obj_set_width(sh->stabBar, lv_pct(pct));
    lv_obj_set_style_bg_color(sh->stabBar,
                              lv_color_hex(ok ? COL_GREEN : COL_RED), 0);
    lv_obj_set_style_bg_grad_color(sh->stabBar,
                                   lv_color_hex(ok ? COL_GREEN_DIM : COL_STAB_BAR_RED_GRAD), 0);

    /* The core cools from red towards amber as stability recovers. */
    if (ok)
    {
        lv_label_set_text(sh->stabIcon, LV_SYMBOL_OK);
        lv_obj_set_style_text_color(sh->stabIcon, lv_color_hex(COL_GREEN), 0);

        lv_obj_set_style_bg_color(sh->coreGlow, lv_color_hex(COL_CORE_WARM_GLOW), 0);
        lv_obj_set_style_shadow_color(sh->coreGlow, lv_color_hex(COL_CORE_WARM_SHADOW), 0);
        lv_obj_set_style_shadow_opa(sh->coreGlow, LV_OPA_30, 0);
        lv_obj_set_style_bg_color(sh->coreBody, lv_color_hex(COL_CORE_WARM_BODY), 0);
        lv_obj_set_style_bg_grad_color(sh->coreBody, lv_color_hex(COL_CORE_WARM_BODY_DEEP), 0);
        lv_obj_set_style_bg_color(sh->coreFilament, lv_color_hex(COL_CORE_WARM_FILAMENT), 0);
    }
    else
    {
        lv_label_set_text(sh->stabIcon, LV_SYMBOL_WARNING);
        lv_obj_set_style_text_color(sh->stabIcon, lv_color_hex(COL_RED), 0);
    }

    lv_label_set_text(sh->stabFoot, foot ? foot : "");
    lv_obj_set_style_text_color(sh->stabFoot,
                                lv_color_hex(ok ? COL_GREEN_DIM : COL_TEXT_MUTED), 0);
}

void shell_set_phase_lock(Shell* sh, bool unlocked,
                          const char* title, const char* sub)
{
    panel_set_tone(sh->lockPanel, unlocked ? PANEL_NEUTRAL : PANEL_DEEP);

    const uint32_t col = unlocked ? COL_CYAN : COL_TEXT_FAINT;

    lv_label_set_text(sh->lockIcon, unlocked ? LV_SYMBOL_EYE_OPEN : LV_SYMBOL_CLOSE);
    lv_obj_set_style_text_color(sh->lockIcon, lv_color_hex(col), 0);

    lv_label_set_text(sh->lockTitle, title);
    lv_obj_set_style_text_color(sh->lockTitle, lv_color_hex(col), 0);

    lv_label_set_text(sh->lockSub, sub);
    lv_obj_set_style_text_color(sh->lockSub,
                                lv_color_hex(unlocked ? COL_CYAN_DIM : COL_TEXT_FAINT), 0);

    if (unlocked) lv_obj_remove_flag(sh->lockArrow, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(sh->lockArrow, LV_OBJ_FLAG_HIDDEN);

    if (unlocked)
    {
        lv_obj_set_style_border_color(sh->lockPanel, lv_color_hex(COL_CYAN_DIM), 0);
    }
}
