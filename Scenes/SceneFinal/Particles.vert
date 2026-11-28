#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in float aLifeRatio;

uniform mat4 view;
uniform mat4 projection;

out float vLifeRatio;

void main()
{
    vLifeRatio = aLifeRatio;
    vec4 viewPos = view * vec4(aPos, 1.0);
    gl_Position = projection * viewPos;

    float dist = max(-viewPos.z, 0.5);
    gl_PointSize = clamp((110.0 / dist) * (0.4 + 0.6 * aLifeRatio), 2.0, 22.0);
}