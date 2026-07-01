// #include <print>
#include <iostream>

#include "raylib.h"
#include "raymath.h"
#include "imgui.h"
#include "rlImGui.h"

#define RLIGHTS_IMPLEMENTATION
#include "rlights.h"

#include <stdlib.h>         // Required for: calloc(), free()

// #if defined(PLATFORM_DESKTOP)
     #define GLSL_VERSION            330
// #else   // PLATFORM_ANDROID, PLATFORM_WEB
//     #define GLSL_VERSION            100
// #endif

// #define MAX_INSTANCES  10000
#define MAX_INSTANCES  1000

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------

int main(int argc, char* argv[]) {
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 450;

    // do not set the FLAG_WINDOW_HIGHDPI flag, that scales a low res framebuffer up to the native resolution.
    // use the native resolution and scale your geometry.
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "raylib [shaders] example - mesh instancing");

    // Define the camera to look into our 3d world
    Camera camera = { 0 };
    camera.position = (Vector3){ -125.0f, 125.0f, -125.0f };    // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };              // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };                  // Camera up vector (rotation towards target)
    camera.fovy = 45.0f;                                        // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;                     // Camera projection type

    // Define mesh to be instanced
    Mesh cube = GenMeshCube(1.0f, 1.0f, 1.0f);
    // Mesh cube = GenMeshTorus(10,10,10,10);

    // Define transforms to be uploaded to GPU for instances
    Matrix *transforms = (Matrix *)RL_CALLOC(MAX_INSTANCES, sizeof(Matrix));   // Pre-multiplied transformations passed to rlgl

    //Translate and rotate cubes randomly
    for (int i = 0; i < MAX_INSTANCES; i++)
    {
        Matrix translation = MatrixTranslate((float)GetRandomValue(-50, 50), (float)GetRandomValue(-50, 50), (float)GetRandomValue(-50, 50));
        Vector3 axis = Vector3Normalize((Vector3){ (float)GetRandomValue(0, 360), (float)GetRandomValue(0, 360), (float)GetRandomValue(0, 360) });
        float angle = (float)GetRandomValue(0, 180)*DEG2RAD;
        Matrix rotation = MatrixRotate(axis, angle);

        transforms[i] = MatrixMultiply(rotation, translation);
    }

    // Load lighting shader
    Shader shader = LoadShader(TextFormat("resources/shaders/glsl%i/lighting_instancing.vs", GLSL_VERSION),
                               TextFormat("resources/shaders/glsl%i/lighting.fs", GLSL_VERSION));
    // Get shader locations
    shader.locs[SHADER_LOC_MATRIX_MVP] = GetShaderLocation(shader, "mvp");
    shader.locs[SHADER_LOC_VECTOR_VIEW] = GetShaderLocation(shader, "viewPos");

    // Set shader value: ambient light level
    int ambientLoc = GetShaderLocation(shader, "ambient");
    float ambientColor[4] = { 0.2f, 0.2f, 0.2f, 1.0f };
    SetShaderValue(shader, ambientLoc, ambientColor, SHADER_UNIFORM_VEC4);
    // Create one light
    CreateLight(LIGHT_DIRECTIONAL, (Vector3){ 50.0f, 50.0f, 0.0f }, Vector3Zero(), WHITE, shader);

    // NOTE: We are assigning the intancing shader to material.shader
    // to be used on mesh drawing with DrawMeshInstanced()
    Material matInstances = LoadMaterialDefault();
    matInstances.shader = shader;
    // matInstances.maps[MATERIAL_MAP_DIFFUSE].color = RED;
    matInstances.maps[MATERIAL_MAP_DIFFUSE].color = DARKPURPLE;

    // Load default material (using raylib intenral default shader) for non-instanced mesh drawing
    // WARNING: Default shader enables vertex color attribute BUT GenMeshCube() does not generate vertex colors, so,
    // when drawing the color attribute is disabled and a default color value is provided as input for thevertex attribute
    Material matDefault = LoadMaterialDefault();
    matDefault.maps[MATERIAL_MAP_DIFFUSE].color = BLUE;

    // SetTargetFPS(60);                   // Set our game to run at 60 frames-per-second

    rlImGuiSetup(true);

    bool isQuit = false;

    //----------------------------------------------------------------------------------
    // Main game loop
    //----------------------------------------------------------------------------------

    while (!WindowShouldClose() && !isQuit)        // Detect window close button or ESC key
    {
        UpdateCamera(&camera, CAMERA_ORBITAL);

        // Update the light shader with the camera view position
        float cameraPos[3] = { camera.position.x, camera.position.y, camera.position.z };
        SetShaderValue(shader, shader.locs[SHADER_LOC_VECTOR_VIEW], cameraPos, SHADER_UNIFORM_VEC3);

        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        // Draw cube mesh with default material (BLUE)
        // DrawMesh(cube, matDefault, MatrixTranslate(-10.0f, 0.0f, 0.0f));

        // Draw meshes instanced using material containing instancing shader (RED + lighting),
        // transforms[] for the instances should be provided, they are dynamically
        // updated in GPU every frame, so we can animate the different mesh instances
        DrawMeshInstanced(cube, matInstances, transforms, MAX_INSTANCES);

        // Draw cube mesh with default material (BLUE)
        // DrawMesh(cube, matDefault, MatrixTranslate(10.0f, 0.0f, 0.0f));

        EndMode3D();

        DrawFPS(10, 30);

        // --- imgui begin ---
        rlImGuiBegin();
        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Quit")) {
                    isQuit = true;
                }
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }
        rlImGuiEnd();
        // --- imgui end ---

        EndDrawing();

        // move boxes randomly.
        for (int i = 0; i < MAX_INSTANCES; i++) {
            Matrix translation = MatrixTranslate((float)GetRandomValue(-1, 1), (float)GetRandomValue(-1, 1), (float)GetRandomValue(-1, 1));
            transforms[i] = MatrixMultiply(transforms[i], translation);
        }
        // OR do grid
        //
        // for (int i = 0; i < MAX_INSTANCES; i++) {
        //     int x = i % 20;   // column (0–19), resets every 20
        //     int z = i / 20;   // row (0–49 for 1000 instances)
        //     int y = i % 20;   // height (same pattern as x — a quirky choice)
        //
        //     transforms[i] = MatrixTranslate(
        //         x * 2.0f,                      // spaced 2 units apart on X
        //         1.0f,     // random Y jitter per frame
        //         z * 2.0f                       // spaced 2 units apart on Z
        //     );
        // }

    }

    //--------------------------------------------------------------------------------------
    // De-Initialization
    //--------------------------------------------------------------------------------------
    rlImGuiShutdown();
    RL_FREE(transforms);    // Free transforms

    CloseWindow();          // Close window and OpenGL context

    return 0;
}

