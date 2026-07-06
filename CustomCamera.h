
#pragma once

#include "raylib.h"

// Movement styles for the custom camera.
// EDITOR: ground-plane movement, similar to Unity scene view.
// FLY: full 3D movement using the camera's forward/right/up axes.
enum CustomCameraMoveMode
{
    CUSTOM_CAMERA_MODE_EDITOR = 0,
    CUSTOM_CAMERA_MODE_FLY = 1
};

struct CustomCamera
{
    // Euler rotation in degrees.
    float yaw;
    float pitch;

    // Translation tuning.
    float moveSpeed;
    float sprintMultiplier;
    float minSpeed;
    float maxSpeed;

    // Mouse rotation sensitivity.
    float mouseSensitivity;

    // Camera FOV limits.
    float minFov;
    float maxFov;

    // True while RMB is held and the cursor is captured for look rotation.
    bool rotatingView;

    // Current movement behavior, editor or fly.
    int moveMode;

    // Orthonormal basis vectors derived from yaw/pitch every frame.
    Vector3 forward;
    Vector3 right;
    Vector3 up;
};

// Initializes the runtime camera state from an existing raylib Camera3D.
CustomCamera CustomCameraInit(Camera3D camera);

// Updates mouse look, basis vectors, movement, speed, and writes back to Camera3D.
void CustomCameraUpdate(CustomCamera *cam, Camera3D *camera, float dt);

// Draws a small ImGui debug/control panel for the camera.
void CustomCameraDrawImGuiControls(CustomCamera *cam, Camera3D *camera);