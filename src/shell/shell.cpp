#include "shell/shell.h"
#include "components/panel.h"
#include "components/statusItem.h"
#include "theme/tokens.h"

#include <cstdio>

/* A hexagon stand-in: two stacked chamfered rects. Close enough at 26px
 * that it reads as the emblem in the reference. */
static void build_emblem(lv_obj_t* parent, int32_t x, int32_t y,
                         int32_t size, uint32_t colour)
{
    lv_obj_t* outer = create_rect(parent, x, y, size, size,
                                  COL_CYAN_DEEP, size / 4);
    lv_obj_set_style_border_color(outer, lv_color_hex(colour), 0);
    lv_obj_set_style_border_width(outer, 1, 0);
    lv_obj_set_style_border_opa(outer, LV_OPA_80, 0);

    const int32_t inner = size / 2;
    lv_obj_t* core = create_rect(parent,
                                 x + (size - inner) / 2,
                                 y + (size - inner) / 2,
                                 inner, inner, colour, inner / 3);
    lv_obj_set_style_bg_opa(core, LV_OPA_70, 0);
}

/* ---------------------------------------------------------------- top bar */

static void build_top_bar(Shell* sh, ShellConfig cfg)
{
    /* One flex row instead of hand-computed x offsets: each panel's
     * position falls out of the widths of the ones before it, so
     * resizing a sibling no longer means editing this whole function. */
    lv_obj_t* bar = create_bare(sh->screen, EDGE, EDGE, SCREEN_W - 2 * EDGE, TOPBAR_H);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(bar, GAP, 0);

    /* --- Identity block (left) --- */
    PanelConfig idc;
    idc.w = 236;
    idc.h = TOPBAR_H;
    idc.pad = 6;
    lv_obj_t* id = create_panel(bar, idc);

    lv_obj_t* t1 = create_text(id, "REAKTOR KONTROLTERMINAL", FONT_SM, COL_TEXT);
    lv_obj_align(t1, LV_ALIGN_LEFT_MID, 8, -8);

    lv_obj_t* t2 = create_text(id, "SYSTEMGRAENSEFLADE v2.4.1", FONT_XS, COL_TEXT_FAINT);
    lv_obj_align(t2, LV_ALIGN_LEFT_MID, 8, 8);

    /* --- Phase banner (centre) --- */
    PanelConfig pc;
    pc.w = 306;
    pc.h = TOPBAR_H;
    pc.pad = 4;
    sh->phasePanel = create_panel(bar, pc);

    /* Bright inner hairline at the top edge - the banner in the reference
     * is lit from above, unlike the flatter side panels. */
    lv_obj_t* lip = create_rect(sh->phasePanel, 0, 0, 306 - 10, 1,
                                COL_CYAN_DEEP, 0);
    lv_obj_align(lip, LV_ALIGN_TOP_MID, 0, -2);

    sh->phaseIcon = create_text(sh->phasePanel, LV_SYMBOL_OK, FONT_LG, COL_GREEN);
    lv_obj_align(sh->phaseIcon, LV_ALIGN_LEFT_MID, 22, -6);
    lv_obj_add_flag(sh->phaseIcon, LV_OBJ_FLAG_HIDDEN);

    sh->phaseTitle = create_text(sh->phasePanel, cfg.phaseTitle, FONT_XL, COL_CYAN);
    lv_obj_align(sh->phaseTitle, LV_ALIGN_TOP_MID, 0, 6);

    sh->phaseSub = create_text(sh->phasePanel,
                               cfg.phaseSub ? cfg.phaseSub : "", FONT_XS, COL_TEXT_MUTED);
    lv_obj_align(sh->phaseSub, LV_ALIGN_BOTTOM_MID, 0, -3);
    if (!cfg.phaseSub) lv_obj_add_flag(sh->phaseSub, LV_OBJ_FLAG_HIDDEN);

    /* --- Core status (right): grows to fill whatever's left --- */
    PanelConfig sc;
    sc.h = TOPBAR_H;
    sc.tone = PANEL_ALERT;
    sc.pad = 6;
    sh->statusPanel = create_panel(bar, sc);
    lv_obj_set_flex_grow(sh->statusPanel, 1);

    lv_obj_t* warn = create_text(sh->statusPanel, LV_SYMBOL_WARNING, FONT_XL, COL_RED);
    lv_obj_align(warn, LV_ALIGN_LEFT_MID, 2, 0);

    sh->statusTitle = create_text(sh->statusPanel, "KERNESTATUS: KRITISK", FONT_MD, COL_RED);
    lv_obj_align(sh->statusTitle, LV_ALIGN_LEFT_MID, 32, -8);

    sh->statusSub = create_text(sh->statusPanel,
                                "OEJEBLIKKELIG STABILISERING KRAEVES", FONT_XS, COL_RED_DIM);
    lv_obj_align(sh->statusSub, LV_ALIGN_LEFT_MID, 32, 8);
}

/* ---------------------------------------------------------------- sidebar */

static void build_core_diagram(Shell* sh, lv_obj_t* parent,
                               int32_t x, int32_t y, int32_t w, int32_t h)
{
    PanelConfig dc;
    dc.x = x;
    dc.y = y;
    dc.w = w;
    dc.h = h;
    dc.tone = PANEL_DEEP;
    dc.pad = 0;
    lv_obj_t* box = create_panel(parent, dc);

    const int32_t cw = w - 2;
    const int32_t ch = h - 2;
    const int32_t cx = cw / 2;

    /* --- Back plate: a few faint strata for depth, nothing more --- */
    for (int i = 0; i < 4; i++)
    {
        const int32_t by = 30 + i * 42;
        if (by > ch - 20) break;
        lv_obj_t* st = create_rect(box, 14, by, cw - 28, 1, COL_CORE_STRATA, 0);
        lv_obj_set_style_bg_opa(st, LV_OPA_50, 0);
    }

    /* --- Containment sleeve --- */
    const int32_t sleeveW = 64;
    const int32_t sleeveH = 152;
    const int32_t sleeveY = (ch - sleeveH) / 2 - 6;

    lv_obj_t* sleeve = create_rect(box, cx - sleeveW / 2, sleeveY,
                                   sleeveW, sleeveH, COL_SLEEVE_BODY, 4);
    lv_obj_set_style_bg_grad_color(sleeve, lv_color_hex(COL_SLEEVE_SHADE), 0);
    lv_obj_set_style_bg_grad_dir(sleeve, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_border_color(sleeve, lv_color_hex(COL_SLEEVE_BORDER), 0);
    lv_obj_set_style_border_width(sleeve, 1, 0);

    /* Banding rings across the sleeve */
    for (int i = 0; i < 4; i++)
    {
        lv_obj_t* band = create_rect(sleeve, -1, 16 + i * 34,
                                     sleeveW - 2, 3, COL_SLEEVE_BAND, 0);
        lv_obj_set_style_bg_opa(band, LV_OPA_70, 0);
    }

    /* --- The core, built as three stacked layers ---
     * outer bloom -> mid body -> hot filament. Stacking is how you fake
     * a light source in LVGL; a single rect with a shadow reads flat. */
    const int32_t glowW = 46, glowH = 128;
    sh->coreGlow = create_rect(sleeve, (sleeveW - 2 - glowW) / 2,
                               (sleeveH - 2 - glowH) / 2,
                               glowW, glowH, COL_RED_DIM, 4);
    lv_obj_set_style_bg_opa(sh->coreGlow, LV_OPA_50, 0);
    lv_obj_set_style_shadow_color(sh->coreGlow, lv_color_hex(COL_RED), 0);
    lv_obj_set_style_shadow_width(sh->coreGlow, 30, 0);
    lv_obj_set_style_shadow_spread(sh->coreGlow, 2, 0);
    lv_obj_set_style_shadow_opa(sh->coreGlow, LV_OPA_50, 0);

    const int32_t bodyW = 26, bodyH = 112;
    sh->coreBody = create_rect(sh->coreGlow, (glowW - bodyW) / 2,
                               (glowH - bodyH) / 2,
                               bodyW, bodyH, COL_RED, 3);
    lv_obj_set_style_bg_grad_color(sh->coreBody, lv_color_hex(COL_CORE_BODY_DEEP), 0);
    lv_obj_set_style_bg_grad_dir(sh->coreBody, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_main_stop(sh->coreBody, 60, 0);

    const int32_t filW = 8;
    sh->coreFilament = create_rect(sh->coreBody, (bodyW - filW) / 2, 10,
                                   filW, bodyH - 20, COL_RED_BRIGHT, 2);
    lv_obj_set_style_bg_opa(sh->coreFilament, LV_OPA_90, 0);

    /* Cap plates top and bottom of the rod */
    for (int i = 0; i < 2; i++)
    {
        lv_obj_t* cap = create_rect(sleeve, (sleeveW - 2 - 34) / 2,
                                    i == 0 ? 8 : sleeveH - 2 - 16,
                                    34, 8, COL_CAP_PLATE, 2);
        lv_obj_set_style_border_color(cap, lv_color_hex(COL_CAP_BORDER), 0);
        lv_obj_set_style_border_width(cap, 1, 0);
    }

    panel_add_brackets(box, COL_CYAN_DIM, 16, 5);
}

static void build_sidebar(Shell* sh)
{
    const int32_t x = SCREEN_W - EDGE - SIDEBAR_W;

    PanelConfig sc;
    sc.x = x;
    sc.y = CONTENT_Y;
    sc.w = SIDEBAR_W;
    sc.h = CONTENT_H;
    sc.pad = 8;
    lv_obj_t* side = create_panel(sh->screen, sc);

    lv_obj_t* title = create_text(side, "REAKTORKERNE DIAGRAM", FONT_XS, COL_CYAN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);

    const int32_t innerW = SIDEBAR_W - 16 - 2;
    build_core_diagram(sh, side, 0, 18, innerW, 208);

    /* Stability panel */
    PanelConfig bc;
    bc.x = 0;
    bc.y = 18 + 208 + GAP;
    bc.w = innerW;
    bc.h = CONTENT_H - bc.y - 18;
    bc.tone = PANEL_ALERT;
    bc.pad = 6;
    sh->stabPanel = create_panel(side, bc);

    sh->stabIcon = create_text(sh->stabPanel, LV_SYMBOL_WARNING, FONT_MD, COL_RED);
    lv_obj_align(sh->stabIcon, LV_ALIGN_TOP_LEFT, 2, 2);

    sh->stabTitle = create_text(sh->stabPanel, "KERNEOVERBELASTNING", FONT_XS, COL_RED);
    lv_obj_align(sh->stabTitle, LV_ALIGN_TOP_LEFT, 22, 5);

    sh->stabValue = create_text(sh->stabPanel, "STABILITET 18%", FONT_XS, COL_RED_DIM);
    lv_obj_align(sh->stabValue, LV_ALIGN_TOP_LEFT, 2, 22);

    /* Progress track: recessed groove + fill + tick divisions */
    const int32_t trackW = innerW - 12;

    lv_obj_t* track = create_rect(sh->stabPanel, 0, 40, trackW, 11, COL_TRACK_BG, 2);
    lv_obj_set_style_border_color(track, lv_color_hex(COL_TRACK_BORDER), 0);
    lv_obj_set_style_border_width(track, 1, 0);

    sh->stabBar = create_rect(track, 0, 0, trackW * 18 / 100, 9, COL_RED, 2);
    lv_obj_set_style_bg_grad_color(sh->stabBar, lv_color_hex(COL_STAB_BAR_RED_GRAD), 0);
    lv_obj_set_style_bg_grad_dir(sh->stabBar, LV_GRAD_DIR_VER, 0);
    lv_obj_align(sh->stabBar, LV_ALIGN_LEFT_MID, 0, 0);

    for (int i = 1; i < 5; i++)
    {
        lv_obj_t* d = create_rect(track, trackW * i / 5, 0, 1, 9, COL_TRACK_TICK, 0);
        lv_obj_set_style_bg_opa(d, LV_OPA_50, 0);
    }

    lv_obj_t* s0 = create_text(sh->stabPanel, "0%", FONT_XS, COL_TEXT_FAINT);
    lv_obj_align(s0, LV_ALIGN_TOP_LEFT, 0, 54);
    lv_obj_t* s50 = create_text(sh->stabPanel, "50%", FONT_XS, COL_TEXT_FAINT);
    lv_obj_align(s50, LV_ALIGN_TOP_MID, 0, 54);
    lv_obj_t* s100 = create_text(sh->stabPanel, "100%", FONT_XS, COL_TEXT_FAINT);
    lv_obj_align(s100, LV_ALIGN_TOP_RIGHT, 0, 54);

    sh->stabFoot = create_text(sh->stabPanel, "", FONT_XS, COL_TEXT_MUTED);
    lv_obj_align(sh->stabFoot, LV_ALIGN_BOTTOM_MID, 0, 0);
}

/* ------------------------------------------------------------- bottom bar */

static void build_bottom_bar(Shell* sh, ShellConfig cfg)
{
    const int32_t y = SCREEN_H - EDGE - BOTBAR_H;

    lv_obj_t* bar = create_bare(sh->screen, EDGE, y, SCREEN_W - 2 * EDGE, BOTBAR_H);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(bar, GAP, 0);

    PanelConfig tc;
    tc.w = 516;
    tc.h = BOTBAR_H;
    tc.pad = 8;
    lv_obj_t* tele = create_panel(bar, tc);

    lv_obj_set_flex_flow(tele, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(tele, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(tele, GAP, 0);

    struct { const char* icon; const char* label; const char* value; } items[] = {
        { LV_SYMBOL_CHARGE,   "KERNETEMP",    "1.247 C" },
        { LV_SYMBOL_LOOP,     "KERNETRYK",    "9,8 MPa" },
        { LV_SYMBOL_SHUFFLE,  "INDESLUTNING", "NOMINEL" },
    };
    const int itemCount = sizeof(items) / sizeof(items[0]);

    for (int i = 0; i < itemCount; i++)
    {
        StatusItemConfig c;
        c.icon  = items[i].icon;
        c.label = items[i].label;
        c.value = items[i].value;
        c.w     = 140;
        create_status_item(tele, c);

        if (i < itemCount - 1) create_divider(tele, 26);
    }

    /* Phase gate (right): grows to fill whatever's left */
    PanelConfig lc;
    lc.h = BOTBAR_H;
    lc.tone = PANEL_DEEP;
    lc.pad = 8;
    sh->lockPanel = create_panel(bar, lc);
    lv_obj_set_flex_grow(sh->lockPanel, 1);

    sh->lockIcon = create_text(sh->lockPanel, LV_SYMBOL_CLOSE, FONT_LG, COL_TEXT_FAINT);
    lv_obj_align(sh->lockIcon, LV_ALIGN_LEFT_MID, 2, 0);

    sh->lockTitle = create_text(sh->lockPanel, cfg.lockTitle, FONT_MD, COL_TEXT_FAINT);
    lv_obj_align(sh->lockTitle, LV_ALIGN_LEFT_MID, 26, -8);

    sh->lockSub = create_text(sh->lockPanel, cfg.lockSub, FONT_XS, COL_TEXT_FAINT);
    lv_obj_align(sh->lockSub, LV_ALIGN_LEFT_MID, 26, 8);

    sh->lockArrow = create_text(sh->lockPanel, LV_SYMBOL_RIGHT, FONT_XL, COL_CYAN);
    lv_obj_align(sh->lockArrow, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_add_flag(sh->lockArrow, LV_OBJ_FLAG_HIDDEN);
}

/* ------------------------------------------------------------------- API */

/* Reactor stability belongs to the reactor, not to any one screen's Shell.
 * Each screen builds its own Shell instance, so without this, navigating
 * to a new screen would reset the sidebar to build_sidebar()'s cold-boot
 * default (18%, critical) instead of wherever the reactor actually stood. */
static int         g_stabPct   = 18;
static bool        g_stabOk    = false;
static const char* g_stabTitle = "KERNEOVERBELASTNING";
static const char* g_stabFoot  = nullptr;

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
    shell_set_stability(sh, g_stabPct, g_stabOk, g_stabTitle, g_stabFoot);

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
    g_stabPct   = pct;
    g_stabOk    = ok;
    g_stabTitle = title;
    g_stabFoot  = foot;

    panel_set_tone(sh->stabPanel, ok ? PANEL_OK : PANEL_ALERT);

    lv_label_set_text(sh->stabTitle, title);
    lv_obj_set_style_text_color(sh->stabTitle,
                                lv_color_hex(ok ? COL_GREEN : COL_RED), 0);

    char buf[32];
    snprintf(buf, sizeof(buf), "STABILITET %d%%", pct);
    lv_label_set_text(sh->stabValue, buf);
    lv_obj_set_style_text_color(sh->stabValue,
                                lv_color_hex(ok ? COL_GREEN_DIM : COL_RED_DIM), 0);

    lv_obj_t* track = lv_obj_get_parent(sh->stabBar);
    const int32_t trackW = lv_obj_get_width(track);
    lv_obj_set_width(sh->stabBar, trackW * pct / 100);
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
