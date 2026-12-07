#version 330 core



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
flat out int faceNum; // uniform int face; // 0-3 front to left, 4 up 5 down


void main()
{
    gl_Position = mvpMatrix * vec4(position, 1.0);
    aPosition = vec3(modelMatrix * vec4(position, 1.0));
    aNormal = mat3(transpose(inverse(modelMatrix))) * normal;
    if (normal.y > normal.x && normal.y > normal.z)
        faceNum = normal.y > 0.0 ? 4 : 5;
    else if (normal.z >= normal.x)
        faceNum = normal.z > 0.0 ? 0 : 2;
    else
        faceNum = normal.x > 0.0 ? 1 : 3; 

    aTexCoord = vec2(uv.x,1-uv.y);
    
}