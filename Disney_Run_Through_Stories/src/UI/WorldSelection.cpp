#include "WorldSelection.h"
#include "UIManager.h"
#include "../Engine/AudioManager.h"
#include <cmath>

WorldSelection::WorldSelection()
    : m_selectedWorldIndex(0),
      m_animPulse(0.0f),
      m_startBtnHovered(false),
      m_backBtnHovered(false)
{
}

WorldSelection::~WorldSelection() {}

void WorldSelection::init(const std::vector<DisneyWorldDef>& worlds) {
    m_worlds = worlds;
    m_selectedWorldIndex = 0;
}

void WorldSelection::update(float dt) {
    m_animPulse += dt * 4.0f;
}

void WorldSelection::navigateLeft() {
    int col = m_selectedWorldIndex % 4;
    if (col > 0) {
        m_selectedWorldIndex--;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
        AudioManager::getInstance().playWorldVoice(m_selectedWorldIndex);
    }
}

void WorldSelection::navigateRight() {
    int col = m_selectedWorldIndex % 4;
    if (col < 3 && m_selectedWorldIndex + 1 < (int)m_worlds.size()) {
        m_selectedWorldIndex++;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
        AudioManager::getInstance().playWorldVoice(m_selectedWorldIndex);
    }
}

void WorldSelection::navigateUp() {
    int row = m_selectedWorldIndex / 4;
    if (row > 0) {
        m_selectedWorldIndex -= 4;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
        AudioManager::getInstance().playWorldVoice(m_selectedWorldIndex);
    }
}

void WorldSelection::navigateDown() {
    int row = m_selectedWorldIndex / 4;
    if (row < 1 && m_selectedWorldIndex + 4 < (int)m_worlds.size()) {
        m_selectedWorldIndex += 4;
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
        AudioManager::getInstance().playWorldVoice(m_selectedWorldIndex);
    }
}

WorldSelectionAction WorldSelection::selectCurrent() {
    AudioManager::getInstance().playSound(SoundEffect::MenuSelect);
    return WorldSelectionAction::StartGame;
}

WorldSelectionAction WorldSelection::handleClick(double mouseX, double mouseY) {
    // 1. Check 4x2 World Cards
    float startX = 60.0f;
    float startY = 110.0f;
    float cardW = 275.0f;
    float cardH = 210.0f;
    float gapX = 20.0f;
    float gapY = 20.0f;

    for (size_t i = 0; i < m_worlds.size() && i < 8; ++i) {
        int col = (int)i % 4;
        int row = (int)i / 4;

        float cx = startX + col * (cardW + gapX);
        float cy = startY + row * (cardH + gapY);

        if (mouseX >= cx && mouseX <= cx + cardW && mouseY >= cy && mouseY <= cy + cardH) {
            m_selectedWorldIndex = static_cast<int>(i);
            AudioManager::getInstance().playSound(SoundEffect::MenuNav);
            AudioManager::getInstance().playWorldVoice(m_selectedWorldIndex);
            return WorldSelectionAction::None;
        }
    }

    // 2. Check "START ADVENTURE" Button
    float btnY = 580.0f;
    float startBtnX = 360.0f;
    float startBtnW = 260.0f;
    float btnH = 50.0f;

    if (mouseX >= startBtnX && mouseX <= startBtnX + startBtnW && mouseY >= btnY && mouseY <= btnY + btnH) {
        return selectCurrent();
    }

    // 3. Check "BACK" Button
    float backBtnX = 660.0f;
    float backBtnW = 260.0f;

    if (mouseX >= backBtnX && mouseX <= backBtnX + backBtnW && mouseY >= btnY && mouseY <= btnY + btnH) {
        AudioManager::getInstance().playSound(SoundEffect::MenuNav);
        return WorldSelectionAction::Back;
    }

    return WorldSelectionAction::None;
}

void WorldSelection::render() const {
    auto& ui = UIManager::getInstance();
    float sw = (float)ui.getScreenWidth();
    float sh = (float)ui.getScreenHeight();
    float cx = sw * 0.5f;

    // Dark backdrop overlay
    ui.drawRect(0.0f, 0.0f, sw, sh, glm::vec4(0.03f, 0.05f, 0.10f, 0.94f));

    // Screen Title
    ui.drawText("SELECT YOUR DISNEY STORY WORLD", cx, 35.0f, 2.8f, glm::vec4(1.0f, 0.90f, 0.35f, 1.0f), 1);
    ui.drawText("CHOOSE A HERO AND RUN THROUGH THEIR TALE WHILE ESCAPING THEIR VILLAIN",
                cx, 75.0f, 1.6f, glm::vec4(0.70f, 0.82f, 0.95f, 0.90f), 1);

    // 4 Columns x 2 Rows Grid
    float startX = 60.0f;
    float startY = 110.0f;
    float cardW = 275.0f;
    float cardH = 210.0f;
    float gapX = 20.0f;
    float gapY = 20.0f;

    for (size_t i = 0; i < m_worlds.size() && i < 8; ++i) {
        const auto& w = m_worlds[i];
        int col = (int)i % 4;
        int row = (int)i / 4;

        float x = startX + col * (cardW + gapX);
        float y = startY + row * (cardH + gapY);

        bool isSelected = (m_selectedWorldIndex == (int)i);

        glm::vec4 bg = isSelected ? glm::vec4(0.12f, 0.22f, 0.42f, 0.95f) : glm::vec4(0.08f, 0.11f, 0.18f, 0.85f);
        glm::vec4 border = isSelected ? glm::vec4(1.0f, 0.88f, 0.25f, 1.0f) : glm::vec4(0.35f, 0.45f, 0.60f, 0.60f);

        ui.drawCard(x, y, cardW, cardH, bg, border, isSelected);

        // Header badge
        float badgeH = 32.0f;
        ui.drawRect(x + 2.0f, y + 2.0f, cardW - 4.0f, badgeH, glm::vec4(0.15f, 0.22f, 0.35f, 0.9f));
        ui.drawText(w.hero, x + cardW * 0.5f, y + 10.0f, 1.8f, isSelected ? glm::vec4(1.0f, 0.95f, 0.4f, 1.0f) : glm::vec4(0.9f, 0.9f, 0.95f, 1.0f), 1);

        // World details
        ui.drawText("VILLAIN: " + w.villain, x + 12.0f, y + 48.0f, 1.4f, glm::vec4(0.95f, 0.45f, 0.45f, 1.0f));
        ui.drawText("COLLECT: " + w.collectible, x + 12.0f, y + 78.0f, 1.4f, glm::vec4(0.95f, 0.85f, 0.35f, 1.0f));
        ui.drawText("POWER: " + w.ability, x + 12.0f, y + 108.0f, 1.3f, glm::vec4(0.45f, 0.85f, 1.0f, 1.0f));

        // Short World summary line
        ui.drawText(w.title, x + 12.0f, y + 145.0f, 1.3f, glm::vec4(0.75f, 0.82f, 0.92f, 0.9f));

        if (isSelected) {
            ui.drawRect(x + 10.0f, y + cardH - 26.0f, cardW - 20.0f, 18.0f, glm::vec4(0.85f, 0.72f, 0.15f, 0.8f));
            ui.drawText(">>> SELECTED <<<", x + cardW * 0.5f, y + cardH - 23.0f, 1.3f, glm::vec4(0.05f, 0.05f, 0.1f, 1.0f), 1);
        }
    }

    // Active World Story Lore & Briefing Banner
    if (m_selectedWorldIndex >= 0 && m_selectedWorldIndex < (int)m_worlds.size()) {
        const auto& sel = m_worlds[m_selectedWorldIndex];
        float briefW = 1140.0f;
        float briefH = 36.0f;
        float briefX = (sw - briefW) * 0.5f;
        float briefY = 534.0f;
        ui.drawRect(briefX, briefY, briefW, briefH, glm::vec4(0.06f, 0.12f, 0.24f, 0.92f));
        std::string briefText = "STORY MISSION: " + sel.storyObjective;
        ui.drawText(briefText, cx, briefY + 11.0f, 1.4f, glm::vec4(1.0f, 0.92f, 0.45f, 1.0f), 1);
    }

    // Bottom Action Buttons
    float btnY = 582.0f;
    float btnH = 50.0f;

    // "START ADVENTURE" Button
    float startBtnX = 360.0f;
    float startBtnW = 260.0f;
    ui.drawCard(startBtnX, btnY, startBtnW, btnH,
                glm::vec4(0.18f, 0.48f, 0.25f, 0.95f),
                glm::vec4(0.45f, 0.95f, 0.50f, 1.0f), true);
    ui.drawText("START ADVENTURE", startBtnX + startBtnW * 0.5f, btnY + 16.0f, 2.0f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);

    // "BACK TO MAIN MENU" Button
    float backBtnX = 660.0f;
    float backBtnW = 260.0f;
    ui.drawCard(backBtnX, btnY, backBtnW, btnH,
                glm::vec4(0.20f, 0.22f, 0.30f, 0.90f),
                glm::vec4(0.55f, 0.60f, 0.75f, 0.90f), false);
    ui.drawText("BACK TO MAIN MENU", backBtnX + backBtnW * 0.5f, btnY + 16.0f, 1.9f, glm::vec4(0.85f, 0.90f, 0.95f, 1.0f), 1);

    // Navigation guide footer
    ui.drawText("[ARROW KEYS / CLICK] SELECT WORLD  |  [ENTER] START  |  [ESC] BACK",
                cx, sh - 35.0f, 1.5f, glm::vec4(0.65f, 0.75f, 0.88f, 0.8f), 1);
}
