#version 330 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

uniform int   useVertexColor;
uniform vec3  objectColor;
uniform vec3  attenuationCoeffs;
uniform vec3  lightPosition;
uniform vec3  lightColor = vec3(1.0);
uniform float ambientStrength;
uniform int   u_isHighlighted;

out vec4 fragColor;

float attenuation(float d, vec3 coeffs)
{
    float att = 1.0 / (coeffs.x + coeffs.y * d + coeffs.z * d * d);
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
    float att = attenuation(dist, attenuationCoeffs);

    vec3 ambient = ambientStrength * lightColor * baseColor;
    vec3 diffuse = diffuseFactor * lightColor * baseColor;


    if (u_isHighlighted == 1)
    {
        fragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
    else
    {
        fragColor = vec4(ambient + diffuse * att, 1.0);
    }
}