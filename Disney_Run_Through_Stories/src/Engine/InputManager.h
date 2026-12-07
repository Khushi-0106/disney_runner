#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <GLFW/glfw3.h>
#include <map>
#include <vector>
#include <functional>

enum class InputAction {
    MoveLeft,
    MoveRight,
    Jump,
    Slide,
    Pause,
    Select,
    Mute,
    ToggleDebug
};

class InputManager {
public:
    static InputManager& getInstance();

    void init(GLFWwindow* window);
    void update();

    bool isActionPressed(InputAction action);
    bool isActionDown(InputAction action);

    double getMouseX() const { return m_mouseX; }
    double getMouseY() const { return m_mouseY; }
    bool isMouseClicked();

    void keyCallback(int key, int scancode, int action, int mods);
    void mouseButtonCallback(int button, int action, int mods);
    void cursorPosCallback(double xpos, double ypos);

private:
    InputManager();
    ~InputManager();

    GLFWwindow* m_window;
    std::map<int, bool> m_keysDown;
    std::map<int, bool> m_keysPressed;
    std::map<InputAction, std::vector<int>> m_actionBindings;

    double m_mouseX, m_mouseY;
    bool m_mouseClicked;
    bool m_mouseButtonDown;
};

#endif // INPUT_MANAGER_H
