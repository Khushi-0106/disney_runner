#ifndef GAME_OVER_H
#define GAME_OVER_H

#include "../Worlds/World.h"
#include <string>

enum class GameOverAction {
    None,
    Retry,
    ChangeWorld,
    MainMenu
};

class GameOver {
public:
    GameOver();
    ~GameOver();

    void update(float dt);
    void render(int score, int distance, int collectibles, int highScore,
                const std::string& defeatReason, const DisneyWorldDef& world) const;

    void navigateUp();
    void navigateDown();
    GameOverAction selectCurrent();
    GameOverAction handleClick(double mouseX, double mouseY);

private:
    int m_selectedIndex;
    float m_animPulse;
};

#endif // GAME_OVER_H
