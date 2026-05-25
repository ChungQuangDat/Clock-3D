#include "Input.h"
#include "Globals.h"
#include <GL/glut.h>
#include <cstdlib>  // Cho exit()

// HÀM XỬ LÝ INPUT 
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case ' ': isFastMode = !isFastMode; break;
    case 'l': case 'L': isLightingOn = !isLightingOn; break;
    case '1': currentBodyTexture = woodTexture; break;
    case '2': currentBodyTexture = metalTexture; break;
    case '3': currentBodyTexture = dialTexture; break;
    case 'i': case 'I': cameraRadius -= 0.3f; if (cameraRadius < 2.0f) cameraRadius = 2.0f; break;
    case 'o': case 'O': cameraRadius += 0.3f; break;
    case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT: cameraAngleX -= 0.05f; break;
    case GLUT_KEY_RIGHT: cameraAngleX += 0.05f; break;
    case GLUT_KEY_UP: cameraAngleY += 0.05f; if (cameraAngleY > 1.4f) cameraAngleY = 1.4f; break;
    case GLUT_KEY_DOWN: cameraAngleY -= 0.05f; if (cameraAngleY < -1.4f) cameraAngleY = -1.4f; break;
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            mouseLeftDown = true;
            lastMouseX = x;
            lastMouseY = y;
        }
        else {
            mouseLeftDown = false;
        }
    }
}

void mouseMotion(int x, int y) {
    if (mouseLeftDown) {
        cameraAngleX += (x - lastMouseX) * 0.01f;
        cameraAngleY += (y - lastMouseY) * 0.01f;
        if (cameraAngleY > 1.4f) cameraAngleY = 1.4f;
        if (cameraAngleY < -1.4f) cameraAngleY = -1.4f;
        lastMouseX = x;
        lastMouseY = y;
        glutPostRedisplay();
    }
}
