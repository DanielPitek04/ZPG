#version 330 core

in vec3 vertexColor;

uniform int u_isHighlighted;

out vec4 fragColor;

void main()
{
    if (u_isHighlighted == 1)
    {
        fragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
    else
    {
        fragColor = vec4(vertexColor, 1.0); 
    }
}