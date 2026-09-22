//
// Created by Aksel Glyholt on 16/09/2026.
//

#ifndef HARDWARE_LOCK_H
#define HARDWARE_LOCK_H

/* The door lock hangs off the keypad UNO, not a GIGA pin: we send the state
 * over the serial link (hardware/link.h) and the UNO drives the mechanism. */

/* Puts the lock in its locked resting state. Call once from setup(), and
 * only after link_init() - writing Serial1 before begin() dereferences a
 * null port object and hard-faults. */
void lock_init();

/**
 * Update the lock's state, between unlocked and locked.
 * Sends "LOCK:1\n" to unlock or "LOCK:0\n" to lock; that is what the UNO
 * sketch parses. Every call transmits, and the write blocks for the whole
 * line (~7ms at 9600), so call this on state changes only, never per frame.
 * @param state Will the lock be unlocked, yes for unlock, no for lock
 */
void lock_unlock(bool state);

#endif //HARDWARE_LOCK_H
