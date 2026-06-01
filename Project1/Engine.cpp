#include <GL/glut.h>
#include <cmath>

#include "Engine.h"
#include "Globals.h"
#include "Material.h"

#define PI 3.1415926535f

float engineRotation = 0.0f;

void updateEngine()
{
    float speed = fastMode ? 240.0f : 90.0f;
    engineRotation += speed * deltaTime;
}

void drawCylinder(float x, float y, float z)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    applyGoldMaterial();

    GLUquadric* q = gluNewQuadric();

    glRotatef(90, 1, 0, 0);

    gluCylinder(q, 0.45, 0.45, 1.25, 36, 8);

    gluDeleteQuadric(q);

    glPopMatrix();
}

void drawVerticalRod(float x, float y, float z, float length, float angle)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glRotatef(angle, 0, 0, 1);

    applyGoldMaterial();

    glScalef(0.08f, length, 0.08f);

    glutSolidCube(1.0);

    glPopMatrix();
}

void drawCrankArm(float x, float y, float z, float angle)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glRotatef(angle, 0, 0, 1);

    applySteelMaterial();

    glScalef(0.9f, 0.06f, 0.06f);

    glutSolidCube(1.0);

    glPopMatrix();
}

void drawJoint(float x, float y, float z)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    applyDarkMetalMaterial();

    glutSolidSphere(0.12, 20, 20);

    glPopMatrix();
}

void drawPiston(float offsetX, float phase)
{
    float rad = (engineRotation + phase) * PI / 180.0f;

    float move = sin(rad) * 0.35f;

    float baseY = -4.15f;
    float z = -2.35f;

    drawCylinder(offsetX, baseY, z);

    // piston head
    glPushMatrix();

    glTranslatef(offsetX, baseY + 0.58f + move, z);

    applyDarkMetalMaterial();

    glScalef(0.75f, 0.18f, 0.75f);

    glutSolidCube(1.0);

    glPopMatrix();

    // short vertical rod, không chọc lên bánh răng nữa
    drawVerticalRod(
        offsetX,
        baseY + 1.05f + move,
        z,
        0.95f,
        sin(rad) * 10.0f
    );

    // crank wheel nhỏ phía trước piston
    glPushMatrix();

    glTranslatef(offsetX, baseY + 0.25f, z + 0.35f);

    glRotatef(engineRotation + phase, 0, 0, 1);

    applySteelMaterial();

    glutSolidTorus(0.04, 0.35, 16, 40);

    glPopMatrix();

    drawCrankArm(
        offsetX,
        baseY + 0.25f,
        z + 0.38f,
        engineRotation + phase
    );

    drawJoint(offsetX, baseY + 1.55f + move, z + 0.05f);
}

void renderEngine()
{
    drawPiston(-2.1f, 0.0f);
    drawPiston(0.0f, 120.0f);
    drawPiston(2.1f, 240.0f);
}