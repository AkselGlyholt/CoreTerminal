//
// Created by Aksel Glyholt on 16/09/2026.
//

#include "lock.h"

#include "hardware/link.h"

/* No #ifdef ARDUINO guard here, unlike the other hardware/ modules: this one
 * no longer touches a GIGA pin, and link_send() is already a no-op in the
 * sim build. */

void lock_init()
{
    lock_unlock(false);
}

void lock_unlock(bool state)
{
    link_send(state ? "LOCK:1" : "LOCK:0");
}
