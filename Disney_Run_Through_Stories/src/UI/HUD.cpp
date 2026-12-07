#include "HUD.h"
#include "UIManager.h"
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <sstream>

HUD::HUD() : m_animPulse(0.0f) {}

HUD::~HUD() {}

void HUD::update(float dt) {
    m_animPulse += dt * 4.5f;
}

void HUD::render(int score, int distance, int collectibles, int multiplier, int lives,
                const Villain& villain, const DisneyWorldDef& world,
                int activePowerUpType, float activePowerUpDuration,
                const ObstacleAlert& alert,
                float storyProgress, bool isTransitioning, const std::string& transitionMsg,
                bool hasWarningBanner, const std::string& warningMsg, const glm::vec4& warningColor,
                bool isMuted, bool showDebug) const
{
    auto& ui = UIManager::getInstance();
    float sw = (float)ui.getScreenWidth();
    float sh = (float)ui.getScreenHeight();

    // 1. Top-Left: Score and Distance Stats Panel
    ui.drawCard(20.0f, 20.0f, 280.0f, 75.0f,
                glm::vec4(0.06f, 0.08f, 0.16f, 0.85f),
                glm::vec4(0.35f, 0.45f, 0.65f, 0.8f), false);

    ui.drawText("SCORE: " + std::to_string(score), 35.0f, 32.0f, 2.0f, glm::vec4(1.0f, 0.95f, 0.35f, 1.0f));
    ui.drawText("DISTANCE: " + std::to_string(distance) + " M", 35.0f, 62.0f, 1.6f, glm::vec4(0.85f, 0.90f, 0.98f, 1.0f));

    // 1b. Dedicated Heart Extra Lives Panel (Directly below Score)
    ui.drawCard(20.0f, 102.0f, 280.0f, 40.0f,
                glm::vec4(0.12f, 0.06f, 0.12f, 0.90f),
                glm::vec4(1.0f, 0.30f, 0.48f, 0.90f), false);
    ui.drawText("LIVES:", 35.0f, 115.0f, 1.5f, glm::vec4(1.0f, 0.72f, 0.82f, 1.0f));
    int shownHearts = std::min(lives, 5);
    for (int i = 0; i < shownHearts; ++i) {
        ui.drawHeartIcon(110.0f + i * 28.0f, 111.0f, 24.0f, glm::vec4(1.0f, 0.18f, 0.35f, 1.0f));
    }
    if (lives == 0) {
        ui.drawHeartIcon(110.0f, 111.0f, 24.0f, glm::vec4(0.45f, 0.22f, 0.28f, 0.75f));
        ui.drawText("0", 142.0f, 115.0f, 1.5f, glm::vec4(0.95f, 0.75f, 0.80f, 0.90f));
    } else if (lives > 5) {
        ui.drawText("+" + std::to_string(lives - 5), 252.0f, 115.0f, 1.5f, glm::vec4(1.0f, 0.45f, 0.60f, 1.0f));
    }

    if (multiplier > 1) {
        ui.drawRect(230.0f, 30.0f, 55.0f, 25.0f, glm::vec4(0.85f, 0.25f, 0.25f, 0.95f));
        ui.drawText(std::to_string(multiplier) + "X", 257.0f, 34.0f, 1.8f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);
    }

    // 2. Top-Center: Disney Story Dialogue & Movie Quote Banner
    float quoteW = 620.0f;
    float quoteH = 48.0f;
    float quoteX = (sw - quoteW) * 0.5f;
    ui.drawCard(quoteX, 15.0f, quoteW, quoteH,
                glm::vec4(0.06f, 0.08f, 0.16f, 0.90f),
                glm::vec4(0.92f, 0.78f, 0.25f, 0.9f), false);

    int quoteCycle = (int)(m_animPulse * 0.25f) % 2;
    if (quoteCycle == 0) {
        ui.drawText(world.hero + ": \"" + world.movieQuote + "\"", quoteX + quoteW * 0.5f, 28.0f, 1.4f, glm::vec4(1.0f, 0.92f, 0.45f, 1.0f), 1);
    } else {
        ui.drawText(world.villain + ": \"" + world.villainQuote + "\"", quoteX + quoteW * 0.5f, 28.0f, 1.4f, glm::vec4(0.95f, 0.45f, 0.45f, 1.0f), 1);
    }

    // 3. Top-Right: Collectibles and World Badge Panel
    ui.drawCard(sw - 300.0f, 20.0f, 280.0f, 75.0f,
                glm::vec4(0.06f, 0.08f, 0.16f, 0.85f),
                glm::vec4(0.35f, 0.45f, 0.65f, 0.8f), false);

    ui.drawText(world.collectible + ": " + std::to_string(collectibles),
                sw - 285.0f, 32.0f, 1.6f, glm::vec4(0.95f, 0.80f, 0.25f, 1.0f));
    ui.drawText(world.hero + " VS " + world.villain,
                sw - 285.0f, 62.0f, 1.4f, glm::vec4(0.75f, 0.85f, 0.95f, 0.9f));

    // 4. Story World Progression Meter (Below Quote)
    float progW = 380.0f;
    float progH = 14.0f;
    float progX = (sw - progW) * 0.5f;
    float progY = 68.0f;
    ui.drawRect(progX, progY, progW, progH, glm::vec4(0.1f, 0.12f, 0.2f, 0.8f));
    ui.drawRect(progX + 2.0f, progY + 2.0f, (progW - 4.0f) * storyProgress, progH - 4.0f, glm::vec4(0.3f, 0.85f, 0.95f, 0.95f));
    ui.drawText("NEXT STORY CHAPTER (100 PTS)", sw * 0.5f, progY + 16.0f, 1.1f, glm::vec4(0.85f, 0.95f, 1.0f, 0.9f), 1);

    // 4b. Graze Warning / Extra Heart Life Feedback Banner
    if (hasWarningBanner && !warningMsg.empty()) {
        float wW = 540.0f;
        float wH = 44.0f;
        float wX = (sw - wW) * 0.5f;
        float wY = 200.0f;
        ui.drawCard(wX, wY, wW, wH, glm::vec4(0.10f, 0.08f, 0.14f, 0.94f), warningColor, true);
        ui.drawText(warningMsg, sw * 0.5f, wY + 13.0f, 1.7f, warningColor, 1);
    }

    // 5. PROACTIVE UPCOMING OBSTACLE ALERT NOTIFICATIONS
    if (alert.hasAlert && alert.distance < 33.0f) {
        float alertW = 440.0f;
        float alertH = 68.0f;
        float alertX = (sw - alertW) * 0.5f;
        float alertY = 120.0f;

        float pulse = std::abs(std::sin(m_animPulse * 3.0f)) * 0.25f;

        if (alert.category == ObstacleCategory::LowHurdle) {
            // Category A: Flashing Gold JUMP Alert
            glm::vec4 bgCol(0.35f + pulse, 0.28f, 0.05f, 0.95f);
            glm::vec4 bdrCol(1.0f, 0.85f, 0.15f, 1.0f);
            ui.drawCard(alertX, alertY, alertW, alertH, bgCol, bdrCol, true);
            ui.drawText(">>> [ JUMP! ] <<<", alertX + alertW * 0.5f, alertY + 16.0f, 2.4f, glm::vec4(1.0f, 0.95f, 0.2f, 1.0f), 1);
            ui.drawText("LOW HURDLE IN " + std::to_string((int)alert.distance) + "M - PRESS [W / UP / SPACE]",
                        alertX + alertW * 0.5f, alertY + 44.0f, 1.4f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);
        } else if (alert.category == ObstacleCategory::Overhead) {
            // Category B: Flashing Cyan SLIDE Alert
            glm::vec4 bgCol(0.08f, 0.25f + pulse, 0.38f, 0.95f);
            glm::vec4 bdrCol(0.35f, 0.85f, 1.0f, 1.0f);
            ui.drawCard(alertX, alertY, alertW, alertH, bgCol, bdrCol, true);
            ui.drawText(">>> [ SLIDE! ] <<<", alertX + alertW * 0.5f, alertY + 16.0f, 2.4f, glm::vec4(0.4f, 0.95f, 1.0f, 1.0f), 1);
            ui.drawText("OVERHEAD BARRIER IN " + std::to_string((int)alert.distance) + "M - PRESS [S / DOWN]",
                        alertX + alertW * 0.5f, alertY + 44.0f, 1.4f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);
        } else {
            // Category C: Flashing Red Urgent DODGE Alert
            glm::vec4 bgCol(0.45f + pulse, 0.08f, 0.12f, 0.95f);
            glm::vec4 bdrCol(1.0f, 0.25f, 0.25f, 1.0f);
            ui.drawCard(alertX, alertY, alertW, alertH, bgCol, bdrCol, true);
            if (alert.safeLane < alert.lane) {
                ui.drawText("<<< [ DODGE LEFT! ]", alertX + alertW * 0.5f, alertY + 16.0f, 2.4f, glm::vec4(1.0f, 0.3f, 0.3f, 1.0f), 1);
                ui.drawText("FULL BLOCKER IN " + std::to_string((int)alert.distance) + "M - PRESS [A / LEFT]",
                            alertX + alertW * 0.5f, alertY + 44.0f, 1.4f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);
            } else {
                ui.drawText("[ DODGE RIGHT! ] >>>", alertX + alertW * 0.5f, alertY + 16.0f, 2.4f, glm::vec4(1.0f, 0.3f, 0.3f, 1.0f), 1);
                ui.drawText("FULL BLOCKER IN " + std::to_string((int)alert.distance) + "M - PRESS [D / RIGHT]",
                            alertX + alertW * 0.5f, alertY + 44.0f, 1.4f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);
            }
        }
    }

    // 6. CHAPTER TRANSITION ANNOUNCEMENT BANNER
    if (isTransitioning) {
        float transW = 760.0f;
        float transH = 95.0f;
        float transX = (sw - transW) * 0.5f;
        float transY = sh * 0.38f;

        ui.drawCard(transX, transY, transW, transH,
                    glm::vec4(0.12f, 0.25f, 0.48f, 0.96f),
                    glm::vec4(1.0f, 0.90f, 0.25f, 1.0f), true);

        ui.drawText("*** STORY CHAPTER COMPLETED! ***", sw * 0.5f, transY + 22.0f, 2.8f, glm::vec4(1.0f, 0.95f, 0.35f, 1.0f), 1);
        ui.drawText(transitionMsg, sw * 0.5f, transY + 62.0f, 1.8f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);
    }

    // 7. Bottom-Center: Villain Pursuit Proximity Gauge
    float gaugeW = 460.0f;
    float gaugeH = 45.0f;
    float gaugeX = (sw - gaugeW) * 0.5f;
    float gaugeY = sh - 75.0f;

    ui.drawCard(gaugeX, gaugeY, gaugeW, gaugeH,
                glm::vec4(0.06f, 0.08f, 0.14f, 0.90f),
                glm::vec4(0.40f, 0.50f, 0.65f, 0.8f), false);

    float villainDist = villain.getDistanceToPlayer();
    float ratio = std::clamp((villainDist - 0.75f) / 4.5f, 0.0f, 1.0f);

    glm::vec4 barCol(0.20f, 0.80f, 0.35f, 1.0f); // Green = Safe
    if (villain.getTier() == VillainTier::Warning) {
        barCol = glm::vec4(0.95f, 0.75f, 0.15f, 1.0f); // Yellow = Warning
    } else if (villain.getTier() == VillainTier::Critical || villain.getTier() == VillainTier::Caught) {
        float pulse = std::abs(std::sin(m_animPulse)) * 0.3f;
        barCol = glm::vec4(0.95f, 0.15f + pulse, 0.15f, 1.0f); // Pulsing Red = Danger!
    }

    // Inner filled bar
    float innerW = (gaugeW - 16.0f) * ratio;
    ui.drawRect(gaugeX + 8.0f, gaugeY + 22.0f, innerW, 14.0f, barCol);

    // Villain status text
    std::ostringstream ss;
    ss << "PURSUING: " << world.villain << " (" << std::fixed << std::setprecision(1) << villainDist << "M)";
    ui.drawText(ss.str(), gaugeX + gaugeW * 0.5f, gaugeY + 6.0f, 1.4f, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), 1);

    // 4. Active Power-Up Timer Bar (if active)
    if (activePowerUpType != -1 && activePowerUpDuration > 0.0f) {
        float pW = 260.0f;
        float pH = 35.0f;
        float pX = (sw - pW) * 0.5f;
        float pY = 20.0f;

        ui.drawCard(pX, pY, pW, pH,
                    glm::vec4(0.12f, 0.22f, 0.38f, 0.90f),
                    glm::vec4(0.45f, 0.85f, 1.0f, 1.0f), true);

        std::string pName = "SHIELD";
        if (activePowerUpType == 1) pName = "CARPET DASH";
        else if (activePowerUpType == 2) pName = "2X SCORE";
        else if (activePowerUpType == 3) pName = "COIN MAGNET";

        ui.drawText(pName + " (" + std::to_string((int)activePowerUpDuration + 1) + "S)",
                    pX + pW * 0.5f, pY + 10.0f, 1.5f, glm::vec4(1.0f, 0.95f, 0.4f, 1.0f), 1);
    }

    // Controls reminder & mute status
    if (isMuted) {
        ui.drawText("[MUTED]", sw - 80.0f, sh - 30.0f, 1.4f, glm::vec4(0.95f, 0.35f, 0.35f, 0.9f));
    }

    if (showDebug) {
        ui.drawText("FCG TELEMETRY: OPENGL 3.3 CORE | GLSL 330 | BLINN-PHONG | 60 FPS",
                    20.0f, sh - 30.0f, 1.3f, glm::vec4(0.45f, 0.95f, 0.55f, 0.9f));
    }
}
