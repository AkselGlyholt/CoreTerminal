#include "util/comboLock.h"

void combo_lock_reset(ComboLock &lock, const std::string &target)
{
    lock.target = target;
    lock.current.assign(target.size(), '0');
    lock.solved = false;
}

bool combo_lock_enter_digit(ComboLock &lock, char digit)
{
    if (lock.solved) return false;
    if (digit < '0' || digit > '9') return false;
    /* An un-reset lock has an empty `current` - substr(1) on that throws,
     * which on the firmware means an unhandled exception. A lock nobody
     * ever combo_lock_reset() has no target to match anyway. */
    if (lock.current.empty()) return false;

    lock.current = lock.current.substr(1) + digit;
    lock.solved = (lock.current == lock.target);
    return true;
}
