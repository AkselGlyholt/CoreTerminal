#include <Arduino_H7_Video.h>
#include <lvgl.h>

#include "components/panel.h"
#include "components/button.h"
#include "components/knob.h"
#include "components/waveform.h"
#include "components/statusItem.h"
#include "flow/flow.h"
#include "hardware/link.h"
#include "hardware/lock.h"
#include "screens/third/thirdScreen.h"
#include "theme/tokens.h"

Arduino_H7_Video Display(SCREEN_W, SCREEN_H, GigaDisplayShield);

/* Display.begin() is what calls lv_init(). If it fails there is no LVGL to
 * draw into, so the UI is never built and loop() must not pump LVGL either. */
static bool uiReady = false;

/* Keypad 'D': start the whole run over, same as the board's reset button,
 * so every screen, puzzle and LED is back to its boot state. Lives here, not
 * in flow.cpp, because the sim shares flow.cpp and has no NVIC.
 *
 * Locks explicitly first instead of trusting setup()'s lock_init(): the TX
 * pin can glitch during reset and garble that boot-time line. link_send()
 * returns with the '\n' still on the wire (~1ms at 9600), so wait it out or
 * the reset cuts the line short. */
[[noreturn]] static void restart()
{
    lock_unlock(false);
    delay(3);
    NVIC_SystemReset();
}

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

    flow_init();

    Serial.begin(115200);

    /* link_init() first: lock_init() sends the lock's resting state over
     * Serial1, and writing that port before begin() hard-faults. */
    link_init();

    lock_init();

    thirdScreen_initLeds();

    uiReady = true;
}

void loop()
{
    if (uiReady)
    {
        for (int key = link_read(); key >= 0; key = link_read())
        {
            if (key == 'D') restart();
            flow_handle_key(static_cast<char>(key));
        }

        flow_update(millis());

        lv_timer_handler();
    }
}
