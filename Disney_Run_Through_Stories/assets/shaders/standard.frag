#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 VertexColor;

out vec4 FragColor;

uniform vec3 u_LightDir;
uniform vec3 u_LightColor;
uniform vec3 u_AmbientColor;
uniform vec3 u_ViewPos;

uniform vec3 u_FogColor;
uniform float u_FogNear;
uniform float u_FogFar;

uniform float u_Shininess;
uniform float u_SpecularStrength;
uniform float u_RimStrength;

uniform sampler2D u_Texture;
uniform int u_UseTexture;

void main()
{
    // Base surface color from vertex color or texture
    vec4 baseColor = VertexColor;
    if (u_UseTexture == 1) {
        vec4 texColor = texture(u_Texture, TexCoords);
        baseColor = baseColor * texColor;
    }
    
    // Normal and light direction vectors
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(-u_LightDir);
    vec3 viewDir = normalize(u_ViewPos - FragPos);
    
    // 1. Ambient component (Hemispheric blend)
    vec3 ambient = u_AmbientColor * baseColor.rgb;
    
    // 2. Diffuse component (Lambertian)
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * u_LightColor * baseColor.rgb;
    
    // 3. Specular component (Blinn-Phong)
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(norm, halfwayDir), 0.0), max(u_Shininess, 1.0));
    vec3 specular = u_SpecularStrength * spec * u_LightColor;
    
    // 4. Rim Lighting (Fresnel glow for Disney magical highlight)
    float rim = 1.0 - max(dot(viewDir, norm), 0.0);
    rim = pow(rim, 3.0);
    vec3 rimLight = u_RimStrength * rim * u_LightColor;
    
    // Combined illumination
    vec3 result = ambient + diffuse + specular + rimLight;
    
    // 5. Distance Fog
    float dist = length(u_ViewPos - FragPos);
    float fogFactor = clamp((dist - u_FogNear) / (u_FogFar - u_FogNear), 0.0, 1.0);
    result = mix(result, u_FogColor, fogFactor);
    
    FragColor = vec4(result, baseColor.a);
}
