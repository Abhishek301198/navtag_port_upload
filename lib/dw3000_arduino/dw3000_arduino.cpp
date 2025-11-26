#include "dw3000_arduino.h"

// Use ESP32-C3 default HSPI
static SPIClass& DW_SPI = SPI;

extern const struct dwt_driver_s dw3000_driver;
extern const struct dwt_driver_s dw3720_driver;
const struct dwt_driver_s* tmp_ptr[] = { &dw3000_driver, &dw3720_driver };

// -----------------------------------------------------------------
// SPI function table for DW driver
// -----------------------------------------------------------------

static struct dwt_spi_s g_arduino_spi = {
    .readfromspi       = arduino_readfromspi,
    .writetospi        = arduino_writetospi,
    .writetospiwithcrc = arduino_writetospiwithcrc,
    .setslowrate       = arduino_setslowrate,
    .setfastrate       = arduino_setfastrate,
};

const struct dwt_probe_s dw3000_probe_interf = 
{
    .dw = NULL,
    .spi = (void*)&g_arduino_spi,
    .wakeup_device_with_io = wakeup_device_with_io,
    .driver_list = (struct dwt_driver_s **)tmp_ptr,
    .dw_driver_num = 2,
};

// -----------------------------------------------------------------
// SPI IMPLEMENTATION
// -----------------------------------------------------------------

int32_t arduino_writetospi(uint16_t headerLength,
                           const uint8_t* headerBuffer,
                           uint16_t bodyLength,
                           const uint8_t* bodyBuffer)
{
    digitalWrite(DW_CS_PIN, LOW);

    for (uint16_t i = 0; i < headerLength; i++)
        DW_SPI.transfer(headerBuffer[i]);

    for (uint16_t i = 0; i < bodyLength; i++)
        DW_SPI.transfer(bodyBuffer[i]);

    digitalWrite(DW_CS_PIN, HIGH);
    return DWT_SUCCESS;
}

int32_t arduino_readfromspi(uint16_t headerLength,
                            uint8_t* headerBuffer,
                            uint16_t readLength,
                            uint8_t* readBuffer)
{
    digitalWrite(DW_CS_PIN, LOW);

    for (uint16_t i = 0; i < headerLength; i++)
        DW_SPI.transfer(headerBuffer[i]);

    for (uint16_t i = 0; i < readLength; i++)
        readBuffer[i] = DW_SPI.transfer(0x00);

    digitalWrite(DW_CS_PIN, HIGH);
    return DWT_SUCCESS;
}

int32_t arduino_writetospiwithcrc(uint16_t headerLength,
                                  const uint8_t* headerBuffer,
                                  uint16_t bodyLength,
                                  const uint8_t* bodyBuffer,
                                  uint8_t /*crc8*/)
{
    // CRC ignored (Qorvo SDK does not need it when SPI CRC is disabled)
    return arduino_writetospi(headerLength, headerBuffer, bodyLength, bodyBuffer);
}

void arduino_setslowrate(void)
{
    // Slow speed for initialization
    DW_SPI.setFrequency(2000000);   // 2MHz
}

void arduino_setfastrate(void)
{
    // Higher speed after probe
    DW_SPI.setFrequency(16000000);  // 16MHz
}

// -----------------------------------------------------------------
// WAKEUP FUNCTION
// -----------------------------------------------------------------

void wakeup_device_with_io(void)
{
    digitalWrite(DW_WAKEUP_Pin, LOW);
    delayMicroseconds(500);
    digitalWrite(DW_WAKEUP_Pin, HIGH);
    delay(5);
}

// -----------------------------------------------------------------
// DRIVER LIST
// -----------------------------------------------------------------

extern "C" const struct dwt_driver_s dw3000_driver;

static struct dwt_driver_s* g_driver_list[] = {
    (struct dwt_driver_s*)&dw3000_driver,
};

// -----------------------------------------------------------------
// PUBLIC INIT
// -----------------------------------------------------------------

bool dwm3000_arduino_init()
{
    // GPIO setup
    pinMode(DW_CS_PIN, OUTPUT);
    digitalWrite(DW_CS_PIN, HIGH);

    pinMode(DW_RST_PIN, OUTPUT);
    digitalWrite(DW_RST_PIN, HIGH);

    pinMode(DW_IRQ_PIN, INPUT);

    // SPI setup
    DW_SPI.begin();  // use default pins
    DW_SPI.setDataMode(SPI_MODE0);
    DW_SPI.setBitOrder(MSBFIRST);

    arduino_setslowrate();

    struct dwt_probe_s probe = {0};
    probe.dw                     = NULL;
    probe.spi                    = &g_arduino_spi;
    probe.wakeup_device_with_io  = wakeup_device_with_io;
    probe.driver_list            = g_driver_list;
    probe.dw_driver_num          = (uint8_t)(sizeof(g_driver_list) / sizeof(g_driver_list[0]));

    int32_t ret = dwt_probe(&probe);
    if (ret != DWT_SUCCESS) {
        Serial.print("dwt_probe failed, ret = ");
        Serial.println(ret);
        return false;
    }

    // Switch to high-speed SPI
    arduino_setfastrate();

    Serial.print("DW3000 API version = 0x");
    Serial.println(dwt_apiversion(), HEX);

    return true;
}
