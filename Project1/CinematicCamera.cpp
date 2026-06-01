#include <cmath>

#include "CinematicCamera.h"
#include "Globals.h"

#define PI 3.1415926535f

// ======================================
// CAMERA TIME
// ======================================

float cinematicTime = 0.0f;

// ======================================
// UPDATE CAMERA
// ======================================

void updateCinematicCamera()
{
    if (!autoCameraEnabled)
        return;

    cinematicTime +=
        deltaTime * 0.35f;

    // ==========================
    // ORBIT MOTION
    // ==========================

    cameraAngleY =
        cinematicTime * 30.0f;

    // ==========================
    // FLOATING MOTION
    // ==========================

    cameraAngleX =
        18.0f
        + sin(cinematicTime * 0.6f)
        * 6.0f;

    // ==========================
    // DYNAMIC ZOOM
    // ==========================

    cameraDistance =
        17.0f
        + sin(cinematicTime * 0.35f)
        * 2.0f;
}