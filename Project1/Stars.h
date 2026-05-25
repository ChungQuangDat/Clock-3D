#pragma once
#pragma once
#include <vector>
#include <GL/glut.h>

struct Star {
    float x, y, z;
};

std::vector<Star> stars;

void initStars() {
    for (int i = 0; i < 500; i++) {
        stars.push_back({
            (float)(rand() % 400 - 200) / 10.0f,
            (float)(rand() % 400 - 200) / 10.0f,
            (float)(rand() % 400 - 200) / 10.0f
            });
    }
}

void drawStars() {
    glDisable(GL_LIGHTING);
    glPointSize(2.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS);
    for (auto& s : stars) {
        glVertex3f(s.x, s.y, s.z);
    }
    glEnd();
}

void updateStars() {
    for (auto& s : stars) {
        s.z += 0.08f; // Tốc độ bay
        if (s.z > 20.0f) s.z = -20.0f; // Hồi sinh ngôi sao khi bay xa
    }
}