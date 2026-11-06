#version 330 core

in vec2 uv;

uniform sampler2D textureUnitID;
uniform vec3  lightColor;
uniform float ambientStrength;

out vec4 fragColor;

void main()
{
    vec4 tex = texture(textureUnitID, uv);
    vec3 ambient = ambientStrength * lightColor * tex.rgb;
    fragColor = vec4(ambient, tex.a);
}