#version 330 core

out vec4 FragColor;

uniform sampler2D textureUnitID;
uniform int u_isHighlighted; 

in vec2 uv;

void main()
{
    vec4 texColor = texture(textureUnitID, uv);

    if (u_isHighlighted == 1)
    {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0); 
    }
    else
    {
        FragColor = texColor; 
    }
}