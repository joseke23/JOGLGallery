#version 330 core

in vec2 aTexCoord;
in vec3 aPosition;

out vec4 FragColor;

uniform sampler2D skyboxTex;
uniform int face; // 0-3 front to left, 4 up 5 down

void main()
{
    vec2 texSub = vec2(aTexCoord.x/4.0,aTexCoord.y/3.0);
    texSub.y += face<=3 ? 1.0/3.0 : (face == 5 ? 2.0/3.0:0.0);
    texSub.x += face<=3? face/4.0 : 1.0/4.0;
    float distance = distance(aPosition, vec3(0.0))/75;
    vec3 fogColor = texture (skyboxTex, texSub).rgb;
    FragColor = vec4 (texture (skyboxTex, texSub).rgb*(1-distance) + distance*fogColor,1.0);
}