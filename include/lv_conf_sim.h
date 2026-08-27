#ifndef LV_CONF_SIM_H
#define LV_CONF_SIM_H

/* Desktop/SDL override of lv_conf.h, used only by the `sim` PlatformIO env.
 * Pulls in the real config unmodified - color depth, memory, widgets, fonts
 * all stay identical to the firmware build - and re-points just the display
 * driver at SDL instead of the GIGA's panel. #undef+#define works here
 * because this include happens before anything else touches LV_USE_SDL. */
#include "lv_conf.h"

#undef LV_USE_SDL
#define LV_USE_SDL 1
#if LV_USE_SDL
    /* Homebrew's sdl2-config puts the SDL2 dir itself on the include path
     * (-I/opt/homebrew/include/SDL2), so the header is reached as <SDL.h>,
     * not the <SDL2/SDL.h> some Linux distros use. */
    #define LV_SDL_INCLUDE_PATH    <SDL.h>
    #define LV_SDL_RENDER_MODE     LV_DISPLAY_RENDER_MODE_DIRECT
    #define LV_SDL_BUF_COUNT       1
    #define LV_SDL_FULLSCREEN      0
    #define LV_SDL_DIRECT_EXIT     1
#endif

#endif /* LV_CONF_SIM_H */
