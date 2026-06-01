#include <GL/glut.h>

#include "Lighting.h"
#include "Globals.h"

void setupLighting()
{
    // ==========================
    // LIGHT TOGGLE
    // ==========================

    if (!lightingEnabled)
    {
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
        glDisable(GL_LIGHT1);
        glDisable(GL_LIGHT2);
        return;
    }

    glEnable(GL_LIGHTING);

    // ==========================
    // MAIN LIGHT
    // ==========================

    glEnable(GL_LIGHT0);

    GLfloat lightPos0[] =
    {
        8.0f,
        10.0f,
        8.0f,
        1.0f
    };

    GLfloat ambient0[] =
    {
        0.25f,
        0.25f,
        0.25f,
        1.0f
    };

    GLfloat diffuse0[] =
    {
        1.0f,
        0.95f,
        0.85f,
        1.0f
    };

    GLfloat specular0[] =
    {
        1.0f,
        1.0f,
        1.0f,
        1.0f
    };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse0);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular0);

    // ==========================
    // BACK LIGHT
    // ==========================

    glEnable(GL_LIGHT1);

    GLfloat lightPos1[] =
    {
        -10.0f,
        6.0f,
        -10.0f,
        1.0f
    };

    GLfloat diffuse1[] =
    {
        0.3f,
        0.45f,
        0.6f,
        1.0f
    };

    glLightfv(GL_LIGHT1, GL_POSITION, lightPos1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse1);

    // ==========================
    // MATERIAL SETTINGS
    // ==========================

    GLfloat materialSpecular[] =
    {
        1.0f,
        1.0f,
        1.0f,
        1.0f
    };

    GLfloat materialShininess[] =
    {
        90.0f
    };

    glMaterialfv(
        GL_FRONT,
        GL_SPECULAR,
        materialSpecular
    );

    glMaterialfv(
        GL_FRONT,
        GL_SHININESS,
        materialShininess
    );

    // ==========================
    // COLOR TRACKING
    // ==========================

    glDisable(GL_COLOR_MATERIAL);

    // ==========================
    // SMOOTH SHADING
    // ==========================

    glShadeModel(GL_SMOOTH);

    // ==========================
    // NORMALIZE NORMALS
    // ==========================

    glEnable(GL_NORMALIZE);
}