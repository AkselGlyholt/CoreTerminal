#include "components/numberInput.h"
#include "components/panel.h"
#include "theme/tokens.h"

#include <cstdio>

static void number_input_render(NumberInput *in)
{
    char buf[NUMBER_INPUT_MAX_DIGITS + 1];
    snprintf(buf, sizeof(buf), "%0*d", (int)in->digitCount, (int)in->value);

    for (int i = 0; i < in->digitCount; i++) {
        const char d[2] = { buf[i], '\0' };
        lv_label_set_text(in->digits[i], d);
    }
}

NumberInput *create_number_input(lv_obj_t *parent, NumberInputConfig cfg)
{
    NumberInput *in = new NumberInput();
    in->digitCount = cfg.digitCount;
    in->value = cfg.value;

    PanelConfig rc;
    rc.x   = cfg.x;
    rc.y   = cfg.y;
    rc.w   = cfg.w;
    rc.h   = cfg.h;
    rc.pad = 16;
    in->root = create_panel(parent, rc);

    lv_obj_set_flex_flow(in->root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(in->root, LV_FLEX_ALIGN_SPACE_BETWEEN,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    create_text(in->root, cfg.label, FONT_XL, COL_TEXT);

    /* Digit cells + unit share one group so the unit always sits flush
     * against the last cell, regardless of how wide the row is. */
    lv_obj_t *group = create_bare(in->root, 0, 0, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(group, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(group, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(group, 14, 0);

    lv_obj_t *cells = create_bare(group, 0, 0, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(cells, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(cells, 6, 0);

    for (int i = 0; i < cfg.digitCount; i++) {
        PanelConfig cc;
        cc.w      = cfg.digitW;
        cc.h      = 60;
        cc.tone   = PANEL_DEEP;
        cc.radius = RAD_INSET;
        cc.pad    = 0;
        lv_obj_t *cell = create_panel(cells, cc);

        in->digits[i] = create_text(cell, "0", FONT_VALUE, COL_CYAN);
        lv_obj_center(in->digits[i]);
    }

    create_text(group, cfg.unit, FONT_LG, COL_TEXT_MUTED);

    number_input_render(in);

    return in;
}

void number_input_set_value(NumberInput *in, int32_t value)
{
    int32_t max = 1;
    for (int i = 0; i < in->digitCount; i++) max *= 10;
    max -= 1;

    if (value < 0) value = 0;
    if (value > max) value = max;
    in->value = value;
    number_input_render(in);
}

void number_input_set_selected(NumberInput *in, bool selected)
{
    lv_obj_set_style_outline_width(in->root, selected ? 2 : 0, 0);
    lv_obj_set_style_outline_color(in->root, lv_color_hex(COL_CYAN_BRIGHT), 0);
    lv_obj_set_style_outline_pad(in->root, 2, 0);
}

void number_input_set_solved(NumberInput *in, bool solved)
{
    panel_set_tone(in->root, solved ? PANEL_OK : PANEL_NEUTRAL);
    for (int i = 0; i < in->digitCount; i++) {
        lv_obj_set_style_text_color(in->digits[i],
            lv_color_hex(solved ? COL_GREEN : COL_CYAN), 0);
    }
}
