#version 330 core

in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;
in mat3 TBN;

out vec4 FragColor;

uniform sampler2D Texture0;
uniform sampler2D NormalMap;
uniform bool UseNormalMap = false;
uniform bool UseTexture = true;
uniform bool IsEmissive = false;

uniform vec3 viewPos;
uniform float ambientStrenght = 0.25;

uniform vec3 pointLightPos;
uniform vec3 pointLightColor = vec3(1.0, 0.55, 0.2);
uniform vec3 uMaterialColor = vec3(0.85, 0.85, 0.88);

uniform vec3 spotLightPos;
uniform vec3 spotLightDir;
uniform vec3 spotLightColor = vec3(0.9, 0.95, 1.0);
uniform float spotCutOff = 0.91;
uniform float spotOuterCutOff = 0.82;
uniform bool spotLightEnable = true;

uniform float alpha = 1.0;

uniform float FogDensity = 0.03;
uniform float FogStart = 5.0;
uniform float FogEnd = 80.0;
uniform vec4 FogColor = vec4(0.05, 0.07, 0.14, 1.0);
uniform int FogMode = 1;
uniform bool FogEnable = true;

vec3 GetNormal()
{
    if (UseNormalMap)
    {
        vec3 n = texture(NormalMap, TexCoord).rgb;
        n = n * 2.0 - 1.0;
        return normalize(TBN * n);
    }
    return normalize(Normal);
}

vec3 CalcPointLight(vec3 norm, vec3 viewDir)
{
    vec3 lightDir = normalize(pointLightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 64.0);

    float dist = length(pointLightPos - FragPos);
    float attenuation = 1.0 / (1.0 + 0.14 * dist + 0.07 * dist * dist);

    vec3 ambient = ambientStrenght * vec3(0.55, 0.62, 0.80);
    vec3 diffuse = diff * pointLightColor * 1.1;
    vec3 specular = spec * pointLightColor * 0.08;

    return ambient + (diffuse + specular) * attenuation;
}

vec3 CalcSpotLight(vec3 norm, vec3 viewDir)
{
    if (!spotLightEnable) return vec3(0.0);

    vec3 lightDir = normalize(spotLightPos - FragPos);
    float theta = dot(lightDir, normalize(-spotLightDir));
    float epsilon = spotCutOff - spotOuterCutOff;
    float intensity = clamp((theta - spotOuterCutOff) / epsilon, 0.0, 1.0);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);

    float dist = length(spotLightPos - FragPos);
    float attenuation = 1.0 / (1.0 + 0.022 * dist + 0.0019 * dist * dist);

    return (diff * spotLightColor * 0.5 + spec * spotLightColor * 0.1) * attenuation * intensity;
}

float GetFogFactor()
{
    float C = distance(viewPos, FragPos);
    if (C >= FogEnd) return 1.0;
    if (C <= FogStart) return 0.0;

    if (FogMode == 0)
        return 1.0 - (FogEnd - C) / (FogEnd - FogStart);
    else if (FogMode == 1)
        return 1.0 - exp(-FogDensity * C);
    else
        return 1.0 - exp(-FogDensity * FogDensity * C * C);
}

vec3 CalcMoonLight(vec3 norm)
{
    vec3 moonDir = normalize(vec3(0.3, 1.0, 0.2));
    float diff = max(dot(norm, moonDir), 0.0);
    return diff * vec3(0.18, 0.24, 0.38);
}

void main()
{
    vec4 texColor = UseTexture ? texture(Texture0, TexCoord) : vec4(uMaterialColor, 1.0);
    if (texColor.a < 0.1)
        discard;

    vec3 norm = GetNormal();
    vec3 viewDir = normalize(viewPos - FragPos);

    
    vec4 result;

    if (IsEmissive)
    {
        result = vec4(texColor.rgb * pointLightColor * 1.2, texColor.a * alpha);
    }
    else
    {
        vec3 lighting = CalcPointLight(norm, viewDir) + CalcSpotLight(norm, viewDir) + CalcMoonLight(norm);
        result = vec4(texColor.rgb * lighting, texColor.a * alpha);
    }

    if (FogEnable)
    {
        float fogFactor = GetFogFactor();
        FragColor = vec4(mix(result.rgb, FogColor.rgb, fogFactor), result.a);
    }
    else
    {
        FragColor = result;
    }
}