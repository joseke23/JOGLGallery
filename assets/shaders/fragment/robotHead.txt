#version 330 core

// Set from Material
uniform sampler2D diffuseTex;
uniform sampler2D specularTex;
uniform sampler2D emmissiveTex;

uniform vec3 mAmbient;
uniform vec3 mDiffuse;
uniform vec3 mSpecular;
uniform float mShininess;

uniform vec3 headColor;
uniform float percentage;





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
in vec3 mPosition;

// ----- OUTPUT ------
out vec4 fragColor;

// -----Helper Function-----
vec3 CalcLightContribution(Light light, vec3 normal, vec3 position, vec3 viewDir)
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
    vec3 ambient =light.color  * mAmbient * vec3 (texture(diffuseTex, aTexCoord)) *0.05f/highestIntensity;


    // gives the cosine of the angle between light direction and light-frag vector
    float diffAngle = dot (-lightDir, normalize(light.direction));
    float cutoffDiff = light.innerConeLimit - light.outerConeLimit;
    cutoffDiff= cutoffDiff == 0? 0.00000001:cutoffDiff;
    float directionalIntensity = light.type == 2 ? clamp ((diffAngle-light.outerConeLimit)/cutoffDiff, 0.0, 1.0): 1.0; 

    //gives the cosine of the angle between normal and light direction
    float diff = max(dot(normal, lightDir), 0.0);
    float interpolation = min(2-(mPosition.y/2+0.5)-percentage,1.0);
    vec3 diffuse =  light.color * diff  * mDiffuse * vec3(texture(diffuseTex,aTexCoord)) * directionalIntensity *attenuation/highestIntensity; //
    diffuse = diffuse*interpolation+headColor*(1-interpolation);
    vec3 reflectDir = reflect(-lightDir, aNormal);
    vec3 specular = min(pow(max(dot(viewDir, reflectDir), 0.0), mShininess) *light.color,1.0) * vec3(texture(specularTex,aTexCoord))*mSpecular * directionalIntensity;
    

    vec3 result = min(ambient + diffuse + specular,1.0);
    return result;
}

// -----MAIN-----
void main()
{
    vec3 norm = normalize (aNormal);
    vec3 viewDir = normalize(viewPos - aPosition);
    vec3 result = vec3(0.0);

    for(int i = 0; i < numLights; i++)
        result +=CalcLightContribution(lights[i], norm, aPosition, viewDir);
    
    vec3 emmission = vec3(texture(emmissiveTex,aTexCoord));

    result = result + emmission;

    fragColor = vec4 (result,1.0);
}