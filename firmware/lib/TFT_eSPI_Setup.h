// TFT_eSPI User Setup for PidginTranslator
// Copy this to your TFT_eSPI library folder or use platformio build_flags

#define USER_SETUP_INFO "PidginTranslator_ILI9488"

// Driver
#define ILI9488_DRIVER

// Screen dimensions
#define TFT_WIDTH  320
#define TFT_HEIGHT 480

// ESP32-S3 8-bit parallel interface pins
#define TFT_CS   3   // Chip select (can be tied to GND for single display)
#define TFT_DC   4   // Data/Command (RS pin)
#define TFT_RST  -1  // Reset (use EN pin or leave floating)

#define TFT_WR   5   // Write strobe
#define TFT_RD   6   // Read strobe

// 8-bit parallel data bus
#define TFT_D0   7
#define TFT_D1   15
#define TFT_D2   16
#define TFT_D3   17
#define TFT_D4   18
#define TFT_D5   8
#define TFT_D6   19
#define TFT_D7   20

// Fonts
#define LOAD_GLCD   // Font 1. Original Adafruit 8 pixel font needs ~1820 bytes in FLASH
#define LOAD_FONT2  // Font 2. Small 16 pixel high font, needs ~3534 bytes in FLASH
#define LOAD_FONT4  // Font 4. Medium 26 pixel high font, needs ~5848 bytes in FLASH
#define LOAD_FONT6  // Font 6. Large 48 pixel font, needs ~2666 bytes in FLASH
#define LOAD_FONT7  // Font 7. 7 segment 48 pixel font, needs ~2438 bytes in FLASH
#define LOAD_FONT8  // Font 8. Large 75 pixel font needs ~3256 bytes in FLASH
#define LOAD_GFXFF  // FreeFonts. Include access to the 48 Adafruit_GFX free fonts

#define SMOOTH_FONT // Enable anti-aliased fonts

// Color depth
#define TFT_RGB_ORDER TFT_BGR  // Colour order Blue-Green-Red
#define SPI_FREQUENCY  27000000 // Not used for parallel, but required

// PSRAM for smooth graphics
#define USE_PSRAM

// Performance
#define SUPPORT_TRANSACTIONS
