#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include "../Engine/Shader.h"
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct UIVertex {
    glm::vec2 pos;
    glm::vec2 uv;
    glm::vec4 color;
};

class UIManager {
public:
    static UIManager& getInstance();

    void init(int screenWidth, int screenHeight);
    void updateDimensions(int screenWidth, int screenHeight);

    void begin();
    void end();

    void drawRect(float x, float y, float width, float height, const glm::vec4& color);
    void drawBorder(float x, float y, float width, float height, float thickness, const glm::vec4& color);
    void drawCard(float x, float y, float width, float height, const glm::vec4& bg, const glm::vec4& border, bool selected);
    void drawHeartIcon(float x, float y, float size, const glm::vec4& color);
    void drawText(const std::string& text, float x, float y, float scale, const glm::vec4& color, int alignment = 0); // 0=left, 1=center, 2=right

    int getScreenWidth() const { return m_screenWidth; }
    int getScreenHeight() const { return m_screenHeight; }
    const Shader& getShader() const { return m_uiShader; }

private:
    UIManager();
    ~UIManager();

    int m_screenWidth;
    int m_screenHeight;
    Shader m_uiShader;

    GLuint m_VAO, m_VBO, m_EBO;
    std::vector<UIVertex> m_vertices;
    std::vector<unsigned int> m_indices;

    void flush();
    void renderChar(char c, float x, float y, float size, const glm::vec4& color);
};

#endif // UI_MANAGER_H
