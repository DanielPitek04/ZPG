#version 330 core

in vec2 uv;
in vec3 worldPosition;
in vec3 worldNormal;

uniform sampler2D textureUnitID;
uniform vec3  lightPosition;
uniform vec3  lightColor = vec3(1.0);
uniform vec3  cameraPosition;
uniform vec3  attenuationCoeffs;
uniform float shininess;
uniform float specularStrength;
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
    vec4 tex = texture(textureUnitID, uv);
    vec3 baseColor = tex.rgb;

    vec3 normalVector = normalize(worldNormal);
    vec3 lightVector = normalize(lightPosition - worldPosition);
    vec3 viewVector  = normalize(cameraPosition - worldPosition);

    float dotLN = max(dot(normalVector, lightVector), 0.0);

    vec3 ambient = ambientStrength * lightColor * baseColor;
    vec3 diffuse = dotLN * lightColor * baseColor;

    float spec = 0.0;

    if (dotLN > 0.0)
    {
        vec3 halfwayVector = normalize(lightVector + viewVector);
        spec = pow(max(dot(normalVector, halfwayVector), 0.0), max(shininess, 1.0));
    }
    vec3 specular = specularStrength * spec * lightColor;

    float dist = length(lightPosition - worldPosition);
    float att = attenuation(dist, attenuationCoeffs);

    if (u_isHighlighted == 1)
    {
        fragColor = vec4(1.0, 0.0, 0.0, tex.a);
    }
    else
    {
        fragColor = vec4(ambient + (diffuse + specular) * att, tex.a);
    }
}