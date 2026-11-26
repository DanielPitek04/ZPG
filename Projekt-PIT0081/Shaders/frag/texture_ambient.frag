#version 330 core

in vec2 uv;

uniform sampler2D textureUnitID;
uniform vec3  lightColor = vec3(1.0);
uniform float ambientStrength;
uniform int   u_isHighlighted; 

out vec4 fragColor;

void main()
{
    vec4 tex = texture(textureUnitID, uv);
    vec3 ambient = ambientStrength * lightColor * tex.rgb;

    if (u_isHighlighted == 1)
    {
        fragColor = vec4(1.0, 0.0, 0.0, tex.a); 
    }
    else
    {
        fragColor = vec4(ambient, tex.a);
    }
}