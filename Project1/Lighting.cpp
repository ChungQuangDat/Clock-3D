#include "Lighting.h"
#include "Globals.h"
#include <GL/glut.h>

// ÁNH SÁNG 
void setupLights() {
    if (!isLightingOn) {
        glDisable(GL_LIGHTING);
        return;
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    GLfloat light0_pos[] = { 5.0f, 5.0f, 5.0f, 1.0f };
    GLfloat light0_diff[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat light0_amb[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, light0_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diff);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_amb);

    GLfloat light1_pos[] = { -3.0f, 2.0f, 4.0f, 1.0f };
    GLfloat light1_diff[] = { 0.6f, 0.5f, 0.4f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diff);
}
