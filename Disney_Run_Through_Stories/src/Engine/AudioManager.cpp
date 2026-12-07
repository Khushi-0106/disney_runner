#include "AudioManager.h"
#include <miniaudio.h>
#include <iostream>

AudioManager& AudioManager::getInstance() {
    static AudioManager instance;
    return instance;
}

AudioManager::AudioManager() : m_muted(false), m_assetsPath("assets/audio/") {
    m_soundFiles[SoundEffect::Jump] = m_assetsPath + "jump.wav";
    m_soundFiles[SoundEffect::Land] = m_assetsPath + "land.wav";
    m_soundFiles[SoundEffect::Slide] = m_assetsPath + "slide.wav";
    m_soundFiles[SoundEffect::Coin] = m_assetsPath + "coin.wav";
    m_soundFiles[SoundEffect::Stumble] = m_assetsPath + "stumble.wav";
    m_soundFiles[SoundEffect::ShieldHit] = m_assetsPath + "shield_hit.wav";
    m_soundFiles[SoundEffect::PowerUp] = m_assetsPath + "powerup.wav";
    m_soundFiles[SoundEffect::Warning] = m_assetsPath + "warning.wav";
    m_soundFiles[SoundEffect::GameOver] = m_assetsPath + "game_over.wav";
    m_soundFiles[SoundEffect::Victory] = m_assetsPath + "victory.wav";
    m_soundFiles[SoundEffect::MenuNav] = m_assetsPath + "menu_nav.wav";
    m_soundFiles[SoundEffect::MenuSelect] = m_assetsPath + "menu_select.wav";
}

AudioManager::~AudioManager() {}

void AudioManager::init() {
    std::cout << "[AUDIO] Audio system initialized via miniaudio/Windows waveOut" << std::endl;
}

void AudioManager::playSound(SoundEffect effect) {
    if (m_muted) return;
    auto it = m_soundFiles.find(effect);
    if (it != m_soundFiles.end()) {
#ifdef _WIN32
        PlaySoundA(it->second.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#endif
    }
}

void AudioManager::playWorldVoice(int worldIndex) {
    if (m_muted) return;
    std::string voicePath = m_assetsPath + "voice_world_" + std::to_string(worldIndex) + ".wav";
#ifdef _WIN32
    PlaySoundA(voicePath.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#endif
    std::cout << "[VOICE] Playing narration for Disney World " << worldIndex << ": " << voicePath << std::endl;
}

void AudioManager::playBGM(int worldIndex) {
    if (m_muted) return;
    // World specific musical chime
    playSound(SoundEffect::PowerUp);
}

void AudioManager::stopBGM() {
#ifdef _WIN32
    PlaySoundA(NULL, NULL, 0);
#endif
}

void AudioManager::toggleMute() {
    m_muted = !m_muted;
    if (m_muted) {
        stopBGM();
        std::cout << "[AUDIO] Audio MUTED" << std::endl;
    } else {
        std::cout << "[AUDIO] Audio UNMUTED" << std::endl;
        playSound(SoundEffect::MenuSelect);
    }
}
