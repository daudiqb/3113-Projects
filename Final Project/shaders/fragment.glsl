#version 330

const float LINEAR_TERM = 0.00003;
const float QUADRATIC_TERM = 0.00003;
const float MIN_BRIGHTNESS = 0.05;

const float LOW_HEALTH = 0.3;
const float BLEED_EDGE  = 450.0;
const float BLEED_WIDTH = 400.0;
const float MAX_RED = 0.45;
const vec3 BLOOD = vec3(0.8, 0.05, 0.05);

uniform sampler2D texture0;
uniform vec2 lightPosition;
uniform int isDark;
uniform int isLowHealth;
uniform float healthRatio;

in vec2 fragTexCoord;
in vec2 fragPosition;
in vec4 fragColor;

out vec4 finalColor;

float attenuate(float distance, float linearTerm, float quadraticTerm)
{
    float attenuation = 1.0 / (1.0 + 
                               linearTerm * distance + 
                               quadraticTerm * distance * distance);

    return max(attenuation, MIN_BRIGHTNESS);
}

void main()
{
    vec4 color = texture(texture0, fragTexCoord) * fragColor;
    float distanceToDroid = distance(lightPosition, fragPosition);

    if (isDark == 1)
    {
        float brightness = attenuate(distanceToDroid, LINEAR_TERM, QUADRATIC_TERM);
        color.rgb = color.rgb * brightness;
    }

    if (isLowHealth == 1)
    {
        float edge = BLEED_EDGE * healthRatio / LOW_HEALTH;
        float red  = (distanceToDroid - edge) / BLEED_WIDTH;

        if (red < 0.0)     red = 0.0;
        if (red > MAX_RED) red = MAX_RED;

        color.rgb = color.rgb * (1.0 - red) + BLOOD * red;
    }

    finalColor = color;
}