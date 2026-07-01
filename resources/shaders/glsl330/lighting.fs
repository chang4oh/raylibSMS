#version 330

// Input vertex attributes (from vertex shader)
in vec3 fragPosition;             // Fragment/world position used for lighting
in vec2 fragTexCoord;             // UV coordinates for texture lookup
in vec4 fragColor;                // Color passed from the vertex shader
in vec3 fragNormal;               // Normal vector passed from the vertex shader

// Input uniform values
uniform sampler2D texture0;       // Base texture
uniform vec4 colDiffuse;          // Diffuse tint from the engine/application

// Output fragment color
out vec4 finalColor;              // Final pixel color written to the framebuffer

// NOTE: Add your custom variables here

#define MAX_LIGHTS 4
#define LIGHT_DIRECTIONAL 0
#define LIGHT_POINT 1

struct Light {
    int enabled;                  // 1 if this light is active, 0 otherwise
    int type;                     // Light type: directional or point
    vec3 position;                // Light position in world space
    vec3 target;                  // Directional light target point
    vec4 color;                   // Light color and intensity
};

// Input lighting values
uniform Light lights[MAX_LIGHTS]; // Array of lights supplied by CPU code
uniform vec4 ambient;             // Ambient light contribution
uniform vec3 viewPos;             // Camera position in world space

void main()
{
    // Texel color fetching from texture sampler
    vec4 texelColor = texture(texture0, fragTexCoord);
    vec3 lightDot = vec3(0.0);
    vec3 normal = normalize(fragNormal);
    vec3 viewD = normalize(viewPos - fragPosition);
    vec3 specular = vec3(0.0);

    vec4 tint = colDiffuse*fragColor;

    // NOTE: Implement here your fragment shader code
    for (int i = 0; i < MAX_LIGHTS; i++)
    {
        if (lights[i].enabled == 1)
        {
            vec3 light = vec3(0.0);

            if (lights[i].type == LIGHT_DIRECTIONAL)
                light = -normalize(lights[i].target - lights[i].position);

            if (lights[i].type == LIGHT_POINT)
                light = normalize(lights[i].position - fragPosition);

            float NdotL = max(dot(normal, light), 0.0);
            lightDot += lights[i].color.rgb*NdotL;

            float specCo = 0.0;
            if (NdotL > 0.0) specCo = pow(max(0.0, dot(viewD, reflect(-(light), normal))), 16.0); // 16 refers to shine
            specular += specCo;
        }
    }

    finalColor = (texelColor*((tint + vec4(specular, 1.0))*vec4(lightDot, 1.0)));
    finalColor += texelColor*(ambient/10.0)*tint;

    // Gamma correction
    finalColor = pow(finalColor, vec4(1.0/2.2));
}