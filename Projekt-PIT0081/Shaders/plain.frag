#version 330 core

uniform int   u_isHighlighted;

out vec4 fragColor;

void main()
{
    if (u_isHighlighted == 1)
    {
        fragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
    else
    {
        fragColor = vec4(0.25, 0.40, 0.18, 1.0);   
    }  
}