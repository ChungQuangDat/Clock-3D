#include <GL/glut.h>
#include <cmath>

#include "Spotlight.h"
#include "Globals.h"

#define PI 3.1415926535f

// ======================================
// SPOTLIGHT DATA
// ======================================

float spotlightTime = 0.0f;

// ======================================
// UPDATE
// ======================================

void updateSpotlight()
{
    spotlightTime +=
        deltaTime * 0.7f;
}

// ======================================
// SETUP SPOTLIGHT
// ======================================

void setupMovingSpotlight()
{
    glEnable(GL_LIGHT2);

    // ==========================
    // MOVING POSITION
    // ==========================

    float x =
        cos(spotlightTime)
        * 10.0f;

    float z =
        sin(spotlightTime)
        * 10.0f;

    GLfloat position[] =
    {
        x,
        8.0f,
        z,
        1.0f
    };

    // ==========================
    // TARGET DIRECTION
    // ==========================

    GLfloat direction[] =
    {
        -x,
        -8.0f,
        -z
    };

    // ==========================
    // LIGHT COLOR
    // ==========================

    GLfloat diffuse[] =
    {
        1.0f,
        0.82f,
        0.45f,
        1.0f
    };

    GLfloat specular[] =
    {
        1.0f,
        0.9f,
        0.7f,
        1.0f
    };

    // ==========================
    // APPLY LIGHT
    // ==========================

    glLightfv(
        GL_LIGHT2,
        GL_POSITION,
        position
    );

    glLightfv(
        GL_LIGHT2,
        GL_SPOT_DIRECTION,
        direction
    );

    glLightfv(
        GL_LIGHT2,
        GL_DIFFUSE,
        diffuse
    );

    glLightfv(
        GL_LIGHT2,
        GL_SPECULAR,
        specular
    );

    glLightf(
        GL_LIGHT2,
        GL_SPOT_CUTOFF,
        35.0f
    );

    glLightf(
        GL_LIGHT2,
        GL_SPOT_EXPONENT,
        20.0f
    );

    glLightf(
        GL_LIGHT2,
        GL_CONSTANT_ATTENUATION,
        1.0f
    );

    glLightf(
        GL_LIGHT2,
        GL_LINEAR_ATTENUATION,
        0.04f
    );
}