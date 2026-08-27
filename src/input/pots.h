#ifndef INPUT_POTS_H
#define INPUT_POTS_H

#include <Arduino.h>

/* A noise-reduced read of an analog pin - see pots.cpp for why this isn't
 * just analogRead(). */
int32_t readPotAveraged(pin_size_t pin);

#endif /* INPUT_POTS_H */
