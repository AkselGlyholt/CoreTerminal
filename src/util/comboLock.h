#ifndef UTIL_COMBO_LOCK_H
#define UTIL_COMBO_LOCK_H

#include <string>

/* Combination-lock style digit entry: each new digit enters on the right,
 * the oldest one falls off the left, until `current` matches `target`.
 * Shared shape behind secondScreen's per-parameter fields and thirdScreen's
 * LED sequence field - only what happens on solve differs between them,
 * which is why that part stays with each caller instead of moving in here. */
struct ComboLock
{
    std::string current;
    std::string target;
    bool solved = false;
};

/* Resets `current` to all zeros (same width as `target`) and clears `solved`. */
void combo_lock_reset(ComboLock &lock, const std::string &target);

/* Shifts `digit` in from the right and returns true if it was accepted (a
 * digit, and the lock isn't already solved) - a no-op false otherwise, e.g.
 * once solved or on a non-digit key. Check `lock.solved` right after a true
 * return to tell "just solved by this digit" from "still open". */
bool combo_lock_enter_digit(ComboLock &lock, char digit);

#endif /* UTIL_COMBO_LOCK_H */
