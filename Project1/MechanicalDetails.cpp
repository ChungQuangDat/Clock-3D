#include <GL/glut.h>
#include <cmath>

#include "MechanicalDetails.h"
#include "Globals.h"
#include "Material.h"

#define PI 3.1415926535f

float mechAngle = 0.0f;

void updateMechanicalDetails()
{
    float speed = fastMode ? 220.0f : 80.0f;
    mechAngle += speed * deltaTime;
}

void drawMiniGear(float x, float y, float z, float radius, int teeth, float angle, bool gold)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(angle, 0, 0, 1);

    if (gold) applyGoldMaterial();
    else applySteelMaterial();

    glutSolidTorus(0.08, radius, 20, teeth * 2);

    for (int i = 0; i < teeth; i++)
    {
        glPushMatrix();

        glRotatef(i * 360.0f / teeth, 0, 0, 1);
        glTranslatef(0, radius + 0.13f, 0);

        glScalef(0.12f, 0.28f, 0.12f);
        glutSolidCube(1.0);

        glPopMatrix();
    }

    applyDarkMetalMaterial();
    glutSolidSphere(0.14f, 20, 20);

    glPopMatrix();
}

void drawRod(float x, float y, float z, float length, float angle)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(angle, 0, 0, 1);

    applyGoldMaterial();

    glScalef(length, 0.06f, 0.06f);
    glutSolidCube(1.0);

    glPopMatrix();
}

void drawBolt(float x, float y, float z)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    applySteelMaterial();

    glutSolidSphere(0.12, 16, 16);

    glPopMatrix();
}

void drawBelt(float x, float y, float z, float sx, float sy)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    applyDarkMetalMaterial();

    glScalef(sx, sy, 0.05f);

    glutSolidTorus(0.08, 1.0, 20, 80);

    glPopMatrix();
}

void renderMechanicalDetails()
{
    float z = -2.65f;

    // ==========================
    // MINI GEARS CLUSTER
    // ==========================

    drawMiniGear(-1.8f, 2.3f, z, 0.55f, 18, mechAngle * 1.8f, true);
    drawMiniGear(-0.7f, 2.55f, z, 0.38f, 14, -mechAngle * 2.4f, false);
    drawMiniGear(0.6f, 2.35f, z, 0.48f, 16, mechAngle * 2.0f, true);
    drawMiniGear(1.65f, 2.7f, z, 0.35f, 12, -mechAngle * 2.8f, false);

    drawMiniGear(-1.7f, -1.8f, z, 0.45f, 16, -mechAngle * 1.6f, false);
    drawMiniGear(1.65f, -1.9f, z, 0.45f, 16, mechAngle * 1.6f, true);

    drawMiniGear(-3.2f, 1.65f, z, 0.42f, 14, mechAngle * 2.2f, true);
    drawMiniGear(3.2f, 1.65f, z, 0.42f, 14, -mechAngle * 2.2f, false);

    // ==========================
    // CROSS MECHANICAL RODS
    // ==========================

    drawRod(0.0f, 1.85f, z + 0.1f, 6.2f, 0.0f);
    drawRod(0.0f, -1.75f, z + 0.1f, 5.5f, 0.0f);

    drawRod(-2.45f, 0.2f, z + 0.1f, 3.8f, 65.0f);
    drawRod(2.45f, 0.2f, z + 0.1f, 3.8f, -65.0f);

    // moving crank rods
    drawRod(-0.95f, 0.8f, z + 0.2f, 1.7f, sin(mechAngle * PI / 180.0f) * 25.0f);
    drawRod(0.95f, 0.8f, z + 0.2f, 1.7f, -sin(mechAngle * PI / 180.0f) * 25.0f);

    // ==========================
    // BELTS / PULLEYS
    // ==========================

    drawBelt(-2.6f, 0.5f, z - 0.15f, 1.0f, 1.7f);
    drawBelt(2.6f, 0.5f, z - 0.15f, 1.0f, 1.7f);

    // ==========================
    // BOLTS AROUND FRAME
    // ==========================

    drawBolt(-4.3f, 3.2f, z + 0.2f);
    drawBolt(4.3f, 3.2f, z + 0.2f);
    drawBolt(-4.3f, -3.2f, z + 0.2f);
    drawBolt(4.3f, -3.2f, z + 0.2f);

    drawBolt(-2.0f, 3.45f, z + 0.2f);
    drawBolt(2.0f, 3.45f, z + 0.2f);
    drawBolt(-2.0f, -3.45f, z + 0.2f);
    drawBolt(2.0f, -3.45f, z + 0.2f);
}