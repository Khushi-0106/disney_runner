#ifndef SCORE_MANAGER_H
#define SCORE_MANAGER_H

#include <string>
#include <vector>

class ScoreManager {
public:
    static ScoreManager& getInstance();

    void init();
    void reset();
    void update(float dt, float forwardSpeed);

    void addCollectiblePoints(int count = 1);
    void addDodgePoints();
    void addAbilityPoints();
    void setMultiplier(int mult) { m_multiplier = mult; }

    int getCurrentScore() const { return m_score; }
    int getDistance() const { return (int)m_distance; }
    int getCollectibleCount() const { return m_collectibles; }
    int getMultiplier() const { return m_multiplier; }

    int getHighScore(int worldIndex) const;
    int getAllTimeHighScore() const;
    void saveScore(int worldIndex);

private:
    ScoreManager();
    ~ScoreManager();

    int m_score;
    float m_scoreAccumulator;
    float m_distance;
    int m_collectibles;
    int m_multiplier;

    std::vector<int> m_worldHighScores;
    std::string m_saveFilePath;

    void loadScores();
    void writeScores();
};

#endif // SCORE_MANAGER_H
