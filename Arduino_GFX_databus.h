// ====== Configuración del bus SPI para diferentes plataformas ======

// General software SPI (opcional, si no usas hardware SPI)
// Arduino_DataBus *bus = new Arduino_SWSPI(TFT_DC, TFT_CS, 18 /* SCK */, 23 /* MOSI */, GFX_NOT_DEFINED /* MISO */);

// ====== Hardware SPI (usa el bus nativo del microcontrolador) ======
#if defined(ARDUINO_ARCH_NRF52840)
Arduino_DataBus *bus = new Arduino_NRFXSPI(TFT_DC, TFT_CS, 13 /* SCK */, 11 /* MOSI */, 12 /* MISO */);

#elif defined(TARGET_RP2040) || defined(PICO_RP2350)
Arduino_DataBus *bus = new Arduino_RPiPicoSPI(TFT_DC, TFT_CS, 18 /* SCK */, 19 /* MOSI */, 16 /* MISO */, spi0 /* spi */);

#elif defined(ESP32) && (CONFIG_IDF_TARGET_ESP32)
Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, 18 /* SCK */, 23 /* MOSI */, GFX_NOT_DEFINED /* MISO */, VSPI /* spi_num */);

#elif defined(ESP32) && (CONFIG_IDF_TARGET_ESP32S2)
Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, 36 /* SCK */, 35 /* MOSI */, GFX_NOT_DEFINED /* MISO */, HSPI /* spi_num */);

#elif defined(ESP32) && (CONFIG_IDF_TARGET_ESP32S3)
// ====== 💡 TU CONFIGURACIÓN PERSONALIZADA PARA ESP32-S3 ======
Arduino_DataBus *bus = new Arduino_ESP32SPI(
    TFT_DC,    // Pin DC → 9
    TFT_CS,    // Pin CS → 10
    TFT_SCLK,  // SCK  → 12
    TFT_MOSI,  // MOSI → 11
    TFT_MISO,  // MISO → 13
    FSPI       // Bus SPI principal
);
// ============================================================

#elif defined(ESP32) && (CONFIG_IDF_TARGET_ESP32C3)
Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, 4 /* SCK */, 6 /* MOSI */, GFX_NOT_DEFINED /* MISO */, FSPI /* spi_num */);

#elif defined(ESP8266)
Arduino_DataBus *bus = new Arduino_ESP8266SPI(TFT_DC, TFT_CS);

#else
// General hardware SPI (fallback)
Arduino_DataBus *bus = new Arduino_HWSPI(TFT_DC, TFT_CS);
#endif
