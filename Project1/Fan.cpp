#include <GL/glut.h>

#include "Fan.h"
#include "Globals.h"
#include "Material.h"

// ======================================
// FAN DATA
// ======================================

float fanRotation = 0.0f;

// ======================================
// UPDATE
// ======================================

void updateFan()
{
    float speed =
        fastMode ? 520.0f : 280.0f;

    fanRotation +=
        speed * deltaTime;
}

// ======================================
// DRAW FAN BLADE
// ======================================

void drawBlade()
{
    glPushMatrix();

    glTranslatef(0, 1.1f, 0);

    glScalef(
        0.22f,
        2.2f,
        0.05f
    );

    glutSolidCube(1.0);

    glPopMatrix();
}

// ======================================
// MAIN RENDER
// ======================================

void renderFan()
{
    glPushMatrix();

    // ==========================
    // POSITION
    // ==========================

    glTranslatef(0, 4.5f, -5.0f);

    // ==========================
    // MOTOR BODY
    // ==========================

    applyDarkMetalMaterial();

    glutSolidSphere(
        0.45,
        30,
        30
    );

    // ==========================
    // FAN ROTATION
    // ==========================

    glRotatef(
        fanRotation,
        0,
        0,
        1
    );

    // ==========================
    // FAN BLADES
    // ==========================

    applySteelMaterial();

    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();

        glRotatef(
            i * 90.0f,
            0,
            0,
            1
        );

        drawBlade();

        glPopMatrix();
    }

    // ==========================
    // CENTER CAP
    // ==========================

    applyGoldMaterial();

    glutSolidSphere(
        0.18,
        20,
        20
    );

    glPopMatrix();
}