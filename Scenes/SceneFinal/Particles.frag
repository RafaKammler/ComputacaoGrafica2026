#version 330 core

in float vLifeRatio;
out vec4 FragColor;

void main()
{
    vec2 coord = gl_PointCoord - vec2(0.5);
    float dist = length(coord);
    if (dist > 0.5)
        discard;

    float glow = pow(1.0 - dist * 2.0, 2.0);
    vec3 hotColor = vec3(1.0, 0.90, 0.45);
    vec3 coolColor = vec3(1.0, 0.28, 0.04);
    vec3 color = mix(coolColor, hotColor, vLifeRatio);

    float alpha = glow * smoothstep(0.0, 0.25, vLifeRatio);
    FragColor = vec4(color, alpha);
}