#pragma once

#include "raylib.h"

//==============================================================
// Custom Free Camera
//
// Controls:
//
// Right Mouse Button  -> Look around
// W A S D             -> Move
// Space               -> Move Up
// Left Ctrl           -> Move Down
// Left Shift          -> Sprint
// Mouse Wheel         -> Change movement speed
//
//==============================================================

struct CustomCamera
{
    //----------------------------------------------------------
    // Rotation
    //----------------------------------------------------------

    float yaw;
    float pitch;

    //----------------------------------------------------------
    // Movement
    //----------------------------------------------------------

    float moveSpeed;
    float sprintMultiplier;

    float minSpeed;
    float maxSpeed;

    //----------------------------------------------------------
    // Mouse
    //----------------------------------------------------------

    float mouseSensitivity;

    //----------------------------------------------------------
    // Camera (Zoom)
    //----------------------------------------------------------

    float zoomSpeed;

    float minFov;
    float maxFov;

    //----------------------------------------------------------
    // Direction vectors
    //----------------------------------------------------------

    Vector3 forward;
    Vector3 right;
    Vector3 up;
};

//==============================================================
// Initialization
//==============================================================

CustomCamera CustomCameraInit(Camera3D camera);

//==============================================================
// Update
//==============================================================

void CustomCameraUpdate(
    CustomCamera *cam,
    Camera3D *camera,
    float dt
);

//==============================================================
// ImGui
//==============================================================

void CustomCameraDrawImGuiControls(
    CustomCamera *cam,
    Camera3D *camera
);