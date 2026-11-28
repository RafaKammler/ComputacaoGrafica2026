#version 330 core
in vec3 Normal;
in vec3 Position;

out vec4 FragColor;

uniform vec3 cameraPos;
uniform samplerCube skybox;
uniform int envMode = 0;
uniform float refractionRatio = 1.0 / 1.52;
uniform float alpha = 1.0;

void main()
{
    vec3 I = normalize(Position - cameraPos);
    vec3 N = normalize(Normal);
    vec3 dir = (envMode == 0) ? reflect(I, N) : refract(I, N, refractionRatio);
    FragColor = vec4(texture(skybox, dir).rgb, alpha);
}