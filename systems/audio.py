"""
audio.py - Built-in Audio Engine and Procedural Sound Synthesizer.
Provides Disney-inspired musical fanfares, chimes, and gameplay sound effects
without external binary dependencies using standard library wave + winsound.
"""

import os
import sys
import math
import wave
import struct
import threading
from pathlib import Path
from typing import Optional, Dict

from config import settings


def _generate_wav(filepath: Path, duration: float, sample_rate: int = 22050, gen_fn=None) -> None:
    """Generates a 16-bit mono PCM WAV file using a sample generator function."""
    filepath.parent.mkdir(parents=True, exist_ok=True)
    if filepath.exists() and filepath.stat().st_size > 44:
        return  # Already generated

    total_samples = int(duration * sample_rate)
    with wave.open(str(filepath), 'wb') as wf:
        wf.setnchannels(1)        # Mono
        wf.setsampwidth(2)        # 16-bit
        wf.setframerate(sample_rate)

        frames = bytearray()
        for i in range(total_samples):
            t = float(i) / sample_rate
            val = gen_fn(t, duration) if gen_fn else 0.0
            val = max(-1.0, min(1.0, val))
            sample = int(val * 32767.0)
            frames.extend(struct.pack('<h', sample))

        wf.writeframes(frames)


def _ensure_default_sounds(audio_dir: Path) -> None:
    """Procedurally synthesizes Disney-like game sound effects into audio_dir."""

    # 1. Menu Navigate: Subtle friendly tick
    def gen_menu_nav(t, d):
        env = max(0.0, 1.0 - t / d) ** 2
        return math.sin(2.0 * math.pi * 587.33 * t) * 0.3 * env

    # 2. Menu Select: Bright crystal chime
    def gen_menu_select(t, d):
        env = max(0.0, 1.0 - t / d) ** 1.5
        f1 = 523.25 + (350.0 * (t / d))
        return (math.sin(2.0 * math.pi * f1 * t) * 0.4 +
                math.sin(2.0 * math.pi * f1 * 2.0 * t) * 0.2) * env

    # 3. Jump: Upward aerodynamic swoosh
    def gen_jump(t, d):
        env = math.sin(math.pi * (t / d))
        freq = 240.0 + 480.0 * (t / d) ** 1.5
        return math.sin(2.0 * math.pi * freq * t) * 0.45 * env

    # 4. Land: Soft cushion impact
    def gen_land(t, d):
        env = max(0.0, 1.0 - t / d) ** 3
        noise = (math.sin(t * 1234.5) * 43758.5453) % 1.0 - 0.5
        bass = math.sin(2.0 * math.pi * 85.0 * t) * 0.6
        return (bass + noise * 0.2) * env

    # 5. Slide: Swift ground friction sweep
    def gen_slide(t, d):
        env = math.sin(math.pi * (t / d))
        freq = 380.0 - 160.0 * (t / d)
        noise = ((math.sin(t * 3456.7) * 23421.1) % 1.0 - 0.5) * 0.25
        return (math.sin(2.0 * math.pi * freq * t) * 0.35 + noise) * env

    # 6. Lane switch: Subtle wind pan
    def gen_lane(t, d):
        env = math.sin(math.pi * (t / d))
        freq = 320.0 + 120.0 * math.sin(math.pi * t / d)
        return math.sin(2.0 * math.pi * freq * t) * 0.25 * env

    # 7. Coin Collect: Sparkling Disney magic chime (harmonic bells)
    def gen_coin(t, d):
        env = max(0.0, 1.0 - t / d) ** 1.8
        # Pentatonic chime notes (E6, G#6, B6)
        c1 = math.sin(2.0 * math.pi * 1318.51 * t) * 0.40
        c2 = math.sin(2.0 * math.pi * 1661.22 * t) * 0.30
        c3 = math.sin(2.0 * math.pi * 1975.53 * t) * 0.25
        return (c1 + c2 + c3) * env

    # 8. Power-up: Ascending triumphant magical arpeggio
    def gen_powerup(t, d):
        # Arpeggio steps: C5 -> E5 -> G5 -> C6 -> E6
        notes = [523.25, 659.25, 783.99, 1046.50, 1318.51]
        idx = min(len(notes) - 1, int((t / d) * len(notes)))
        freq = notes[idx]
        env = math.sin(math.pi * ((t % (d / len(notes))) / (d / len(notes))))
        bell = math.sin(2.0 * math.pi * freq * t) + 0.3 * math.sin(2.0 * math.pi * freq * 2.0 * t)
        return bell * 0.45 * env

    # 9. Shield Hit: Crystalline glass dispersion
    def gen_shield_hit(t, d):
        env = max(0.0, 1.0 - t / d) ** 2
        f = 1400.0 - 600.0 * (t / d)
        sparkle = math.sin(2.0 * math.pi * f * t) * 0.5 + math.sin(2.0 * math.pi * (f * 1.5) * t) * 0.3
        return sparkle * env

    # 10. Stumble: Heavy hurdle thud
    def gen_stumble(t, d):
        env = max(0.0, 1.0 - t / d) ** 2.5
        thud = math.sin(2.0 * math.pi * 110.0 * t) * 0.7
        rattle = ((math.sin(t * 892.1) * 321.4) % 1.0 - 0.5) * 0.4
        return (thud + rattle) * env

    # 11. Villain Warning Pulse: Ominous low heartbeat
    def gen_warning(t, d):
        env = math.sin(math.pi * (t / d)) ** 2
        sub = math.sin(2.0 * math.pi * 65.0 * t) * 0.8
        mid = math.sin(2.0 * math.pi * 130.0 * t) * 0.3
        return (sub + mid) * env

    # 12. Caught / Game Over: Minor dramatic descent
    def gen_game_over(t, d):
        env = max(0.0, 1.0 - (t / d))
        f = 330.0 - 180.0 * (t / d)
        return (math.sin(2.0 * math.pi * f * t) * 0.5 +
                math.sin(2.0 * math.pi * (f * 0.5) * t) * 0.4) * env

    # 13. Victory: Majestic triumphant Disney fanfare
    def gen_victory(t, d):
        notes = [523.25, 659.25, 783.99, 1046.50]  # C Major chord
        val = 0.0
        env = max(0.0, 1.0 - (t / d) * 0.7)
        for n in notes:
            val += math.sin(2.0 * math.pi * n * t) * 0.2
        return val * env

    sound_specs = [
        ("menu_nav.wav", 0.08, gen_menu_nav),
        ("menu_select.wav", 0.22, gen_menu_select),
        ("jump.wav", 0.28, gen_jump),
        ("land.wav", 0.16, gen_land),
        ("slide.wav", 0.38, gen_slide),
        ("lane.wav", 0.14, gen_lane),
        ("coin.wav", 0.30, gen_coin),
        ("powerup.wav", 0.65, gen_powerup),
        ("shield_hit.wav", 0.35, gen_shield_hit),
        ("stumble.wav", 0.30, gen_stumble),
        ("warning.wav", 0.32, gen_warning),
        ("game_over.wav", 1.20, gen_game_over),
        ("victory.wav", 1.80, gen_victory),
    ]

    for fname, duration, fn in sound_specs:
        _generate_wav(audio_dir / fname, duration=duration, gen_fn=fn)


class AudioManager:
    """
    Centralized Audio Controller supporting sound effects, volume control,
    and mute toggle with non-blocking asynchronous playback on Windows.
    """
    _instance: Optional["AudioManager"] = None

    def __init__(self, audio_dir: Optional[Path] = None):
        self.audio_dir = audio_dir or (settings.PROJECT_ROOT / "assets" / "audio")
        self.audio_dir.mkdir(parents=True, exist_ok=True)
        self.enabled = True
        self.muted = False
        self.volume: float = 0.8  # 0.0 to 1.0
        self.sounds: Dict[str, Path] = {}

        # Synthesize sound assets if missing
        try:
            _ensure_default_sounds(self.audio_dir)
            for f in self.audio_dir.glob("*.wav"):
                self.sounds[f.stem] = f
        except Exception as e:
            print(f"[AUDIO] Notice: Procedural sound initialization skipped: {e}")

    @classmethod
    def get(cls) -> "AudioManager":
        if cls._instance is None:
            cls._instance = AudioManager()
        return cls._instance

    def toggle_mute(self) -> bool:
        """Toggles audio mute state. Returns new muted boolean."""
        self.muted = not self.muted
        return self.muted

    def set_volume(self, volume: float) -> None:
        """Sets master volume between 0.0 and 1.0."""
        self.volume = max(0.0, min(1.0, float(volume)))

    def play(self, sound_name: str) -> None:
        """Plays a named sound effect asynchronously without blocking game loop."""
        if self.muted or not self.enabled or sound_name not in self.sounds:
            return

        sound_path = str(self.sounds[sound_name])

        def _play_worker():
            try:
                if sys.platform == "win32":
                    import winsound
                    # SND_ASYNC plays sound in background, SND_FILENAME specifies file
                    winsound.PlaySound(sound_path, winsound.SND_ASYNC | winsound.SND_FILENAME)
            except Exception:
                pass

        threading.Thread(target=_play_worker, daemon=True).start()

    def play_world_voice(self, world_index: int) -> None:
        """Plays the narration voice for the selected Disney World."""
        if self.muted or not self.enabled:
            return
        voice_path = self.audio_dir / f"voice_world_{world_index}.wav"
        if not voice_path.exists():
            return

        def _play_voice():
            try:
                if sys.platform == "win32":
                    import winsound
                    winsound.PlaySound(str(voice_path), winsound.SND_ASYNC | winsound.SND_FILENAME)
            except Exception:
                pass

        threading.Thread(target=_play_voice, daemon=True).start()

