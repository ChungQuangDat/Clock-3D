#define _CRT_SECURE_NO_WARNINGS
#include "Clock.h"
#include "Globals.h"
#include <GL/glut.h>
#include <ctime>
#include <cmath>
#include <cstdio>

//  CẬP NHẬT THỜI GIAN 
void updateTimeAngles() {
    time_t rawtime;
    struct tm* timeinfo;
    time(&rawtime);
    timeinfo = localtime(&rawtime);

    int seconds = timeinfo->tm_sec;
    int minutes = timeinfo->tm_min;
    int hours = timeinfo->tm_hour % 12;

    if (!isFastMode) {
        secondAngle = seconds * 6.0f;
        minuteAngle = minutes * 6.0f + seconds * 0.1f;
        hourAngle = hours * 30.0f + minutes * 0.5f;
        gearAngle += 1.0f;
    }
    else {
        static float fastSecond = 0;
        static float fastMinute = 0;
        static float fastHour = 0;

        fastSecond += 72.0f;
        if (fastSecond >= 360.0f) {
            fastSecond -= 360.0f;
            fastMinute += 6.0f;
        }
        if (fastMinute >= 360.0f) {
            fastMinute -= 360.0f;
            fastHour += 30.0f;
        }
        if (fastHour >= 360.0f) fastHour -= 360.0f;

        secondAngle = fastSecond;
        minuteAngle = fastMinute;
        hourAngle = fastHour;
        gearAngle += 24.0f;
    }

    if (gearAngle > 360.0f) gearAngle -= 360.0f;
}

//  VẼ HÌNH TRỤ 
void drawSolidCylinder(float radius, float height, int slices) {
    float angleStep = 2.0f * 3.14159f / slices;

    glBegin(GL_QUADS);
    for (int i = 0; i < slices; i++) {
        float angle1 = i * angleStep;
        float angle2 = (i + 1) * angleStep;
        float x1 = radius * cos(angle1);
        float z1 = radius * sin(angle1);
        float x2 = radius * cos(angle2);
        float z2 = radius * sin(angle2);

        glNormal3f(x1, 0, z1);
        glVertex3f(x1, -height / 2, z1);
        glVertex3f(x1, height / 2, z1);
        glNormal3f(x2, 0, z2);
        glVertex3f(x2, height / 2, z2);
        glVertex3f(x2, -height / 2, z2);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, -1, 0);
    glVertex3f(0, -height / 2, 0);
    for (int i = 0; i <= slices; i++) {
        float angle = i * angleStep;
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        glVertex3f(x, -height / 2, z);
    }
    glEnd();

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(0, height / 2, 0);
    for (int i = 0; i <= slices; i++) {
        float angle = i * angleStep;
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        glVertex3f(x, height / 2, z);
    }
    glEnd();
}

void drawHand(float length, float width, float thickness, float angleDeg, float r, float g, float b) {
    glPushMatrix();
    glRotatef(90.0f - angleDeg, 0, 0, 1);
    glColor3f(r, g, b);

    glBegin(GL_QUADS);
    glVertex3f(0.0f, -width / 2, thickness / 2);
    glVertex3f(length, -width / 2, thickness / 2);
    glVertex3f(length, width / 2, thickness / 2);
    glVertex3f(0.0f, width / 2, thickness / 2);
    glEnd();

    glPushMatrix();
    glTranslatef(length, 0, 0);
    glutSolidSphere(width * 1.3f, 16, 16);
    glPopMatrix();

    glPopMatrix();
}

//  BÁNH RĂNG ĐẸP 
void drawBeautifulGear(float radius, float angle, float r, float g, float b, int teeth) {
    glPushMatrix();
    glRotatef(angle, 0, 0, 1);

    if (isLightingOn) glEnable(GL_LIGHTING);
    glColor3f(r, g, b);

    float toothAngleStep = 360.0f / teeth;
    for (int i = 0; i < teeth; i++) {
        glPushMatrix();
        glRotatef(i * toothAngleStep, 0, 0, 1);

        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glVertex3f(radius - 0.12f, -0.10f, 0.08f);
        glVertex3f(radius + 0.10f, -0.10f, 0.08f);
        glVertex3f(radius + 0.10f, 0.10f, 0.08f);
        glVertex3f(radius - 0.12f, 0.10f, 0.08f);

        glNormal3f(0, 0, -1);
        glVertex3f(radius - 0.12f, -0.10f, -0.08f);
        glVertex3f(radius - 0.12f, 0.10f, -0.08f);
        glVertex3f(radius + 0.10f, 0.10f, -0.08f);
        glVertex3f(radius + 0.10f, -0.10f, -0.08f);
        glEnd();

        glPopMatrix();
    }

    glutSolidTorus(0.10f, radius - 0.22f, 24, 60);

    glPushMatrix();
    glTranslatef(0, 0, 0);
    drawSolidCylinder(0.18f, 0.12f, 24);
    glPopMatrix();

    for (int i = 0; i < 6; i++) {
        glPushMatrix();
        glRotatef(i * 60.0f, 0, 0, 1);
        glBegin(GL_QUADS);
        glNormal3f(0, 0, 1);
        glVertex3f(0.28f, -0.05f, 0.06f);
        glVertex3f(radius - 0.35f, -0.05f, 0.06f);
        glVertex3f(radius - 0.35f, 0.05f, 0.06f);
        glVertex3f(0.28f, 0.05f, 0.06f);
        glEnd();
        glPopMatrix();
    }

    glPopMatrix();
}

// VẼ MẶT ĐỒNG HỒ ĐẸP 
void drawClockFace() {
    glPushMatrix();
    glTranslatef(0, 0, 0.48f);

    if (isLightingOn) glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, currentBodyTexture);

    GLUquadric* quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);
    gluDisk(quad, 0.0f, 1.88f, 64, 1);
    gluDeleteQuadric(quad);

    glDisable(GL_TEXTURE_2D);

    glDisable(GL_LIGHTING);
    glLineWidth(2.0f);
    glColor3f(0.80f, 0.68f, 0.45f);

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float rad = i * 3.14159f / 180.0f;
        glVertex3f(1.88f * cos(rad), 1.88f * sin(rad), 0.03f);
    }
    glEnd();

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float rad = i * 3.14159f / 180.0f;
        glVertex3f(1.82f * cos(rad), 1.82f * sin(rad), 0.03f);
    }
    glEnd();

    if (isLightingOn) glEnable(GL_LIGHTING);

    glPopMatrix();
}

// VẼ TOÀN BỘ MÔ HÌNH 
void drawClock() {
    drawClockFace();

    // VẠCH SỐ (TAM GIÁC NHỎ CHỈ VÀO SỐ)
    glPushMatrix();
    glTranslatef(0, 0, 0.56f);

    for (int i = 1; i <= 12; i++) {
        float angleDeg = 90.0f - i * 30.0f;
        float rad = angleDeg * 3.14159f / 180.0f;

        float markX = 1.70f * cos(rad);
        float markY = 1.70f * sin(rad);

        glPushMatrix();
        glTranslatef(markX, markY, 0.02f);
        glRotatef(angleDeg, 0, 0, 1);

        glDisable(GL_LIGHTING);
        glColor3f(0.92f, 0.78f, 0.38f);

        glBegin(GL_TRIANGLES);
        glVertex2f(0.00f, 0.12f);
        glVertex2f(-0.05f, -0.08f);
        glVertex2f(0.05f, -0.08f);
        glEnd();

        if (isLightingOn) glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    // SỐ 
    for (int i = 1; i <= 12; i++) {
        float angleDeg = 90.0f - i * 30.0f;
        float rad = angleDeg * 3.14159f / 180.0f;

        float numX = 1.44f * cos(rad);
        float numY = 1.44f * sin(rad);

        char num[4];
        sprintf(num, "%d", i);

        glDisable(GL_LIGHTING);

        glColor3f(0.05f, 0.05f, 0.05f);
        glRasterPos3f(numX - 0.07f, numY - 0.07f, 0.05f);
        for (char* c = num; *c != '\0'; c++)
            glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);

        glColor3f(0.98f, 0.94f, 0.82f);
        glRasterPos3f(numX - 0.05f, numY - 0.05f, 0.06f);
        for (char* c = num; *c != '\0'; c++)
            glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);

        if (isLightingOn) glEnable(GL_LIGHTING);
    }

    glPopMatrix();

    // KIM ĐỒNG HỒ 
    glPushMatrix();
    glTranslatef(0, 0, 0.59f);

    drawHand(1.35f, 0.04f, 0.02f, secondAngle, 1.0f, 0.25f, 0.25f);
    drawHand(1.20f, 0.07f, 0.04f, minuteAngle, 0.25f, 0.45f, 0.85f);
    drawHand(0.85f, 0.10f, 0.05f, hourAngle, 0.92f, 0.78f, 0.38f);

    glColor3f(0.85f, 0.70f, 0.35f);
    glutSolidSphere(0.10f, 24, 24);

    glPopMatrix();

    // BÁNH RĂNG (5 CÁI - MỖI CÁI MỘT MÀU) 
    glPushMatrix();
    glTranslatef(0, 0, -0.78f);

    // Bánh răng trung tâm lớn - Màu VÀNG KIM
    drawBeautifulGear(1.32f, gearAngle, 0.95f, 0.80f, 0.25f, 32);

    // Bánh răng phải trên - Màu ĐỒNG ĐỎ
    glPushMatrix();
    glTranslatef(2.15f, 1.25f, 0);
    drawBeautifulGear(0.88f, -gearAngle * 1.8f, 0.85f, 0.45f, 0.25f, 26);
    glPopMatrix();

    // Bánh răng trái dưới - Màu BẠC
    glPushMatrix();
    glTranslatef(-1.95f, -1.15f, 0);
    drawBeautifulGear(0.78f, gearAngle * 2.2f, 0.75f, 0.78f, 0.85f, 22);
    glPopMatrix();

    // Bánh răng phải dưới - Màu XANH ĐỒNG
    glPushMatrix();
    glTranslatef(1.85f, -1.35f, 0);
    drawBeautifulGear(0.72f, -gearAngle * 1.5f, 0.45f, 0.70f, 0.65f, 20);
    glPopMatrix();

    // Bánh răng trái trên - Màu HỒNG KIM LOẠI
    glPushMatrix();
    glTranslatef(-2.05f, 1.35f, 0);
    drawBeautifulGear(0.68f, gearAngle * 1.3f, 0.85f, 0.55f, 0.65f, 18);
    glPopMatrix();

    glPopMatrix();
}


