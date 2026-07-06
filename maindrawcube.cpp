#include "raylib.h"

#define CUBE_COUNT 1000

// A struct to keep our cube data organized
typedef struct {
    Vector3 position;
    Color color;
} CustomCube;

int main(void)
{
    // 1. Initialize Window
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Raylib - 1000 Random Cubes");

    // 2. Set up the 3D Camera
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 40.0f, 30.0f, 40.0f }; // Camera looking from above/angle
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Looking at the center
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    // 3. Initialize the cubes array
    CustomCube cubes[CUBE_COUNT] = { 0 };

    // Randomize initial positions in a 3D grid area
    for (int i = 0; i < CUBE_COUNT; i++)
    {
        cubes[i].position = (Vector3){
            (float)GetRandomValue(-20, 20),
            (float)GetRandomValue(-20, 20),
            (float)GetRandomValue(-20, 20)
        };
    }

    SetTargetFPS(60);

    // Timer variables to control color change speed (optional)
    float colorUpdateTimer = 0.0f;
    float colorUpdateInterval = 0.1f; // Change colors every 0.1 seconds

    // 4. Main Game Loop
    while (!WindowShouldClose())
    {
        // --- UPDATE ---

        // Update the timer
        colorUpdateTimer += GetFrameTime();

        // Randomize colors constantly (but throttled by the timer so it isn't a blinding strobe)
        // If you truly want them to change EVERY single frame, just remove the 'if' check.
        if (colorUpdateTimer >= colorUpdateInterval)
        {
            for (int i = 0; i < CUBE_COUNT; i++)
            {
                cubes[i].color = (Color){
                    (unsigned char)GetRandomValue(50, 255), // Red (avoiding pure black)
                    (unsigned char)GetRandomValue(50, 255), // Green
                    (unsigned char)GetRandomValue(50, 255), // Blue
                    255                                     // Alpha (fully opaque)
                };
            }
            colorUpdateTimer = 0.0f; // Reset timer
        }

        UpdateCamera(&camera, CAMERA_ORBITAL); // Makes the camera slowly spin around the cubes

        // --- DRAW ---
        BeginDrawing();
            ClearBackground(RAYWHITE);

            BeginMode3D(camera);

                // Loop through and draw all 1000 cubes
                for (int i = 0; i < CUBE_COUNT; i++)
                {
                    DrawCube(cubes[i].position, 1.0f, 1.0f, 1.0f, cubes[i].color);

                    // Optional: Draw black wires around the cubes so they don't blend into a giant blob
                    DrawCubeWires(cubes[i].position, 1.0f, 1.0f, 1.0f, BLACK);
                }

            EndMode3D();

            // Display performance
            DrawFPS(10, 10);
            DrawText("Cubes with constantly randomizing colors!", 10, 40, 20, DARKGRAY);

        EndDrawing();
    }

    // 5. Cleanup
    CloseWindow();

    return 0;
}