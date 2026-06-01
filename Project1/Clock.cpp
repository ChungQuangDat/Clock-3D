#include <GL/glut.h>
#include <ctime>
#include <cmath>

#include "Clock.h"
#include "Material.h"
#include "Globals.h"

#define PI 3.1415926535f

float secondAngle = 0.0f;
float minuteAngle = 0.0f;
float hourAngle = 0.0f;

float simulatedSeconds = 0.0f;

void updateClock()
{
    float speed = fastMode ? 25.0f : 1.0f;

    simulatedSeconds += deltaTime * speed;

    float totalSeconds = simulatedSeconds;

    secondAngle = fmod(totalSeconds * 6.0f, 360.0f);
    minuteAngle = fmod((totalSeconds / 60.0f) * 6.0f, 360.0f);
    hourAngle = fmod((totalSeconds / 3600.0f) * 30.0f, 360.0f);
}

void drawText3D(float x, float y, float z, const char* text)
{
    glDisable(GL_LIGHTING);

    glColor3f(0.08f, 0.08f, 0.08f);

    glRasterPos3f(x, y, z);

    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *text);
        text++;
    }

    glEnable(GL_LIGHTING);
}

void drawHand(float length, float width, float angle, float r, float g, float b)
{
    glPushMatrix();

    glRotatef(-angle, 0, 0, 1);

    glColor3f(r, g, b);

    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, length + 0.18f, 0.35f);
    glVertex3f(-width, 0.0f, 0.35f);
    glVertex3f(width, 0.0f, 0.35f);
    glEnd();

    glBegin(GL_QUADS);
    glVertex3f(-width * 0.6f, -0.35f, 0.35f);
    glVertex3f(width * 0.6f, -0.35f, 0.35f);
    glVertex3f(width, 0.2f, 0.35f);
    glVertex3f(-width, 0.2f, 0.35f);
    glEnd();

    glPopMatrix();
}

void drawMarkers()
{
    for (int i = 0; i < 60; i++)
    {
        glPushMatrix();

        glRotatef(i * 6.0f, 0, 0, 1);

        if (i % 5 == 0)
        {
            applyDarkMetalMaterial();

            glBegin(GL_QUADS);
            glVertex3f(-0.07f, 3.15f, 0.32f);
            glVertex3f(0.07f, 3.15f, 0.32f);
            glVertex3f(0.07f, 3.55f, 0.32f);
            glVertex3f(-0.07f, 3.55f, 0.32f);
            glEnd();
        }
        else
        {
            glColor3f(0.22f, 0.22f, 0.22f);

            glBegin(GL_QUADS);
            glVertex3f(-0.025f, 3.28f, 0.32f);
            glVertex3f(0.025f, 3.28f, 0.32f);
            glVertex3f(0.025f, 3.48f, 0.32f);
            glVertex3f(-0.025f, 3.48f, 0.32f);
            glEnd();
        }

        glPopMatrix();
    }
}

void drawRomanNumbers()
{
    const char* nums[12] =
    {
        "XII", "I", "II", "III", "IV", "V",
        "VI", "VII", "VIII", "IX", "X", "XI"
    };

    for (int i = 0; i < 12; i++)
    {
        float angle = (90.0f - i * 30.0f) * PI / 180.0f;

        float radius = 2.75f;

        float x = cos(angle) * radius - 0.18f;
        float y = sin(angle) * radius - 0.1f;

        drawText3D(x, y, 0.38f, nums[i]);
    }
}

void drawGlassCover()
{
    glPushMatrix();

    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.75f, 0.9f, 1.0f, 0.14f);

    GLUquadric* glass = gluNewQuadric();

    glTranslatef(0, 0, 0.43f);

    gluDisk(glass, 0, 3.95, 100, 1);

    gluDeleteQuadric(glass);

    glDisable(GL_BLEND);

    glEnable(GL_LIGHTING);

    glPopMatrix();
}

void renderClock()
{
    glPushMatrix();

    // ==========================
    // BACK BODY
    // ==========================

    glPushMatrix();

    glTranslatef(0, 0, -0.45f);

    applyDarkMetalMaterial();

    glutSolidTorus(0.45, 4.25, 80, 140);

    glPopMatrix();

    // ==========================
    // OUTER GOLD RING
    // ==========================

    glPushMatrix();

    glTranslatef(0, 0, 0.08f);

    applyGoldMaterial();

    glutSolidTorus(0.13, 4.35, 60, 140);

    glPopMatrix();

    // ==========================
    // MAIN BLACK RING
    // ==========================

    glPushMatrix();

    glTranslatef(0, 0, 0.12f);

    applyDarkMetalMaterial();

    glutSolidTorus(0.28, 4.08, 80, 140);

    glPopMatrix();

    // ==========================
    // CLOCK FACE
    // ==========================

    glPushMatrix();

    glTranslatef(0, 0, 0.18f);

    glColor3f(0.92f, 0.90f, 0.82f);

    glDisable(GL_LIGHTING);

    GLUquadric* disk = gluNewQuadric();

    gluDisk(disk, 0, 3.82, 120, 1);

    gluDeleteQuadric(disk);

    glEnable(GL_LIGHTING);

    glPopMatrix();

    // ==========================
    // INNER DECORATIVE RING
    // ==========================

    glPushMatrix();

    glTranslatef(0, 0, 0.30f);

    applyGoldMaterial();

    glutSolidTorus(0.025, 3.0, 30, 100);

    glPopMatrix();

    // ==========================
    // MARKERS + ROMAN NUMBERS
    // ==========================

    drawMarkers();
    drawRomanNumbers();

    // ==========================
    // HANDS
    // ==========================

    drawHand(1.65f, 0.16f, hourAngle, 0.95f, 0.82f, 0.35f);
    drawHand(2.55f, 0.10f, minuteAngle, 0.95f, 0.82f, 0.35f);
    drawHand(3.15f, 0.035f, secondAngle, 1.0f, 0.15f, 0.08f);

    // ==========================
    // CENTER CAP
    // ==========================

    glPushMatrix();

    glTranslatef(0, 0, 0.48f);

    applyGoldMaterial();

    glutSolidSphere(0.18, 35, 35);

    glPopMatrix();

    drawGlassCover();

    glPopMatrix();
}