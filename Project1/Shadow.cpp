#include <GL/glut.h>
#include <cmath>

// ======================================
// FAKE SHADOW
// ======================================

void renderFakeShadow()
{
    glPushMatrix();

    // ==========================
    // DISABLE LIGHTING
    // ==========================

    glDisable(GL_LIGHTING);

    // ==========================
    // ENABLE BLENDING
    // ==========================

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    // ==========================
    // SHADOW COLOR
    // ==========================

    glColor4f(
        0.0f,
        0.0f,
        0.0f,
        0.28f
    );

    // ==========================
    // FLOOR SHADOW
    // ==========================

    glTranslatef(0, -5.95f, 0);

    glScalef(
        1.0f,
        0.0f,
        1.0f
    );

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0, 0, 0);

    for (int i = 0; i <= 100; i++)
    {
        float angle =
            i * 3.1415926f * 2.0f / 100;

        float x =
            cos(angle) * 5.5f;

        float z =
            sin(angle) * 3.5f;

        glVertex3f(x, 0, z);
    }

    glEnd();

    // ==========================
    // RESTORE STATES
    // ==========================

    glDisable(GL_BLEND);

    glEnable(GL_LIGHTING);

    glPopMatrix();
}