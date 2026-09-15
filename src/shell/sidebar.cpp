#include "shell/shellInternal.h"
#include "components/panel.h"
#include "theme/tokens.h"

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

void build_sidebar(Shell* sh)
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
