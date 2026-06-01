#include <GL/glut.h>
#include <cmath>

#include "Glow.h"
#include "Globals.h"

#define PI 3.1415926535f

// ======================================
// GLOW DATA
// ======================================

float glowTime = 0.0f;

// ======================================
// UPDATE
// ======================================

void updateGlow()
{
    glowTime +=
        deltaTime * 2.0f;
}

// ======================================
// DRAW GLOW DISC
// ======================================

void drawGlowDisc(
    float radius,
    float alpha)
{
    glBegin(GL_TRIANGLE_FAN);

    glColor4f(
        1.0f,
        0.75f,
        0.2f,
        alpha
    );

    glVertex3f(0, 0, 0);

    for (int i = 0; i <= 100; i++)
    {
        float angle =
            i * 2.0f * PI / 100;

        float x =
            cos(angle) * radius;

        float y =
            sin(angle) * radius;

        glColor4f(
            1.0f,
            0.65f,
            0.15f,
            0.0f
        );

        glVertex3f(x, y, 0);
    }

    glEnd();
}

// ======================================
// MAIN RENDER
// ======================================

void renderGlow()
{
    glPushMatrix();

    // ==========================
    // DISABLE LIGHTING
    // ==========================

    glDisable(GL_LIGHTING);

    // ==========================
    // ADDITIVE BLENDING
    // ==========================

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE
    );

    // ==========================
    // PULSE EFFECT
    // ==========================

    float pulse =
        0.22f
        + sin(glowTime)
        * 0.08f;

    // ==========================
    // CENTER ENERGY CORE
    // ==========================

    glTranslatef(0, 0, 0.45f);

    drawGlowDisc(
        1.2f,
        pulse
    );

    drawGlowDisc(
        2.0f,
        pulse * 0.5f
    );

    // ==========================
    // RESTORE
    // ==========================

    glDisable(GL_BLEND);

    glEnable(GL_LIGHTING);

    glPopMatrix();
}