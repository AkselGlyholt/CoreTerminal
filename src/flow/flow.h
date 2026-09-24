#ifndef FLOW_H
#define FLOW_H

#include <cstdint>

/* The reactor's three-phase screen sequence (alignment -> parameters ->
 * light sequence), independent of whatever's delivering keypad digits -
 * both the real firmware (the keypad UNO over hardware/link.h) and the
 * desktop sim (keyboard, see sim/main_sim.cpp) drive it through the same
 * two calls. */

/* Builds and loads the initial screen (phase 1 normally, or the selected
 * debug start screen). Call once after Display.begin()/lv_init() and the
 * component style inits. */
void flow_init();

/* Routes one keypad digit (or 'A') to whichever screen/puzzle is currently
 * active, advancing to the next screen the instant its puzzle solves.
 * Repeat or out-of-turn keys are safely ignored. */
void flow_handle_key(char key);

/* Per-loop upkeep for whichever screen is active - currently just the
 * phase 3 LED chase, which needs to keep stepping independently of keypad
 * input. Call every loop() iteration once flow_init() has run. */
void flow_update(uint32_t now);

#endif /* FLOW_H */
