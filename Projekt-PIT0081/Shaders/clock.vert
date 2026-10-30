#version 330 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 color;      

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform mat3 normalMatrix; 
uniform float time;

out vec3 baseColor;
out vec3 worldPosition;
out vec3 fragNormal;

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
    float speed = 2.0;

    if (isPart(vec3(1.0, 1.0, 1.0))) 
    {
        baseColor = vec3(1.0, 1.0, 1.0);                            
    } 
    else if (isPart(vec3(1.0, 1.0, 0.0))) 
    {
        baseColor = vec3(5.0, 195.0, 222.0) / 255.0;                
    } 
    else if (isPart(vec3(1.0, 0.0, 0.0))) 
    {
        baseColor = vec3(0.85, 0.0, 0.0);  
        localPos = rotateZ(time * speed) * localPos;                          
    } 
    else if (isPart(vec3(0.0, 1.0, 0.0))) 
    {
        baseColor = vec3(0.05);                                      
        localPos = rotateZ(time * (speed / 60.0)) * localPos;
    } 
    else if (isPart(vec3(0.0, 0.0, 1.0))) 
    {
        baseColor = vec3(0.05);
        localPos = rotateZ(time * (speed / 720.0)) * localPos;
    } 
    else 
    {
        baseColor = vec3(0.60);                                      
    }

    vec4 wPos = modelMatrix * localPos;
    worldPosition = wPos.xyz;
    fragNormal = normalize(normalMatrix * normal);
    
    gl_Position = projectionMatrix * viewMatrix * wPos;
}