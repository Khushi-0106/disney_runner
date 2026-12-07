#include "Shader.h"
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader() : m_programID(0) {}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) : m_programID(0) {
    loadFromFiles(vertexPath, fragmentPath);
}

Shader::~Shader() {
    if (m_programID != 0) {
        glDeleteProgram(m_programID);
    }
}

std::string Shader::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Shader file not found: " << path << std::endl;
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint Shader::compileShader(GLenum type, const std::string& source) {
    if (source.empty()) return 0;
    GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
        std::cerr << "[ERROR] Shader compilation failed (" 
                  << (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT") 
                  << "):\n" << infoLog << std::endl;
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

bool Shader::loadFromFiles(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertCode = readFile(vertexPath);
    std::string fragCode = readFile(fragmentPath);
    return loadFromSource(vertCode, fragCode);
}

bool Shader::loadFromSource(const std::string& vertexSource, const std::string& fragmentSource) {
    GLuint vert = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint frag = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (!vert || !frag) {
        if (vert) glDeleteShader(vert);
        if (frag) glDeleteShader(frag);
        return false;
    }

    if (m_programID != 0) {
        glDeleteProgram(m_programID);
    }

    m_programID = glCreateProgram();
    glAttachShader(m_programID, vert);
    glAttachShader(m_programID, frag);
    glLinkProgram(m_programID);

    GLint success;
    glGetProgramiv(m_programID, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetProgramInfoLog(m_programID, 1024, nullptr, infoLog);
        std::cerr << "[ERROR] Shader linking failed:\n" << infoLog << std::endl;
        glDeleteShader(vert);
        glDeleteShader(frag);
        glDeleteProgram(m_programID);
        m_programID = 0;
        return false;
    }

    glDeleteShader(vert);
    glDeleteShader(frag);
    return true;
}

void Shader::use() const {
    if (m_programID != 0) {
        glUseProgram(m_programID);
    }
}

void Shader::setMat4(const std::string& name, const glm::mat4& mat) const {
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    if (loc != -1) {
        glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(mat));
    }
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) const {
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    if (loc != -1) {
        glUniform3fv(loc, 1, glm::value_ptr(vec));
    }
}

void Shader::setVec4(const std::string& name, const glm::vec4& vec) const {
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    if (loc != -1) {
        glUniform4fv(loc, 1, glm::value_ptr(vec));
    }
}

void Shader::setFloat(const std::string& name, float val) const {
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    if (loc != -1) {
        glUniform1f(loc, val);
    }
}

void Shader::setInt(const std::string& name, int val) const {
    GLint loc = glGetUniformLocation(m_programID, name.c_str());
    if (loc != -1) {
        glUniform1i(loc, val);
    }
}
