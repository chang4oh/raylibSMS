#include "raylib.h"
#include "settings.h"
#include "rlgl.h"
#include <string>
#include <iostream>
#include "rlImGui.h"
#include "imgui.h"
#include <math.h>

// ─── Wireframe Sphere ────────────────────────────────────────────────────────
void DrawWireframeSphere(Vector3 center, float radius, int rings, int slices, Color color) {
    // Latitude rings
    for (int i = 1; i < rings; i++) {
        float pitch = ((float)i / rings) * PI - PI / 2.0f;
        float y     = center.y + radius * sinf(pitch);
        float r     = radius   * cosf(pitch);
        for (int j = 0; j < slices; j++) {
            float a0 = ((float)j       / slices) * 2.0f * PI;
            float a1 = ((float)(j + 1) / slices) * 2.0f * PI;
            DrawLine3D(
                { center.x + r * cosf(a0), y, center.z + r * sinf(a0) },
                { center.x + r * cosf(a1), y, center.z + r * sinf(a1) },
                color
            );
        }
    }
    // Longitude slices
    for (int j = 0; j < slices; j++) {
        float angle = ((float)j / slices) * 2.0f * PI;
        float cosA  = cosf(angle);
        float sinA  = sinf(angle);
        for (int i = 0; i < rings; i++) {
            float p0 = ((float)i       / rings) * PI - PI / 2.0f;
            float p1 = ((float)(i + 1) / rings) * PI - PI / 2.0f;
            DrawLine3D(
                { center.x + radius * cosf(p0) * cosA, center.y + radius * sinf(p0), center.z + radius * cosf(p0) * sinA },
                { center.x + radius * cosf(p1) * cosA, center.y + radius * sinf(p1), center.z + radius * cosf(p1) * sinA },
                color
            );
        }
    }
}

int main()
{
    std::cout << "Dear ImGui Version: " << ImGui::GetVersion() << std::endl;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE.data());
    rlImGuiSetup(true);

    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 2.0f;
    ImGui::GetStyle().ScaleAllSizes(2.0f);

    // ─── Assets ──────────────────────────────────────────────────────────────
    Font myFont = LoadFont((std::string(FONTS_DIR) + "ASansrounded.ttf").c_str());

    // ─── Camera ──────────────────────────────────────────────────────────────
    Camera3D camera = { 0 };
    camera.up         = { 0, 1, 0 };
    camera.fovy       = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    float orbitYaw    = 45.0f;
    float orbitPitch  = 45.0f;
    float orbitDist   = 200.0f;
    Vector3 orbitTarget = { 0, 0, 0 };

    // ─── Ground Grid ─────────────────────────────────────────────────────────
    float cellWidth  = 1.5f;
    float cellHeight = 1.5f;
    int   gridCountX = 50;
    int   gridCountZ = 50;

    // ─── Drone ───────────────────────────────────────────────────────────────
    float innerDiameter = 0.5f;
    float outerDiameter = 1.5f;

    // ─── Display Plane ───────────────────────────────────────────────────────────
    float planeCellSize = 1.5f;   // size of each cell in meters (matches ground grid default)
    int   planeCellsX   = 5;
    int   planeCellsZ   = 5;
    float planePosX     = 0.0f;
    float planePosY     = 0.0f;
    float planePosZ     = 0.0f;
    float planeRotation = 0.0f;

    // Total size is always derived — never set manually
    // float planeWidth = planeCellsX * planeCellSize;  ← auto
    // float planeDepth = planeCellsZ * planeCellSize;  ← auto

    // ─── Main loop ───────────────────────────────────────────────────────────
    bool isQuit = false;
    while (!WindowShouldClose() && !isQuit)
    {
        // ── Camera input (only when imgui doesn't want mouse) ─────────────
        if (!ImGui::GetIO().WantCaptureMouse) {
            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                Vector2 delta = GetMouseDelta();
                orbitYaw   += delta.x * 0.1f;
                orbitPitch -= delta.y * 0.1f;
                if (orbitPitch >  89.0f) orbitPitch =  89.0f;
                if (orbitPitch <   1.0f) orbitPitch =   1.0f;
            }
            float scroll = GetMouseWheelMove();
            orbitDist -= scroll * orbitDist * 0.1f;
            if (orbitDist <    1.0f) orbitDist =    1.0f;
            if (orbitDist > 1000.0f) orbitDist = 1000.0f;
        }

        // ── Spherical → cartesian ─────────────────────────────────────────
        float yawRad   = orbitYaw   * DEG2RAD;
        float pitchRad = orbitPitch * DEG2RAD;
        camera.position = Vector3{
            orbitTarget.x + orbitDist * cosf(pitchRad) * sinf(yawRad),
            orbitTarget.y + orbitDist * sinf(pitchRad),
            orbitTarget.z + orbitDist * cosf(pitchRad) * cosf(yawRad)
        };
        camera.target = orbitTarget;

        // ─────────────────────────────────────────────────────────────────────
        BeginDrawing();
        ClearBackground(BG_COLOR);

        BeginMode3D(camera);

            // ── Ground grid ───────────────────────────────────────────────
            float totalWidth = gridCountX * cellWidth;
            float totalDepth = gridCountZ * cellHeight;
            float startX     = -totalWidth / 2.0f;
            float startZ     = -totalDepth / 2.0f;

            for (int i = 0; i <= gridCountX; i++) {
                float x = startX + i * cellWidth;
                DrawLine3D({ x, 0, startZ }, { x, 0, startZ + totalDepth }, GRAY);
            }
            for (int j = 0; j <= gridCountZ; j++) {
                float z = startZ + j * cellHeight;
                DrawLine3D({ startX, 0, z }, { startX + totalWidth, 0, z }, GRAY);
            }
            DrawPlane({ 0, -0.001f, 0 }, { totalWidth, totalDepth }, LIGHTGRAY);

            // ── Display plane + drones ────────────────────────────────────
            rlPushMatrix();
            rlTranslatef(planePosX, planePosY, planePosZ);
            rlRotatef(planeRotation, 0, 1, 0);

            // Derived from cell count × cell size — always exact
            float planeWidth = planeCellsX * planeCellSize;
            float planeDepth = planeCellsZ * planeCellSize;
            float pStartX    = -planeWidth / 2.0f;
            float pStartZ    = -planeDepth / 2.0f;

            // Grid lines
            for (int i = 0; i <= planeCellsX; i++) {
                float x = pStartX + i * planeCellSize;
                DrawLine3D({ x, 0, pStartZ }, { x, 0, pStartZ + planeDepth }, BLUE);
            }
            for (int j = 0; j <= planeCellsZ; j++) {
                float z = pStartZ + j * planeCellSize;
                DrawLine3D({ pStartX, 0, z }, { pStartX + planeWidth, 0, z }, BLUE);
            }

            // Drones — cell center is always start + col*size + size/2
            float halfCell = planeCellSize * 0.5f;
            for (int row = 0; row < planeCellsZ; row++) {
                for (int col = 0; col < planeCellsX; col++) {
                    Vector3 pos = {
                        pStartX + col * planeCellSize + halfCell,   // exact cell center X
                        innerDiameter / 2.0f,                       // sit on plane surface
                        pStartZ + row * planeCellSize + halfCell    // exact cell center Z
                    };
                    DrawSphere(pos, innerDiameter / 2.0f, RED);
                    DrawWireframeSphere(pos, outerDiameter / 2.0f, 8, 12, WHITE);
                }
            }
            rlPopMatrix();

        EndMode3D();

        // ── HUD text ──────────────────────────────────────────────────────
        DrawTextEx(myFont, TextFormat("FPS: %d", GetFPS()),
                   { 20.0f, 60.0f }, FONT_SMALL, SPACING, TEXT_COLOR);

        // ─── ImGui ───────────────────────────────────────────────────────────
        rlImGuiBegin();

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("File")) {
                if (ImGui::MenuItem("Quit")) isQuit = true;
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        // Side panel — pinned to right edge
        float menuBarH   = ImGui::GetFrameHeight();
        ImVec2 panelSize = ImVec2(600, (float)GetRenderHeight() - menuBarH);
        ImVec2 panelPos  = ImVec2((float)GetRenderWidth() - panelSize.x, menuBarH);

        ImGui::SetNextWindowPos(panelPos,   ImGuiCond_Always);
        ImGui::SetNextWindowSize(panelSize, ImGuiCond_Once);    // Once = allows collapse

        ImGuiWindowFlags panelFlags =
            ImGuiWindowFlags_NoResize          |
            ImGuiWindowFlags_NoMove            |
            ImGuiWindowFlags_NoScrollbar       |
            ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,  0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

        if (ImGui::Begin("Settings", nullptr, panelFlags)) {

            // ── Ground grid ───────────────────────────────────────────────
            if (ImGui::CollapsingHeader("Ground Grid")) {
                ImGui::DragFloat("Cell Width",  &cellWidth,  0.1f, 0.1f, 3.0f, "%.1f m");
                ImGui::DragFloat("Cell Height", &cellHeight, 0.1f, 0.1f, 3.0f, "%.1f m");
                ImGui::DragInt("Cells X", &gridCountX, 1, 1, 500);
                ImGui::DragInt("Cells Z", &gridCountZ, 1, 1, 500);
                ImGui::Text("Total: %.1f m x %.1f m", gridCountX * cellWidth, gridCountZ * cellHeight);
            }

            // ── Drone ─────────────────────────────────────────────────────
            if (ImGui::CollapsingHeader("Drone")) {
                ImGui::DragFloat("Inner Diameter", &innerDiameter, 0.05f, 0.1f, 10.0f, "%.2f m");
                ImGui::DragFloat("Outer Diameter", &outerDiameter, 0.05f, 0.1f, 20.0f, "%.2f m");
                if (outerDiameter <= innerDiameter)
                    outerDiameter = innerDiameter + 0.1f;
            }

            // ── Display plane ─────────────────────────────────────────────
            if (ImGui::CollapsingHeader("Display Plane")) {
                ImGui::DragFloat("Cell Size",      &planeCellSize, 0.1f,  0.5f, 10.0f, "%.1f m");
                ImGui::DragInt("Drone Columns",    &planeCellsX,   1, 1, 50);
                ImGui::DragInt("Drone Rows",       &planeCellsZ,   1, 1, 50);
                ImGui::DragFloat("Position X",     &planePosX,     0.5f, -500.0f, 500.0f, "%.1f m");
                ImGui::DragFloat("Position Y",     &planePosY,     0.1f,  0.0f,  100.0f, "%.1f m");
                ImGui::DragFloat("Position Z",     &planePosZ,     0.5f, -500.0f, 500.0f, "%.1f m");
                ImGui::DragFloat("Rotation Y",     &planeRotation, 1.0f, -180.0f, 180.0f, "%.1f deg");
                ImGui::Spacing();
                ImGui::Text("Plane size: %.1f m x %.1f m", planeCellsX * planeCellSize, planeCellsZ * planeCellSize);
                ImGui::Text("Drones: %d total", planeCellsX * planeCellsZ);
            }
        }
        ImGui::End();
        ImGui::PopStyleVar(2);

        rlImGuiEnd();
        EndDrawing();
    }

    // ─── Cleanup ─────────────────────────────────────────────────────────────
    rlImGuiShutdown();
    UnloadFont(myFont);
    CloseWindow();
    return 0;
}