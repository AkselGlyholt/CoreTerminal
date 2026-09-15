#include "screens/alignment/alignmentMath.h"

#include "util/math.h"

#include <cmath>

float coil_alignment(int32_t current, int32_t target, int32_t lo, int32_t hi)
{
    const float d = fabsf(value_frac(current, lo, hi) - value_frac(target, lo, hi));
    return 1.0f - d;
}

int32_t coil_tolerance(int32_t lo, int32_t hi)
{
    /* Fraction of a coil's own sweep - never narrower than one step of the
     * dial. The arc reports whole numbers, and a narrow enough sweep rounds
     * that fraction to less than 1, demanding an exact hit that no amount
     * of dragging reliably lands. */
    const float ALIGN_TOLERANCE_FRAC = 4.0f / 360.0f;
    const int32_t t = (int32_t)lroundf(ALIGN_TOLERANCE_FRAC * (float)(hi - lo));
    return t < 1 ? 1 : t;
}

int32_t pot_raw_to_value(int32_t rawAdc, int32_t outMin, int32_t outMax)
{
    /* A pot's physical end-stops rarely land exactly on 0/1023 - wiring and
     * component tolerance eat a few counts off each end. A fixed deadband
     * at each raw extreme absorbs that: anything inside it snaps to
     * outMin/outMax instead of requiring an exact hit on 0/1023.
     *
     * This used to be learned live (each coil's raw range widened as the
     * knob visited its true extremes), but that made every sample that set
     * a new min/max snap the mapping to that min/max right then - since the
     * guard margin was a percentage of the learned span, and the current
     * sample is by construction at the edge of that span right after it
     * updates it. In practice the knob banged between its two ends and only
     * settled into a smooth 1:1 mapping once the pot had been turned
     * through its full physical travel at least once. A fixed range has no
     * such ritual: it's correct from the very first sample. */
    const int32_t rawMax = 1023;   /* analogRead() default resolution is 10-bit */
    const int32_t deadband = 40;   /* ~4% of full scale, absorbed at each end */

    const int32_t loGuard = deadband;
    const int32_t hiGuard = rawMax - deadband;

    if (rawAdc <= loGuard) return outMin;
    if (rawAdc >= hiGuard) return outMax;

    return outMin + ((rawAdc - loGuard) * (outMax - outMin)) / (hiGuard - loGuard);
}

unsigned int pitch_to_tone_freq(float pitch, float freqMin, float freqMax)
{
    return (unsigned int)lroundf(freqMin + (freqMax - freqMin) * pitch);
}

int pitch_to_stability_pct(float pitch, int floorPct, int spanPct)
{
    return floorPct + (int)(pitch * (float)spanPct);
}
