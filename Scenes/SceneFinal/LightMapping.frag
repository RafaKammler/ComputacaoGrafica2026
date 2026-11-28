#version 330 core

in vec2 TexCoord0;
out vec4 FragColor;

uniform sampler2D Texture0;
uniform sampler2D Texture1;
uniform float uTime;

void main()
{
    vec4 diffuse = texture(Texture0, TexCoord0);
    vec3 lightmap = texture(Texture1, TexCoord0).rgb;

    float flicker = 0.92 + 0.08 * sin(uTime * 6.0);
    vec3 ambient = vec3(0.08, 0.10, 0.16);
    vec3 finalLight = ambient + lightmap * 0.65 * flicker;

    FragColor = vec4(diffuse.rgb * finalLight, diffuse.a);
}