#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat3 normalMatrix;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

void main()
{
    vec4 wPos = modelMatrix * vec4(position, 1.0);
    worldPosition = wPos.xyz;
    worldNormal = normalize(normalMatrix * normal);

    gl_Position = projectionMatrix * viewMatrix * wPos;

    if (gl_VertexID > 36443)
    {
        float posFactor = sin(modelMatrix[3].x * 5.0 + modelMatrix[3].z * 3.0);
        float h = posFactor * 0.5 + 0.5;
        vertexColor = vec3(0.05 + 0.10 * h, 0.35 + 0.45 * h, 0.05 + 0.10 * h);
    }
    else
    {
        vertexColor = vec3(0.40, 0.25, 0.10);
    }
}