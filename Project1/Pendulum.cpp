#include <GL/glut.h>
#include <cmath>

#include "Pendulum.h"
#include "Globals.h"

#define PI 3.1415926535f

// ======================================
// PENDULUM DATA
// ======================================

float pendulumTime = 0.0f;
float pendulumAngle = 0.0f;

// ======================================
// UPDATE
// ======================================

void updatePendulum()
{
    pendulumTime += deltaTime;

    float speed = fastMode ? 4.0f : 2.0f;

    pendulumAngle =
        sin(pendulumTime * speed)
        * 22.0f;
}

// ======================================
// RENDER
// ======================================

void renderPendulum()
{
    glPushMatrix();

    // đưa lục lạc lên phía trên đồng hồ
    glTranslatef(0.0f, 4.85f, -2.6f);

    // xoay cả cụm quanh điểm treo
    glRotatef(
        pendulumAngle,
        0,
        0,
        1
    );

    // ==========================
    // TOP HOLDER
    // ==========================

    glPushMatrix();

    glColor3f(
        0.95f,
        0.68f,
        0.12f
    );

    glutSolidSphere(
        0.22,
        28,
        28
    );

    glPopMatrix();

    // ==========================
    // SHORT ROD
    // ==========================

    glPushMatrix();

    glColor3f(
        0.95f,
        0.75f,
        0.20f
    );

    glTranslatef(0.0f, -0.75f, 0.0f);

    glScalef(
        0.055f,
        1.45f,
        0.055f
    );

    glutSolidCube(1.0);

    glPopMatrix();

    // ==========================
    // PENDULUM BALL
    // ==========================

    glPushMatrix();

    glColor3f(
        0.95f,
        0.72f,
        0.18f
    );

    glTranslatef(0.0f, -1.55f, 0.0f);

    glutSolidSphere(
        0.36,
        36,
        36
    );

    glPopMatrix();

    glPopMatrix();
}