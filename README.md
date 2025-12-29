# PidginTranslator

> Handheld translator for Nigerian languages. No internet needed for common phrases, YarnGPT for everything else.

A pocket-sized translation device built specifically for communication gaps in Nigeria. Supports English, Nigerian Pidgin, Yoruba, and Igbo with offline phrase database and online AI backup.

## The Problem

Try using Google Translate in a Nigerian market. First, you need internet (good luck). Second, it doesn't understand "How much be this?" or "I no fit pay dat price." Third, reading translations off your phone while negotiating looks sketchy.

Tourists, expats, and even Nigerians traveling between language regions need something that:
- Works offline for common phrases
- Understands Nigerian context and slang
- Fits in your pocket
- Has audio playback (not everyone can read)
- Doesn't require pulling out an expensive phone

## What This Is

A handheld device (think old-school MP3 player size) with:
- **3.5" touchscreen** - Tap to select language and phrase
- **Speaker** - Hear the translation pronounced correctly
- **Offline database** - 5,000+ common phrases work without internet
- **YarnGPT integration** - Connect to WiFi for complex translations
- **Dual mode** - Offline-first, online when needed
- **Battery lasts 12+ hours** - Full market day usage

## How It Works

### Offline Mode (Default):
1. Select source language (English/Pidgin/Yoruba/Igbo)
2. Browse categories: Greetings, Shopping, Directions, Food, etc.
3. Tap a phrase
4. Hear native speaker pronunciation
5. Show screen to person if needed

### Online Mode (WiFi available):
1. Type or speak custom phrase
2. Device connects to YarnGPT API
3. Gets translation in target language
4. Plays audio + shows text
5. Optionally saves to offline database

## Hardware

**Components:**
- ESP32-S3-WROOM-1 (16MB Flash, WiFi)
- 3.5" ILI9488 Touch LCD (480×320)
- MAX98357A I2S Audio Amplifier
- 3W 8Ω Speaker
- 18650 Li-Ion Battery (3000mAh)
- TP4056 Charging Module (USB-C)
- Custom 3D-printed enclosure

**Size:** 120mm × 75mm × 22mm (slightly bigger than a phone, thicker)
**Weight:** ~180g with battery
**Cost:** ~$60 in materials

## Software Stack

### Firmware (ESP32):
- **Platform:** ESP-IDF / Arduino
- **UI Framework:** LVGL (lightweight graphics)
- **Storage:** LittleFS for phrase database
- **Audio:** I2S playback of MP3/OGG files
- **Network:** WiFi client for YarnGPT API calls

### Translation System:
- **Offline:** Pre-loaded phrase pairs with audio files
- **Online:** YarnGPT API for custom translations
- **Database:** JSON structure with categories and context

### YarnGPT Integration:
```
API Endpoint: https://yarngpt.ai/api/v1/translate
Features Used:
- Multi-language support
- Cultural context preservation
- Natural Nigerian speech patterns
```

## Project Structure

```
PidginTranslator/
├── firmware/          # ESP32 source code
│   ├── src/          # Main application code
│   ├── lib/          # LVGL, audio libraries
│   └── data/         # Phrase database (JSON)
│
├── hardware/         # PCB and enclosure designs
│   ├── schematics/   # Circuit diagrams
│   ├── pcb/          # KiCAD files
│   └── case/         # 3D printable STL files
│
├── assets/           # Translation database
│   ├── phrases/      # JSON phrase files
│   └── audio/        # Pre-recorded pronunciations
│
└── docs/             # Documentation
    └── api-integration.md
```

## Current Status

**Phase 1: Hardware Prototype (In Progress)**
- [ ] Design schematic
- [ ] Create PCB layout
- [ ] Order components
- [ ] 3D model enclosure
- [ ] Print and assemble prototype

**Phase 2: Firmware Foundation**
- [ ] Setup ESP-IDF project
- [ ] Implement LVGL UI basics
- [ ] Test audio playback
- [ ] Build phrase browser

**Phase 3: Translation Database**
- [ ] Collect 5,000 common phrases
- [ ] Record native speaker audio
- [ ] Organize by category
- [ ] Implement search function

**Phase 4: YarnGPT Integration**
- [ ] Setup API authentication
- [ ] Build translation request handler
- [ ] Cache translated phrases
- [ ] Handle offline/online switching

**Phase 5: Field Testing**
- [ ] Test in Lagos markets
- [ ] Gather user feedback
- [ ] Refine UI based on real usage
- [ ] Optimize battery life

## Why This Will Work

**Offline-first approach:** Most common phrases (greetings, prices, directions) don't need AI. Pre-recorded audio from native speakers sounds more natural than TTS.

**YarnGPT as backup:** For complex conversations, having AI translation available when WiFi exists gives best of both worlds.

**Form factor matters:** Dedicated device is faster than unlocking phone → opening app → typing. Just pull out, tap, translate.

**Nigerian-specific:** Not a generic translator. Database includes "I no gree" (I disagree), "Oga" (boss/sir), "How far?" (What's up?) - phrases Google Translate butchers.

## Budget Breakdown

**For 1 Working Prototype:**
- ESP32-S3 development board: $12
- 3.5" Touch LCD: $18
- Audio components (amp + speaker): $8
- Battery + charging: $12
- Breadboard testing: $10
- Prototype enclosure (3D print): $5
- **Total: ~$65**

**For Blueprint Funding ($500 request):**
- Custom PCB design + manufacturing (10 units): $150
- Components bulk order (10 units): $400
- 3D printing filament: $50
- Native speaker recording fees: $200
- YarnGPT API credits (testing): $50
- Field testing (transport to markets): $100
- **Total: $950** (requesting $500, covering rest myself)

## License

MIT License - See [LICENSE](LICENSE) file

## Contact

Building this as a high school project for Hack Club Blueprint.

*Making Nigerian languages accessible, one translation at a time.*
