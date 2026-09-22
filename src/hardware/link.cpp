#include "hardware/link.h"

#ifdef ARDUINO
#include <Arduino.h>

static constexpr unsigned long baud = 9600;

void link_init()
{
    Serial1.begin(baud);
}

int link_read()
{
    return Serial1.available() ? Serial1.read() : -1;
}

void link_send(const char* line)
{
    Serial1.print(line);
    Serial1.write(static_cast<uint8_t>('\n'));
}

#else

void link_init() {}

int link_read()
{
    return -1;
}

void link_send(const char*) {}

#endif
