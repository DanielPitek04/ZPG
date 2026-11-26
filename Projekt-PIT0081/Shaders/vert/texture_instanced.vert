#version 330 core

layout (location = 0) in vec3 vertexPosition;
layout (location = 1) in vec3 vertexNormal;
layout (location = 2) in vec2 vertexUV;
layout (location = 3) in mat4 aInstanceMatrix;

out vec2 uv;
out vec3 worldPosition;
out vec3 worldNormal;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

void main()
{
    vec4 worldPos = aInstanceMatrix * vec4(vertexPosition, 1.0);
    worldPosition = worldPos.xyz / worldPos.w;

    worldNormal = normalize(mat3(aInstanceMatrix) * vertexNormal);

    uv = vertexUV;
    gl_Position = projectionMatrix * viewMatrix * worldPos;
}