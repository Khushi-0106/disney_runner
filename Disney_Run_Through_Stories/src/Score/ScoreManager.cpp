#include "ScoreManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

ScoreManager& ScoreManager::getInstance() {
    static ScoreManager instance;
    return instance;
}

ScoreManager::ScoreManager()
    : m_score(0),
      m_scoreAccumulator(0.0f),
      m_distance(0.0f),
      m_collectibles(0),
      m_multiplier(1),
      m_worldHighScores(8, 0),
      m_saveFilePath("saves/highscores.txt")
{
}

ScoreManager::~ScoreManager() {
    writeScores();
}

void ScoreManager::init() {
    loadScores();
    reset();
}

void ScoreManager::reset() {
    m_score = 0;
    m_scoreAccumulator = 0.0f;
    m_distance = 0.0f;
    m_collectibles = 0;
    m_multiplier = 1;
}

void ScoreManager::update(float dt, float forwardSpeed) {
    float distDelta = forwardSpeed * dt;
    m_distance += distDelta;
    m_scoreAccumulator += distDelta * 1.2f * m_multiplier;
    if (m_scoreAccumulator >= 1.0f) {
        int pts = static_cast<int>(m_scoreAccumulator);
        m_score += pts;
        m_scoreAccumulator -= static_cast<float>(pts);
    }
}

void ScoreManager::addCollectiblePoints(int count) {
    m_collectibles += count;
    m_score += count * 10 * m_multiplier;
}

void ScoreManager::addDodgePoints() {
    m_score += 5 * m_multiplier;
}

void ScoreManager::addAbilityPoints() {
    m_score += 50 * m_multiplier;
}

int ScoreManager::getHighScore(int worldIndex) const {
    if (worldIndex >= 0 && worldIndex < (int)m_worldHighScores.size()) {
        return m_worldHighScores[worldIndex];
    }
    return 0;
}

int ScoreManager::getAllTimeHighScore() const {
    int maxScore = 0;
    for (int s : m_worldHighScores) {
        if (s > maxScore) maxScore = s;
    }
    return maxScore;
}

void ScoreManager::saveScore(int worldIndex) {
    if (worldIndex >= 0 && worldIndex < (int)m_worldHighScores.size()) {
        if (m_score > m_worldHighScores[worldIndex]) {
            m_worldHighScores[worldIndex] = m_score;
            writeScores();
        }
    }
}

void ScoreManager::loadScores() {
    std::ifstream file(m_saveFilePath);
    if (!file.is_open()) {
        // Initialize default scores
        m_worldHighScores.assign(8, 1000);
        writeScores();
        return;
    }

    std::string line;
    int idx = 0;
    while (std::getline(file, line) && idx < 8) {
        if (!line.empty() && line[0] != '#') {
            try {
                m_worldHighScores[idx] = std::stoi(line);
                idx++;
            } catch (...) {}
        }
    }
}

void ScoreManager::writeScores() {
    std::ofstream file(m_saveFilePath);
    if (!file.is_open()) return;

    file << "# Disney Run Through the Stories - High Scores\n";
    for (int score : m_worldHighScores) {
        file << score << "\n";
    }
}
