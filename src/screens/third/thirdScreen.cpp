#include "screens/third/thirdScreen.h"
#include "shell/shell.h"

#include <cstdlib>
#include <string>

#include "components/numberInput.h"
#include "hardware/leds.h"
#include "hardware/lock.h"
#include "theme/tokens.h"
#include "util/comboLock.h"

lv_obj_t* thirdScreen = nullptr;
static Shell* shell = nullptr;

/* Chase one LED at a time through this fixed order rather than a
 * live-randomized one, so the puzzle (once designed) checks against a
 * sequence that's the same on every boot. Each entry is a bit position
 * (0..7) into the shift register, one per LED. */
static const uint8_t LED_SEQUENCE[] = {2, 5, 0, 7, 3, 6, 1, 4};
static const int LED_SEQUENCE_LEN = sizeof(LED_SEQUENCE) / sizeof(LED_SEQUENCE[0]);
static const uint32_t LED_STEP_MS = 1000;

/* The LEDs are numbered 1-8 on the physical panel, not 0-7 - bit position 0
 * is silently labelled "8" there rather than "0", so that's the digit the
 * puzzle expects on the keypad for it. Every other bit position keys in as
 * its own number. */
static char led_keypad_digit(uint8_t bitPos)
{
    return static_cast<char>('0' + (bitPos == 0 ? 8 : bitPos));
}

/* All 8 LEDs blink together before the chase's first step and again every
 * time it wraps back to the start, so a lap boundary reads as a deliberate
 * restart rather than the chase silently jumping back to LED 0. */
static const uint8_t ALL_LEDS_MASK = 0xFF;
static const int BLINK_COUNT = 3;                 /* on/off cycles */
static const uint32_t BLINK_STEP_MS = 150;         /* duration of each on or off half */
static const int BLINK_HALF_STEPS = BLINK_COUNT * 2;

enum class LedPhase { Blink, Chase };

/* --- Puzzle: read the chase order off the physical LEDs, key it in ---
 * The chase above lights one LED at a time in LED_SEQUENCE order. The
 * operator copies that order down as they watch it, then keys all eight
 * bit-position digits into one continuous combo-lock field (same UX as
 * phase 2's parameters, just one row instead of per-parameter rows). The
 * target code is sliced straight out of LED_SEQUENCE in buildThirdScreen()
 * so the puzzle can't drift from what the hardware actually shows. */
static_assert(LED_SEQUENCE_LEN <= NUMBER_INPUT_MAX_DIGITS,
             "LED_SEQUENCE must fit in one NumberInput row");

static ComboLock sequenceLock;
static NumberInput* sequenceInput = nullptr;

/* Gates the LED freeze in thirdScreen_stepLeds() below - once true, the
 * chase stops and the bank latches solid instead of continuing to advance. */
static bool puzzleSolved = false;

void passKeypadInputToThirdScreen(char key)
{
    if (!combo_lock_enter_digit(sequenceLock, key)) return;
    number_input_set_value(sequenceInput, atoi(sequenceLock.current.c_str()));

    if (sequenceLock.solved)
    {
        puzzleSolved = true;
        number_input_set_solved(sequenceInput, true);
        number_input_set_selected(sequenceInput, false);

        shell_set_phase(shell, "FASE 3 FULDFØRT", "LYSSEKVENS BEKRÆFTET", true);
        shell_set_core_status(shell, "KERNESTATUS: STABIL", "REAKTOR ONLINE", false);
        shell_set_stability(shell, 100, true, "KERNESTABILITET", "FULD EFFEKT");
        shell_set_phase_lock(shell, true, "REAKTOR STABIL", "LAD DER BLIVE LYS");

        // Unlock door lock
        lock_unlock(true);
    }
}

void thirdScreen_initLeds()
{
    leds_init();
}

void thirdScreen_stepLeds(uint32_t now)
{
    /* Once the operator has keyed in the sequence correctly, stop chasing
     * and light every LED solid - the reactor coming fully online is the
     * puzzle's reward, not just a green checkmark on the display. */
    static bool litSolid = false;
    if (puzzleSolved)
    {
        if (!litSolid)
        {
            leds_write(ALL_LEDS_MASK);
            litSolid = true;
        }
        return;
    }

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
        leds_write((blinkHalfStep % 2 == 0) ? ALL_LEDS_MASK : 0);

        blinkHalfStep++;
        if (blinkHalfStep >= BLINK_HALF_STEPS)
        {
            phase = LedPhase::Chase;
            blinkHalfStep = 0;
            seqIndex = 0;
        }
        return;
    }

    leds_write(1 << LED_SEQUENCE[seqIndex]);

    seqIndex++;
    if (seqIndex >= LED_SEQUENCE_LEN)
    {
        /* Lap complete - blink again before the sequence restarts. */
        phase = LedPhase::Blink;
        blinkHalfStep = 0;
    }
}

void buildThirdScreen()
{
    thirdScreen = lv_obj_create(NULL);

    ShellConfig sc;
    sc.phaseTitle = "FASE 3: LYSSEKVENS";
    sc.phaseSub = nullptr;
    sc.lockTitle = "MISSION LÅST";
    sc.lockSub = "SEKVENS PÅKRÆVET";
    shell = shell_create(thirdScreen, sc);

    lv_obj_t* body = shell->content;

    char code[LED_SEQUENCE_LEN + 1];
    for (int i = 0; i < LED_SEQUENCE_LEN; i++)
    {
        code[i] = led_keypad_digit(LED_SEQUENCE[i]);
    }
    code[LED_SEQUENCE_LEN] = '\0';

    combo_lock_reset(sequenceLock, code);
    puzzleSolved = false;

    NumberInputConfig ic;
    ic.x = 0;
    ic.y = 0;
    ic.w = CONTENT_W;
    ic.h = CONTENT_H;
    ic.label = "SEKVENS";
    ic.unit = "";
    ic.value = 0;
    ic.digitCount = LED_SEQUENCE_LEN;
    ic.digitW = 40; /* narrower cells - 8 of them need to fit on one line */

    sequenceInput = create_number_input(body, ic);
    number_input_set_selected(sequenceInput, true);
}
