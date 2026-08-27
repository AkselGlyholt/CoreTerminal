#ifndef UTIL_MATH_H
#define UTIL_MATH_H

#include <cmath>
#include <cstdint>

/* Where `v` falls within [lo, hi], as 0.0..1.0. */
inline float value_frac(int32_t v, int32_t lo, int32_t hi)
{
    return (float)(v - lo) / (float)(hi - lo);
}

/* The w/h of a rect of thickness `thk` and length `len`, oriented along
 * `angle` (radians) so it reads as a line segment pointing that way once
 * centred - cheaper and steadier than rotating a transform on many objects.
 * Shared by every ring of objects scattered radially around a dial. */
inline void oriented_wh(float angle, int32_t thk, int32_t len, int32_t *w, int32_t *h)
{
    const float ca = fabsf(cosf(angle));
    const float sa = fabsf(sinf(angle));
    *w = (int32_t)(thk + (len - thk) * ca);
    *h = (int32_t)(thk + (len - thk) * sa);
}

#endif /* UTIL_MATH_H */
