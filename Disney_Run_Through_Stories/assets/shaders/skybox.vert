#version 330 core

layout (location = 0) in vec3 aPos;

out vec3 TexCoords;

uniform mat4 u_Projection;
uniform mat4 u_View;

void main()
{
    TexCoords = aPos;
    // Remove translation from view matrix so skybox is centered on camera
    mat4 staticView = mat4(mat3(u_View));
    vec4 pos = u_Projection * staticView * vec4(aPos, 1.0);
    gl_Position = pos.xyww; // Force z to maximum depth (1.0 in NDC)
}
