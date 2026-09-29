#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform vec3 u_translate = vec3(0.0, 0.0, 0.0);
uniform float u_scale = 0.6;
uniform float u_angle = 0.0;

out vec3 vertexColor; 

void main()
{
    vec3 scaledPos = position * u_scale;

    float c = cos(u_angle);
    float s = sin(u_angle);
    float x_rot = c * scaledPos.x + s * scaledPos.z;
    float y_rot = scaledPos.y;
    float z_rot = -s * scaledPos.x + c * scaledPos.z;
    vec3 rotatedPos = vec3(x_rot, y_rot, z_rot);

    vec3 finalPos = rotatedPos + u_translate;

    gl_Position = vec4(finalPos, 1.0);
    vertexColor = abs(normal); 
}