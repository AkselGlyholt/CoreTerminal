#include <Arduino.h>
#include <Wire.h>

void setup() {
    Serial.begin(115200);
    while (!Serial) {}

    Wire.begin();
    Serial.println("I2C scanner starting...");
}

void loop() {
    Serial.println("Scanning...");

    uint8_t found = 0;
    for (uint8_t address = 1; address < 127; address++) {
        Wire.beginTransmission(address);
        uint8_t error = Wire.endTransmission();

        if (error == 0) {
            Serial.print("Device found at 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
            found++;
        } else if (error == 4) {
            Serial.print("Unknown error at 0x");
            if (address < 16) Serial.print("0");
            Serial.println(address, HEX);
        }
    }

    if (found == 0) {
        Serial.println("No I2C devices found");
    }

    delay(3000);
}
