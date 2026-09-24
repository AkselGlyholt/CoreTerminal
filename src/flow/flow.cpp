#include "flow/flow.h"

#include <lvgl.h>

#include "screens/alignment/alignmentScreen.h"
#include "screens/second/secondScreen.h"
#include "screens/third/thirdScreen.h"

/* Each phase's screen, uniformly: how to build and load it, how to route a
 * keypad key into it, when (if ever) that unlocks the next phase, and what
 * it needs polled every loop() tick. Any of the last three may be nullptr -
 * a screen only supplies the ones it needs. */
struct ScreenModule
{
    void (*load)();
    void (*handleKey)(char key);           /* nullable */
    bool (*shouldAdvance)(char key);       /* nullable - never advances if null */
    void (*update)(uint32_t now);          /* nullable */
};

static void load_alignment() { buildAlignmentScreen(); lv_scr_load(alignmentScreen); }
static void load_second()    { buildSecondScreen();    lv_scr_load(secondScreen); }
static void load_third()     { buildThirdScreen();     lv_scr_load(thirdScreen); }

/* Phase 1 takes no keypad digits (the puzzle is pot-driven) - it only
 * watches for the 'A' that hands off once solved. */
static bool alignment_shouldAdvance(char key)
{
    return key == 'A' && alignmentScreen_isSucceeded();
}

/* Phase 2 has no "press A" prompt (unlike phase 1's success modal) - the
 * last correct digit advances on its own instead of waiting on a keypress
 * nothing tells the user to make. */
static bool second_shouldAdvance(char)
{
    return secondScreen_isSucceeded();
}

static const ScreenModule MODULES[] = {
    { load_alignment, nullptr,                         alignment_shouldAdvance, alignmentScreen_update },
    { load_second,    passKeypadInputToParameterScreen, second_shouldAdvance,    nullptr                },
    { load_third,     passKeypadInputToThirdScreen,     nullptr,                 thirdScreen_stepLeds   },
};
static const int MODULE_COUNT = sizeof(MODULES) / sizeof(MODULES[0]);

#ifdef DEBUG_START_SCREEN
/* Human-facing screen numbers start at 1; MODULES is zero-indexed. */
static_assert(DEBUG_START_SCREEN >= 1 && DEBUG_START_SCREEN <= MODULE_COUNT,
              "DEBUG_START_SCREEN must name an existing screen (1-3)");
static int currentScreen = DEBUG_START_SCREEN - 1;
#else
static int currentScreen = 0;
#endif

void flow_init()
{
    MODULES[currentScreen].load();
}

void flow_handle_key(char key)
{
    const ScreenModule& m = MODULES[currentScreen];

    if (m.handleKey) m.handleKey(key);

    if (m.shouldAdvance && m.shouldAdvance(key) && currentScreen + 1 < MODULE_COUNT)
    {
        currentScreen++;
        MODULES[currentScreen].load();
    }
}

void flow_update(uint32_t now)
{
    if (MODULES[currentScreen].update) MODULES[currentScreen].update(now);
}
