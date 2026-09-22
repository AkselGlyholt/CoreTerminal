#ifndef HARDWARE_LINK_H
#define HARDWARE_LINK_H

/* The 9600-baud link to the keypad UNO, on Serial1 (GIGA D0 = RX, D1 = TX,
 * per the GIGA variant's SERIAL1_RX/SERIAL1_TX). Full duplex: the UNO sends
 * keypad bytes, and we can answer on the same pair. */

/* Opens the link. Call once from setup(). */
void link_init();

/* Next byte from the UNO, or -1 when nothing is waiting. Drain it in a loop
 * rather than reading one byte per frame: 9600 baud delivers ~960 bytes/s,
 * faster than loop() iterates once lv_timer_handler() is in the way, so a
 * burst backs up and overflows the core's 256-byte RX ring. */
int link_read();

/* Sends a line to the UNO, terminated with a bare '\n' (not println()'s
 * "\r\n", so the UNO can readBytesUntil('\n') without stripping a stray
 * '\r').
 *
 * Blocks for the entire transmission. This core drives Serial1 with
 * mbed::UnbufferedSerial and does not override availableForWrite(), so
 * there is no TX buffer to hand bytes off to: every byte costs a full
 * character time, ~1.04ms at 9600 8N1. A 10-char line is ~10ms, which is a
 * dropped LVGL frame. Keep lines short and send them on events, never every
 * loop(). If this ever needs to be chatty, it wants an outbound ring buffer
 * drained a byte at a time, not a longer string here. */
void link_send(const char* line);

#endif /* HARDWARE_LINK_H */
