#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;
layout (location = 2) in vec4 aColor;

out vec2 TexCoords;
out vec4 VertexColor;

uniform mat4 u_Projection;

void main()
{
    TexCoords = aTexCoords;
    VertexColor = aColor;
    gl_Position = u_Projection * vec4(aPos, 0.0, 1.0);
}
