#ifndef WORLD_SELECTION_H
#define WORLD_SELECTION_H

#include "../Worlds/World.h"
#include <vector>

enum class WorldSelectionAction {
    None,
    StartGame,
    Back
};

class WorldSelection {
public:
    WorldSelection();
    ~WorldSelection();

    void init(const std::vector<DisneyWorldDef>& worlds);
    void update(float dt);
    void render() const;

    void navigateLeft();
    void navigateRight();
    void navigateUp();
    void navigateDown();

    WorldSelectionAction selectCurrent();
    WorldSelectionAction handleClick(double mouseX, double mouseY);

    int getSelectedWorldIndex() const { return m_selectedWorldIndex; }
    void setSelectedWorldIndex(int index) { m_selectedWorldIndex = index; }

private:
    int m_selectedWorldIndex;
    std::vector<DisneyWorldDef> m_worlds;
    float m_animPulse;

    bool m_startBtnHovered;
    bool m_backBtnHovered;
};

#endif // WORLD_SELECTION_H
