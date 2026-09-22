#include <lvgl.h>
#include <SDL.h>

#include "theme/tokens.h"
#include "components/panel.h"
#include "components/button.h"
#include "components/knob.h"
#include "components/waveform.h"
#include "components/statusItem.h"
#include "flow/flow.h"
#include "screens/alignment/alignmentScreen.h"

/* Desktop stand-in for src/main.cpp, built only by `pio run -e sim`. Same
 * setup()/loop() shape as the real sketch - the only things that differ are
 * the driver-init lines (SDL window + mouse instead of Display.begin()) and
 * the peripherals a desktop doesn't have (LCD, pots, Serial). Every
 * screen/component header above is the exact same source the firmware
 * build compiles, so what renders here is what ships.
 *
 * The knobs themselves aren't pointer-interactive on either target - see
 * knob.cpp, LV_OBJ_FLAG_CLICKABLE is deliberately removed from the arc -
 * they're a readout driven by alignmentScreen_setKnobFromPot(), same as on
 * hardware. So the pots need a stand-in too: Q/W/E raise coils 1-3, Z/X/C
 * lower them, read via SDL_GetKeyboardState() (a snapshot poll, not
 * SDL_PollEvent) so it doesn't steal events out of LVGL's own SDL event
 * pump. 'A' is left free to mirror the firmware's 'A' gate off the UNO
 * link - the success screen's own on-screen copy says "press A", so the
 * sim honors that literally instead of binding a different key underneath
 * it. */

static bool uiReady = false;

static void setup()
{
    lv_init();

    lv_display_t *display = lv_sdl_window_create(SCREEN_W, SCREEN_H);
    lv_indev_t   *mouse   = lv_sdl_mouse_create();
    (void)display;
    (void)mouse;

    init_button_styles();
    init_knob_styles();
    init_panel_styles();
    init_status_item_styles();
    init_waveform_styles();

    flow_init();

    uiReady = true;
}

static void pollSimKeys()
{
    static int32_t simPot[3] = {512, 512, 512};
    /* Coil i keeps whatever start value buildAlignmentScreen() authored for
     * it until the tester actually jogs it - otherwise every coil would
     * jump to its own range midpoint on frame 1, which happens to sit near
     * a couple of the puzzle's targets and starts the sim already
     * half-solved instead of matching the device's real boot state. */
    static bool touched[3] = {false, false, false};
    static const SDL_Scancode incKeys[3] = {SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E};
    static const SDL_Scancode decKeys[3] = {SDL_SCANCODE_Z, SDL_SCANCODE_X, SDL_SCANCODE_C};

    const Uint8 *keys = SDL_GetKeyboardState(nullptr);
    for (int i = 0; i < 3; i++) {
        if (keys[incKeys[i]] && simPot[i] < 1023) { touched[i] = true; simPot[i] += 4; }
        if (keys[decKeys[i]] && simPot[i] > 0)    { touched[i] = true; simPot[i] -= 4; }
        if (touched[i]) alignmentScreen_setKnobFromPot(i, simPot[i]);
    }

    /* flow_handle_key() is idempotent past the first successful 'A' - it's
     * safe to call every frame the key is held rather than only on the
     * edge. There's no keypad stand-in for phases 2/3 here, so 'A' is the
     * only key this sim ever feeds it. */
    if (keys[SDL_SCANCODE_A]) {
        flow_handle_key('A');
    }
}

static void loop()
{
    if (uiReady) {
        pollSimKeys();

        uint32_t delay_ms = lv_timer_handler();
        lv_delay_ms(delay_ms);
    }
}

int main()
{
    setup();

    while (true) {
        loop();
    }

    return 0;
}
