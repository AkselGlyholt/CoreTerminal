#include "components/statusItem.h"
#include "components/panel.h"
#include "theme/tokens.h"

static lv_style_t s_root;
static lv_style_t s_icon_box;
static bool s_ready = false;

void init_status_item_styles()
{
    if (s_ready) return;

    lv_style_init(&s_root);
    lv_style_set_bg_opa(&s_root, LV_OPA_TRANSP);
    lv_style_set_border_width(&s_root, 0);
    lv_style_set_pad_all(&s_root, 0);
    lv_style_set_pad_column(&s_root, 8);

    /* The icon wells in the reference are recessed: darker than the bar,
     * with a lit top edge. Gradient + border gets most of the way there. */
    lv_style_init(&s_icon_box);
    lv_style_set_bg_color(&s_icon_box, lv_color_hex(COL_PANEL_INSET));
    lv_style_set_bg_grad_color(&s_icon_box, lv_color_hex(COL_PANEL_DEEP));
    lv_style_set_bg_grad_dir(&s_icon_box, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&s_icon_box, LV_OPA_COVER);
    lv_style_set_border_color(&s_icon_box, lv_color_hex(COL_BORDER));
    lv_style_set_border_width(&s_icon_box, 1);
    lv_style_set_radius(&s_icon_box, RAD_INSET);
    lv_style_set_pad_all(&s_icon_box, 0);
    lv_style_set_text_color(&s_icon_box, lv_color_hex(COL_CYAN_DIM));

    s_ready = true;
}

StatusItem *create_status_item(lv_obj_t *parent, StatusItemConfig cfg)
{
    StatusItem *it = new StatusItem();

    it->root = lv_obj_create(parent);
    lv_obj_remove_style_all(it->root);
    lv_obj_add_style(it->root, &s_root, 0);
    lv_obj_set_size(it->root, cfg.w, 34);
    lv_obj_remove_flag(it->root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(it->root, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_flex_flow(it->root, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(it->root, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    if (cfg.icon) {
        lv_obj_t *box = lv_obj_create(it->root);
        lv_obj_remove_style_all(box);
        lv_obj_add_style(box, &s_icon_box, 0);
        lv_obj_set_size(box, 30, 30);
        lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_remove_flag(box, LV_OBJ_FLAG_CLICKABLE);

        it->icon = create_text(box, cfg.icon, FONT_MD, COL_CYAN_DIM);
        lv_obj_center(it->icon);
    } else {
        it->icon = nullptr;
    }

    lv_obj_t *col = create_bare(it->root, 0, 0, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_pad_row(col, 1, 0);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN);

    if (cfg.value) {
        it->label = create_text(col, cfg.label, FONT_XS, COL_TEXT_MUTED);
        it->value = create_text(col, cfg.value, FONT_SM, COL_TEXT);
    } else {
        it->label = create_text(col, cfg.label, FONT_SM, COL_TEXT);
        it->value = nullptr;
    }

    return it;
}

void status_item_set_value(StatusItem *it, const char *value)
{
    if (it->value) lv_label_set_text(it->value, value);
}

lv_obj_t *create_divider(lv_obj_t *parent, int32_t h)
{
    lv_obj_t *d = create_rect(parent, 0, 0, 1, h, COL_BORDER, 0);
    lv_obj_set_style_bg_opa(d, LV_OPA_70, 0);
    return d;
}