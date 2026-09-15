#ifndef SCREEN_ALIGNMENT_MATH_H
#define SCREEN_ALIGNMENT_MATH_H

#include <cstdint>

/* Pure math backing the phase 1 puzzle - no LVGL, no screen state, so it's
 * cheap to reason about (and could be unit tested) in isolation from
 * alignmentScreen.cpp's widget wiring. */

/* 0.0 (opposite ends of the sweep) .. 1.0 (exact) for one coil. */
float coil_alignment(int32_t current, int32_t target, int32_t lo, int32_t hi);

/* The "in range" window in value units, never narrower than one step of the
 * dial - see alignmentMath.cpp for why that floor matters. */
int32_t coil_tolerance(int32_t lo, int32_t hi);

/* Maps a raw analogRead() sample (0..POT_RAW_MAX) onto [outMin, outMax],
 * snapping anything inside a fixed deadband at either raw extreme to that
 * end - see alignmentMath.cpp for why the deadband is fixed rather than
 * learned live. */
int32_t pot_raw_to_value(int32_t rawAdc, int32_t outMin, int32_t outMax);

/* Audible/visual feedback frequency for a given alignment pitch (0.0..1.0),
 * linear between the two bounds. */
unsigned int pitch_to_tone_freq(float pitch, float freqMin, float freqMax);

/* Core stability percentage for a given alignment pitch: `floorPct` while
 * unresonant, rising to `floorPct + spanPct` once dead-on. */
int pitch_to_stability_pct(float pitch, int floorPct, int spanPct);

#endif /* SCREEN_ALIGNMENT_MATH_H */
