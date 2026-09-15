#include "shell/shellInternal.h"
#include "components/panel.h"
#include "theme/tokens.h"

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

void build_top_bar(Shell* sh, ShellConfig cfg)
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

    lv_obj_t* t2 = create_text(id, "SYSTEMGRÆNSEFLADE v2.4.1", FONT_XS, COL_TEXT_FAINT);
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
                                "ØJEBLIKKELIG STABILISERING KRÆVES", FONT_XS, COL_RED_DIM);
    lv_obj_align(sh->statusSub, LV_ALIGN_LEFT_MID, 32, 8);
}
