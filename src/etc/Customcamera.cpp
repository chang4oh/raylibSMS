#include "../../CustomCamera.h"

#include "raymath.h"
#include "imgui.h"
#include <cmath>

CustomCamera CustomCameraInit(Camera3D camera)
{
    CustomCamera cam = {};

    //-----------------------------------
    // Calculate initial direction
    //-----------------------------------

    Vector3 direction =
        Vector3Normalize(
            Vector3Subtract(
                camera.target,
                camera.position
            )
        );

    //-----------------------------------
    // Convert to yaw/pitch
    //-----------------------------------

    cam.pitch = RAD2DEG * asinf(direction.y);

    cam.yaw =
        RAD2DEG *
        atan2f(direction.z, direction.x);

    //-----------------------------------
    // Default movement
    //-----------------------------------

    cam.moveSpeed = 20.0f;

    cam.sprintMultiplier = 4.0f;

    cam.minSpeed = 1.0f;

    cam.maxSpeed = 100.0f;

    //-----------------------------------
    // Mouse
    //-----------------------------------

    cam.mouseSensitivity = 0.15f;

    //-----------------------------------
    // Zoom
    //-----------------------------------

    cam.moveSpeed = 2.0f;

    cam.minFov = 20.0f;

    cam.maxFov = 90.0f;

    //-----------------------------------
    // World Up
    //-----------------------------------

    cam.up = {0,1,0};

    return cam;
}

void CustomCameraUpdate(
    CustomCamera *cam,
    Camera3D *camera,
    float dt
) {
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
    {
        DisableCursor();

        Vector2 delta = GetMouseDelta();

        cam->yaw +=
            delta.x *
            cam->mouseSensitivity;

        cam->pitch -=
            delta.y *
            cam->mouseSensitivity;
    }
    else
    {
        EnableCursor();
    }
}