# Blueprint Application: PidginTranslator

## What I'm Building

A pocket-sized translator for Nigerian languages that works offline for common phrases and uses AI (YarnGPT) for complex translations when WiFi is available.

Think of it like an old iPod, but instead of music, it plays translations. Touch the screen, pick a phrase like "How much is this?" and it speaks it in Pidgin, Yoruba, or Igbo.

## Why This Matters

I'm Nigerian, and I've watched tourists struggle in our markets because Google Translate doesn't understand "How much be this?" or "Abeg reduce am small." Even between Nigerian states - someone from Lagos visiting Kano needs Hausa translations, but data is expensive and unreliable.

The problem isn't just language barriers. It's that existing solutions assume:
- You have constant internet (Nigeria has spotty coverage)
- You trust pulling out an expensive phone in a crowded market
- Generic translation AI understands Nigerian slang and context

None of that is true here.

## How It's Different

**Offline-First Design:** 5,000 pre-loaded phrases cover 90% of daily needs. No internet required for "Good morning," "Where is the bathroom?" or "That's too expensive."

**Nigerian Context:** Database includes actual Nigerian speech patterns:
- "I no fit pay that price" not "I cannot afford that"
- "How far?" not "How are you?"
- Cultural notes (when to use "Oga" vs "Sir")

**Hardware Matters:** Dedicated device means:
- No unlocking phone while juggling shopping bags
- Faster than app navigation
- Speaker loud enough for noisy markets
- Battery lasts all day

**YarnGPT Backup:** When you need something complex ("Where can I find authentic Jollof rice ingredients?"), connect to WiFi and use AI translation. Device saves the result for offline use next time.

## What's Original About This

I'm not copying an existing project. This is:
- Custom PCB design optimized for battery life and audio quality
- My own phrase database collected from real Nigerian speakers
- Original UI designed for touch screens (not repurposed phone app)
- Hybrid offline/online architecture I'm designing from scratch
- 3D-printed case form factor I'm modeling myself

The ESP32 is off-the-shelf, but how I'm using it is completely new.

## Technical Approach

**Hardware:**
- ESP32-S3 microcontroller (has WiFi + enough Flash for database)
- 3.5" touch screen (LVGL graphics library)
- I2S audio amplifier + speaker
- 18650 battery (12+ hour runtime)
- Custom PCB to shrink it down

**Software:**
- Firmware in ESP-IDF (C/C++)
- Translation database in JSON (easy to update)
- LVGL for the UI (buttons, categories, search)
- YarnGPT API client for online mode
- Audio files stored in LittleFS filesystem

**Translation System:**
```
User taps "Shopping" → "How much is this?"
├─ Offline: Play pre-recorded Yoruba audio
└─ Online: Send to YarnGPT if custom phrase
    └─ Cache result for offline use
```

## Timeline (7 Months)

### Months 1-2: Hardware Design
- Schematic design in KiCAD
- PCB layout and ordering
- Source components (ESP32, LCD, battery, etc.)
- Design 3D enclosure in Fusion 360
- 3D print prototype case

### Months 3-4: Firmware Development
- Setup ESP-IDF environment
- Get LCD working with LVGL
- Implement audio playback system
- Build phrase database loader
- Create basic UI (language selection, categories)

### Month 5: Translation Database
- Collect 5,000 common phrases
- Pay native speakers to record audio
- Organize into categories (Greetings, Shopping, Travel, etc.)
- Add cultural context notes
- Test pronunciation quality

### Month 6: YarnGPT Integration
- Get YarnGPT API access
- Build HTTP client for ESP32
- Implement caching system
- Handle offline/online switching
- Add WiFi setup screen

### Month 7: Testing & Refinement
- Field test in Lagos markets (Balogun, Computer Village)
- Test with non-tech-savvy users
- Fix UI issues discovered in real use
- Optimize battery life
- Document everything

## Budget ($500 Request)

**What I Need Money For:**

| Item | Cost | Quantity | Total |
|------|------|----------|-------|
| Custom PCB manufacturing | $15/board | 10 boards | $150 |
| ESP32-S3 modules | $12 | 10 | $120 |
| 3.5" Touch LCDs | $18 | 10 | $180 |
| Audio components (amps + speakers) | $8/set | 10 | $80 |
| Batteries + charging circuits | $12/set | 10 | $120 |
| 3D printing filament (PETG) | $25/kg | 2kg | $50 |
| Native speaker recording fees | | | $200 |
| YarnGPT API testing credits | | | $50 |
| **TOTAL** | | | **$950** |

**I'm requesting $500.** I'll cover the remaining $450 from savings and a part-time job.

**What I Already Have:**
- Computer with KiCAD and Fusion 360
- Basic electronics tools (soldering iron, multimeter)
- 3D printer access (school makerspace)
- ESP32 dev board for early testing

## Success Metrics

**By Month 7, I Will Have:**
- 1 working prototype that I can demonstrate
- 5,000 phrase database with audio recordings
- YarnGPT integration that switches smoothly between offline/online
- Field test feedback from 20+ Nigerian market vendors/shoppers
- Full documentation (schematic, code, 3D files) on GitHub
- Video demo showing real-world usage

**Long-term Vision:**
If this works, I want to open-source everything so:
- Other Nigerian students can build their own
- Database grows through community contributions
- Different form factors (keychain version, watch-size)
- Support more Nigerian languages (Efik, Edo, Tiv)

## Why I Can Do This

**What I Know:**
- ESP32 programming (built WiFi weather station last year)
- KiCAD PCB design (made custom keyboard PCB)
- 3D modeling (designed phone cases, desk organizers)
- Embedded systems (robotics club for 2 years)

**What I'm Learning:**
- LVGL graphics library (watching tutorials now)
- Audio processing on ESP32 (experimenting with I2S)
- API integration (reading YarnGPT docs)
- User testing methods (reading books on UX research)

**Risks I See:**
- Audio quality might be bad with cheap speaker → will test multiple speakers
- Battery life could be shorter than 12 hours → optimize power consumption
- Database too large for 16MB Flash → compress audio or prioritize phrases
- YarnGPT API might be slow → add loading indicator, cache aggressively

I'm not afraid to fail on technical details. I'll iterate until it works.

## The Impact

**Who This Helps:**
- Tourists visiting Nigeria (easier to haggle, ask directions, order food)
- Expats working in Nigerian cities (communicate with staff, drivers, vendors)
- Nigerians traveling between regions (Igbo speaker visiting Hausa areas)
- Elderly Nigerians who struggle with smartphone apps
- Students learning Nigerian languages

**Broader Impact:**
This shows that language technology doesn't have to be cloud-based and data-hungry. Offline-first design works for communities with unreliable internet. Other African countries (Ghana, Kenya, Tanzania) could adapt this for their languages.

## What Happens After Blueprint

**If This Works:**
- Open-source all designs on GitHub
- Write build guide for other makers
- Submit to Nigerian tech blogs (Techpoint, Technext)
- Apply to other grants (MEST, She Code Africa)
- Potentially start small business (made-to-order units)

**If It Fails:**
I'll still learn PCB design, embedded audio, UI/UX, and API integration. Plus I'll have a translation database that could become a phone app or website.

Either way, I'm building something Nigeria needs.

---

*I'm a high school student building technology for my community. This isn't about making money - it's about solving a real problem I see every day.*
