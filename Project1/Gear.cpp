#include <GL/glut.h>
#include <cmath>

#include "Gear.h"
#include "Globals.h"
#include "Material.h"

#define PI 3.1415926535f

float gearAngle = 0.0f;

void drawGear(
    float innerRadius,
    float outerRadius,
    int teeth,
    float thickness,
    float toothDepth)
{
    float angleStep = 2.0f * PI / teeth;

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= teeth; i++)
    {
        float angle = i * angleStep;
        float r1 = outerRadius;
        float r2 = outerRadius + toothDepth;

        glNormal3f(0, 0, 1);
        glVertex3f(r1 * cos(angle), r1 * sin(angle), thickness);
        glVertex3f(r2 * cos(angle), r2 * sin(angle), thickness);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= teeth; i++)
    {
        float angle = i * angleStep;
        float r1 = outerRadius;
        float r2 = outerRadius + toothDepth;

        glNormal3f(0, 0, -1);
        glVertex3f(r1 * cos(angle), r1 * sin(angle), -thickness);
        glVertex3f(r2 * cos(angle), r2 * sin(angle), -thickness);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= teeth; i++)
    {
        float angle = i * angleStep;
        float r = outerRadius + toothDepth;

        glNormal3f(cos(angle), sin(angle), 0);
        glVertex3f(r * cos(angle), r * sin(angle), thickness);
        glVertex3f(r * cos(angle), r * sin(angle), -thickness);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= teeth; i++)
    {
        float angle = i * angleStep;

        glNormal3f(-cos(angle), -sin(angle), 0);
        glVertex3f(innerRadius * cos(angle), innerRadius * sin(angle), thickness);
        glVertex3f(innerRadius * cos(angle), innerRadius * sin(angle), -thickness);
    }
    glEnd();

    applyDarkMetalMaterial();
    glutSolidTorus(0.04, innerRadius, 20, 40);
}

void drawAxle(float x, float y, float z)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    applyDarkMetalMaterial();

    GLUquadric* q = gluNewQuadric();

    glRotatef(90, 0, 1, 0);

    gluCylinder(q, 0.12, 0.12, 0.9, 24, 4);

    gluDeleteQuadric(q);

    glPopMatrix();
}

void drawOneGear(
    float x,
    float y,
    float z,
    float scale,
    float angle,
    bool gold)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glScalef(scale, scale, scale);

    glRotatef(angle, 0, 0, 1);

    if (gold)
    {
        applyGoldMaterial();
    }
    else
    {
        applySteelMaterial();
    }

    drawGear(
        0.35f,
        1.0f,
        28,
        0.18f,
        0.18f
    );

    glPopMatrix();

    drawAxle(x, y, z);
}

void drawSupportBar(float x, float y, float z, float sx, float sy, float sz)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    applyDarkMetalMaterial();

    glScalef(sx, sy, sz);

    glutSolidCube(1.0);

    glPopMatrix();
}

void updateGearSystem()
{
    float speed = fastMode ? 190.0f : 65.0f;

    gearAngle += speed * deltaTime;
}

void renderGearSystem()
{
    float z = -2.9f;

    drawSupportBar(0.0f, 0.0f, z - 0.25f, 8.0f, 0.12f, 0.12f);
    drawSupportBar(0.0f, 2.8f, z - 0.25f, 7.0f, 0.12f, 0.12f);
    drawSupportBar(0.0f, -2.8f, z - 0.25f, 7.0f, 0.12f, 0.12f);

    drawOneGear(-4.4f, 0.7f, z, 1.15f, gearAngle, true);
    drawOneGear(4.4f, 0.7f, z, 1.15f, -gearAngle * 1.2f, false);

    drawOneGear(-2.8f, 3.0f, z, 0.85f, -gearAngle * 1.8f, false);
    drawOneGear(2.8f, 3.0f, z, 0.85f, gearAngle * 1.8f, true);

    drawOneGear(-2.6f, -2.6f, z, 0.9f, gearAngle * 1.5f, true);
    drawOneGear(2.6f, -2.6f, z, 0.9f, -gearAngle * 1.5f, false);
}