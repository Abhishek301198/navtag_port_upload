#include <Arduino.h>

// Declare the init function we wrote in dw3xxx_arduino.cpp
bool dwm3000_arduino_init();

extern "C" {
#include "deca_device_api.h"
}

void setup()
{
    Serial.begin(115200);
    while (!Serial) {
        ; // wait for USB Serial
    }
    delay(1000);

    Serial.println("DW3000 SDK + ESP32-C3 (PlatformIO) starting...");

    if (!dwm3000_arduino_init()) {
        Serial.println("DW3000 init failed!");
        while (true) {
            delay(1000);
        }
    }

    // At this point, dwt_* APIs are ready to use.
    uint32_t devid = dwt_readdevid();
    Serial.print("DW device ID = 0x");
    Serial.println(devid, HEX);

    // Here you can add dwt_initialise(), dwt_configure(), etc.
}

void loop()
{
    // later: ranging logic, blinking LED, etc.
    delay(1000);
}
