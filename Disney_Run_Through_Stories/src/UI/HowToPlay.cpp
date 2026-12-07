#include "HowToPlay.h"
#include "UIManager.h"
#include "../Engine/AudioManager.h"

HowToPlay::HowToPlay() : m_animPulse(0.0f) {}

HowToPlay::~HowToPlay() {}

void HowToPlay::update(float dt) {
    m_animPulse += dt;
}

bool HowToPlay::handleClick(double mouseX, double mouseY) {
    auto& ui = UIManager::getInstance();
    float cx = ui.getScreenWidth() * 0.5f;
    float btnY = 590.0f;
    float btnW = 280.0f;
    float btnH = 50.0f;
    float bx = cx - btnW * 0.5f;

    if (mouseX >= bx && mouseX <= bx + btnW && mouseY >= btnY && mouseY <= btnY + btnH) {
        AudioManager::getInstance().playSound(SoundEffect::MenuSelect);
        return true;
    }
    return false;
}

void HowToPlay::render() const {
    auto& ui = UIManager::getInstance();
    float sw = (float)ui.getScreenWidth();
    float sh = (float)ui.getScreenHeight();
    float cx = sw * 0.5f;

    ui.drawRect(0.0f, 0.0f, sw, sh, glm::vec4(0.04f, 0.06f, 0.12f, 0.94f));

    ui.drawText("HOW TO PLAY - DISNEY RUN THROUGH THE STORIES", cx, 35.0f, 2.6f, glm::vec4(1.0f, 0.90f, 0.35f, 1.0f), 1);

    // Guide Panel
    float cardW = 900.0f;
    float cardH = 480.0f;
    float cardX = cx - cardW * 0.5f;
    float cardY = 85.0f;

    ui.drawCard(cardX, cardY, cardW, cardH,
                glm::vec4(0.08f, 0.12f, 0.22f, 0.95f),
                glm::vec4(0.35f, 0.45f, 0.65f, 0.8f), false);

    float textX = cardX + 35.0f;
    float y = cardY + 30.0f;

    ui.drawText("1. CONTROLS", textX, y, 2.0f, glm::vec4(1.0f, 0.85f, 0.35f, 1.0f));
    y += 35.0f;
    ui.drawText("- A / LEFT ARROW  : SWITCH TO LEFT LANE", textX + 20.0f, y, 1.5f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- D / RIGHT ARROW : SWITCH TO RIGHT LANE", textX + 20.0f, y, 1.5f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- W / UP / SPACE  : JUMP OVER LOW HURDLES & GAPS", textX + 20.0f, y, 1.5f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- S / DOWN ARROW  : SLIDE UNDER OVERHEAD BARRIERS", textX + 20.0f, y, 1.5f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- P / ESCAPE      : PAUSE / RESUME GAMEPLAY", textX + 20.0f, y, 1.5f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- M KEY           : MUTE / UNMUTE GAME AUDIO", textX + 20.0f, y, 1.5f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));

    y += 45.0f;
    ui.drawText("2. OBSTACLE TIERS & VILLAIN PURSUIT", textX, y, 2.0f, glm::vec4(1.0f, 0.85f, 0.35f, 1.0f));
    y += 35.0f;
    ui.drawText("- CATEGORY A (HURDLES) : JUMP OVER. IMPACT CAUSES STUMBLE & VILLAIN SURGE.", textX + 20.0f, y, 1.4f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- CATEGORY B (OVERHEAD): SLIDE UNDER. IMPACT SHAKES CAMERA & BREAKS SHIELD.", textX + 20.0f, y, 1.4f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- CATEGORY C (BLOCKERS): FULL BLOCK. MUST DODGE TO ADJACENT LANE.", textX + 20.0f, y, 1.4f, glm::vec4(0.9f, 0.9f, 0.95f, 1.0f));
    y += 26.0f;
    ui.drawText("- PURSUING VILLAIN     : KEEPS CONSTANT PACE BEHIND YOU. IF THEY CLOSE TO 2.2M, YOU ARE CAUGHT!", textX + 20.0f, y, 1.4f, glm::vec4(0.95f, 0.45f, 0.45f, 1.0f));

    // Return button
    float btnY = 590.0f;
    float btnW = 280.0f;
    float btnH = 50.0f;
    float bx = cx - btnW * 0.5f;

    ui.drawCard(bx, btnY, btnW, btnH,
                glm::vec4(0.18f, 0.32f, 0.58f, 0.95f),
                glm::vec4(1.0f, 0.88f, 0.25f, 1.0f), true);
    ui.drawText("RETURN TO MENU", cx, btnY + 16.0f, 2.0f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);
}
