#version 330 core

in vec2 TexCoords;
in vec4 VertexColor;

out vec4 FragColor;

uniform sampler2D u_Texture;
uniform int u_UseTexture;

void main()
{
    vec4 col = VertexColor;
    if (u_UseTexture == 1) {
        col = col * texture(u_Texture, TexCoords);
    }
    FragColor = col;
}
