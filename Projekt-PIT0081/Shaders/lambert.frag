#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform int  useVertexColor = 0;
uniform vec3 objectColor    = vec3(0.385, 0.647, 0.812);
uniform vec3 lightPosition  = vec3(0.0);
uniform vec3 lightColor     = vec3(1.0);

out vec4 fragColor;

float attenuation(float d, float c, float l, float q)
{
    float att = 1.0 / (c + l * d + q * d * d);
    return clamp(att, 0.0, 1.0);
}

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

    vec3 normalVector = normalize(worldNormal);
    vec3 lightVector  = normalize(lightPosition - worldPosition);

    float diffuseFactor = max(dot(normalVector, lightVector), 0.0);

    float dist = length(lightPosition - worldPosition);
    float att = attenuation(dist, 1.0, 0.09, 0.032);

    vec3 ambient = 0.1 * baseColor;
    vec3 diffuse = diffuseFactor * lightColor * baseColor;

    fragColor = vec4(ambient + diffuse * att, 1.0);
}