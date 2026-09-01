#!/usr/bin/env bash
# Regenerates the lv_font_montserrat_*_da.c files in this directory.
#
# These are the same Montserrat Medium builds LVGL ships (ASCII, degree,
# bullet, and the LV_SYMBOL_* icon set pulled from FontAwesome5), with
# AEOEAA/aeoeaa added to the glyph range so Danish copy renders without a
# fallback font. Run this again if the icon set, sizes, or glyph range
# ever need to change - it needs `npx` (Node) and a checked-out
# .pio/libdeps/<env>/lvgl (run `pio pkg install` first if missing).
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")"

LVGL_DIR="../../../.pio/libdeps/giga_r1_m7/lvgl"
FONT_SRC_DIR="$LVGL_DIR/scripts/built_in_font"
MONTSERRAT="$FONT_SRC_DIR/Montserrat-Medium.ttf"
FONT_AWESOME="$FONT_SRC_DIR/FontAwesome5-Solid+Brands+Regular.woff"

if [[ ! -f "$MONTSERRAT" ]]; then
    echo "error: $MONTSERRAT not found - run 'pio pkg install' first" >&2
    exit 1
fi

# Same 63 FontAwesome5 codepoints LVGL's own built_in_font_gen.py uses for
# the LV_SYMBOL_* icons (LV_SYMBOL_OK, LV_SYMBOL_WARNING, etc.).
ICON_RANGE="61441,61448,61451,61452,61452,61453,61457,61459,61461,61465,61468,61473,61478,61479,61480,61502,61507,61512,61515,61516,61517,61521,61522,61523,61524,61543,61544,61550,61552,61553,61556,61559,61560,61561,61563,61587,61589,61636,61637,61639,61641,61664,61671,61674,61683,61724,61732,61787,61931,62016,62017,62018,62019,62020,62087,62099,62212,62189,62810,63426,63650"

# 0x20-0x7F: ASCII. 0xB0: degree. 0x2022: bullet. 0xC5,0xC6,0xD8: AA,AE,OE.
# 0xE5,0xE6,0xF8: aa,ae,oe.
DA_RANGE="0x20-0x7F,0xB0,0x2022,0xC5,0xC6,0xD8,0xE5,0xE6,0xF8"

for SIZE in 10 12 14 16 20; do
    echo "=== size $SIZE ==="
    npx --yes lv_font_conv \
        --no-compress --no-prefilter \
        --bpp 4 --size "$SIZE" \
        --font "$MONTSERRAT" -r "$DA_RANGE" \
        --font "$FONT_AWESOME" -r "$ICON_RANGE" \
        --format lvgl \
        -o "lv_font_montserrat_${SIZE}_da.c" \
        --force-fast-kern-format

    # lv_font_conv emits an LV_LVGL_H_INCLUDE_SIMPLE/else include block
    # that doesn't resolve from this project's include path; swap it for
    # the plain #include <lvgl.h> every other file here uses.
    python3 - "lv_font_montserrat_${SIZE}_da.c" <<'PYEOF'
import sys
path = sys.argv[1]
with open(path, encoding="utf-8") as fh:
    text = fh.read()
old = '#ifdef LV_LVGL_H_INCLUDE_SIMPLE\n#include "lvgl.h"\n#else\n#include "lvgl/lvgl.h"\n#endif\n'
if old in text:
    text = text.replace(old, '#include <lvgl.h>\n')
    with open(path, "w", encoding="utf-8") as fh:
        fh.write(text)
PYEOF
done

echo "done - review the diff before committing"
