# YarnGPT API Integration

This document explains how PidginTranslator integrates with YarnGPT for online translation mode.

## API Overview

**Base URL:** `https://yarngpt.ai/api`  
**Documentation:** https://yarngpt.ai/api-docs

## Authentication

Get your API key from YarnGPT dashboard and store in `firmware/src/secrets.h`:

```cpp
#ifndef SECRETS_H
#define SECRETS_H

#define YARNGPT_API_KEY "your-api-key-here"
#define WIFI_SSID "your-wifi-ssid"
#define WIFI_PASSWORD "your-wifi-password"

#endif
```

**Note:** Never commit `secrets.h` to git (already in .gitignore)

## Translation Endpoint

### Request
```http
POST /v1/translate
Content-Type: application/json
Authorization: Bearer YOUR_API_KEY

{
  "text": "How much is this?",
  "source_lang": "en",
  "target_lang": "yo",
  "context": "market_shopping"
}
```

### Response
```json
{
  "translation": "Elo ni eleyi jẹ?",
  "confidence": 0.95,
  "audio_url": "https://yarngpt.ai/tts/abc123.mp3"
}
```

## ESP32 Implementation

```cpp
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

String translateWithYarnGPT(String text, String sourceLang, String targetLang) {
    HTTPClient http;
    http.begin("https://yarngpt.ai/api/v1/translate");
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", String("Bearer ") + YARNGPT_API_KEY);
    
    StaticJsonDocument<512> requestDoc;
    requestDoc["text"] = text;
    requestDoc["source_lang"] = sourceLang;
    requestDoc["target_lang"] = targetLang;
    requestDoc["context"] = "general";
    
    String requestBody;
    serializeJson(requestDoc, requestBody);
    
    int httpCode = http.POST(requestBody);
    
    if (httpCode == 200) {
        String response = http.getString();
        StaticJsonDocument<1024> responseDoc;
        deserializeJson(responseDoc, response);
        
        String translation = responseDoc["translation"];
        String audioUrl = responseDoc["audio_url"];
        
        // Download audio file
        downloadAudio(audioUrl);
        
        // Cache translation for offline use
        cacheTranslation(text, translation, sourceLang, targetLang);
        
        http.end();
        return translation;
    }
    
    http.end();
    return "Translation failed";
}
```

## Offline Caching

When YarnGPT returns a translation, we save it locally:

```cpp
void cacheTranslation(String original, String translated, String srcLang, String tgtLang) {
    File cache = LittleFS.open("/cache/translations.json", "r+");
    
    StaticJsonDocument<4096> cacheDoc;
    deserializeJson(cacheDoc, cache);
    
    JsonObject entry = cacheDoc.createNestedObject();
    entry["original"] = original;
    entry["translated"] = translated;
    entry["src"] = srcLang;
    entry["tgt"] = tgtLang;
    entry["timestamp"] = millis();
    
    cache.close();
    
    cache = LittleFS.open("/cache/translations.json", "w");
    serializeJson(cacheDoc, cache);
    cache.close();
}
```

## Rate Limiting

YarnGPT limits:
- Free tier: 100 requests/day
- Paid tier: 10,000 requests/day

**Strategy:**
- Check cache before API call
- Show "offline mode" when quota exceeded
- Queue requests when WiFi reconnects

## Error Handling

```cpp
enum TranslationResult {
    SUCCESS,
    NO_INTERNET,
    API_QUOTA_EXCEEDED,
    INVALID_LANGUAGE,
    SERVER_ERROR
};

TranslationResult handleAPIResponse(int httpCode) {
    switch(httpCode) {
        case 200: return SUCCESS;
        case 429: return API_QUOTA_EXCEEDED;
        case 400: return INVALID_LANGUAGE;
        case -1: return NO_INTERNET;
        default: return SERVER_ERROR;
    }
}
```

## Language Codes

| Language | Code |
|----------|------|
| English | `en` |
| Nigerian Pidgin | `pcm` |
| Yoruba | `yo` |
| Igbo | `ig` |
| Hausa | `ha` |

## Testing

Use Postman or curl to test API before implementing in firmware:

```bash
curl -X POST https://yarngpt.ai/api/v1/translate \
  -H "Authorization: Bearer YOUR_KEY" \
  -H "Content-Type: application/json" \
  -d '{
    "text": "Good morning",
    "source_lang": "en",
    "target_lang": "yo"
  }'
```

## Cost Estimation

- Free tier should cover prototype testing
- Production: ~$0.002 per translation
- Budget $50 for 25,000 test translations
