#version 330 core

in vec3 fragNormal;
in vec3 baseColor;

uniform int u_isHighlighted; 

out vec4 FragColor;

void main()
{
    float shade = 0.3 + 0.7 * abs(fragNormal.y);

    if (u_isHighlighted == 1)
    {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
    else
    {
        FragColor = vec4(shade * baseColor, 1.0);
    }
}