#include "input/pots.h"

/* Averaging a burst of back-to-back samples knocks down ordinary ADC jitter
 * without adding response lag the way a running average would - each poll
 * still reflects the pot's current position, just a less noisy read of it.
 * It can't fix a genuinely floating pin (bad/missing GND or 3.3V leg), only
 * mask ordinary noise on an otherwise sound connection.
 *
 * The three pots share one ADC mux and sample-and-hold capacitor. Right
 * after the mux switches to this pin, that capacitor still carries residual
 * charge from whichever pin was read last, so the first conversion on a
 * newly-selected channel is pulled toward the previous channel's voltage
 * ("channel-to-channel crosstalk") - hence knob 1 bleeding into knob 2's
 * reading. One throwaway read lets the mux settle before the samples that
 * actually get averaged. */
int32_t readPotAveraged(pin_size_t pin)
{
    analogRead(pin);

    const int SAMPLES = 8;
    int32_t sum = 0;
    for (int i = 0; i < SAMPLES; i++) {
        sum += analogRead(pin);
    }
    return sum / SAMPLES;
}
