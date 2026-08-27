#ifndef SCREEN_ALIGNMENT_H
#define SCREEN_ALIGNMENT_H

#include <lvgl.h>

extern lv_obj_t *alignmentScreen;

void buildAlignmentScreen();

/* Feed a raw analogRead() sample (0..1023 - nothing calls
 * analogReadResolution(), so the core's 10-bit default applies) into coil
 * `idx`'s knob - maps it across that coil's own min..max sweep, same as a
 * touch drag would, then re-runs the puzzle's alignment check. */
void alignmentScreen_setKnobFromPot(int idx, int32_t rawAdc);

/* True once the puzzle has been solved at least once. Latched: unlike the
 * live "all coils tight right now" state, this never reverts, so a later
 * ADC-noise dropout can't undo the numpad hand-off the success modal
 * promised. Used to gate advancing to the next screen. */
bool alignmentScreen_isSucceeded();

#endif /* SCREEN_ALIGNMENT_H */
