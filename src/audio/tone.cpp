#include "audio/tone.h"

#include "Arduino.h"
#include "mbed.h"

#define TONE_PIN 11

/* Arduino's tone()/Tone (Tone.cpp) tears down and reallocates its
 * DigitalOut+Ticker pair on every call - and leaks the old DigitalOut,
 * since Tone::stop() nulls the pointer before ~Tone() tries to delete it.
 * Callers that change frequency often (every pot-poll tick, every knob
 * drag event) crash the board outright, even after throttling how often
 * tone() itself was called: the churn of building and tearing down the
 * Ticker is what's unsafe, not just its rate. A single persistent
 * DigitalOut+Ticker, re-armed via Ticker::attach() - which mbed documents
 * as safe to call repeatedly, it just replaces the pending callback rather
 * than allocating - avoids the churn entirely. */
static mbed::DigitalOut *s_tonePin = nullptr;
static mbed::Ticker      s_toneTicker;

static void tone_toggle()
{
    *s_tonePin = !*s_tonePin;
}

void tone_set(unsigned int freqHz)
{
    if (!s_tonePin) {
        s_tonePin = new mbed::DigitalOut(digitalPinToPinName(TONE_PIN));
    }
    s_toneTicker.attach(tone_toggle, std::chrono::microseconds(500000 / freqHz));
}

void tone_stop()
{
    s_toneTicker.detach();
    if (s_tonePin) {
        *s_tonePin = 0;
    }
}
