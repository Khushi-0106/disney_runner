#include "MainMenu.h"
#include "UIManager.h"
#include "../Engine/AudioManager.h"
#include <cmath>

MainMenu::MainMenu()
    : m_selectedIndex(0), m_animPulse(0.0f)
{
    m_buttons = { "PLAY GAME", "HOW TO PLAY", "SETTINGS", "EXIT" };
}

MainMenu::~MainMenu() {}

void MainMenu::update(float dt) {
    m_animPulse += dt * 3.5f;
}

void MainMenu::navigateUp() {
    if (m_selectedIndex > 0) {
        m_selectedIndex--;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
    }
}

void MainMenu::navigateDown() {
    if (m_selectedIndex < (int)m_buttons.size() - 1) {
        m_selectedIndex++;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
    }
}

MainMenuAction MainMenu::selectCurrent() {
    AudioManager::getInstance().playSound(SoundEffect::MenuSelect);
    switch (m_selectedIndex) {
        case 0: return MainMenuAction::Play;
        case 1: return MainMenuAction::HowToPlay;
        case 2: return MainMenuAction::Settings;
        case 3: return MainMenuAction::Exit;
        default: return MainMenuAction::None;
    }
}

MainMenuAction MainMenu::handleClick(double mouseX, double mouseY) {
    auto& ui = UIManager::getInstance();
    float cx = ui.getScreenWidth() * 0.5f;
    float startY = 320.0f;
    float btnW = 320.0f;
    float btnH = 55.0f;
    float btnGap = 20.0f;

    for (size_t i = 0; i < m_buttons.size(); ++i) {
        float by = startY + i * (btnH + btnGap);
        float bx = cx - btnW * 0.5f;

        if (mouseX >= bx && mouseX <= bx + btnW && mouseY >= by && mouseY <= by + btnH) {
            m_selectedIndex = static_cast<int>(i);
            return selectCurrent();
        }
    }
    return MainMenuAction::None;
}

void MainMenu::render() const {
    auto& ui = UIManager::getInstance();
    float sw = (float)ui.getScreenWidth();
    float sh = (float)ui.getScreenHeight();
    float cx = sw * 0.5f;

    // Dark fantasy magical backdrop overlay
    ui.drawRect(0.0f, 0.0f, sw, sh, glm::vec4(0.04f, 0.06f, 0.12f, 0.88f));

    // Title Banner with Golden Frame
    float titleW = 820.0f;
    float titleH = 110.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = 80.0f;

    ui.drawCard(titleX, titleY, titleW, titleH,
                glm::vec4(0.08f, 0.12f, 0.22f, 0.95f),
                glm::vec4(0.92f, 0.78f, 0.25f, 1.0f), true);

    ui.drawText("DISNEY: RUN THROUGH THE STORIES", cx, titleY + 30.0f, 3.2f, glm::vec4(1.0f, 0.92f, 0.40f, 1.0f), 1);
    ui.drawText("AN ENDLESS 3D ADVENTURE ACROSS EIGHT MAGICAL WORLDS", cx, titleY + 75.0f, 1.8f, glm::vec4(0.75f, 0.88f, 1.0f, 1.0f), 1);

    // Interactive Navigation Buttons
    float startY = 300.0f;
    float btnW = 340.0f;
    float btnH = 55.0f;
    float btnGap = 20.0f;

    for (size_t i = 0; i < m_buttons.size(); ++i) {
        float by = startY + i * (btnH + btnGap);
        float bx = cx - btnW * 0.5f;
        bool isSelected = (m_selectedIndex == (int)i);

        glm::vec4 bgCol = isSelected ? glm::vec4(0.18f, 0.32f, 0.58f, 0.95f) : glm::vec4(0.10f, 0.14f, 0.22f, 0.85f);
        glm::vec4 borderCol = isSelected ? glm::vec4(1.0f, 0.88f, 0.25f, 1.0f) : glm::vec4(0.40f, 0.50f, 0.65f, 0.80f);
        glm::vec4 textCol = isSelected ? glm::vec4(1.0f, 1.0f, 1.0f, 1.0f) : glm::vec4(0.78f, 0.85f, 0.95f, 1.0f);

        ui.drawCard(bx, by, btnW, btnH, bgCol, borderCol, isSelected);
        ui.drawText(m_buttons[i], cx, by + 18.0f, 2.2f, textCol, 1);
    }

    // Controls hint footer
    ui.drawText("[UP / DOWN / CLICK] NAVIGATE  |  [ENTER / SPACE] SELECT  |  [ESC] QUIT",
                cx, sh - 45.0f, 1.6f, glm::vec4(0.65f, 0.72f, 0.85f, 0.80f), 1);
}
