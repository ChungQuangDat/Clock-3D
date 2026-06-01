#include <GL/glut.h>

#include "Material.h"

void drawBox(float x, float y, float z, float sx, float sy, float sz)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    glutSolidCube(1.0);

    glPopMatrix();
}

void drawFloor()
{
    glPushMatrix();

    glTranslatef(0, -6.0f, 0);

    glColor3f(0.16f, 0.16f, 0.16f);

    glBegin(GL_QUADS);

    glNormal3f(0, 1, 0);

    glVertex3f(-40, 0, -40);
    glVertex3f(40, 0, -40);
    glVertex3f(40, 0, 40);
    glVertex3f(-40, 0, 40);

    glEnd();

    glPopMatrix();
}

void drawBackWall()
{
    glDisable(GL_DEPTH_TEST);

    glPushMatrix();

    glTranslatef(0, 7.0f, -18.0f);

    glColor3f(0.06f, 0.06f, 0.07f);

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);

    glVertex3f(-35, -20, 0);
    glVertex3f(35, -20, 0);
    glVertex3f(35, 20, 0);
    glVertex3f(-35, 20, 0);

    glEnd();

    glEnable(GL_DEPTH_TEST);

    glPopMatrix();
}

void drawClockBase()
{
    applyDarkMetalMaterial();

    drawBox(0, -5.35f, -1.2f, 8.6f, 0.35f, 4.6f);

    glColor3f(0.26f, 0.16f, 0.08f);

    drawBox(0, -5.0f, -1.2f, 8.0f, 0.5f, 4.0f);

    applyGoldMaterial();

    drawBox(0, -4.65f, -1.2f, 8.3f, 0.08f, 4.3f);
}

void drawMachineBackPlate()
{
    glPushMatrix();

    glTranslatef(0, 0, -3.25f);

    applyDarkMetalMaterial();

    glScalef(1.0f, 1.0f, 0.12f);

    glutSolidTorus(0.22, 4.9, 60, 140);

    glPopMatrix();

    applyDarkMetalMaterial();

    drawBox(0, 0, -3.35f, 8.8f, 0.18f, 0.18f);
    drawBox(0, 2.8f, -3.35f, 7.6f, 0.16f, 0.16f);
    drawBox(0, -2.8f, -3.35f, 7.6f, 0.16f, 0.16f);
    drawBox(-4.2f, 0, -3.35f, 0.18f, 5.6f, 0.18f);
    drawBox(4.2f, 0, -3.35f, 0.18f, 5.6f, 0.18f);
}

void drawSupports()
{
    applySteelMaterial();

    drawBox(-3.7f, -2.0f, -1.6f, 0.28f, 6.0f, 0.28f);
    drawBox(3.7f, -2.0f, -1.6f, 0.28f, 6.0f, 0.28f);

    applyGoldMaterial();

    drawBox(-3.7f, 1.1f, -1.6f, 0.45f, 0.18f, 0.45f);
    drawBox(3.7f, 1.1f, -1.6f, 0.45f, 0.18f, 0.45f);
}

void renderEnvironment()
{
    drawFloor();
    drawBackWall();
    drawClockBase();
    drawMachineBackPlate();
    drawSupports();
}