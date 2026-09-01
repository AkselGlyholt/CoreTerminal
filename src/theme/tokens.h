#ifndef THEME_TOKENS_H
#define THEME_TOKENS_H

#include "theme/fonts_da.h"

/* ------------------------------------------------------------------
 * Raw design tokens. No lv_style_t objects live here - only values.
 * Each component builds its own styles from these.
 * ------------------------------------------------------------------ */

/* ---- Surfaces ---- */
#define COL_BG            0x03070A
#define COL_FRAME         0x0F2A35   /* outer chrome hairline           */

#define COL_PANEL         0x0A141B
#define COL_PANEL_TOP     0x0E1C25   /* gradient top of a panel         */
#define COL_PANEL_DEEP    0x060D13
#define COL_PANEL_INSET   0x0D1A23

#define COL_BORDER        0x18404F
#define COL_BORDER_SOFT   0x0E242E

/* ---- Cyan family ---- */
#define COL_CYAN          0x3FD4F0
#define COL_CYAN_BRIGHT   0x8AE9FF
#define COL_CYAN_DIM      0x2A8AA4
#define COL_CYAN_DEEP     0x123A48
#define COL_CYAN_GLOW     0x1E6E85

/* ---- Metal (knob bodies) ---- */
#define COL_METAL_HI      0x24363F   /* lit top edge of the disc        */
#define COL_KNURL_HI      0x2E4552
#define COL_KNURL_LO      0x0B141A

/* ---- Text ---- */
#define COL_TEXT          0xA8CFDD
#define COL_TEXT_MUTED    0x5A7986
#define COL_TEXT_FAINT    0x3C5560

/* ---- Alert / success ---- */
#define COL_RED           0xF04A2A
#define COL_RED_BRIGHT    0xFF8A5C
#define COL_RED_DIM       0x9E2A1A
#define COL_RED_DEEP      0x2A0D08

#define COL_GREEN         0x5BE07A
#define COL_GREEN_BRIGHT  0x9BFFB4
#define COL_GREEN_DIM     0x2E7A44
#define COL_GREEN_DEEP    0x0C2416

/* ---- Reactor core diagram (sidebar) ---- */
#define COL_CORE_STRATA        0x101C23   /* faint back-plate lines       */
#define COL_SLEEVE_BODY        0x18262E
#define COL_SLEEVE_SHADE       0x0C151B   /* sleeve gradient bottom       */
#define COL_SLEEVE_BORDER      0x273A44
#define COL_SLEEVE_BAND        0x2A3F4A   /* banding rings on the sleeve  */
#define COL_CORE_BODY_DEEP     0x8A1D08   /* core body gradient bottom    */
#define COL_CAP_PLATE          0x22343E
#define COL_CAP_BORDER         0x30474F
#define COL_STAB_BAR_RED_GRAD  0xB03018   /* stability bar, critical      */
#define COL_TRACK_BG           0x160A07   /* stability track groove       */
#define COL_TRACK_BORDER       0x2E120B
#define COL_TRACK_TICK         0x000000   /* tick divisions on the track  */

/* Core cooling from red to amber once stability recovers. */
#define COL_CORE_WARM_GLOW       0xB0431F
#define COL_CORE_WARM_SHADOW     0xE8703A
#define COL_CORE_WARM_BODY       0xE8642A
#define COL_CORE_WARM_BODY_DEEP  0x6E2A0C
#define COL_CORE_WARM_FILAMENT   0xFFB07A

/* ---- Knob metal detail ---- */
#define COL_KNOB_DISC_BORDER  0x2C424E

/* ---- Metrics ---- */
#define RAD_PANEL     6
#define RAD_INSET     4
#define PAD_PANEL     8
#define GAP           6

#define SCREEN_W      800
#define SCREEN_H      480

#define TOPBAR_H      52
#define BOTBAR_H      52
#define SIDEBAR_W     190
#define EDGE          5

/* Derived content geometry */
#define CONTENT_Y     (EDGE + TOPBAR_H + GAP)
#define CONTENT_H     (SCREEN_H - CONTENT_Y - BOTBAR_H - GAP - EDGE)
#define CONTENT_W     (SCREEN_W - (2 * EDGE) - SIDEBAR_W - GAP)

/* ---- Fonts ----
 * FONT_XS..FONT_XL are the Danish-glyph Montserrat rebuilds declared in
 * fonts_da.h (ASCII + icons + AEOEAA/aeoeaa - see that header for why).
 * FONT_VALUE stays the plain lv_font_montserrat_28 since it only ever
 * draws digits; enable LV_FONT_MONTSERRAT_28 in lv_conf.h before building.
 */
#define FONT_XS       &lv_font_montserrat_10_da
#define FONT_SM       &lv_font_montserrat_12_da
#define FONT_MD       &lv_font_montserrat_14_da
#define FONT_LG       &lv_font_montserrat_16_da
#define FONT_XL       &lv_font_montserrat_20_da
#define FONT_VALUE    &lv_font_montserrat_28

#endif /* THEME_TOKENS_H */