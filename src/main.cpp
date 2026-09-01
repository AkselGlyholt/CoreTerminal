#include <Arduino_H7_Video.h>
#include <lvgl.h>

#include "components/panel.h"
#include "components/button.h"
#include "components/knob.h"
#include "components/waveform.h"
#include "components/statusItem.h"
#include "screens/alignment/alignmentScreen.h"
#include "screens/second/secondScreen.h"
#include "screens/third/thirdScreen.h"
#include "theme/tokens.h"
#include "input/pots.h"

Arduino_H7_Video Display(SCREEN_W, SCREEN_H, GigaDisplayShield);

/* Display.begin() is what calls lv_init(). If it fails there is no LVGL to
 * draw into, so the UI is never built and loop() must not pump LVGL either. */
static bool uiReady = false;

#if LV_USE_LOG
/* LV_ASSERT_HANDLER is a bare while(1) (see lv_conf.h) - without a log
 * sink attached, a failed assert hangs silently with no clue why. This
 * routes LVGL's own log/assert messages out over the same Serial used
 * for debug prints. */
static void lvgl_log_print(lv_log_level_t level, const char* buf)
{
    (void)level;
    Serial.println(buf);
}
#endif

void setup()
{
    if (Display.begin() != 0)
    {
        return;
    }

    init_button_styles();
    init_knob_styles();
    init_panel_styles();
    init_status_item_styles();
    init_waveform_styles();

    buildAlignmentScreen();

    lv_scr_load(alignmentScreen);

    Serial.begin(115200);
    Serial1.begin(9600);

    thirdScreen_initLeds();

#if LV_USE_LOG
    lv_log_register_print_cb(lvgl_log_print);
#endif



    uiReady = true;
}

void loop()
{
    if (uiReady)
    {
        /* One-way gates: each only fires once, on the first opportunity
         * after its screen's puzzle succeeds, so a later dropout or repeat
         * input can't re-trigger or double-navigate. Kept at loop() scope
         * (rather than nested in the blocks that set them) since the LED
         * chase below also needs to know whether phase 3 is current. */
        static bool advancedToSecondScreen = false;
        static bool advancedToThirdScreen = false;

        /* Poll every 20ms rather than every lv_timer_handler() tick - the
         * dial still tracks the knob smoothly but knob_set_value()/
         * recalculate() aren't rerun on every single frame. */
        static uint32_t lastPotMs = 0;
        const uint32_t now = millis();
        if (now - lastPotMs >= 20)
        {
            lastPotMs = now;
            alignmentScreen_setKnobFromPot(0, readPotAveraged(A0));
            alignmentScreen_setKnobFromPot(1, readPotAveraged(A1));
            alignmentScreen_setKnobFromPot(2, readPotAveraged(A2));
        }

        if (Serial1.available())
        {
            char key = Serial1.read();

            /* Built lazily here, not up front in setup(), so its Shell
             * picks up the reactor's real stability at hand-off time
             * instead of the cold-boot default that was current back at
             * setup(). */
            if (key == 'A' && alignmentScreen_isSucceeded() && !advancedToSecondScreen)
            {
                advancedToSecondScreen = true;
                buildSecondScreen();
                lv_scr_load(secondScreen);
            }
            else if (advancedToSecondScreen && !advancedToThirdScreen)
            {
                passKeypadInputToParameterScreen(key);

                /* No "press A" prompt on this screen (unlike phase 1's
                 * success modal) - the last correct digit advances on its
                 * own instead of waiting on a keypress nothing tells the
                 * user to make. */
                if (secondScreen_isSucceeded())
                {
                    advancedToThirdScreen = true;
                    buildThirdScreen();
                    lv_scr_load(thirdScreen);
                }
            }
            else if (advancedToThirdScreen)
            {
                passKeypadInputToThirdScreen(key);
            }
        }

        if (advancedToThirdScreen)
        {
            thirdScreen_stepLeds(now);
        }

        lv_timer_handler();
    }
    /* Don't starve the RTOS here: the mbed core's USB event thread runs at
     * loop()'s priority and is what turns the host's 1200bps touch into a
     * DFU reboot. lv_timer_handler() currently yields enough; if you add
     * blocking work to loop(), uploads are what breaks first. */
}
