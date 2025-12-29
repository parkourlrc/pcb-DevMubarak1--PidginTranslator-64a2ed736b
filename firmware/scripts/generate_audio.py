"""
Audio Generator for PidginTranslator
Generates temporary TTS audio files for testing until native speakers record real audio
"""

import os
import json
from gtts import gTTS
from pathlib import Path

# Language mapping for gTTS
LANG_MAP = {
    'en': 'en',
    'pcm': 'en',  # Pidgin uses English TTS with different text
    'yo': 'yo',   # Yoruba (if supported)
    'ig': 'ig'    # Igbo (if supported)
}

def load_phrase_file(filepath):
    """Load phrases from JSON file"""
    with open(filepath, 'r', encoding='utf-8') as f:
        return json.load(f)

def generate_audio_for_phrase(phrase, category, output_dir):
    """Generate audio files for a single phrase"""
    phrase_id = phrase['id']
    
    for lang_code in ['pcm', 'yo', 'ig']:
        text = phrase.get(lang_code)
        if not text:
            print(f"Warning: Missing {lang_code} translation for phrase {phrase_id}")
            continue
        
        # Get audio filename from phrase data
        audio_path = phrase['audio'].get(lang_code, '')
        if not audio_path:
            print(f"Warning: Missing audio path for {lang_code} in phrase {phrase_id}")
            continue
        
        # Extract filename from path
        filename = os.path.basename(audio_path)
        output_path = output_dir / category / filename
        
        # Create directory if it doesn't exist
        output_path.parent.mkdir(parents=True, exist_ok=True)
        
        # Generate TTS
        try:
            tts_lang = LANG_MAP.get(lang_code, 'en')
            tts = gTTS(text=text, lang=tts_lang, slow=False)
            tts.save(str(output_path))
            print(f"✓ Generated: {output_path}")
        except Exception as e:
            print(f"✗ Failed to generate {output_path}: {e}")

def main():
    # Paths
    project_root = Path(__file__).parent.parent
    phrases_dir = project_root / 'assets' / 'phrases'
    audio_output_dir = project_root / 'assets' / 'audio'
    
    # Get all phrase JSON files
    phrase_files = list(phrases_dir.glob('*.json'))
    
    if not phrase_files:
        print("No phrase files found in assets/phrases/")
        return
    
    total_generated = 0
    
    for phrase_file in phrase_files:
        if phrase_file.name == 'README.md':
            continue
            
        print(f"\nProcessing {phrase_file.name}...")
        
        data = load_phrase_file(phrase_file)
        category = data.get('category', phrase_file.stem)
        phrases = data.get('phrases', [])
        
        print(f"Found {len(phrases)} phrases in category '{category}'")
        
        for phrase in phrases:
            generate_audio_for_phrase(phrase, category, audio_output_dir)
            total_generated += 3  # 3 languages per phrase
    
    print(f"\n✓ Audio generation complete!")
    print(f"Total files generated: {total_generated}")
    print(f"Output directory: {audio_output_dir}")
    print("\nNext steps:")
    print("1. Review audio quality")
    print("2. Copy audio files to firmware/data/audio/")
    print("3. Upload to ESP32 with: pio run --target uploadfs")

if __name__ == '__main__':
    try:
        main()
    except Exception as e:
        print(f"Error: {e}")
        print("\nMake sure you have installed gTTS:")
        print("  pip install gtts")
