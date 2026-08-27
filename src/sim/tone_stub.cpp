#include "audio/tone.h"

/* No speaker on a desktop. Swapped in for audio/tone.cpp only in the `sim`
 * env, since the real implementation needs mbed's Ticker/DigitalOut. */

void tone_set(unsigned int)
{
}

void tone_stop()
{
}
