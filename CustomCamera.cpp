#include "CustomCamera.h"
#include "raymath.h"
#include "imgui.h"
#include <cmath>

static void UpdateVectors(CustomCamera *cam)
{
    float yawRad = DEG2RAD * cam->yaw;
    float pitchRad = DEG2RAD * cam->pitch;

    cam->forward.x = cosf(yawRad) * cosf(pitchRad);
    cam->forward.y = sinf(pitchRad);
    cam->forward.z = sinf(yawRad) * cosf(pitchRad);
    cam->forward = Vector3Normalize(cam->forward);

    cam->right = Vector3CrossProduct(cam->forward, (Vector3){ 0.0f, 1.0f, 0.0f });
    if (Vector3LengthSqr(cam->right) <= 0.000001f) cam->right = (Vector3){ 1.0f, 0.0f, 0.0f };
    else cam->right = Vector3Normalize(cam->right);

    cam->up = Vector3Normalize(Vector3CrossProduct(cam->right, cam->forward));
}

CustomCamera CustomCameraInit(Camera3D camera)
{
    CustomCamera cam = {};

    Vector3 dir = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    cam.pitch = RAD2DEG * asinf(dir.y);
    cam.yaw = RAD2DEG * atan2f(dir.z, dir.x);

    cam.moveSpeed = 20.0f;
    cam.sprintMultiplier = 4.0f;
    cam.minSpeed = 1.0f;
    cam.maxSpeed = 100.0f;
    cam.mouseSensitivity = 0.10f;
    cam.minFov = 20.0f;
    cam.maxFov = 90.0f;
    cam.rotatingView = false;
    cam.moveMode = CUSTOM_CAMERA_MODE_EDITOR;

    cam.forward = dir;
    cam.right = (Vector3){ 1.0f, 0.0f, 0.0f };
    cam.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    UpdateVectors(&cam);

    return cam;
}

static void UpdateMouse(CustomCamera *cam)
{
    bool wantRotate = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

    if (wantRotate && !cam->rotatingView)
    {
        cam->rotatingView = true;
        DisableCursor();
        GetMouseDelta();
    }
    else if (!wantRotate && cam->rotatingView)
    {
        cam->rotatingView = false;
        EnableCursor();
    }

    if (!cam->rotatingView) return;

    Vector2 delta = GetMouseDelta();
    cam->yaw += delta.x * cam->mouseSensitivity;
    cam->pitch -= delta.y * cam->mouseSensitivity;

    if (cam->pitch > 89.0f) cam->pitch = 89.0f;
    if (cam->pitch < -89.0f) cam->pitch = -89.0f;
}

static void UpdateMovementEditor(CustomCamera *cam, Camera3D *camera, float speed)
{
    Vector3 moveForward = cam->forward;
    moveForward.y = 0.0f;
    if (Vector3LengthSqr(moveForward) > 0.000001f) moveForward = Vector3Normalize(moveForward);

    Vector3 moveRight = cam->right;
    moveRight.y = 0.0f;
    if (Vector3LengthSqr(moveRight) > 0.000001f) moveRight = Vector3Normalize(moveRight);

    if (IsKeyDown(KEY_W)) camera->position = Vector3Add(camera->position, Vector3Scale(moveForward, speed));
    if (IsKeyDown(KEY_S)) camera->position = Vector3Subtract(camera->position, Vector3Scale(moveForward, speed));
    if (IsKeyDown(KEY_A)) camera->position = Vector3Subtract(camera->position, Vector3Scale(moveRight, speed));
    if (IsKeyDown(KEY_D)) camera->position = Vector3Add(camera->position, Vector3Scale(moveRight, speed));
    if (IsKeyDown(KEY_SPACE)) camera->position.y += speed;
    if (IsKeyDown(KEY_LEFT_CONTROL)) camera->position.y -= speed;
}

static void UpdateMovementFly(CustomCamera *cam, Camera3D *camera, float speed)
{
    if (IsKeyDown(KEY_W)) camera->position = Vector3Add(camera->position, Vector3Scale(cam->forward, speed));
    if (IsKeyDown(KEY_S)) camera->position = Vector3Subtract(camera->position, Vector3Scale(cam->forward, speed));
    if (IsKeyDown(KEY_A)) camera->position = Vector3Subtract(camera->position, Vector3Scale(cam->right, speed));
    if (IsKeyDown(KEY_D)) camera->position = Vector3Add(camera->position, Vector3Scale(cam->right, speed));
    if (IsKeyDown(KEY_SPACE)) camera->position = Vector3Add(camera->position, Vector3Scale(cam->up, speed));
    if (IsKeyDown(KEY_LEFT_CONTROL)) camera->position = Vector3Subtract(camera->position, Vector3Scale(cam->up, speed));
}

static void UpdateMovement(CustomCamera *cam, Camera3D *camera, float dt)
{
    float speed = cam->moveSpeed;
    if (IsKeyDown(KEY_LEFT_SHIFT)) speed *= cam->sprintMultiplier;
    speed *= dt;

    if (cam->moveMode == CUSTOM_CAMERA_MODE_FLY) UpdateMovementFly(cam, camera, speed);
    else UpdateMovementEditor(cam, camera, speed);
}

static void UpdateSpeed(CustomCamera *cam)
{
    float wheel = GetMouseWheelMove();
    if (wheel == 0.0f) return;

    cam->moveSpeed += wheel;
    cam->moveSpeed = Clamp(cam->moveSpeed, cam->minSpeed, cam->maxSpeed);
}

void CustomCameraUpdate(CustomCamera *cam, Camera3D *camera, float dt)
{
    if (IsKeyPressed(KEY_TAB))
    {
        cam->moveMode = (cam->moveMode == CUSTOM_CAMERA_MODE_EDITOR)
            ? CUSTOM_CAMERA_MODE_FLY
            : CUSTOM_CAMERA_MODE_EDITOR;
    }

    UpdateMouse(cam);
    UpdateVectors(cam);
    UpdateMovement(cam, camera, dt);
    UpdateSpeed(cam);

    camera->target = Vector3Add(camera->position, cam->forward);
    camera->up = cam->up;
    camera->fovy = Clamp(camera->fovy, cam->minFov, cam->maxFov);
}

void CustomCameraDrawImGuiControls(CustomCamera *cam, Camera3D *camera)
{
    ImGui::Begin("Camera", nullptr, ImGuiWindowFlags_NoNavInputs | ImGuiWindowFlags_NoNavFocus);
    ImGui::Text("RMB hold = rotate view");
    ImGui::Text("Cursor is free when RMB is not held");
    ImGui::Text("TAB = switch movement mode only");

    const char *modeLabel = (cam->moveMode == CUSTOM_CAMERA_MODE_FLY) ? "Fly" : "Editor";
    ImGui::Text("Mode: %s", modeLabel);
    ImGui::Text("Rotating: %s", cam->rotatingView ? "Yes" : "No");

    if (ImGui::Button("Toggle Move Mode"))
    {
        cam->moveMode = (cam->moveMode == CUSTOM_CAMERA_MODE_EDITOR)
            ? CUSTOM_CAMERA_MODE_FLY
            : CUSTOM_CAMERA_MODE_EDITOR;
    }

    ImGui::SliderFloat("Move Speed", &cam->moveSpeed, cam->minSpeed, cam->maxSpeed);
    ImGui::SliderFloat("Mouse Sensitivity", &cam->mouseSensitivity, 0.01f, 1.0f);
    ImGui::SliderFloat("Sprint Multiplier", &cam->sprintMultiplier, 1.0f, 10.0f);
    ImGui::SliderFloat("FOV", &camera->fovy, cam->minFov, cam->maxFov);
    ImGui::Text("Position: %.2f %.2f %.2f", camera->position.x, camera->position.y, camera->position.z);
    ImGui::End();
}