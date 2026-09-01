#ifndef COMPONENT_NUMBER_INPUT_H
#define COMPONENT_NUMBER_INPUT_H

#include <lvgl.h>

/* ------------------------------------------------------------------
 * A labelled row: NAME  [0][0][0][0]  UNIT
 *
 * Purely a readout - it has no keypad logic of its own. The caller (see
 * secondScreen.cpp) tracks which row is selected and whether its code
 * matches the target, and drives this component's digits/outline/tone
 * accordingly.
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
 *   number_input_set_selected(in, true);   // outline it - awaiting input
 *   number_input_set_solved(in, true);     // tint it green - code matched
 * ------------------------------------------------------------------ */

#define NUMBER_INPUT_MAX_DIGITS 8

struct NumberInput {
    lv_obj_t *root;
    lv_obj_t *digits[NUMBER_INPUT_MAX_DIGITS];
    int32_t   digitCount;
    int32_t   value;
};

struct NumberInputConfig {
    int32_t     x          = 0;
    int32_t     y          = 0;
    int32_t     w          = 400;
    int32_t     h          = 100;
    const char *label      = "";
    const char *unit       = "";
    int32_t     value      = 0;   /* 0..(10^digitCount - 1) */
    int32_t     digitCount = 4;   /* <= NUMBER_INPUT_MAX_DIGITS */
    int32_t     digitW     = 46;  /* width of one digit cell - shrink for wider codes */
};

NumberInput *create_number_input(lv_obj_t *parent, NumberInputConfig cfg);

void number_input_set_value(NumberInput *in, int32_t value);

/* Outline the row to mark it as the one currently receiving keypad input. */
void number_input_set_selected(NumberInput *in, bool selected);

/* Retint the row once its code matches the target. */
void number_input_set_solved(NumberInput *in, bool solved);

#endif /* COMPONENT_NUMBER_INPUT_H */
