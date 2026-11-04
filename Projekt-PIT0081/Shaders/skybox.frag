#version 330 core
in vec3 TexCoord;
out vec4 fragColor;

uniform samplerCube textureUnitID; 

void main()
{
    fragColor = texture(textureUnitID, TexCoord);
}