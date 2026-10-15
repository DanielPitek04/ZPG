#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec4 inColor; 
layout(location = 2) in vec3 normal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec4 vertexColor; 

void main()
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vec4(position, 1.0);
    vertexColor = vec4(0.05, 0.3, 0.05, 1.0);
}