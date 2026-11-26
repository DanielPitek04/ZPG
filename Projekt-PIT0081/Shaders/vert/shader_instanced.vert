#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 color;
layout(location = 3) in mat4 aInstanceMatrix;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);

void main()
{
    vec4 worldPos = aInstanceMatrix * vec4(position, 1.0);
    worldPosition = worldPos.xyz / worldPos.w;

    worldNormal = normalize(mat3(aInstanceMatrix) * normal);

    vertexColor = color;
    gl_Position = projectionMatrix * viewMatrix * worldPos;
}