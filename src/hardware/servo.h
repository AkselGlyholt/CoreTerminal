#ifndef HARDWARE_SERVO_H
#define HARDWARE_SERVO_H

#include <cstdint>

/* Thin driver for the standard 0-180 servo on pin 9. ARDUINO is only
 * defined on the real firmware build (see platformio.ini's -DARDUINO=...
 * for env:giga_r1_m7) - both functions are no-ops on the desktop sim,
 * which has no servo wired up. */

/* Attaches the servo and centers it. Call once from setup(). */
void servo_init();

/* Sweeps the servo back and forth between its end stops. Call every
 * loop() tick; internally time-gated so it only steps every SERVO_STEP_MS. */
void servo_sweepUpdate(uint32_t now);

#endif /* HARDWARE_SERVO_H */
