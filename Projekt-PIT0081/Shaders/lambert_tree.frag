#version 330 core

in vec3 fragNormal;
in vec3 baseColor;
in vec3 worldPosition;

out vec4 fragColor;

uniform vec3 lightPosition;
uniform vec3 lightColor;
uniform vec3 attenuationCoeffs;
uniform float ambientStrength; 
uniform int   u_isHighlighted;

float attenuation(float d, vec3 coeffs)
{
    float att = 1.0 / (coeffs.x + coeffs.y * d + coeffs.z * d * d);
    return clamp(att, 0.0, 1.0);
}

void main()
{
    vec3 ambient = ambientStrength * baseColor;

    vec3 norm = normalize(fragNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);
    float dotLN = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = dotLN * lightColor * baseColor;

    float dist = length(lightPosition - worldPosition);
    float att = attenuation(dist, attenuationCoeffs);

    if (u_isHighlighted == 1)
    {
        fragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
    else
    {
        fragColor = vec4(ambient + (diffuse * att), 1.0);
    }
}