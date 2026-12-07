#include "InputManager.h"

InputManager& InputManager::getInstance() {
    static InputManager instance;
    return instance;
}

InputManager::InputManager()
    : m_window(nullptr), m_mouseX(0.0), m_mouseY(0.0), m_mouseClicked(false), m_mouseButtonDown(false)
{
    m_actionBindings[InputAction::MoveLeft] = { GLFW_KEY_A, GLFW_KEY_LEFT };
    m_actionBindings[InputAction::MoveRight] = { GLFW_KEY_D, GLFW_KEY_RIGHT };
    m_actionBindings[InputAction::Jump] = { GLFW_KEY_W, GLFW_KEY_UP, GLFW_KEY_SPACE };
    m_actionBindings[InputAction::Slide] = { GLFW_KEY_S, GLFW_KEY_DOWN };
    m_actionBindings[InputAction::Pause] = { GLFW_KEY_P, GLFW_KEY_ESCAPE };
    m_actionBindings[InputAction::Select] = { GLFW_KEY_ENTER };
    m_actionBindings[InputAction::Mute] = { GLFW_KEY_M };
    m_actionBindings[InputAction::ToggleDebug] = { GLFW_KEY_F3 };
}

InputManager::~InputManager() {}

static void globalKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    InputManager::getInstance().keyCallback(key, scancode, action, mods);
}

static void globalMouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    InputManager::getInstance().mouseButtonCallback(button, action, mods);
}

static void globalCursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    InputManager::getInstance().cursorPosCallback(xpos, ypos);
}

void InputManager::init(GLFWwindow* window) {
    m_window = window;
    glfwSetKeyCallback(window, globalKeyCallback);
    glfwSetMouseButtonCallback(window, globalMouseButtonCallback);
    glfwSetCursorPosCallback(window, globalCursorPosCallback);
}

void InputManager::update() {
    m_keysPressed.clear();
    m_mouseClicked = false;
}

void InputManager::keyCallback(int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        m_keysDown[key] = true;
        m_keysPressed[key] = true;
    } else if (action == GLFW_RELEASE) {
        m_keysDown[key] = false;
    }
}

void InputManager::mouseButtonCallback(int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            m_mouseButtonDown = true;
            m_mouseClicked = true;
        } else if (action == GLFW_RELEASE) {
            m_mouseButtonDown = false;
        }
    }
}

void InputManager::cursorPosCallback(double xpos, double ypos) {
    m_mouseX = xpos;
    m_mouseY = ypos;
}

bool InputManager::isActionPressed(InputAction action) {
    auto it = m_actionBindings.find(action);
    if (it != m_actionBindings.end()) {
        for (int key : it->second) {
            if (m_keysPressed[key]) return true;
        }
    }
    return false;
}

bool InputManager::isActionDown(InputAction action) {
    auto it = m_actionBindings.find(action);
    if (it != m_actionBindings.end()) {
        for (int key : it->second) {
            if (m_keysDown[key]) return true;
        }
    }
    return false;
}

bool InputManager::isMouseClicked() {
    bool clicked = m_mouseClicked;
    m_mouseClicked = false;
    return clicked;
}
