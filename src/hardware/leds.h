#ifndef HARDWARE_LEDS_H
#define HARDWARE_LEDS_H

#include <cstdint>

/* Thin driver for the phase 3 LED bank, wired through a 74HC595 shift
 * register. ARDUINO is only defined on the real firmware build (see
 * platformio.ini's -DARDUINO=... for env:giga_r1_m7) - both functions are
 * no-ops on the desktop sim, which has no shift register wired up. */

/* Configures the shift-register pins. Call once from setup(), before
 * leds_write() ever runs. */
void leds_init();

/* Latches `mask` out to the 8 LEDs, one bit per LED. */
void leds_write(uint8_t mask);

#endif /* HARDWARE_LEDS_H */
