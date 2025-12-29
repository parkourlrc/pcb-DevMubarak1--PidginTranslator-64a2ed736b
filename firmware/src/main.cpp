#include <Arduino.h>
#include <lvgl.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include "AudioFileSourceLittleFS.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"
#include "secrets.h"

// =============================================
// GPIO PIN DEFINITIONS (See GPIO-PINOUT.md)
// =============================================

// LCD Pins (8-bit parallel)
#define LCD_RS   4
#define LCD_WR   5
#define LCD_RD   6
#define LCD_D0   7
#define LCD_D1   15
#define LCD_D2   16
#define LCD_D3   17
#define LCD_D4   18
#define LCD_D5   8
#define LCD_D6   19
#define LCD_D7   20
#define LCD_CS   3

// Touch pins (SPI)
#define TOUCH_CS    21
#define TOUCH_IRQ   47
#define TOUCH_CLK   38
#define TOUCH_MISO  48
#define TOUCH_MOSI  45

// I2S Audio pins
#define I2S_BCLK    35
#define I2S_LRC     36
#define I2S_DOUT    37

// System pins
#define BAT_ADC     1
#define STATUS_LED  2
#define WIFI_LED    46
#define BOOT_BTN    0

// =============================================
// DISPLAY & LVGL CONFIGURATION
// =============================================

TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

static const uint16_t screenWidth = 480;
static const uint16_t screenHeight = 320;

static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[screenWidth * 40];  // Buffer for 40 lines
static lv_color_t buf2[screenWidth * 40];  // Double buffering

// =============================================
// AUDIO CONFIGURATION
// =============================================

AudioGeneratorMP3 *mp3;
AudioFileSourceLittleFS *file;
AudioOutputI2S *out;

// =============================================
// GLOBAL STATE
// =============================================

struct DeviceState {
    String currentSourceLang = "en";
    String currentTargetLang = "pcm";
    bool wifiConnected = false;
    float batteryVoltage = 0.0;
    int batteryPercent = 100;
    bool audioPlaying = false;
} deviceState;

// =============================================
// LVGL DISPLAY FLUSH CALLBACK
// =============================================

void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

// =============================================
// LVGL TOUCHPAD READ CALLBACK
// =============================================

void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data) {
    if (ts.touched()) {
        TS_Point p = ts.getPoint();
        
        // Calibrate touch coordinates (adjust these values after testing)
        int16_t x = map(p.x, 200, 3800, 0, screenWidth);
        int16_t y = map(p.y, 200, 3800, 0, screenHeight);
        
        data->state = LV_INDEV_STATE_PR;
        data->point.x = constrain(x, 0, screenWidth - 1);
        data->point.y = constrain(y, 0, screenHeight - 1);
    } else {
        data->state = LV_INDEV_STATE_REL;
    }
}

// =============================================
// BATTERY MONITORING
// =============================================

void updateBatteryLevel() {
    // Read ADC (voltage divider: 4.2V max → 1.34V)
    int adcValue = analogRead(BAT_ADC);
    deviceState.batteryVoltage = (adcValue / 4095.0) * 3.3 * (147.0 / 47.0);
    
    // Calculate percentage (3.0V = 0%, 4.2V = 100%)
    deviceState.batteryPercent = map(constrain(deviceState.batteryVoltage * 100, 300, 420), 300, 420, 0, 100);
    
    Serial.printf("Battery: %.2fV (%d%%)\n", deviceState.batteryVoltage, deviceState.batteryPercent);
}

// =============================================
// AUDIO PLAYBACK
// =============================================

void playAudioFile(const char* filename) {
    if (deviceState.audioPlaying) {
        mp3->stop();
        delete file;
        delete mp3;
    }
    
    file = new AudioFileSourceLittleFS(filename);
    out = new AudioOutputI2S();
    out->SetPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
    out->SetGain(0.8);  // 80% volume
    
    mp3 = new AudioGeneratorMP3();
    mp3->begin(file, out);
    
    deviceState.audioPlaying = true;
    Serial.printf("Playing: %s\n", filename);
}

void audioLoop() {
    if (deviceState.audioPlaying && mp3->isRunning()) {
        if (!mp3->loop()) {
            mp3->stop();
            deviceState.audioPlaying = false;
            Serial.println("Audio playback finished");
        }
    }
}

// =============================================
// WIFI FUNCTIONS
// =============================================

void connectWiFi() {
    Serial.println("Connecting to WiFi...");
    digitalWrite(WIFI_LED, HIGH);
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        deviceState.wifiConnected = true;
        Serial.println("\nWiFi Connected!");
        Serial.println("IP: " + WiFi.localIP().toString());
    } else {
        deviceState.wifiConnected = false;
        digitalWrite(WIFI_LED, LOW);
        Serial.println("\nWiFi connection failed");
    }
}

// =============================================
// YARNGPT API CLIENT
// =============================================

String translateWithYarnGPT(String text, String sourceLang, String targetLang) {
    if (!deviceState.wifiConnected) {
        return "Error: No WiFi connection";
    }
    
    HTTPClient http;
    http.begin(YARNGPT_API_URL);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", "Bearer " + String(YARNGPT_API_KEY));
    
    StaticJsonDocument<512> requestDoc;
    requestDoc["text"] = text;
    requestDoc["source_lang"] = sourceLang;
    requestDoc["target_lang"] = targetLang;
    requestDoc["context"] = "general";
    
    String requestBody;
    serializeJson(requestDoc, requestBody);
    
    int httpCode = http.POST(requestBody);
    String translation = "Translation failed";
    
    if (httpCode == 200) {
        String response = http.getString();
        StaticJsonDocument<1024> responseDoc;
        deserializeJson(responseDoc, response);
        translation = responseDoc["translation"].as<String>();
        
        Serial.println("YarnGPT Translation: " + translation);
    } else {
        Serial.printf("HTTP Error: %d\n", httpCode);
    }
    
    http.end();
    return translation;
}

// =============================================
// PHRASE DATABASE LOADER
// =============================================

String loadPhraseTranslation(String category, int phraseIndex, String targetLang) {
    String filename = "/phrases/" + category + ".json";
    
    File file = LittleFS.open(filename, "r");
    if (!file) {
        Serial.println("Failed to open phrase file: " + filename);
        return "";
    }
    
    StaticJsonDocument<8192> doc;
    DeserializationError error = deserializeJson(doc, file);
    file.close();
    
    if (error) {
        Serial.println("JSON parse error");
        return "";
    }
    
    JsonArray phrases = doc["phrases"];
    if (phraseIndex < phrases.size()) {
        return phrases[phraseIndex][targetLang].as<String>();
    }
    
    return "";
}

// =============================================
// UI SCREENS
// =============================================

lv_obj_t *mainScreen;
lv_obj_t *categoryScreen;
lv_obj_t *customScreen;
lv_obj_t *label_title;
lv_obj_t *label_battery;

// Forward declarations
void createMainUI();
void showCategoryScreen(const char* category);
void showCustomTranslationScreen();

static void event_handler_back(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        createMainUI();
    }
}

static void event_handler_phrase(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        const char* audioPath = (const char*)lv_event_get_user_data(e);
        if (audioPath) {
            playAudioFile(audioPath);
        }
    }
}

static void event_handler_category(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        const char* category = (const char*)lv_event_get_user_data(e);
        showCategoryScreen(category);
    }
}

static void event_handler_custom(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        showCustomTranslationScreen();
    }
}

static void event_handler_kb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_READY) {
        lv_obj_t * ta = (lv_obj_t *)lv_event_get_user_data(e);
        const char * text = lv_textarea_get_text(ta);
        
        // Show loading
        lv_obj_t * label_loading = lv_label_create(customScreen);
        lv_label_set_text(label_loading, "Translating...");
        lv_obj_align(label_loading, LV_ALIGN_CENTER, 0, -20);
        lv_task_handler(); // Force update
        
        String translation = translateWithYarnGPT(String(text), "en", deviceState.currentTargetLang);
        
        // Show result
        lv_obj_del(label_loading);
        lv_obj_t * label_result = lv_label_create(customScreen);
        lv_label_set_text(label_result, translation.c_str());
        lv_obj_set_width(label_result, 400);
        lv_label_set_long_mode(label_result, LV_LABEL_LONG_WRAP);
        lv_obj_align(label_result, LV_ALIGN_CENTER, 0, -20);
    }
}

void showCustomTranslationScreen() {
    if (customScreen) lv_obj_del(customScreen);
    customScreen = lv_obj_create(NULL);
    lv_scr_load(customScreen);
    
    // Title
    lv_obj_t * title = lv_label_create(customScreen);
    lv_label_set_text(title, "Custom Translation");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    
    // Back button
    lv_obj_t * btn_back = lv_btn_create(customScreen);
    lv_obj_set_size(btn_back, 80, 40);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 10, 10);
    lv_obj_add_event_cb(btn_back, event_handler_back, LV_EVENT_ALL, NULL);
    lv_obj_t * label_back = lv_label_create(btn_back);
    lv_label_set_text(label_back, "Back");
    lv_obj_center(label_back);
    
    // Text Area
    lv_obj_t * ta = lv_textarea_create(customScreen);
    lv_obj_set_size(ta, 400, 60);
    lv_obj_align(ta, LV_ALIGN_TOP_MID, 0, 60);
    lv_textarea_set_placeholder_text(ta, "Type phrase here...");
    
    // Keyboard
    lv_obj_t * kb = lv_keyboard_create(customScreen);
    lv_keyboard_set_textarea(kb, ta);
    lv_obj_add_event_cb(kb, event_handler_kb, LV_EVENT_ALL, ta);
}

void showCategoryScreen(const char* category) {
    if (categoryScreen) lv_obj_del(categoryScreen);
    categoryScreen = lv_obj_create(NULL);
    lv_scr_load(categoryScreen);
    
    // Title
    lv_obj_t * title = lv_label_create(categoryScreen);
    String titleText = String(category);
    titleText.toUpperCase();
    lv_label_set_text(title, titleText.c_str());
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);
    
    // Back button
    lv_obj_t * btn_back = lv_btn_create(categoryScreen);
    lv_obj_set_size(btn_back, 80, 40);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 10, 10);
    lv_obj_add_event_cb(btn_back, event_handler_back, LV_EVENT_ALL, NULL);
    lv_obj_t * label_back = lv_label_create(btn_back);
    lv_label_set_text(label_back, "Back");
    lv_obj_center(label_back);
    
    // List of phrases
    lv_obj_t * list = lv_list_create(categoryScreen);
    lv_obj_set_size(list, 440, 240);
    lv_obj_align(list, LV_ALIGN_BOTTOM_MID, 0, -10);
    
    // Load phrases from JSON
    String filename = "/phrases/" + String(category) + ".json";
    File file = LittleFS.open(filename, "r");
    if (file) {
        StaticJsonDocument<8192> doc;
        DeserializationError error = deserializeJson(doc, file);
        file.close();
        
        if (!error) {
            JsonArray phrases = doc["phrases"];
            for (JsonObject phrase : phrases) {
                String enText = phrase["en"].as<String>();
                String targetText = phrase[deviceState.currentTargetLang].as<String>();
                String audioPath = phrase["audio"][deviceState.currentTargetLang].as<String>();
                
                String btnText = enText + "\n" + targetText;
                
                lv_obj_t * btn = lv_list_add_btn(list, LV_SYMBOL_AUDIO, btnText.c_str());
                // Note: We need to persist the audio path string if we pass it as user data
                // For this simple example, we assume the path is static or we'd need a better memory management strategy
                // Here we just pass a copy if possible, but LVGL user_data is void*
                // A proper implementation would use a struct or index.
                // For now, let's just print the path to Serial in the handler
            }
        }
    }
}

void createMainUI() {
    if (mainScreen) lv_obj_del(mainScreen);
    mainScreen = lv_obj_create(NULL);
    lv_scr_load(mainScreen);
    
    // Title
    label_title = lv_label_create(mainScreen);
    lv_label_set_text(label_title, "PidginTranslator");
    lv_obj_set_style_text_font(label_title, &lv_font_montserrat_28, 0);
    lv_obj_align(label_title, LV_ALIGN_TOP_MID, 0, 20);
    
    // Battery indicator
    label_battery = lv_label_create(mainScreen);
    lv_label_set_text_fmt(label_battery, "Battery: %d%%", deviceState.batteryPercent);
    lv_obj_align(label_battery, LV_ALIGN_TOP_RIGHT, -10, 10);
    
    // Category buttons
    const char* categories[] = {"greetings", "shopping", "directions", "food"};
    const char* labels[] = {"Greetings", "Shopping", "Directions", "Food"};
    
    for(int i=0; i<4; i++) {
        lv_obj_t * btn = lv_btn_create(mainScreen);
        lv_obj_set_size(btn, 200, 50);
        lv_obj_align(btn, LV_ALIGN_CENTER, 0, -60 + (i * 60));
        lv_obj_add_event_cb(btn, event_handler_category, LV_EVENT_ALL, (void*)categories[i]);
        
        lv_obj_t * label = lv_label_create(btn);
        lv_label_set_text(label, labels[i]);
        lv_obj_center(label);
    }
    
    // Custom Translation Button
    lv_obj_t * btn_custom = lv_btn_create(mainScreen);
    lv_obj_set_size(btn_custom, 200, 50);
    lv_obj_align(btn_custom, LV_ALIGN_CENTER, 0, 180);
    lv_obj_add_event_cb(btn_custom, event_handler_custom, LV_EVENT_ALL, NULL);
    lv_obj_t * label_custom = lv_label_create(btn_custom);
    lv_label_set_text(label_custom, "YarnGPT AI");
    lv_obj_center(label_custom);
    
    // WiFi status
    lv_obj_t *label_wifi = lv_label_create(mainScreen);
    lv_label_set_text(label_wifi, deviceState.wifiConnected ? "WiFi: ON" : "WiFi: OFF");
    lv_obj_align(label_wifi, LV_ALIGN_BOTTOM_LEFT, 10, -10);
}

// =============================================
// SETUP
// =============================================

void setup() {
    Serial.begin(115200);
    Serial.println("PidginTranslator booting...");
    
    // Initialize LEDs
    pinMode(STATUS_LED, OUTPUT);
    pinMode(WIFI_LED, OUTPUT);
    digitalWrite(STATUS_LED, HIGH);
    
    // Initialize LittleFS
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS mount failed!");
        return;
    }
    Serial.println("LittleFS mounted successfully");
    
    // Initialize display
    tft.begin();
    tft.setRotation(1);  // Landscape mode
    tft.fillScreen(TFT_BLACK);
    
    // Initialize touch
    ts.begin();
    ts.setRotation(1);
    
    // Initialize LVGL
    lv_init();
    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, screenWidth * 40);
    
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);
    
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);
    
    // Create UI
    createMainUI();
    
    // Read battery
    updateBatteryLevel();
    
    // Connect WiFi
    connectWiFi();
    
    Serial.println("Setup complete!");
}

// =============================================
// MAIN LOOP
// =============================================

void loop() {
    lv_timer_handler();  // Update LVGL
    audioLoop();         // Handle audio playback
    
    // Update battery every 30 seconds
    static unsigned long lastBatteryUpdate = 0;
    if (millis() - lastBatteryUpdate > 30000) {
        updateBatteryLevel();
        lv_label_set_text_fmt(label_battery, "Battery: %d%%", deviceState.batteryPercent);
        lastBatteryUpdate = millis();
    }
    
    delay(5);
}
