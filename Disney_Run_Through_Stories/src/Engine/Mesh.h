#ifndef MESH_H
#define MESH_H

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
    glm::vec4 Color;

    Vertex() 
        : Position(0.0f), Normal(0.0f, 1.0f, 0.0f), TexCoords(0.0f), Color(1.0f) {}
    Vertex(glm::vec3 pos, glm::vec3 norm, glm::vec2 uv, glm::vec4 col)
        : Position(pos), Normal(norm), TexCoords(uv), Color(col) {}
};

class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    Mesh();
    Mesh(const std::vector<Vertex>& verts, const std::vector<unsigned int>& inds);
    ~Mesh();

    void setupMesh();
    void draw() const;
    void clear();

    GLuint getVAO() const { return m_VAO; }

private:
    GLuint m_VAO, m_VBO, m_EBO;
    bool m_isSetup;
};

#endif // MESH_H
