#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform int  useVertexColor = 0;
uniform vec3 objectColor    = vec3(0.385, 0.647, 0.812);
uniform vec3 ambientLight   = vec3(1.0);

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

    vec3 ambient = ambientLight * baseColor;

    fragColor = vec4(ambient, 1.0);
}