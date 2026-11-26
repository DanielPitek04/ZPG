#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 color;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat3 normalMatrix;
uniform float time;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;

bool isPart(vec3 id)
{
    return distance(color, id) < 0.1;
}

mat4 rotateZ(float angle)
{
    float c = cos(angle);
    float s = sin(angle);
    return mat4(
        c, -s, 0.0, 0.0,
        s,  c, 0.0, 0.0,
        0.0, 0.0, 1.0, 0.0,
        0.0, 0.0, 0.0, 1.0
    );
}

void main()
{
    vec4 localPos = vec4(position, 1.0);
    vec3 localNormal = normal;
    mat4 rot = mat4(1.0);
    float speed = 2.0;

    if (isPart(vec3(1.0, 1.0, 1.0)))
    {
        vertexColor = vec3(1.0);
    }
    else if (isPart(vec3(1.0, 1.0, 0.0)))
    {
        vertexColor = vec3(5.0, 195.0, 222.0) / 255.0;
    }
    else if (isPart(vec3(1.0, 0.0, 0.0)))
    {
        vertexColor = vec3(0.85, 0.0, 0.0);
        rot = rotateZ(time * speed);
    }
    else if (isPart(vec3(0.0, 1.0, 0.0)))
    {
        vertexColor = vec3(0.05);
        rot = rotateZ(time * (speed / 60.0));
    }
    else if (isPart(vec3(0.0, 0.0, 1.0)))
    {
        vertexColor = vec3(0.05);
        rot = rotateZ(time * (speed / 720.0));
    }
    else
    {
        vertexColor = vec3(0.60);
    }

    localPos = rot * localPos;
    localNormal = mat3(rot) * localNormal;

    vec4 wPos = modelMatrix * localPos;
    worldPosition = wPos.xyz / wPos.w;
    worldNormal = normalize(normalMatrix * localNormal);

    gl_Position = projectionMatrix * viewMatrix * wPos;
}