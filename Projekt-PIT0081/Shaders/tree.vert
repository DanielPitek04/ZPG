#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 fragNormal;
out vec3 baseColor;

void main()
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
    fragNormal = normal; 

    if (gl_VertexID > 36443)
    {
        float posFactor = sin(modelMatrix[3].x * 5.0 + modelMatrix[3].z * 3.0);
        float h = posFactor * 0.5 + 0.5;

        baseColor = vec3(0.05 + 0.10 * h, 0.35 + 0.45 * h, 0.05 + 0.10 * h);
    }
    else
    {
        baseColor = vec3(0.40, 0.25, 0.10);
    }
}