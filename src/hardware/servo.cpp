#include "hardware/servo.h"

#ifdef ARDUINO
#include <Arduino.h>
#include <Servo.h>

static const int pin = 9;
static const int minAngle = 0;
static const int maxAngle = 0;
static const uint32_t holdMs = 500;   /* pause at each end before snapping to the other */

static Servo servo;
static int angle = 90;
static uint32_t lastFlipMs = 0;

void servo_init()
{
    servo.attach(pin);
    servo.write(angle);
}

void servo_sweepUpdate(uint32_t now)
{
    if (now - lastFlipMs < holdMs) return;
    lastFlipMs = now;

    angle = (angle == maxAngle) ? minAngle : maxAngle;
    servo.write(angle);
}

#else

void servo_init() {}
void servo_sweepUpdate(uint32_t) {}

#endif
