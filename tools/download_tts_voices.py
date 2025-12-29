#!/usr/bin/env python3
"""
Download and test TTS voices for Nigerian languages
Tests different TTS services to find best quality
"""

from gtts import gTTS
from pathlib import Path
import os

# Test phrases for each language
TEST_PHRASES = {
    "pcm": "How you dey? I dey fine, thank you",
    "yo": "Bawo ni? Mo wa daadaa, o se",
    "ig": "Kedu ka ị mere? Adị m mma, daalụ"
}

OUTPUT_DIR = Path(__file__).parent / "tts_tests"
OUTPUT_DIR.mkdir(exist_ok=True)


def test_gtts():
    """Test Google TTS with different configurations"""
    print("\n🔍 Testing Google TTS (gTTS)...")
    
    configs = [
        # Nigerian Pidgin (using Nigerian English)
        {
            "lang": "pcm",
            "gtts_lang": "en",
            "tld": "com.ng",
            "name": "Nigerian English accent"
        },
        # Yoruba
        {
            "lang": "yo",
            "gtts_lang": "yo",
            "tld": "com",
            "name": "Yoruba native"
        },
        # Igbo
        {
            "lang": "ig",
            "gtts_lang": "ig",
            "tld": "com",
            "name": "Igbo native"
        }
    ]
    
    for config in configs:
        lang = config["lang"]
        text = TEST_PHRASES[lang]
        
        try:
            tts = gTTS(
                text=text,
                lang=config["gtts_lang"],
                tld=config["tld"],
                slow=False
            )
            
            filename = f"test_{lang}_gtts.mp3"
            output_path = OUTPUT_DIR / filename
            tts.save(str(output_path))
            
            size_kb = output_path.stat().st_size / 1024
            print(f"  ✓ {config['name']}: {filename} ({size_kb:.1f} KB)")
            
        except Exception as e:
            print(f"  ✗ {config['name']}: {e}")


def test_accessibility():
    """Test if gTTS package is working"""
    print("\n🔧 Checking gTTS installation...")
    
    try:
        from gtts import gTTS
        print("  ✓ gTTS installed correctly")
        
        # Test basic functionality
        tts = gTTS(text="Test", lang="en")
        test_file = OUTPUT_DIR / "installation_test.mp3"
        tts.save(str(test_file))
        
        if test_file.exists():
            print(f"  ✓ Basic TTS working (created {test_file.name})")
            test_file.unlink()  # Clean up
            return True
        else:
            print("  ✗ TTS failed to create file")
            return False
            
    except ImportError:
        print("  ✗ gTTS not installed")
        print("  Install with: pip install gtts")
        return False
    except Exception as e:
        print(f"  ✗ Error: {e}")
        return False


def list_gtts_languages():
    """List all supported languages in gTTS"""
    print("\n📋 Supported gTTS languages:")
    
    try:
        from gtts.lang import tts_langs
        langs = tts_langs()
        
        # Filter for African languages
        african_codes = ['yo', 'ig', 'ha', 'sw', 'af', 'zu', 'xh']
        african_langs = {k: v for k, v in langs.items() if k in african_codes}
        
        print("\n  African languages available:")
        for code, name in african_langs.items():
            print(f"    {code}: {name}")
        
        print(f"\n  Total languages: {len(langs)}")
        
    except Exception as e:
        print(f"  Error: {e}")


def main():
    print("🎵 TTS Voice Testing Tool")
    print("=" * 50)
    
    # Check installation
    if not test_accessibility():
        print("\n❌ Please install gTTS first:")
        print("   pip install gtts")
        return
    
    # List available languages
    list_gtts_languages()
    
    # Test voices
    test_gtts()
    
    print("\n" + "=" * 50)
    print(f"✅ Test complete! Audio samples saved to:")
    print(f"   {OUTPUT_DIR.absolute()}")
    print("\nListen to the samples and choose the best quality.")


if __name__ == "__main__":
    main()
