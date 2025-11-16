#if defined(__IMXRT1052__) || defined(__IMXRT1062__)
// PJRC Teensy 4.x


#elif defined(ESP32) && (CONFIG_IDF_TARGET_ESP32S3)
// ======== CONFIGURACIÓN PERSONALIZADA (tu hardware) ========
#define TFT_CS   10   // Chip Select
#define TFT_DC    9   // Data/Command
#define TFT_RST   8   // Reset
#define TFT_MOSI 11   // MOSI
#define TFT_SCLK 12   // SCK
#define TFT_MISO 13   // MISO (si se usa)
#define GFX_BL    7   // Retroiluminación
// ===========================================================
#endif
