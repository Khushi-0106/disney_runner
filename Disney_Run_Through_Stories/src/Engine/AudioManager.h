#ifndef AUDIO_MANAGER_H
#define AUDIO_MANAGER_H

#include <string>
#include <map>

enum class SoundEffect {
    Jump,
    Land,
    Slide,
    Coin,
    Stumble,
    ShieldHit,
    PowerUp,
    Warning,
    GameOver,
    Victory,
    MenuNav,
    MenuSelect
};

class AudioManager {
public:
    static AudioManager& getInstance();

    void init();
    void playSound(SoundEffect effect);
    void playWorldVoice(int worldIndex);
    void playBGM(int worldIndex);
    void stopBGM();
    void toggleMute();
    bool isMuted() const { return m_muted; }

private:
    AudioManager();
    ~AudioManager();

    bool m_muted;
    std::string m_assetsPath;
    std::map<SoundEffect, std::string> m_soundFiles;
};

#endif // AUDIO_MANAGER_H
