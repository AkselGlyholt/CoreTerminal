#ifndef SCREEN_SECOND_H
#define SCREEN_SECOND_H

#include <lvgl.h>

extern lv_obj_t *secondScreen;

void buildSecondScreen();

void passKeypadInputToParameterScreen(char key);

/* True once every parameter field has been solved. Latched: selectedIndex
 * only ever advances, so this can't revert once true. */
bool secondScreen_isSucceeded();

#endif /* SCREEN_SECOND_H */
