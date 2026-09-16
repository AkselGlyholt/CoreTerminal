#include <Arduino_H7_Video.h>
#include <lvgl.h>

#include "components/panel.h"
#include "components/button.h"
#include "components/knob.h"
#include "components/waveform.h"
#include "components/statusItem.h"
#include "flow/flow.h"
#include "hardware/servo.h"
#include "hardware/lock.h"
#include "screens/third/thirdScreen.h"
#include "theme/tokens.h"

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

// TODO: Setup the Electronic Lock. Is currently setup on Pin 10.
// Is simply done by setting digitalWrite(10, HIGH/LOW)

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

    servo_init();

    lock_init();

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
        if (Serial1.available())
        {
            flow_handle_key(Serial1.read());
        }

        flow_update(millis());
        servo_sweepUpdate(millis());

        lv_timer_handler();
    }
    /* Don't starve the RTOS here: the mbed core's USB event thread runs at
     * loop()'s priority and is what turns the host's 1200bps touch into a
     * DFU reboot. lv_timer_handler() currently yields enough; if you add
     * blocking work to loop(), uploads are what breaks first. */
}
