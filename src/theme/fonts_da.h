#ifndef THEME_FONTS_DA_H
#define THEME_FONTS_DA_H

#include <lvgl.h>

/* Montserrat rebuilt from the same source (Montserrat-Medium.ttf) with the
 * same recipe LVGL uses for its own built-in fonts - ASCII, degree/bullet,
 * and the full LV_SYMBOL_* icon set - plus AEOEAA/aeoeaa (uppercase and
 * lowercase) added to the glyph range, so Danish copy and icons both
 * render from one font with no fallback lookup. Regenerate with
 * fonts_da/generate.sh if the icon set or sizes ever change. Sizes match
 * FONT_XS..FONT_XL in tokens.h; FONT_VALUE keeps the stock
 * lv_font_montserrat_28 since it only ever draws digits. */
#ifdef __cplusplus
extern "C" {
#endif

extern const lv_font_t lv_font_montserrat_10_da;
extern const lv_font_t lv_font_montserrat_12_da;
extern const lv_font_t lv_font_montserrat_14_da;
extern const lv_font_t lv_font_montserrat_16_da;
extern const lv_font_t lv_font_montserrat_20_da;

#ifdef __cplusplus
}
#endif

#endif /* THEME_FONTS_DA_H */
