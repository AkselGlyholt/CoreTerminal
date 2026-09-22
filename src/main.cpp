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
            flow_handle_key(static_cast<char>(key));
        }

        flow_update(millis());

        lv_timer_handler();
    }
}
