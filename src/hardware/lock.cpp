//
// Created by Aksel Glyholt on 16/09/2026.
//

#include "lock.h"

#include <pinmode_arduino.h>

static const int pin = 10;

void lock_init()
{
    pinMode(pin, OUTPUT);

    lock_unlock(false);
}

/**
 * Update the locks state, between unlocked and locked
 * @param state Will the lock be unlocked, yes for unlock, no for lock
 */
void lock_unlock(bool state)
{
    if (state)
    {
        digitalWrite(pin, LOW);
    }
    else
    {
        digitalWrite(pin, HIGH);
    }
}
