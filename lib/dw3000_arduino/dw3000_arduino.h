#pragma once

#include <Arduino.h>
#include <SPI.h>

extern "C"
{
#include "deca_device_api.h"
#include "deca_interface.h"
#include "deca_rsl.h"
// #include "deca_compat.c"
}

// ---------------- PIN DEFINES ----------------
#define DW_CS_PIN 4
#define DW_RST_PIN 27
#define DW_IRQ_PIN 2 // optional
#define DW_WAKEUP_Pin 5

// Forward declare SPI handlers so C struct can use them
int32_t arduino_readfromspi(uint16_t headerLength, uint8_t *headerBuffer, uint16_t readLength, uint8_t *readBuffer);
int32_t arduino_writetospi(uint16_t headerLength, const uint8_t *headerBuffer, uint16_t bodyLength, const uint8_t *bodyBuffer);
int32_t arduino_writetospiwithcrc(uint16_t headerLength, const uint8_t *headerBuffer, uint16_t bodyLength, const uint8_t *bodyBuffer, uint8_t crc8);
void arduino_setslowrate(void);
void arduino_setfastrate(void);


void wakeup_device_with_io(void);

// Public API
bool dwm3000_arduino_init();
