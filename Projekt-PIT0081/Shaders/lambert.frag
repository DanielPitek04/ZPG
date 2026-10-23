#version 330 core
in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform int  useVertexColor = 0;
uniform vec3 objectColor    = vec3(0.385, 0.647, 0.812);
uniform vec3 lightPosition  = vec3(0.0);
uniform vec3 lightColor     = vec3(1.0);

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

    vec3 lightToVector = normalize(lightPosition - worldPosition);
    vec3 normalVector  = normalize(worldNormal);

    float dotProduct = max(dot(lightToVector, normalVector), 0.0);

    vec3 ambient = 0.1 * baseColor;
    vec3 diffuse = dotProduct * lightColor * baseColor;

    fragColor = vec4(ambient + diffuse, 1.0);
}