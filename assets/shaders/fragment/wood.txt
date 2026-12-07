#version 330 core

// Set from Material
uniform sampler2D diffuseTex;

uniform vec3 mWoodColor;
uniform float mSpecular;
uniform float mShininess;





// Structs Used
struct Light {
    vec3 position;
    vec3 color;
    int type; // Since enums dont exist. 0 is directional, 1 is point, 2 is Spot
    vec3 direction;
    vec3 attenuation;
    float innerConeLimit; // Limits instead of angle
    float outerConeLimit;
};

// -----UNIFORMS-----
// Camera 
uniform vec3 viewPos;

// Light
#define MAX_LIGHTS 5 // Could be higher but should be enough
uniform Light lights[MAX_LIGHTS];
uniform int numLights;
uniform float highestIntensity;

// -----VERTEX SHADER-----
in vec3 aPosition;
in vec3 aNormal;
in vec2 aTexCoord;

// ----- OUTPUT ------
out vec4 fragColor;

// -----Helper Function-----
vec3 CalcLightContribution(Light light, vec3 normal, vec3 position, vec3 viewDir, vec3 procColor)
{
    // Normalised vector between light and frag pos (unless directional)
    vec3 lightDir = normalize(
    light.type == 0
        ? -light.direction
        : light.position - position
        );

    float distance = distance(light.position, position);
    // Only clamps negative so that stupid attenuations fail loud
    float attenuation = max(light.attenuation.x + light.attenuation.y * distance + light.attenuation.z * pow(distance, 2.0),0);

    // All lights, even spotlights, contribute to ambient equally
    vec3 ambient =light.color  * mWoodColor *procColor *0.05f/highestIntensity;


    // gives the cosine of the angle between light direction and light-frag vector
    float diffAngle = dot (-lightDir, normalize(light.direction));
    float cutoffDiff = light.innerConeLimit - light.outerConeLimit;
    cutoffDiff= cutoffDiff == 0? 0.00000001:cutoffDiff;
    float directionalIntensity = light.type == 2 ? clamp ((diffAngle-light.outerConeLimit)/cutoffDiff, 0.0, 1.0): 1.0; 

    //gives the cosine of the angle between normal and light direction
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse =  procColor*light.color * diff  * mWoodColor * directionalIntensity* attenuation/highestIntensity; //

    vec3 reflectDir = reflect(-lightDir, normal);
    vec3 specular = pow(max(dot(viewDir, reflectDir), 0.0), mShininess) *light.color*mSpecular * procColor;
    

    vec3 result = ambient + diffuse + specular;
    return result;
}
// From https://stackoverflow.com/questions/4200224/random-noise-functions-for-glsl
float rand(vec2 co){
    return fract(sin(dot(co, vec2(12.9898, 78.233))) * 43758.5453);
}

// -----MAIN-----
void main()
{
    vec3 norm = normalize (aNormal);
    vec3 viewDir = normalize(viewPos - aPosition);
    vec3 result = vec3(0.0);

    vec3 genColor = vec3(1-clamp((pow( fract(aPosition.x*4 + rand(vec2(floor(aPosition.z*10),floor(aPosition.x*10)))*sin(aPosition.z*10)/10 ) ,2)) ,0,1));


    for(int i = 0; i < numLights; i++)
        result +=CalcLightContribution(lights[i], norm, aPosition, viewDir,genColor);
    
    vec3 emmission = vec3(0);

    result = result + emmission;

    fragColor = vec4 (result,1.0);
}