#define _CRT_SECURE_NO_WARNINGS

#include <GL/glut.h>

#include "Globals.h"
#include "Camera.h"
#include "Lighting.h"
#include "Input.h"
#include "Clock.h"
#include "Gear.h"
#include "Pendulum.h"
#include "Environment.h"
#include "Shadow.h"
#include "HUD.h"
#include "Engine.h"
#include "Spotlight.h"
#include "CinematicCamera.h"
#include "Glow.h"
#include "Fan.h"
#include "MechanicalDetails.h"
#include "WallArt.h"

// ==========================
// UPDATE SYSTEM
// ==========================

void update()
{
    float currentFrame =
        glutGet(GLUT_ELAPSED_TIME) / 1000.0f;

    deltaTime =
        currentFrame - lastFrame;

    lastFrame =
        currentFrame;

    updateClock();
    updateGearSystem();
    updatePendulum();
    updateEngine();
    updateSpotlight();
    updateCinematicCamera();
    updateGlow();
    updateFan();
    updateMechanicalDetails();

    glutPostRedisplay();
}

// ==========================
// DISPLAY SYSTEM
// ==========================

void display()
{
    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    setupCamera();

    setupLighting();
    if (lightingEnabled)
    {
        setupMovingSpotlight();
    }
    else
    {
        glDisable(GL_LIGHT0);
        glDisable(GL_LIGHT1);
        glDisable(GL_LIGHT2);
    }

    renderEnvironment();
    renderWallArt();
    renderFakeShadow();

    renderGearSystem();
    renderMechanicalDetails();
    renderPendulum();
    renderClock();
    renderGlow();

    renderEngine();
    renderFan();

    renderHUD();

    glutSwapBuffers();
}

// ==========================
// RESHAPE WINDOW
// ==========================

void reshape(int width, int height)
{
    if (height == 0)
    {
        height = 1;
    }

    float aspect =
        (float)width / (float)height;

    glViewport(
        0,
        0,
        width,
        height
    );

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        45.0f,
        aspect,
        0.1f,
        100.0f
    );

    glMatrixMode(GL_MODELVIEW);
}

// ==========================
// INIT OPENGL
// ==========================

void init()
{
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    glEnable(GL_NORMALIZE);

    glShadeModel(GL_SMOOTH);

    glClearColor(
        0.03f,
        0.035f,
        0.045f,
        1.0f
    );

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        45.0f,
        1280.0f / 720.0f,
        0.1f,
        100.0f
    );

    glMatrixMode(GL_MODELVIEW);
}

// ==========================
// MAIN
// ==========================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(
        1280,
        720
    );

    glutInitWindowPosition(
        100,
        50
    );

    glutCreateWindow(
        "3D Mechanical Clock Simulator"
    );

    init();

    glutDisplayFunc(display);
    glutIdleFunc(update);
    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glutMainLoop();

    return 0;
}