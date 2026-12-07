#version 330 core

in vec3 TexCoords;
out vec4 FragColor;

uniform vec3 u_SkyTop;
uniform vec3 u_SkyBottom;

void main()
{
    float t = clamp(normalize(TexCoords).y * 0.5 + 0.5, 0.0, 1.0);
    vec3 col = mix(u_SkyBottom, u_SkyTop, t);
    FragColor = vec4(col, 1.0);
}
