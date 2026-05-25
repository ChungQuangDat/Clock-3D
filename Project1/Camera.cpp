#include "Camera.h"
#include "Globals.h"
#include <GL/glut.h>
#include <cmath>

//CAMERA 
void updateCamera() {
    float x = cameraRadius * cos(cameraAngleY) * sin(cameraAngleX);
    float y = cameraRadius * sin(cameraAngleY);
    float z = cameraRadius * cos(cameraAngleY) * cos(cameraAngleX);

    gluLookAt(x, y, z, cameraTargetX, cameraTargetY, cameraTargetZ, 0.0f, 1.0f, 0.0f);
}
