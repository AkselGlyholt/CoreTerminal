#ifndef COMPONENT_STATUS_ITEM_H
#define COMPONENT_STATUS_ITEM_H

#include <lvgl.h>

/* ------------------------------------------------------------------
 * Usage:
 *
 *   lv_obj_t *row = create_bare(parent, 0, 0, 400, 34);
 *   lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
 *
 *   StatusItemConfig cfg;
 *   cfg.icon  = LV_SYMBOL_CHARGE;
 *   cfg.label = "KERNETEMP";
 *   cfg.value = "1.247 C";
 *   cfg.w     = 140;
 *   StatusItem *item = create_status_item(row, cfg);
 *
 *   create_divider(row, 26);
 *
 *   status_item_set_value(item, "1.250 C");   // update later
 * ------------------------------------------------------------------ */

struct StatusItem {
    lv_obj_t *root;
    lv_obj_t *icon;
    lv_obj_t *label;
    lv_obj_t *value;   /* nullptr when the item is label-only */
};

struct StatusItemConfig {
    const char *icon  = nullptr;   /* an LV_SYMBOL_* string */
    const char *label = "";
    const char *value = nullptr;   /* nullptr => single-line item */
    int32_t     w     = 130;
};

void init_status_item_styles();

/* Creates a flex-row item. Intended to be dropped into a flex container. */
StatusItem *create_status_item(lv_obj_t *parent, StatusItemConfig cfg);

void status_item_set_value(StatusItem *it, const char *value);

/* A 1px vertical hairline used to separate items in the bottom bar. */
lv_obj_t *create_divider(lv_obj_t *parent, int32_t h);

#endif /* COMPONENT_STATUS_ITEM_H */
