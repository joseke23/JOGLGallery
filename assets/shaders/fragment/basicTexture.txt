#version 330 core

in vec2 aTexCoord;

out vec4 FragColor;

uniform sampler2D ourTexture;

void main()
{
    FragColor = vec4 (texture (ourTexture, aTexCoord).rgb,1.0);
    //FragColor = vec4(0.5,0.5,0.5,1.0);
}