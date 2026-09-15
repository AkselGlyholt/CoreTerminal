#include "shell/shellInternal.h"
#include "components/panel.h"
#include "components/statusItem.h"
#include "theme/tokens.h"

void build_bottom_bar(Shell* sh, ShellConfig cfg)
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
