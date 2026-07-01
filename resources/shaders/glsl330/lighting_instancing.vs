#version 330

// Input vertex attributes
in vec3 vertexPosition;           // Per-vertex position (x, y, z)
in vec2 vertexTexCoord;           // Per-vertex UV coordinates for texture sampling
in vec3 vertexNormal;             // Per-vertex normal used for lighting
//in vec4 vertexColor;            // Not required here; vertex colors are unused

in mat4 instanceTransform;        // Per-instance transform matrix (instancing)

// Input uniform values
uniform mat4 mvp;                 // Model-View-Projection matrix
uniform mat4 matNormal;           // Matrix used to transform normals correctly

// Output vertex attributes (to fragment shader)
out vec3 fragPosition;            // Transformed position passed to fragment shader
out vec2 fragTexCoord;            // UV coordinates passed through unchanged
out vec4 fragColor;               // White color used as a default tint source
out vec3 fragNormal;              // Transformed normal passed to fragment shader

// NOTE: Add your custom variables here

void main()
{
    // Send vertex attributes to fragment shader
    fragPosition = vec3(instanceTransform*vec4(vertexPosition, 1.0));
    fragTexCoord = vertexTexCoord;
    fragColor = vec4(1.0);
    fragNormal = normalize(vec3(matNormal*vec4(vertexNormal, 1.0)));

    // Calculate final vertex position, note that we multiply mvp by instanceTransform
    gl_Position = mvp*instanceTransform*vec4(vertexPosition, 1.0);
}