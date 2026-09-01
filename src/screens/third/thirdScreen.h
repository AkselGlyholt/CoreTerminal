#ifndef SCREEN_THIRD_H
#define SCREEN_THIRD_H

#include <cstdint>
#include <lvgl.h>

extern lv_obj_t *thirdScreen;

void buildThirdScreen();

/* Routes a keypad digit into whichever sequence field is currently
 * selected. Combo-lock style, like passKeypadInputToParameterScreen() -
 * ignores non-digit keys and does nothing once both fields are solved. */
void passKeypadInputToThirdScreen(char key);

/* Configures the shift-register pins that drive the phase 3 LED chase.
 * Call once from setup(), before thirdScreen_stepLeds() ever runs. */
void thirdScreen_initLeds();

/* Advances the LED chase by one step once LED_STEP_MS has passed since the
 * last step; a no-op otherwise. Call every loop() iteration while this
 * screen is active, passing millis(). */
void thirdScreen_stepLeds(uint32_t now);

#endif /* SCREEN_THIRD_H */
