#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include "CustomCamera.h"
#include "rlImGui.h"
#include "imgui.h"

#define MAX_INSTANCES 10000

const char *instancingVertexShader =
    "#version 330\n"
    "in vec3 vertexPosition;\n"
    "in vec3 vertexNormal;\n"
    "in mat4 instanceTransform;\n"
    "in vec4 instanceColor;\n"
    "uniform mat4 matView;\n"
    "uniform mat4 matProjection;\n"
    "out vec3 fragNormal;\n"
    "out vec3 fragWorldPos;\n"
    "out vec4 fragColor;\n"
    "void main()\n"
    "{\n"
    "    vec4 worldPos = instanceTransform * vec4(vertexPosition, 1.0);\n"
    "    fragWorldPos = worldPos.xyz;\n"
    "    fragNormal = normalize(mat3(instanceTransform) * vertexNormal);\n"
    "    fragColor = instanceColor;\n"
    "    gl_Position = matProjection * matView * worldPos;\n"
    "}\n";

const char *instancingFragmentShader =
    "#version 330\n"
    "in vec3 fragNormal;\n"
    "in vec3 fragWorldPos;\n"
    "in vec4 fragColor;\n"
    "uniform vec3 lightPos;\n"
    "uniform vec4 lightColor;\n"
    "uniform vec4 ambient;\n"
    "out vec4 finalColor;\n"
    "void main()\n"
    "{\n"
    "    vec3 N = normalize(fragNormal);\n"
    "    vec3 L = normalize(lightPos - fragWorldPos);\n"
    "    float diff = max(dot(N, L), 0.0);\n"
    "    float hemi = N.y * 0.5 + 0.5;\n"
    "    vec3 lighting = ambient.rgb + lightColor.rgb * max(diff, hemi * 0.35);\n"
    "    finalColor = vec4(fragColor.rgb * clamp(lighting, 0.0, 1.0), fragColor.a);\n"
    "}\n";

int main(void)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);

    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Raylib - 10,000 Lit Instanced Cubes");
    SetTargetFPS(60);

    rlImGuiSetup(true);
    ImGuiIO &io = ImGui::GetIO();
    io.FontGlobalScale = 2.0f;
    ImGui::GetStyle().ScaleAllSizes(2.0f);

    Camera3D camera = {};
    camera.position = (Vector3){ 60.0f, 40.0f, 60.0f };
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    CustomCamera customCam = CustomCameraInit(camera);

    Matrix *transforms = (Matrix *)MemAlloc(MAX_INSTANCES * sizeof(Matrix));
    float *colors = (float *)MemAlloc(MAX_INSTANCES * 4 * sizeof(float));

    for (int i = 0; i < MAX_INSTANCES; i++)
    {
        float x = (float)GetRandomValue(-40, 40);
        float y = (float)GetRandomValue(-40, 40);
        float z = (float)GetRandomValue(-40, 40);

        transforms[i] = MatrixTranslate(x, y, z);
        colors[i * 4 + 0] = GetRandomValue(80, 255) / 255.0f;
        colors[i * 4 + 1] = GetRandomValue(80, 255) / 255.0f;
        colors[i * 4 + 2] = GetRandomValue(80, 255) / 255.0f;
        colors[i * 4 + 3] = 1.0f;
    }

    Mesh cubeMesh = GenMeshCube(1.0f, 1.0f, 1.0f);
    Material material = LoadMaterialDefault();
    material.shader = LoadShaderFromMemory(instancingVertexShader, instancingFragmentShader);

    int colorLoc = GetShaderLocationAttrib(material.shader, "instanceColor");
    int lightPosLoc = GetShaderLocation(material.shader, "lightPos");
    int lightColorLoc = GetShaderLocation(material.shader, "lightColor");
    int ambientLoc = GetShaderLocation(material.shader, "ambient");

    unsigned int colorVboId = rlLoadVertexBuffer(colors, MAX_INSTANCES * 4 * sizeof(float), true);

    rlEnableVertexArray(cubeMesh.vaoId);
    rlEnableVertexBuffer(colorVboId);
    rlSetVertexAttribute(colorLoc, 4, RL_FLOAT, 0, 0, 0);
    rlEnableVertexAttribute(colorLoc);
    rlSetVertexAttributeDivisor(colorLoc, 1);
    rlDisableVertexBuffer();
    rlDisableVertexArray();

    Vector3 lightPos = { 30.0f, 40.0f, 30.0f };
    float lightColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float ambient[4] = { 0.55f, 0.55f, 0.55f, 1.0f };

    SetShaderValue(material.shader, lightColorLoc, lightColor, SHADER_UNIFORM_VEC4);
    SetShaderValue(material.shader, ambientLoc, ambient, SHADER_UNIFORM_VEC4);

    float colorUpdateTimer = 0.0f;
    const float colorUpdateInterval = 0.1f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        colorUpdateTimer += dt;

        CustomCameraUpdate(&customCam, &camera, dt);
        SetShaderValue(material.shader, lightPosLoc, &lightPos.x, SHADER_UNIFORM_VEC3);

        if (colorUpdateTimer >= colorUpdateInterval)
        {
            for (int i = 0; i < MAX_INSTANCES; i++)
            {
                colors[i * 4 + 0] = GetRandomValue(80, 255) / 255.0f;
                colors[i * 4 + 1] = GetRandomValue(80, 255) / 255.0f;
                colors[i * 4 + 2] = GetRandomValue(80, 255) / 255.0f;
                colors[i * 4 + 3] = 1.0f;
            }

            rlUpdateVertexBuffer(colorVboId, colors, MAX_INSTANCES * 4 * sizeof(float), 0);
            colorUpdateTimer = 0.0f;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);
        DrawGrid(20, 5.0f);
        DrawSphere(lightPos, 2.0f, YELLOW);
        DrawMeshInstanced(cubeMesh, material, transforms, MAX_INSTANCES);
        EndMode3D();

        DrawFPS(10, 10);
        DrawText("Lit instanced cubes", 10, 40, 20, DARKGRAY);
        DrawText("TAB switch mode | yellow sphere = light", 10, 65, 20, GRAY);

        rlImGuiBegin();
        CustomCameraDrawImGuiControls(&customCam, &camera);
        rlImGuiEnd();

        EndDrawing();
    }

    EnableCursor();
    rlImGuiShutdown();
    rlUnloadVertexBuffer(colorVboId);
    UnloadMaterial(material);
    UnloadMesh(cubeMesh);
    MemFree(transforms);
    MemFree(colors);
    CloseWindow();

    return 0;
}