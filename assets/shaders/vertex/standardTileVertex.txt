#version 330 core


uniform int tileX;
uniform int tileY;
// Camera
uniform mat4 mvpMatrix;
uniform mat4 modelMatrix;

// From Vertex Data
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 uv;

// Output
out vec3 aPosition;
out vec3 aNormal;
out vec2 aTexCoord;


void main()
{
    gl_Position = mvpMatrix * vec4(position, 1.0);
    aPosition = vec3(modelMatrix * vec4(position, 1.0));
    aNormal = mat3(transpose(inverse(modelMatrix))) * normal;

    aTexCoord = vec2(uv.x*tileX,(1-uv.y)*tileY);
    
}