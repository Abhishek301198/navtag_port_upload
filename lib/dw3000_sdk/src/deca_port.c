#include <Arduino.h>

// ---------------------------------------------------------------------
// Sleep functions required by DW3000 SDK
// ---------------------------------------------------------------------

void deca_sleep(unsigned int time_ms)
{
    delay(time_ms);
}

void deca_usleep(unsigned int time_us)
{
    delayMicroseconds(time_us);
}

// ---------------------------------------------------------------------
// Mutex functions
//
// On ESP32 these are normally handled with FreeRTOS,
// but DW3000 only needs IRQ masking, NOT true multithreading.
// ---------------------------------------------------------------------

uint32_t decamutexon(void)
{
    noInterrupts();
    return 0;
}

void decamutexoff(uint32_t key)
{
    if (key == 0)
        interrupts();
}
