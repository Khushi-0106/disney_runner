#include "GameOver.h"
#include "UIManager.h"
#include "../Engine/AudioManager.h"
#include <cmath>

GameOver::GameOver() : m_selectedIndex(0), m_animPulse(0.0f) {}

GameOver::~GameOver() {}

void GameOver::update(float dt) {
    m_animPulse += dt * 3.8f;
}

void GameOver::navigateUp() {
    if (m_selectedIndex > 0) {
        m_selectedIndex--;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
    }
}

void GameOver::navigateDown() {
    if (m_selectedIndex < 2) {
        m_selectedIndex++;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
    }
}

GameOverAction GameOver::selectCurrent() {
    AudioManager::getInstance().playSound(SoundEffect::MenuSelect);
    switch (m_selectedIndex) {
        case 0: return GameOverAction::Retry;
        case 1: return GameOverAction::ChangeWorld;
        case 2: return GameOverAction::MainMenu;
        default: return GameOverAction::None;
    }
}

GameOverAction GameOver::handleClick(double mouseX, double mouseY) {
    auto& ui = UIManager::getInstance();
    float cx = ui.getScreenWidth() * 0.5f;
    float startY = 410.0f;
    float btnW = 320.0f;
    float btnH = 50.0f;
    float btnGap = 16.0f;

    for (int i = 0; i < 3; ++i) {
        float by = startY + i * (btnH + btnGap);
        float bx = cx - btnW * 0.5f;

        if (mouseX >= bx && mouseX <= bx + btnW && mouseY >= by && mouseY <= by + btnH) {
            m_selectedIndex = i;
            return selectCurrent();
        }
    }
    return GameOverAction::None;
}

void GameOver::render(int score, int distance, int collectibles, int highScore,
                     const std::string& defeatReason, const DisneyWorldDef& world) const
{
    auto& ui = UIManager::getInstance();
    float sw = (float)ui.getScreenWidth();
    float sh = (float)ui.getScreenHeight();
    float cx = sw * 0.5f;

    // Dark red tinted vignette overlay
    ui.drawRect(0.0f, 0.0f, sw, sh, glm::vec4(0.12f, 0.03f, 0.05f, 0.90f));

    // Defeat Header Card
    float headerW = 740.0f;
    float headerH = 100.0f;
    float headerX = cx - headerW * 0.5f;
    float headerY = 55.0f;

    ui.drawCard(headerX, headerY, headerW, headerH,
                glm::vec4(0.20f, 0.05f, 0.08f, 0.95f),
                glm::vec4(0.92f, 0.25f, 0.25f, 1.0f), true);

    ui.drawText("CAUGHT IN THE STORY!", cx, headerY + 22.0f, 3.2f, glm::vec4(1.0f, 0.25f, 0.25f, 1.0f), 1);
    ui.drawText(defeatReason, cx, headerY + 68.0f, 1.8f, glm::vec4(1.0f, 0.85f, 0.85f, 1.0f), 1);

    // Run Stats Card
    float statsW = 600.0f;
    float statsH = 180.0f;
    float statsX = cx - statsW * 0.5f;
    float statsY = 185.0f;

    ui.drawCard(statsX, statsY, statsW, statsH,
                glm::vec4(0.08f, 0.10f, 0.18f, 0.95f),
                glm::vec4(0.40f, 0.50f, 0.65f, 0.80f), false);

    ui.drawText("FINAL RUN SCORE: " + std::to_string(score), cx, statsY + 30.0f, 2.4f, glm::vec4(1.0f, 0.92f, 0.35f, 1.0f), 1);
    ui.drawText("DISTANCE RUN: " + std::to_string(distance) + " METERS", cx, statsY + 75.0f, 1.8f, glm::vec4(0.85f, 0.90f, 0.98f, 1.0f), 1);
    ui.drawText(world.collectible + "S COLLECTED: " + std::to_string(collectibles), cx, statsY + 110.0f, 1.8f, glm::vec4(0.95f, 0.80f, 0.35f, 1.0f), 1);

    if (score >= highScore && score > 0) {
        ui.drawText("*** NEW RECORD HIGH SCORE! ***", cx, statsY + 148.0f, 1.7f, glm::vec4(0.40f, 1.0f, 0.50f, 1.0f), 1);
    } else {
        ui.drawText("WORLD RECORD HIGH SCORE: " + std::to_string(highScore), cx, statsY + 148.0f, 1.5f, glm::vec4(0.65f, 0.75f, 0.85f, 0.9f), 1);
    }

    // Action Buttons
    const char* btns[3] = { "PLAY AGAIN", "CHANGE STORY WORLD", "MAIN MENU" };
    float startY = 405.0f;
    float btnW = 340.0f;
    float btnH = 50.0f;
    float btnGap = 16.0f;

    for (int i = 0; i < 3; ++i) {
        float by = startY + i * (btnH + btnGap);
        float bx = cx - btnW * 0.5f;
        bool isSel = (m_selectedIndex == i);

        glm::vec4 bgCol = isSel ? glm::vec4(0.25f, 0.40f, 0.70f, 0.95f) : glm::vec4(0.12f, 0.15f, 0.24f, 0.85f);
        glm::vec4 borderCol = isSel ? glm::vec4(1.0f, 0.88f, 0.25f, 1.0f) : glm::vec4(0.40f, 0.50f, 0.65f, 0.80f);

        ui.drawCard(bx, by, btnW, btnH, bgCol, borderCol, isSel);
        ui.drawText(btns[i], cx, by + 16.0f, 2.0f, isSel ? glm::vec4(1.0f, 1.0f, 1.0f, 1.0f) : glm::vec4(0.85f, 0.90f, 0.95f, 1.0f), 1);
    }

    ui.drawText("[UP / DOWN / CLICK] SELECT  |  [ENTER] CONFIRM", cx, sh - 40.0f, 1.5f, glm::vec4(0.65f, 0.72f, 0.85f, 0.8f), 1);
}
