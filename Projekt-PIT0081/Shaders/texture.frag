#version 330 core

out vec4 FragColor;
uniform sampler2D textureUnitID;
in vec2 uv;

void main()
{
    FragColor = texture(textureUnitID, uv);
}