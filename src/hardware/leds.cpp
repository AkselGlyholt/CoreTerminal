#include "hardware/leds.h"

#ifdef ARDUINO
#include <Arduino.h>

static const int dataPin = 7;
static const int clockPin = 5;
static const int latchPin = 6;

void leds_init()
{
    pinMode(dataPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
    pinMode(latchPin, OUTPUT);

    /* The 595's outputs are undefined until the first shiftOut/latch, so
     * without this every LED is garbage before anything else touches it. */
    leds_write(0);
}

void leds_write(uint8_t mask)
{
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, mask);
    digitalWrite(latchPin, HIGH);
}

#else

void leds_init() {}
void leds_write(uint8_t) {}

#endif
