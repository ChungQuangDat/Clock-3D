#include <GL/glut.h>
#include <cstdlib>

#include "Input.h"
#include "Globals.h"

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:
        exit(0);
        break;

    case ' ':
        fastMode = !fastMode;
        break;

    case 'l':
    case 'L':
        lightingEnabled = !lightingEnabled;
        break;

    case 'c':
    case 'C':
        autoCameraEnabled = !autoCameraEnabled;
        break;

    case '1':
        currentTexture = 1;
        break;

    case '2':
        currentTexture = 2;
        break;

    case '3':
        currentTexture = 3;
        break;

    case 'i':
    case 'I':
        cameraDistance -= 0.7f;
        if (cameraDistance < 5.0f) cameraDistance = 5.0f;
        break;

    case 'o':
    case 'O':
        cameraDistance += 0.7f;
        if (cameraDistance > 50.0f) cameraDistance = 50.0f;
        break;
    }
}

void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
    {
        if (state == GLUT_DOWN)
        {
            mouseLeftDown = true;
            lastMouseX = x;
            lastMouseY = y;
        }
        else
        {
            mouseLeftDown = false;
        }
    }

    if (button == 3)
    {
        cameraDistance -= 0.7f;
        if (cameraDistance < 5.0f) cameraDistance = 5.0f;
    }

    if (button == 4)
    {
        cameraDistance += 0.7f;
        if (cameraDistance > 50.0f) cameraDistance = 50.0f;
    }
}

void motion(int x, int y)
{
    if (mouseLeftDown)
    {
        autoCameraEnabled = false;

        cameraAngleY += (x - lastMouseX) * 0.45f;
        cameraAngleX += (y - lastMouseY) * 0.45f;

        if (cameraAngleX > 89.0f) cameraAngleX = 89.0f;
        if (cameraAngleX < -89.0f) cameraAngleX = -89.0f;

        lastMouseX = x;
        lastMouseY = y;
    }
}

void specialKeyboard(int key, int x, int y)
{
    autoCameraEnabled = false;

    switch (key)
    {
    case GLUT_KEY_LEFT:
        cameraAngleY -= 4.0f;
        break;

    case GLUT_KEY_RIGHT:
        cameraAngleY += 4.0f;
        break;

    case GLUT_KEY_UP:
        cameraAngleX += 4.0f;
        break;

    case GLUT_KEY_DOWN:
        cameraAngleX -= 4.0f;
        break;
    }
}

void mouseWheel(int wheel, int direction, int x, int y)
{
}