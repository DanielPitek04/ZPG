#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 color;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

uniform mat4 modelMatrix = mat4(1.0);
uniform mat4 viewMatrix = mat4(1.0);
uniform mat4 projectionMatrix = mat4(1.0);
uniform mat3 normalMatrix = mat3(1.0);

void main()
{
    vec4 worldPos = modelMatrix * vec4(position, 1.0);
    worldPosition = worldPos.xyz / worldPos.w;

    worldNormal = normalize(normalMatrix * normal);

    vertexColor = color;
    gl_Position = projectionMatrix * viewMatrix * worldPos;
}