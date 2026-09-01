#include "screens/third/thirdScreen.h"
#include "shell/shell.h"

#ifdef ARDUINO
#include <Arduino.h>
#endif

lv_obj_t* thirdScreen = nullptr;

/* Chase one LED at a time through this fixed order rather than a
 * live-randomized one, so the puzzle (once designed) checks against a
 * sequence that's the same on every boot. Each entry is a bit position
 * (0..7) into the shift register, one per LED. */
static const uint8_t LED_SEQUENCE[] = {2, 5, 0, 7, 3, 6, 1, 4};
static const int LED_SEQUENCE_LEN = sizeof(LED_SEQUENCE) / sizeof(LED_SEQUENCE[0]);
static const uint32_t LED_STEP_MS = 200;

/* ARDUINO is only defined on the real firmware build (see platformio.ini's
 * -DARDUINO=... for env:giga_r1_m7) - the sim env is a native/SDL build with
 * no shift register wired up, so these two functions are no-ops there. */
#ifdef ARDUINO

static const int dataPin = 7;
static const int clockPin = 5;
static const int latchPin = 6;

static uint8_t leds = 0;

static void writeLeds()
{
    digitalWrite(latchPin, LOW);
    shiftOut(dataPin, clockPin, MSBFIRST, leds);
    digitalWrite(latchPin, HIGH);
}

void thirdScreen_initLeds()
{
    pinMode(dataPin, OUTPUT);
    pinMode(clockPin, OUTPUT);
    pinMode(latchPin, OUTPUT);

    /* The 595's outputs are undefined until the first shiftOut/latch, so
     * without this every LED is garbage before the chase below ever
     * touches it. */
    leds = 0;
    writeLeds();
}

void thirdScreen_stepLeds(uint32_t now)
{
    static uint32_t lastStepMs = 0;
    static int seqIndex = 0;

    if (now - lastStepMs < LED_STEP_MS) return;
    lastStepMs = now;

    /* Assignment (not |=) is what keeps this to a single lit LED - each
     * step replaces the previous one instead of adding to it. */
    leds = 1 << LED_SEQUENCE[seqIndex];
    writeLeds();
    seqIndex = (seqIndex + 1) % LED_SEQUENCE_LEN;
}

#else

void thirdScreen_initLeds() {}
void thirdScreen_stepLeds(uint32_t) {}

#endif

/* Blank for now - the phase 3 puzzle hasn't been designed yet. */
void buildThirdScreen()
{
    thirdScreen = lv_obj_create(NULL);

    ShellConfig sc;
    sc.phaseTitle = "FASE 3";
    sc.phaseSub = nullptr;
    sc.lockTitle = "LÅST";
    sc.lockSub = "";
    shell_create(thirdScreen, sc);
}
