#ifndef HOW_TO_PLAY_H
#define HOW_TO_PLAY_H

class HowToPlay {
public:
    HowToPlay();
    ~HowToPlay();

    void update(float dt);
    void render() const;
    bool handleClick(double mouseX, double mouseY);

private:
    float m_animPulse;
};

#endif // HOW_TO_PLAY_H
