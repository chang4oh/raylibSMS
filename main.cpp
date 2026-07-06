#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include "CustomCamera.h"
#include "rlImGui.h"
#include "imgui.h"

// Number of cube instances drawn in a single instanced draw call.
#define MAX_INSTANCES 10000

// Vertex shader:
// - receives each cube's local vertex position
// - receives per-instance transform from DrawMeshInstanced
// - receives our custom per-instance color attribute
// - outputs the final clip-space position and color
const char *instancingVertexShader =
    "#version 330\n"
    "in vec3 vertexPosition;\n"
    "in mat4 instanceTransform;\n"
    "in vec4 instanceColor;\n"
    "uniform mat4 matView;\n"
    "uniform mat4 matProjection;\n"
    "out vec4 fragColor;\n"
    "void main()\n"
    "{\n"
    "    fragColor = instanceColor;\n"
    "    gl_Position = matProjection * matView * instanceTransform * vec4(vertexPosition, 1.0);\n"
    "}\n";

// Fragment shader:
// just outputs the interpolated per-instance color.
const char *instancingFragmentShader =
    "#version 330\n"
    "in vec4 fragColor;\n"
    "out vec4 finalColor;\n"
    "void main()\n"
    "{\n"
    "    finalColor = fragColor;\n"
    "}\n";

int main(void)
{
    // Window flags for smoother rendering and resize support.
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);

    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Raylib - 10,000 Instanced Cubes");
    SetTargetFPS(60);

    // Initialize Dear ImGui integration.
    rlImGuiSetup(true);
    ImGuiIO &io = ImGui::GetIO();
    io.FontGlobalScale = 2.0f;
    ImGui::GetStyle().ScaleAllSizes(2.0f);

    // Base raylib camera used by BeginMode3D.
    Camera3D camera = {};
    camera.position = (Vector3){ 60.0f, 40.0f, 60.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // Higher-level controller that manages mouse look and movement behavior.
    CustomCamera customCam = CustomCameraInit(camera);

    // Allocate per-instance transforms and per-instance colors.
    Matrix *transforms = (Matrix *)MemAlloc(MAX_INSTANCES * sizeof(Matrix));
    float *colors = (float *)MemAlloc(MAX_INSTANCES * 4 * sizeof(float));

    // Randomly distribute cubes in space and assign initial colors.
    for (int i = 0; i < MAX_INSTANCES; i++)
    {
        float x = (float)GetRandomValue(-40, 40);
        float y = (float)GetRandomValue(-40, 40);
        float z = (float)GetRandomValue(-40, 40);

        transforms[i] = MatrixTranslate(x, y, z);

        colors[i * 4 + 0] = GetRandomValue(50, 255) / 255.0f;
        colors[i * 4 + 1] = GetRandomValue(50, 255) / 255.0f;
        colors[i * 4 + 2] = GetRandomValue(50, 255) / 255.0f;
        colors[i * 4 + 3] = 1.0f;
    }

    // One cube mesh reused for all instances.
    Mesh cubeMesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    Material material = LoadMaterialDefault();

    // Replace the default shader with our instancing-aware shader pair.
    material.shader = LoadShaderFromMemory(instancingVertexShader, instancingFragmentShader);

    // Query the custom vertex attribute location for instanceColor.
    int colorLoc = GetShaderLocationAttrib(material.shader, "instanceColor");

    // Upload the color array as a dynamic GPU vertex buffer.
    unsigned int colorVboId = rlLoadVertexBuffer(colors, MAX_INSTANCES * 4 * sizeof(float), true);

    // Bind our custom color VBO to the mesh VAO as a per-instance attribute.
    rlEnableVertexArray(cubeMesh.vaoId);
    rlEnableVertexBuffer(colorVboId);
    rlSetVertexAttribute(colorLoc, 4, RL_FLOAT, 0, 0, 0);
    rlEnableVertexAttribute(colorLoc);
    rlSetVertexAttributeDivisor(colorLoc, 1);
    rlDisableVertexBuffer();
    rlDisableVertexArray();

    float colorUpdateTimer = 0.0f;
    const float colorUpdateInterval = 0.1f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        colorUpdateTimer += dt;

        // Update custom controller, which writes new view data into camera.
        CustomCameraUpdate(&customCam, &camera, dt);

        // Periodically randomize colors and push them to the GPU buffer.
        if (colorUpdateTimer >= colorUpdateInterval)
        {
            for (int i = 0; i < MAX_INSTANCES; i++)
            {
                colors[i * 4 + 0] = GetRandomValue(50, 255) / 255.0f;
                colors[i * 4 + 1] = GetRandomValue(50, 255) / 255.0f;
                colors[i * 4 + 2] = GetRandomValue(50, 255) / 255.0f;
                colors[i * 4 + 3] = 1.0f;
            }

            rlUpdateVertexBuffer(colorVboId, colors, MAX_INSTANCES * 4 * sizeof(float), 0);
            colorUpdateTimer = 0.0f;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Render the 3D scene.
        BeginMode3D(camera);
        DrawGrid(20, 5.0f);
        DrawMeshInstanced(cubeMesh, material, transforms, MAX_INSTANCES);
        EndMode3D();

        // Overlay debug text and controls.
        DrawFPS(10, 10);
        DrawText("Hold RMB to rotate, release RMB for free cursor", 10, 40, 20, DARKGRAY);
        DrawText("TAB switch mode | Editor: ground move | Fly: camera-direction move", 10, 65, 20, GRAY);

        rlImGuiBegin();
        CustomCameraDrawImGuiControls(&customCam, &camera);
        rlImGuiEnd();

        EndDrawing();
    }

    // Make sure the OS cursor is restored before exiting.
    EnableCursor();

    // Cleanup GPU and heap resources.
    rlImGuiShutdown();
    rlUnloadVertexBuffer(colorVboId);
    UnloadMaterial(material);
    UnloadMesh(cubeMesh);
    MemFree(transforms);
    MemFree(colors);
    CloseWindow();

    return 0;
}