#version 330 core

in vec3 FragPos;
in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D Texture0;
uniform sampler2D Texture1;
uniform sampler2D Texture2;

uniform vec3 viewPos;
uniform float ambientStrenght;
uniform vec3 pointLightPos;
uniform vec3 pointLightColor;

uniform vec4 FogColor;
uniform float FogDensity;
uniform float FogStart;
uniform float FogEnd;
uniform int FogMode;
uniform bool FogEnable;

void main()
{
    vec2 tiledUV = TexCoord * 8.0;
    vec4 grass = texture(Texture0, tiledUV);
    vec4 mask = texture(Texture1, TexCoord);
    vec4 mud = texture(Texture2, tiledUV);

vec3 greenGrass = grass.rgb * vec3(0.35, 0.55, 0.32);
    vec3 darkMud = mud.rgb * 0.55;
    vec3 baseColor = mix(greenGrass, darkMud, mask.r * 0.45);

    vec3 norm = vec3(0.0, 1.0, 0.0);
    vec3 lightDir = normalize(pointLightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);

    float dist = length(pointLightPos - FragPos);
    float attenuation = 1.0 / (1.0 + 0.14 * dist + 0.07 * dist * dist);

    vec3 ambient = ambientStrenght * vec3(0.20, 0.24, 0.35);
    vec3 diffuse = diff * pointLightColor * 1.6;
    vec3 result = baseColor * (ambient + diffuse * attenuation);

    if (FogEnable)
    {
        float camDist = length(viewPos - FragPos);
        float fogFactor = 1.0;

        if (FogMode == 0)
        {
            fogFactor = clamp((FogEnd - camDist) / (FogEnd - FogStart), 0.0, 1.0);
        }
        else if (FogMode == 1)
        {
            fogFactor = clamp(exp(-FogDensity * camDist), 0.0, 1.0);
        }
        else
        {
            fogFactor = clamp(exp(-pow(FogDensity * camDist, 2.0)), 0.0, 1.0);
        }

        result = mix(FogColor.rgb, result, fogFactor);
    }

    FragColor = vec4(result, 1.0);
}