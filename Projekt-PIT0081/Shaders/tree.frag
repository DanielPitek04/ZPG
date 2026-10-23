#version 330 core

in vec3 fragNormal;
in vec3 baseColor;
out vec4 fragColor;

void main()
{
    float shade = 0.3 + 0.7 * abs(fragNormal.y);
    fragColor = vec4(shade * baseColor, 1.0);
}