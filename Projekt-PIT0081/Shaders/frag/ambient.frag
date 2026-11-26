#version 330 core

in vec3 vertexColor;

uniform int   useVertexColor;
uniform vec3  objectColor;
uniform vec3  lightColor = vec3(1.0); 
uniform float ambientStrength;
uniform int u_isHighlighted;

out vec4 fragColor;

void main()
{
    vec3 baseColor;
    if (useVertexColor == 1)
    {
        baseColor = vertexColor;
    }
    else
    {
        baseColor = objectColor;
    }

    vec3 ambient = ambientStrength * lightColor * baseColor;

    if (u_isHighlighted == 1)
    {
        fragColor = vec4(1.0, 0.0, 0.0, 1.0);     
    }
    else
    {
        fragColor = vec4(ambient, 1.0); 
    }
}