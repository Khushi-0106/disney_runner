#include "UIManager.h"
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

UIManager& UIManager::getInstance() {
    static UIManager instance;
    return instance;
}

UIManager::UIManager()
    : m_screenWidth(1280), m_screenHeight(720), m_VAO(0), m_VBO(0), m_EBO(0)
{
}

UIManager::~UIManager() {
    if (m_VAO != 0) {
        glDeleteVertexArrays(1, &m_VAO);
        glDeleteBuffers(1, &m_VBO);
        glDeleteBuffers(1, &m_EBO);
    }
}

void UIManager::init(int screenWidth, int screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

    m_uiShader.loadFromFiles("assets/shaders/ui.vert", "assets/shaders/ui.frag");

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);
    glGenBuffers(1, &m_EBO);

    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    // Dynamic buffer
    glBufferData(GL_ARRAY_BUFFER, 4096 * sizeof(UIVertex), nullptr, GL_DYNAMIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 8192 * sizeof(unsigned int), nullptr, GL_DYNAMIC_DRAW);

    // Attribute 0: Pos (vec2)
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(UIVertex), (void*)offsetof(UIVertex, pos));

    // Attribute 1: UV (vec2)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(UIVertex), (void*)offsetof(UIVertex, uv));

    // Attribute 2: Color (vec4)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(UIVertex), (void*)offsetof(UIVertex, color));

    glBindVertexArray(0);
}

void UIManager::updateDimensions(int screenWidth, int screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
}

void UIManager::begin() {
    m_vertices.clear();
    m_indices.clear();

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_uiShader.use();
    glm::mat4 proj = glm::ortho(0.0f, (float)m_screenWidth, (float)m_screenHeight, 0.0f, -1.0f, 1.0f);
    m_uiShader.setMat4("u_Projection", proj);
    m_uiShader.setInt("u_UseTexture", 0);
}

void UIManager::end() {
    flush();
    glEnable(GL_DEPTH_TEST);
}

void UIManager::flush() {
    if (m_indices.empty()) return;

    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, m_vertices.size() * sizeof(UIVertex), m_vertices.data());

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, m_indices.size() * sizeof(unsigned int), m_indices.data());

    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(m_indices.size()), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);

    m_vertices.clear();
    m_indices.clear();
}

void UIManager::drawRect(float x, float y, float width, float height, const glm::vec4& color) {
    if (m_vertices.size() + 4 >= 4000) flush();

    unsigned int base = static_cast<unsigned int>(m_vertices.size());

    m_vertices.push_back({ glm::vec2(x, y), glm::vec2(0.0f, 0.0f), color });
    m_vertices.push_back({ glm::vec2(x + width, y), glm::vec2(1.0f, 0.0f), color });
    m_vertices.push_back({ glm::vec2(x + width, y + height), glm::vec2(1.0f, 1.0f), color });
    m_vertices.push_back({ glm::vec2(x, y + height), glm::vec2(0.0f, 1.0f), color });

    m_indices.push_back(base + 0);
    m_indices.push_back(base + 1);
    m_indices.push_back(base + 2);
    m_indices.push_back(base + 0);
    m_indices.push_back(base + 2);
    m_indices.push_back(base + 3);
}

void UIManager::drawBorder(float x, float y, float width, float height, float thickness, const glm::vec4& color) {
    // Top
    drawRect(x, y, width, thickness, color);
    // Bottom
    drawRect(x, y + height - thickness, width, thickness, color);
    // Left
    drawRect(x, y, thickness, height, color);
    // Right
    drawRect(x + width - thickness, y, thickness, height, color);
}

void UIManager::drawCard(float x, float y, float width, float height, const glm::vec4& bg, const glm::vec4& border, bool selected) {
    // Card background
    drawRect(x, y, width, height, bg);
    // Border
    float borderThick = selected ? 3.5f : 1.5f;
    glm::vec4 finalBorder = selected ? glm::vec4(1.0f, 0.88f, 0.25f, 1.0f) : border;
    drawBorder(x, y, width, height, borderThick, finalBorder);
}

// Crisp Vector Stroke Character Matrix (5x7 grid)
static unsigned char getFontRow(char c, int row) {
    if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
    switch (c) {
        case ' ': return 0x00;
        case '!': return (row == 5) ? 0x00 : 0x04;
        case '+': return (row == 3) ? 0x1F : ((row >= 1 && row <= 5) ? 0x04 : 0x00);
        case '-': return (row == 3) ? 0x1F : 0x00;
        case ':': return (row == 1 || row == 4) ? 0x04 : 0x00;
        case '.': return (row >= 5) ? 0x04 : 0x00;
        case '(': return (row == 0 || row == 6) ? 0x02 : ((row == 1 || row == 5) ? 0x04 : 0x08);
        case ')': return (row == 0 || row == 6) ? 0x08 : ((row == 1 || row == 5) ? 0x04 : 0x02);
        case '/': { static const unsigned char d[7] = {0x01,0x02,0x04,0x08,0x10,0x00,0x00}; return d[row]; }
        case '>': { static const unsigned char d[7] = {0x10,0x08,0x04,0x02,0x04,0x08,0x10}; return d[row]; }
        case '<': { static const unsigned char d[7] = {0x01,0x02,0x04,0x08,0x04,0x02,0x01}; return d[row]; }
        case '[': return (row == 0 || row == 6) ? 0x0E : 0x0A;
        case ']': return (row == 0 || row == 6) ? 0x0E : 0x0A;
        case '|': return 0x04;
        case '0': { static const unsigned char d[7] = {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}; return d[row]; }
        case '1': { static const unsigned char d[7] = {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}; return d[row]; }
        case '2': { static const unsigned char d[7] = {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}; return d[row]; }
        case '3': { static const unsigned char d[7] = {0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E}; return d[row]; }
        case '4': { static const unsigned char d[7] = {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}; return d[row]; }
        case '5': { static const unsigned char d[7] = {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}; return d[row]; }
        case '6': { static const unsigned char d[7] = {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}; return d[row]; }
        case '7': { static const unsigned char d[7] = {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}; return d[row]; }
        case '8': { static const unsigned char d[7] = {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}; return d[row]; }
        case '9': { static const unsigned char d[7] = {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}; return d[row]; }
        case 'A': { static const unsigned char d[7] = {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}; return d[row]; }
        case 'B': { static const unsigned char d[7] = {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}; return d[row]; }
        case 'C': { static const unsigned char d[7] = {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}; return d[row]; }
        case 'D': { static const unsigned char d[7] = {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}; return d[row]; }
        case 'E': { static const unsigned char d[7] = {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}; return d[row]; }
        case 'F': { static const unsigned char d[7] = {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}; return d[row]; }
        case 'G': { static const unsigned char d[7] = {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}; return d[row]; }
        case 'H': { static const unsigned char d[7] = {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}; return d[row]; }
        case 'I': { static const unsigned char d[7] = {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}; return d[row]; }
        case 'J': { static const unsigned char d[7] = {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}; return d[row]; }
        case 'K': { static const unsigned char d[7] = {0x11,0x12,0x14,0x18,0x14,0x12,0x11}; return d[row]; }
        case 'L': { static const unsigned char d[7] = {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}; return d[row]; }
        case 'M': { static const unsigned char d[7] = {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}; return d[row]; }
        case 'N': { static const unsigned char d[7] = {0x11,0x19,0x15,0x13,0x11,0x11,0x11}; return d[row]; }
        case 'O': { static const unsigned char d[7] = {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}; return d[row]; }
        case 'P': { static const unsigned char d[7] = {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}; return d[row]; }
        case 'Q': { static const unsigned char d[7] = {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}; return d[row]; }
        case 'R': { static const unsigned char d[7] = {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}; return d[row]; }
        case 'S': { static const unsigned char d[7] = {0x0E,0x11,0x10,0x0E,0x01,0x11,0x0E}; return d[row]; }
        case 'T': { static const unsigned char d[7] = {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}; return d[row]; }
        case 'U': { static const unsigned char d[7] = {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}; return d[row]; }
        case 'V': { static const unsigned char d[7] = {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}; return d[row]; }
        case 'W': { static const unsigned char d[7] = {0x11,0x11,0x11,0x15,0x15,0x15,0x0A}; return d[row]; }
        case 'X': { static const unsigned char d[7] = {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}; return d[row]; }
        case 'Y': { static const unsigned char d[7] = {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}; return d[row]; }
        case 'Z': { static const unsigned char d[7] = {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}; return d[row]; }
        default: return 0x00;
    }
}

void UIManager::renderChar(char c, float x, float y, float size, const glm::vec4& color) {
    if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
    if (c < 0 || c >= 128) return;

    float pixelSize = size;
    for (int row = 0; row < 7; ++row) {
        unsigned char bitmask = getFontRow(c, row);
        for (int col = 0; col < 5; ++col) {
            if (bitmask & (0x10 >> col)) {
                drawRect(x + col * pixelSize, y + row * pixelSize, pixelSize, pixelSize, color);
            }
        }
    }
}

void UIManager::drawText(const std::string& text, float x, float y, float scale, const glm::vec4& color, int alignment) {
    float charW = 6.0f * scale;
    float totalW = text.length() * charW;

    float startX = x;
    if (alignment == 1) { // Center
        startX = x - totalW * 0.5f;
    } else if (alignment == 2) { // Right
        startX = x - totalW;
    }

    for (size_t i = 0; i < text.length(); ++i) {
        renderChar(text[i], startX + i * charW, y, scale, color);
    }
}

void UIManager::drawHeartIcon(float x, float y, float size, const glm::vec4& color) {
    // 7x6 crisp heart bitmap
    static const unsigned char heartRows[6] = {
        0x36, // 0110110
        0x7F, // 1111111
        0x7F, // 1111111
        0x3E, // 0111110
        0x1C, // 0011100
        0x08  // 0001000
    };
    float px = size / 7.0f;
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (heartRows[r] & (0x40 >> c)) {
                drawRect(x + c * px, y + r * px, px + 0.5f, px + 0.5f, color);
            }
        }
    }
}
