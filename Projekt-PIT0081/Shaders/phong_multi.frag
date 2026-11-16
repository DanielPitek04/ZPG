#version 330 core
#define MAX_LIGHTS 10

struct LightData 
{
    vec4 position;  
    vec4 direction;  
    vec4 color;     
    vec4 attenuation; 
};

layout (std140) uniform LightBuffer 
{
    LightData lights[MAX_LIGHTS];
};

uniform int   numberOfLights;
uniform int   useVertexColor;
uniform vec3  objectColor;
uniform vec3  cameraPosition;
uniform float shininess;
uniform float specularStrength;
uniform float ambientStrength;
uniform int   u_isHighlighted;

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 vertexColor;

out vec4 fragColor;

float calcAttenuation(float d, vec3 coeffs)
{
    float att = 1.0 / (coeffs.x + coeffs.y * d + coeffs.z * d * d);
    return clamp(att, 0.0, 1.0);
}

vec3 calcLight(LightData light, vec3 normal, vec3 viewDir, vec3 baseColor) 
{
    if (light.direction.w < 0.5)  
    {
        return vec3(0.0);
    }

    int type = int(light.position.w + 0.5);
    vec3 lightDir;
    float att = 1.0;
    float spotIntensity = 1.0;

    if (type == 1) 
    {
        lightDir = normalize(-light.direction.xyz);
    } 
    else 
    {
        vec3 toLight = light.position.xyz - worldPosition;
        float dist = length(toLight);
        lightDir = normalize(toLight);

        att = calcAttenuation(dist, light.attenuation.xyz);

        if (type == 2) 
        {
            float dotLF = dot(normalize(light.direction.xyz), -lightDir);
            float alpha = light.attenuation.w; 
            float beta = light.color.w;        
            spotIntensity = clamp((dotLF - alpha) / (beta - alpha), 0.0, 1.0);
        }
    }

    float dotLN = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = dotLN * light.color.rgb * baseColor;

    float spec = 0.0;
    if (dotLN > 0.0)
    {
        vec3 reflectDir = reflect(-lightDir, normal);
        spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    }

    vec3 specular = specularStrength * spec * light.color.rgb;

    return (diffuse + specular) * att * spotIntensity;
}

void main() 
{
    if (u_isHighlighted == 1) 
    {
        fragColor = vec4(1.0, 0.0, 0.0, 1.0);
        return;
    }

    vec3 baseColor;
    if (useVertexColor == 1)
    {
        baseColor = vertexColor;
    }
    else
    {
        baseColor = objectColor;
    }

    vec3 norm = normalize(worldNormal);
    vec3 viewDir = normalize(cameraPosition - worldPosition);

    vec3 result = ambientStrength * baseColor;

    for (int i = 0; i < numberOfLights && i < MAX_LIGHTS; i++) 
    {
        result += calcLight(lights[i], norm, viewDir, baseColor);
    }

    fragColor = vec4(result, 1.0);
}