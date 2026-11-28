#version 330 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 texCoord;
layout (location = 3) in vec3 tangent;
layout (location = 4) in vec3 bitangent;

out vec2 TexCoord;
out vec3 Normal;
out vec3 FragPos;
out mat3 TBN;

uniform float uTime = 0.0;
uniform bool IsFlame = false;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoord = texCoord;
    FragPos = vec3(model * vec4(position, 1.0));

    if (IsFlame)
    {
        float factor = smoothstep(0.25, 0.90, FragPos.y);
        FragPos.x += sin(uTime * 10.0 + FragPos.y * 5.0) * 0.08 * factor;
        FragPos.z += cos(uTime * 8.0 + FragPos.y * 5.0) * 0.08 * factor;
        FragPos.y += sin(uTime * 14.0) * 0.06 * factor;
    }

    mat3 normalMatrix = mat3(transpose(inverse(model)));
    Normal = normalize(normalMatrix * normal);

    vec3 T = normalize(normalMatrix * tangent);
    vec3 N = Normal;
    T = normalize(T - dot(T, N) * N);
    vec3 B = cross(N, T);
    TBN = mat3(T, B, N);

    gl_Position = projection * view * vec4(FragPos, 1.0);
}