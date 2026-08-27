#include <Arduino_H7_Video.h>
#include <lvgl.h>
#include <LiquidCrystal_I2C.h>

#include "components/panel.h"
#include "components/button.h"
#include "components/knob.h"
#include "components/waveform.h"
#include "components/statusItem.h"
#include "screens/alignment/alignmentScreen.h"
#include "screens/second/secondScreen.h"
#include "theme/tokens.h"
#include "input/pots.h"

Arduino_H7_Video Display(SCREEN_W, SCREEN_H, GigaDisplayShield);

/* Display.begin() is what calls lv_init(). If it fails there is no LVGL to
 * draw into, so the UI is never built and loop() must not pump LVGL either. */
static bool uiReady = false;

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
    if (Display.begin() != 0) {
        return;
    }

    init_button_styles();
    init_knob_styles();
    init_panel_styles();
    init_status_item_styles();
    init_waveform_styles();

    buildAlignmentScreen();

    lv_scr_load(alignmentScreen);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Hello, world!");

    Serial.begin(115200);
    Serial1.begin(9600);

    uiReady = true;
}

void loop() {
    if (uiReady) {
        /* Poll every 20ms rather than every lv_timer_handler() tick - the
         * dial still tracks the knob smoothly but knob_set_value()/
         * recalculate() aren't rerun on every single frame. */
        static uint32_t lastPotMs = 0;
        const uint32_t now = millis();
        if (now - lastPotMs >= 20) {
            lastPotMs = now;
            alignmentScreen_setKnobFromPot(0, readPotAveraged(A0));
            alignmentScreen_setKnobFromPot(1, readPotAveraged(A1));
            alignmentScreen_setKnobFromPot(2, readPotAveraged(A2));
        }

        if (Serial1.available()) {
            char key = Serial1.read();
            lcd.setCursor(0, 1);
            lcd.print(key);
            Serial.println(key);

            /* One-way gate to the next screen: only the first A press after
             * the alignment puzzle succeeds advances, so a repeat press (or
             * one before success) can't re-trigger or double-navigate. Built
             * lazily here, not up front in setup(), so its Shell picks up
             * the reactor's real stability at hand-off time instead of the
             * cold-boot default that was current back at setup(). */
            static bool advancedToSecondScreen = false;
            if (key == 'A' && alignmentScreen_isSucceeded() && !advancedToSecondScreen) {
                advancedToSecondScreen = true;
                buildSecondScreen();
                lv_scr_load(secondScreen);
            }
        }


        lv_timer_handler();
    }
    /* Don't starve the RTOS here: the mbed core's USB event thread runs at
     * loop()'s priority and is what turns the host's 1200bps touch into a
     * DFU reboot. lv_timer_handler() currently yields enough; if you add
     * blocking work to loop(), uploads are what breaks first. */
}
