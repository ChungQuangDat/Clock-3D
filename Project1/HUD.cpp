#include <GL/glut.h>
#include <string>

#include "Globals.h"

void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_9_BY_15, *text);
        text++;
    }
}

const char* textureName()
{
    if (currentTexture == 1) return "1 - WOOD";
    if (currentTexture == 2) return "2 - METAL";
    return "3 - DIAL";
}

void drawPanel()
{
    glColor4f(0.0f, 0.0f, 0.0f, 0.58f);

    glBegin(GL_QUADS);
    glVertex2f(15, 700);
    glVertex2f(405, 700);
    glVertex2f(405, 255);
    glVertex2f(15, 255);
    glEnd();

    glColor4f(0.95f, 0.7f, 0.15f, 0.95f);

    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);
    glVertex2f(15, 700);
    glVertex2f(405, 700);
    glVertex2f(405, 255);
    glVertex2f(15, 255);
    glEnd();
}

void renderHUD()
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    gluOrtho2D(0, 1280, 0, 720);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    drawPanel();

    glColor3f(1.0f, 0.78f, 0.18f);
    drawText(30, 670, "3D MECHANICAL CLOCK SIMULATOR");

    glColor3f(0.92f, 0.92f, 0.92f);

    drawText(30, 625, fastMode ? "FAST MODE   : ON" : "FAST MODE   : OFF");
    drawText(30, 595, lightingEnabled ? "LIGHT       : ON  (L to toggle)" : "LIGHT       : OFF (L to toggle)");
    drawText(30, 565, textureName());

    drawText(
        30,
        535,
        autoCameraEnabled ?
        "CAMERA MODE : CINEMATIC AUTO" :
        "CAMERA MODE : ORBIT"
    );

    drawText(30, 505, "SYSTEM      : ACTIVE");

    glColor3f(0.0f, 0.9f, 1.0f);
    drawText(30, 465, "--- CONTROLS ---");

    glColor3f(0.88f, 0.88f, 0.88f);

    drawText(30, 430, "Space  : Toggle Fast Mode");
    drawText(30, 400, "L      : Toggle Light");
    drawText(30, 370, "1/2/3  : Change Texture Mode");
    drawText(30, 340, "C      : Change Camera Mode");
    drawText(30, 310, "I/O    : Zoom In / Out");
    drawText(30, 280, "Arrows : Rotate Camera");
    drawText(30, 260, "Mouse  : Orbit Camera     ESC : Exit");

    glDisable(GL_BLEND);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}