#define _CRT_SECURE_NO_WARNINGS
#include <time.h>
#include <windows.h>
#include <GL/glut.h>
#include <vector> // Cần thiết cho Stars.h

// Các file header của dự án
#include "Globals.h"
#include "Texture.h"
#include "Clock.h"
#include "Camera.h"
#include "Lighting.h"
#include "Input.h"
#include "Stars.h" // Bước 1: Include file Stars.h đã tạo

#pragma comment(lib, "glut32.lib")
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

// HÀM VẼ GIAO DIỆN CỐ ĐỊNH (UI)
void drawUI() {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1024, 0, 768);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.6f);
    glBegin(GL_QUADS);
    glVertex2f(10, 755);
    glVertex2f(280, 755);
    glVertex2f(280, 520);
    glVertex2f(10, 520);
    glEnd();
    glDisable(GL_BLEND);

    auto drawText = [](int x, int y, const char* text) {
        glRasterPos2i(x, y);
        for (const char* c = text; *c; c++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
        };

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(20, 730, isFastMode ? "FAST MODE: ON" : "FAST MODE: OFF");
    drawText(20, 710, isLightingOn ? "LIGHT: ON (L to toggle)" : "LIGHT: OFF (L to toggle)");
    drawText(20, 690, "Texture: 1-Wood, 2-Metal, 3-Dial");

    glColor3f(0.0f, 1.0f, 1.0f);
    drawText(20, 660, "--- CONTROLS ---");

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(20, 640, "Space: Toggle Fast Mode");
    drawText(20, 620, "I/O: Zoom In/Out");
    drawText(20, 600, "Arrows: Rotate Camera");
    drawText(20, 580, "Mouse Drag: Orbit Camera");
    drawText(20, 560, "ESC: Exit");

    glEnable(GL_DEPTH_TEST);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Bước 4: Vẽ sao ngay sau khi reset ma trận
    drawStars();

    updateCamera();
    setupLights();

    glDisable(GL_LIGHTING);
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_LINES);
    for (float i = -5; i <= 5; i += 0.5f) {
        glVertex3f(i, -1.5f, -5); glVertex3f(i, -1.5f, 5);
        glVertex3f(-5, -1.5f, i); glVertex3f(5, -1.5f, i);
    }
    glEnd();
    if (isLightingOn) glEnable(GL_LIGHTING);

    drawClock();
    drawUI();

    glutSwapBuffers();
}

void idle() {
    updateTimeAngles();
    updateStars(); // Bước 3: Cập nhật vị trí sao
    glutPostRedisplay();
    Sleep(16);
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    glutCreateWindow("3D Mechanical Clock Simulation - Group Project");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.12f, 0.15f, 1.0f);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    initTextures();
    initStars(); // Bước 2: Khởi tạo dữ liệu sao

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotion);

    glutMainLoop();
    return 0;
}