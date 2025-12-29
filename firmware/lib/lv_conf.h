/**
 * LVGL Configuration for PidginTranslator
 * This file configures LVGL v8.3 for ESP32-S3 with ILI9488 display
 */

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

// Color settings
#define LV_COLOR_DEPTH 16       // 16-bit color (RGB565)
#define LV_COLOR_16_SWAP 0      // No byte swap for ESP32

// Memory settings
#define LV_MEM_CUSTOM 0         // Use built-in memory management
#define LV_MEM_SIZE (64U * 1024U)  // 64KB for LVGL (adjust if needed)

// Display settings
#define LV_HOR_RES_MAX 480
#define LV_VER_RES_MAX 320
#define LV_DPI_DEF 130          // Dots per inch (affects default sizes)

// Buffering
#define LV_USE_REFR_DEBUG 0     // Disable refresh debug
#define LV_DISP_DEF_REFR_PERIOD 30  // Refresh every 30ms (33 FPS)

// Input device settings
#define LV_INDEV_DEF_READ_PERIOD 30  // Read touchscreen every 30ms

// Feature usage
#define LV_USE_ANIMATION 1      // Enable animations
#define LV_USE_SHADOW 1         // Enable shadows
#define LV_USE_BLEND_MODES 1    // Enable blend modes
#define LV_USE_OPA_SCALE 1      // Enable opacity scaling
#define LV_USE_IMG_TRANSFORM 1  // Enable image transformations

// Font support
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_22 1
#define LV_FONT_MONTSERRAT_24 1
#define LV_FONT_MONTSERRAT_26 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_MONTSERRAT_30 1
#define LV_FONT_MONTSERRAT_32 1

// Text settings
#define LV_TXT_ENC LV_TXT_ENC_UTF8  // UTF-8 encoding for Nigerian characters
#define LV_USE_BIDI 0               // Bi-directional text (not needed)
#define LV_USE_ARABIC_PERSIAN_CHARS 0

// Widget usage
#define LV_USE_ARC 1
#define LV_USE_BAR 1
#define LV_USE_BTN 1
#define LV_USE_BTNMATRIX 1
#define LV_USE_CANVAS 0
#define LV_USE_CHECKBOX 1
#define LV_USE_DROPDOWN 1
#define LV_USE_IMG 1
#define LV_USE_LABEL 1
#define LV_USE_LINE 1
#define LV_USE_ROLLER 1
#define LV_USE_SLIDER 1
#define LV_USE_SWITCH 1
#define LV_USE_TEXTAREA 1
#define LV_USE_TABLE 1
#define LV_USE_KEYBOARD 1   // Virtual keyboard for custom input

// Extra widgets
#define LV_USE_ANIMIMG 0
#define LV_USE_CALENDAR 0
#define LV_USE_CHART 0
#define LV_USE_COLORWHEEL 0
#define LV_USE_IMGBTN 1     // Image buttons
#define LV_USE_LED 1        // LED indicator
#define LV_USE_LIST 1       // List widget for phrase browsing
#define LV_USE_MENU 1       // Menu for categories
#define LV_USE_METER 0
#define LV_USE_MSGBOX 1     // Message boxes for errors
#define LV_USE_SPAN 0
#define LV_USE_SPINBOX 0
#define LV_USE_SPINNER 1    // Loading spinner for API calls
#define LV_USE_TABVIEW 1    // Tab view for language selection
#define LV_USE_TILEVIEW 0
#define LV_USE_WIN 0

// Themes
#define LV_USE_THEME_DEFAULT 1
#define LV_USE_THEME_BASIC 1
#define LV_THEME_DEFAULT_DARK 0  // Light theme by default

// Layouts
#define LV_USE_FLEX 1       // Flexbox layout
#define LV_USE_GRID 1       // Grid layout

// Logging
#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1     // Use printf for logging

// Performance
#define LV_USE_PERF_MONITOR 0  // Disable in production
#define LV_USE_MEM_MONITOR 0   // Disable in production
#define LV_USE_REFR_DEBUG 0

// GPU acceleration (not available on ESP32)
#define LV_USE_GPU_STM32_DMA2D 0
#define LV_USE_GPU_NXP_PXP 0
#define LV_USE_GPU_NXP_VG_LITE 0
#define LV_USE_GPU_SDL 0

// File system (for loading images from LittleFS)
#define LV_USE_FS_STDIO 0
#define LV_USE_FS_POSIX 0
#define LV_USE_FS_WIN32 0
#define LV_USE_FS_FATFS 1   // Use FatFS (compatible with LittleFS)

// API
#define LV_USE_API_EXTENSION_V6 0
#define LV_USE_API_EXTENSION_V7 0

// Others
#define LV_USE_SNAPSHOT 0
#define LV_USE_MONKEY 0     // Random testing

// Asserts and debug
#define LV_ASSERT_HANDLER_INCLUDE <stdint.h>
#define LV_ASSERT_HANDLER while(1);

// Tick interface
#define LV_TICK_CUSTOM 1
#define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())

#endif // LV_CONF_H
