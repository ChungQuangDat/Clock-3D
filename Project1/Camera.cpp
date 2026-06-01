#include <GL/glut.h>
#include <cmath>

#include "Camera.h"
#include "Globals.h"

#define PI 3.1415926535f

void setupCamera()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // ==========================
    // CONVERT TO RADIAN
    // ==========================

    float radX = cameraAngleX * PI / 180.0f;
    float radY = cameraAngleY * PI / 180.0f;

    // ==========================
    // ORBIT CAMERA POSITION
    // ==========================

    float camX =
        cameraDistance *
        cos(radX) *
        sin(radY);

    float camY =
        cameraDistance *
        sin(radX);

    float camZ =
        cameraDistance *
        cos(radX) *
        cos(radY);

    // ==========================
    // CAMERA LOOK AT
    // ==========================

    gluLookAt(
        camX, camY, camZ, // camera position

        0.0f, 0.0f, 0.0f, // target

        0.0f, 1.0f, 0.0f  // up vector
    );
}