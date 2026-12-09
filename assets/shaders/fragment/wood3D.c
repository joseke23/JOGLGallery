#version 330 core

// Set from Material

uniform vec3 mWoodDark;
uniform vec3 mWoodLight;
uniform float mSpecular;
uniform float mShininess;
uniform float time;
uniform sampler2D noiseOverlayTex;

// Structs Used
struct Light
{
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
vec3 CalcLightContribution(Light light, vec3 normal, vec3 position, vec3 viewDir, vec3 procColor)
{
    // Normalised vector between light and frag pos (unless directional)
    vec3 lightDir = normalize(
        light.type == 0
            ? -light.direction
            : light.position - position);

    float distance = distance(light.position, position);
    // Only clamps negative so that stupid attenuations fail loud
    float attenuation = max(light.attenuation.x + light.attenuation.y * distance + light.attenuation.z * pow(distance, 2.0), 0);

    // All lights, even spotlights, contribute to ambient equally
    vec3 ambient = light.color * procColor * 0.05f / highestIntensity;

    // gives the cosine of the angle between light direction and light-frag vector
    float diffAngle = dot(-lightDir, normalize(light.direction));
    float cutoffDiff = light.innerConeLimit - light.outerConeLimit;
    cutoffDiff = cutoffDiff == 0 ? 0.00000001 : cutoffDiff;
    float directionalIntensity = light.type == 2 ? clamp((diffAngle - light.outerConeLimit) / cutoffDiff, 0.0, 1.0) : 1.0;

    // gives the cosine of the angle between normal and light direction
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = procColor * light.color * diff * directionalIntensity * attenuation / highestIntensity; //

    vec3 reflectDir = reflect(-lightDir, normal);
    vec3 specular = pow(max(dot(viewDir, reflectDir), 0.0), mShininess) * light.color * mSpecular * procColor;

    vec3 result = ambient + diffuse + specular;
    return result;
}

// adapted from https://stackoverflow.com/questions/4200224/random-noise-functions-for-glsl
float rand(vec3 co)
{
    return fract(sin(dot(co, vec3(12.9898, 78.233, 47.9335))) * 43758.5453);
}

vec3 randGrad(vec3 pos)
{
    vec3 grad = vec3(
        dot(pos, vec3(12.9898, 78.233, 72.8216)),
        dot(pos, vec3(55.38254, 183.326, 237.816)),
        dot(pos, vec3(5.7892, 67.6767, 42.069)));
    return normalize(-1.0 + 2.0 * fract(sin(grad) * 43758.5453));
}

vec3 interpol(vec3 pos)
{
    return pos * pos * pos * (pos * (pos * 6.0 - 15.0) + 10.0);
}

float perlin(vec3 pos)
{
    vec3 whole = floor(pos);
    vec3 frac = fract(pos);

    vec3 g000 = randGrad(whole + vec3(0.0, 0.0, 0.0));
    vec3 g001 = randGrad(whole + vec3(0.0, 0.0, 1.0));
    vec3 g010 = randGrad(whole + vec3(0.0, 1.0, 0.0));
    vec3 g011 = randGrad(whole + vec3(0.0, 1.0, 1.0));
    vec3 g100 = randGrad(whole + vec3(1.0, 0.0, 0.0));
    vec3 g101 = randGrad(whole + vec3(1.0, 0.0, 1.0));
    vec3 g110 = randGrad(whole + vec3(1.0, 1.0, 0.0));
    vec3 g111 = randGrad(whole + vec3(1.0, 1.0, 1.0));

    float n000 = dot(g000, frac - vec3(0.0, 0.0, 0.0));
    float n001 = dot(g001, frac - vec3(0.0, 0.0, 1.0));
    float n010 = dot(g010, frac - vec3(0.0, 1.0, 0.0));
    float n011 = dot(g011, frac - vec3(0.0, 1.0, 1.0));
    float n100 = dot(g100, frac - vec3(1.0, 0.0, 0.0));
    float n101 = dot(g101, frac - vec3(1.0, 0.0, 1.0));
    float n110 = dot(g110, frac - vec3(1.0, 1.0, 0.0));
    float n111 = dot(g111, frac - vec3(1.0, 1.0, 1.0));

    // Interpolation
    vec3 interpolConst = interpol(frac);

    float x00 = mix(n000, n100, interpolConst.x);
    float x10 = mix(n010, n110, interpolConst.x);
    float x01 = mix(n001, n101, interpolConst.x);
    float x11 = mix(n011, n111, interpolConst.x);

    float y0 = mix(x00, x10, interpolConst.y);
    float y1 = mix(x01, x11, interpolConst.y);

    return mix(y0, y1, interpolConst.z);
}

float perlinNoise(vec3 pos, int octaves, float persistence)
{
    float total = 0.0;
    float frequency = 1.0;
    float amplitude = 1.0;
    float maxValue = 0.0;

    for (int i = 0; i < octaves; i++)
    {
        total += perlin(pos * frequency) * amplitude;
        maxValue += amplitude;

        amplitude *= persistence;
        frequency *= 2.0;
    }

    return total / maxValue;
}
vec3 getWood(vec3 pos)
{
    float dist = length(pos.xz * 2.0) + perlinNoise(pos * 1.5 + vec3(0.0, time, 0.0), 3, 0.5) * 0.2;
    // dist = 1.0;

    float ring = smoothstep(0.0, 1.0, fract(dist * 10.0));
    float grain = rand(vec3(floor(pos.x * 400), floor(pos.y * 400), floor(pos.z * 50))) * 0.2;
    float knot = 0; // smoothstep(0.60, 0.75, rand(vec3(perlinNoise(pos * vec3(2.0, 2.0, 0.6), 2, 0.5)))) * 0.5;
    float overlayTexFloat = 1 - texture(noiseOverlayTex, vec2(aTexCoord.y, aTexCoord.x) * 3).r;
    bool onScreen = aTexCoord.x >= 0.33 && aTexCoord.x <= 0.66 && aTexCoord.y >= 0.33 && aTexCoord.y <= 0.66;
    overlayTexFloat = onScreen ? overlayTexFloat : 0.0;
    float endDarkness = ring - grain + knot + overlayTexFloat;
    vec3 final = mix(mWoodLight, mWoodDark, endDarkness);
    // final = mPosition / 2.0;
    return final;
}

// -----MAIN-----
void main()
{
    vec3 norm = normalize(aNormal);
    vec3 viewDir = normalize(viewPos - aPosition);
    vec3 result = vec3(0.0);

    vec3 genColor = getWood(mPosition / 2) * vec3(1.0, 1.0, 1.0);

    for (int i = 0; i < numLights; i++)
        result += CalcLightContribution(lights[i], norm, mPosition, viewDir, genColor);

    vec3 emmission = vec3(0);

    result = result + emmission;

    fragColor = vec4(result, 1.0);
}