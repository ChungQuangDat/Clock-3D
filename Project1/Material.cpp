#include <GL/glut.h>
#include "Globals.h"

void applyGoldMaterial()
{
    GLfloat ambient[] = { 0.35f, 0.25f, 0.08f, 1.0f };
    GLfloat diffuse[] = { 0.85f, 0.65f, 0.18f, 1.0f };
    GLfloat specular[] = { 1.0f, 0.9f,  0.5f,  1.0f };
    GLfloat shininess[] = { 120.0f };

    if (currentTexture == 1)
    {
        ambient[0] = 0.25f; ambient[1] = 0.12f; ambient[2] = 0.04f;
        diffuse[0] = 0.45f; diffuse[1] = 0.23f; diffuse[2] = 0.07f;
    }
    else if (currentTexture == 2)
    {
        ambient[0] = 0.22f; ambient[1] = 0.22f; ambient[2] = 0.24f;
        diffuse[0] = 0.70f; diffuse[1] = 0.72f; diffuse[2] = 0.75f;
    }
    else if (currentTexture == 3)
    {
        ambient[0] = 0.38f; ambient[1] = 0.30f; ambient[2] = 0.12f;
        diffuse[0] = 0.95f; diffuse[1] = 0.75f; diffuse[2] = 0.22f;
    }

    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shininess);
}

void applySteelMaterial()
{
    GLfloat ambient[] = { 0.25f, 0.25f, 0.28f, 1.0f };
    GLfloat diffuse[] = { 0.65f, 0.68f, 0.72f, 1.0f };
    GLfloat specular[] = { 0.95f, 0.95f, 1.0f,  1.0f };
    GLfloat shininess[] = { 140.0f };

    if (currentTexture == 1)
    {
        ambient[0] = 0.18f; ambient[1] = 0.09f; ambient[2] = 0.03f;
        diffuse[0] = 0.38f; diffuse[1] = 0.20f; diffuse[2] = 0.07f;
        specular[0] = 0.35f; specular[1] = 0.2f; specular[2] = 0.1f;
    }
    else if (currentTexture == 2)
    {
        ambient[0] = 0.22f; ambient[1] = 0.22f; ambient[2] = 0.25f;
        diffuse[0] = 0.78f; diffuse[1] = 0.80f; diffuse[2] = 0.84f;
        specular[0] = 1.0f; specular[1] = 1.0f; specular[2] = 1.0f;
    }
    else if (currentTexture == 3)
    {
        ambient[0] = 0.45f; ambient[1] = 0.40f; ambient[2] = 0.30f;
        diffuse[0] = 1.0f;  diffuse[1] = 0.93f; diffuse[2] = 0.74f;
        specular[0] = 0.35f; specular[1] = 0.35f; specular[2] = 0.3f;
    }

    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shininess);
}

void applyDarkMetalMaterial()
{
    GLfloat ambient[] = { 0.08f, 0.08f, 0.08f, 1.0f };
    GLfloat diffuse[] = { 0.22f, 0.22f, 0.24f, 1.0f };
    GLfloat specular[] = { 0.7f,  0.7f,  0.7f,  1.0f };
    GLfloat shininess[] = { 90.0f };

    if (currentTexture == 1)
    {
        ambient[0] = 0.12f; ambient[1] = 0.06f; ambient[2] = 0.025f;
        diffuse[0] = 0.28f; diffuse[1] = 0.14f; diffuse[2] = 0.05f;
    }
    else if (currentTexture == 2)
    {
        ambient[0] = 0.10f; ambient[1] = 0.10f; ambient[2] = 0.12f;
        diffuse[0] = 0.32f; diffuse[1] = 0.34f; diffuse[2] = 0.38f;
    }
    else if (currentTexture == 3)
    {
        ambient[0] = 0.32f; ambient[1] = 0.24f; ambient[2] = 0.08f;
        diffuse[0] = 0.75f; diffuse[1] = 0.52f; diffuse[2] = 0.16f;
    }

    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, shininess);
}