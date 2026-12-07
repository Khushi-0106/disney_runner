#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <vector>
#include <string>

enum class MainMenuAction {
    None,
    Play,
    HowToPlay,
    Settings,
    Exit
};

class MainMenu {
public:
    MainMenu();
    ~MainMenu();

    void update(float dt);
    void render() const;

    void navigateUp();
    void navigateDown();
    MainMenuAction selectCurrent();
    MainMenuAction handleClick(double mouseX, double mouseY);

    int getSelectedIndex() const { return m_selectedIndex; }

private:
    int m_selectedIndex;
    std::vector<std::string> m_buttons;
    float m_animPulse;
};

#endif // MAIN_MENU_H
