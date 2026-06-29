// /*  PLANNER
//  *  2. create a 2D ground plane with grid with cells adjustable, with default 1.5m width and height per cell
//  *  3. add a texture to the plane and be able to move the texture
//  *  4. create a camera that can view freely in the 3D space, and R to return to world view
//  *  5. create display plane, perpendicular to the ground plane with the same cell size
//  *  6. adjust display plane to approximate 10 character/line for 3 lines
//  *  6.1 create a text input, test it by displaying the text input to where the display plane is located
//  *  7. create a drone (sphere) .5 meter diameter, and 1.5m diameter for collision detection
//  *  8. create drone input, that will read .csv and move to the location, one drone per truth
//  *  8.1 place the drone input on the ground plane
//  */

#include "raylib.h"
#include "settings.h"
#include <string>
#include <iostream>
#include "rlImGui.h"   // ← gives you rlImGuiBegin/End + rlImGuiSetup/Shutdown
#include "imgui.h"     // ← gives you ImGui::

int main()
{
    std::cout << "Dear ImGui Version: " << ImGui::GetVersion() << std::endl;

    // ─── Window ──────────────────────────────────────────────────────────────
    // FLAG_MSAA_4X_HINT: (Multi-Sample Anti-Aliasing)
    // smooths out jagged edges on your models, shapes, and textures
    //
    // FLAG_VSYNC_HINT: (Vertical Synchronization)
    // locks the game’s frame rate to the refresh rate of your monitor

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE.data());
    // SetTargetFPS(TARGET_FPS);// FLAG_VSYNC_HINT is used instead
    rlImGuiSetup(true);   // ← call once after InitWindow

    // ─── Assets ───────────────────────────────────────────────────────────────
    // Texture: assets/images/texture_s.png
    Texture2D myIMG = LoadTexture((std::string(IMG) + "wc.png").c_str());

    // Font: assets/fonts/AovelSansRounded.ttf
    // Load at a high base size (e.g. 128) so it stays crisp when scaled down.
    // DrawTextEx lets you render at any size from this single loaded font.
    Font myFont = LoadFont((std::string(FONTS_DIR) + "ASansrounded.ttf").c_str());
    // Optional: enable bilinear filtering so the font looks smooth at any size
    // SetTextureFilter(myFont.texture, TEXTURE_FILTER_BILINEAR);

    bool isQuit = false;    // for rlImGui quitting

    // ─── Main loop ───────────────────────────────────────────────────────────
    while (!WindowShouldClose() && !isQuit)
    {
        BeginDrawing();
        ClearBackground(BG_COLOR);

        // ── Draw texture (top-left corner as a test) ──────────────────────
        // Scale it to fill the window while keeping the loop tidy.
        // Swap for DrawTexturePro() later when you need UV offsets / tiling.
        DrawTextureEx(myIMG, { 0.0f, 0.0f }, 0.0f, 1.0f, WHITE);

        // ── Draw FPS counter using the custom font ─────────────────────────
        const char* fpsText = TextFormat("FPS: %d", GetFPS());
        DrawTextEx(myFont, fpsText, { 10.0f, 10.0f }, FONT_SMALL, SPACING, TEXT_COLOR);

        // ── Draw a sample string using the custom font ─────────────────────
        DrawTextEx(myFont, "AovelSansRounded loaded!", { 10.0f, 50.0f },
                    FONT_MEDIUM, SPACING, TEXT_COLOR);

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
    }

    // ─── Cleanup ─────────────────────────────────────────────────────────────
    rlImGuiShutdown();    // ← call once before CloseWindow
    UnloadFont(myFont);          // free font GPU memory
    UnloadTexture(myIMG);  // free texture GPU memory
    CloseWindow();

    return 0;
}