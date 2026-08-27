#ifndef COMPONENT_NUMBER_INPUT_H
#define COMPONENT_NUMBER_INPUT_H

#include <lvgl.h>

/* ------------------------------------------------------------------
 * A labelled row: NAME  [0][0][0][0]  UNIT
 *
 * Purely a readout for now - nothing wires a keypad to it yet, so
 * number_input_set_value() is the only way the digits change.
 *
 * Usage:
 *
 *   NumberInputConfig cfg;
 *   cfg.x     = 0;
 *   cfg.y     = 0;
 *   cfg.w     = CONTENT_W;
 *   cfg.h     = 100;
 *   cfg.label = "FREKVENS";
 *   cfg.unit  = "Hz";
 *   cfg.value = 0;
 *   NumberInput *in = create_number_input(parent, cfg);
 *
 *   number_input_set_value(in, 1337);
 * ------------------------------------------------------------------ */

#define NUMBER_INPUT_DIGITS 4

struct NumberInput {
    lv_obj_t *root;
    lv_obj_t *digits[NUMBER_INPUT_DIGITS];
    int32_t   value;
};

struct NumberInputConfig {
    int32_t     x     = 0;
    int32_t     y     = 0;
    int32_t     w     = 400;
    int32_t     h     = 100;
    const char *label = "";
    const char *unit  = "";
    int32_t     value = 0;   /* 0..9999 */
};

NumberInput *create_number_input(lv_obj_t *parent, NumberInputConfig cfg);

void number_input_set_value(NumberInput *in, int32_t value);

#endif /* COMPONENT_NUMBER_INPUT_H */
