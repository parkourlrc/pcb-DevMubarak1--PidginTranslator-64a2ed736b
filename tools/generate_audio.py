#!/usr/bin/env python3
"""
Audio Generation Script for PidginTranslator
Generates audio files from phrase database using Google TTS and ElevenLabs
"""

import json
import os
from pathlib import Path
from gtts import gTTS
import requests
from typing import Dict, List
import time

# Configuration
ASSETS_DIR = Path(__file__).parent.parent / "assets"
PHRASES_DIR = ASSETS_DIR / "phrases"
AUDIO_DIR = ASSETS_DIR / "audio"

# ElevenLabs API (for better quality - optional)
ELEVENLABS_API_KEY = os.getenv("ELEVENLABS_API_KEY", "")
ELEVENLABS_API_URL = "https://api.elevenlabs.io/v1/text-to-speech"

# Voice IDs for different languages (customize these)
# Note: gTTS doesn't support Yoruba/Igbo directly, using alternatives
VOICE_CONFIG = {
    "pcm": {
        "service": "gtts",
        "lang": "en",
        "tld": "com.ng",  # Nigerian English accent
    },
    "yo": {
        "service": "gtts",
        "lang": "en",  # Use English for now (Yoruba not supported)
        "tld": "com.ng",
        "note": "Using Nigerian English - native recording recommended"
    },
    "ig": {
        "service": "gtts", 
        "lang": "en",  # Use English for now (Igbo not supported)
        "tld": "com.ng",
        "note": "Using Nigerian English - native recording recommended"
    }
}


def generate_with_gtts(text: str, language: str, output_path: Path):
    """Generate audio using Google Text-to-Speech"""
    try:
        config = VOICE_CONFIG.get(language, {"lang": "en"})
        
        tts = gTTS(
            text=text,
            lang=config.get("lang", "en"),
            tld=config.get("tld", "com"),
            slow=False
        )
        
        tts.save(str(output_path))
        print(f"✓ Generated: {output_path.name}")
        return True
        
    except Exception as e:
        print(f"✗ Failed {output_path.name}: {e}")
        return False


def generate_with_elevenlabs(text: str, voice_id: str, output_path: Path):
    """Generate audio using ElevenLabs (premium quality)"""
    if not ELEVENLABS_API_KEY:
        return False
        
    try:
        headers = {
            "Accept": "audio/mpeg",
            "Content-Type": "application/json",
            "xi-api-key": ELEVENLABS_API_KEY
        }
        
        data = {
            "text": text,
            "model_id": "eleven_monolingual_v1",
            "voice_settings": {
                "stability": 0.5,
                "similarity_boost": 0.75
            }
        }
        
        response = requests.post(
            f"{ELEVENLABS_API_URL}/{voice_id}",
            json=data,
            headers=headers
        )
        
        if response.status_code == 200:
            with open(output_path, 'wb') as f:
                f.write(response.content)
            print(f"✓ Generated (ElevenLabs): {output_path.name}")
            return True
        else:
            print(f"✗ ElevenLabs error: {response.status_code}")
            return False
            
    except Exception as e:
        print(f"✗ ElevenLabs failed: {e}")
        return False


def process_phrase_file(phrase_file: Path):
    """Process a single phrase JSON file and generate audio"""
    print(f"\n📂 Processing: {phrase_file.name}")
    
    with open(phrase_file, 'r', encoding='utf-8') as f:
        data = json.load(f)
    
    category = data.get("category", "unknown")
    phrases = data.get("phrases", [])
    
    # Create category audio directory
    category_audio_dir = AUDIO_DIR / category
    category_audio_dir.mkdir(parents=True, exist_ok=True)
    
    stats = {"total": 0, "success": 0, "failed": 0, "skipped": 0}
    
    for phrase in phrases:
        phrase_id = phrase.get("id")
        
        # Generate audio for each language
        for lang in ["pcm", "yo", "ig"]:
            stats["total"] += 1
            
            text = phrase.get(lang, "")
            if not text:
                stats["skipped"] += 1
                continue
            
            # Get audio filename from phrase data
            audio_info = phrase.get("audio", {})
            audio_path_str = audio_info.get(lang, "")
            
            if not audio_path_str:
                stats["skipped"] += 1
                continue
            
            # Convert to actual file path
            audio_filename = Path(audio_path_str).name
            output_path = category_audio_dir / audio_filename
            
            # Skip if file already exists
            if output_path.exists():
                stats["skipped"] += 1
                print(f"⊘ Skipped (exists): {output_path.name}")
                continue
            
            # Generate audio
            success = generate_with_gtts(text, lang, output_path)
            
            if success:
                stats["success"] += 1
            else:
                stats["failed"] += 1
            
            # Rate limiting
            time.sleep(0.5)
    
    print(f"\n📊 Stats for {category}:")
    print(f"   Total: {stats['total']}")
    print(f"   ✓ Generated: {stats['success']}")
    print(f"   ✗ Failed: {stats['failed']}")
    print(f"   ⊘ Skipped: {stats['skipped']}")
    
    return stats


def main():
    """Main function to generate all audio files"""
    print("🎵 PidginTranslator Audio Generator")
    print("=" * 50)
    
    # Check if gTTS is installed
    try:
        import gtts
    except ImportError:
        print("\n❌ Error: gTTS not installed")
        print("Install with: pip install gtts")
        return
    
    # Find all phrase JSON files
    phrase_files = list(PHRASES_DIR.glob("*.json"))
    phrase_files = [f for f in phrase_files if f.name != "README.md"]
    
    if not phrase_files:
        print(f"❌ No phrase files found in {PHRASES_DIR}")
        return
    
    print(f"\nFound {len(phrase_files)} phrase files:")
    for pf in phrase_files:
        print(f"  • {pf.name}")
    
    # Process each file
    total_stats = {"total": 0, "success": 0, "failed": 0, "skipped": 0}
    
    for phrase_file in phrase_files:
        stats = process_phrase_file(phrase_file)
        for key in total_stats:
            total_stats[key] += stats[key]
    
    print("\n" + "=" * 50)
    print("📊 OVERALL STATISTICS:")
    print(f"   Total phrases: {total_stats['total']}")
    print(f"   ✓ Generated: {total_stats['success']}")
    print(f"   ✗ Failed: {total_stats['failed']}")
    print(f"   ⊘ Skipped: {total_stats['skipped']}")
    print("\n✅ Audio generation complete!")


if __name__ == "__main__":
    main()
