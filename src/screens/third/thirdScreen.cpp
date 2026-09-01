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
static const uint32_t LED_STEP_MS = 500;

/* All 8 LEDs blink together before the chase's first step and again every
 * time it wraps back to the start, so a lap boundary reads as a deliberate
 * restart rather than the chase silently jumping back to LED 0. */
static const uint8_t ALL_LEDS_MASK = 0xFF;
static const int BLINK_COUNT = 3;                 /* on/off cycles */
static const uint32_t BLINK_STEP_MS = 150;         /* duration of each on or off half */
static const int BLINK_HALF_STEPS = BLINK_COUNT * 2;

enum class LedPhase { Blink, Chase };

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
    static LedPhase phase = LedPhase::Blink;
    static int blinkHalfStep = 0;

    const uint32_t stepMs = (phase == LedPhase::Blink) ? BLINK_STEP_MS : LED_STEP_MS;
    if (now - lastStepMs < stepMs) return;
    lastStepMs = now;

    if (phase == LedPhase::Blink)
    {
        /* Even half-steps (0, 2, 4...) are "on", odd are "off". */
        leds = (blinkHalfStep % 2 == 0) ? ALL_LEDS_MASK : 0;
        writeLeds();

        blinkHalfStep++;
        if (blinkHalfStep >= BLINK_HALF_STEPS)
        {
            phase = LedPhase::Chase;
            blinkHalfStep = 0;
            seqIndex = 0;
        }
        return;
    }

    /* Assignment (not |=) is what keeps this to a single lit LED - each
     * step replaces the previous one instead of adding to it. */
    leds = 1 << LED_SEQUENCE[seqIndex];
    writeLeds();

    seqIndex++;
    if (seqIndex >= LED_SEQUENCE_LEN)
    {
        /* Lap complete - blink again before the sequence restarts. */
        phase = LedPhase::Blink;
        blinkHalfStep = 0;
    }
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
