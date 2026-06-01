#include <GL/glut.h>

// ==========================
// BASIC BOX
// ==========================

void drawWallBox(float x, float y, float z, float sx, float sy, float sz)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    glutSolidCube(1.0);

    glPopMatrix();
}

// ==========================
// TEXT
// ==========================

void drawWallText(float x, float y, float z, const char* text)
{
    glDisable(GL_LIGHTING);

    glColor3f(0.12f, 0.08f, 0.03f);

    glRasterPos3f(x, y, z);

    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }

    glEnable(GL_LIGHTING);
}

// ==========================
// SIGN BOARD
// ==========================

void drawSign()
{
    // outer frame
    glColor3f(0.15f, 0.08f, 0.035f);

    drawWallBox(
        0.0f,
        4.45f,
        -17.70f,
        4.7f,
        1.05f,
        0.12f
    );

    // gold border
    glColor3f(0.75f, 0.52f, 0.15f);

    drawWallBox(
        0.0f,
        4.45f,
        -17.60f,
        4.35f,
        0.78f,
        0.05f
    );

    // inner board
    glColor3f(0.72f, 0.63f, 0.43f);

    drawWallBox(
        0.0f,
        4.45f,
        -17.53f,
        4.0f,
        0.58f,
        0.04f
    );

    drawWallText(
        -1.45f,
        4.52f,
        -17.45f,
        "MECHANICAL CLOCK"
    );

    drawWallText(
        -0.72f,
        4.24f,
        -17.45f,
        "WORKSHOP"
    );
}

// ==========================
// LAMP
// ==========================

void drawLamp(float x)
{
    // holder
    glColor3f(0.04f, 0.04f, 0.04f);

    drawWallBox(
        x,
        3.85f,
        -17.55f,
        0.25f,
        0.55f,
        0.12f
    );

    // lamp body
    glColor3f(0.10f, 0.08f, 0.05f);

    drawWallBox(
        x,
        3.45f,
        -17.40f,
        0.65f,
        0.18f,
        0.18f
    );

    // bulb
    glColor3f(1.0f, 0.76f, 0.22f);

    glPushMatrix();

    glTranslatef(
        x,
        3.25f,
        -17.28f
    );

    glutSolidSphere(
        0.18,
        24,
        24
    );

    glPopMatrix();

    // fake light cone
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(
        1.0f,
        0.75f,
        0.18f,
        0.18f
    );

    glBegin(GL_TRIANGLES);

    glVertex3f(x, 3.10f, -17.25f);
    glVertex3f(x - 0.9f, 2.05f, -17.25f);
    glVertex3f(x + 0.9f, 2.05f, -17.25f);

    glEnd();

    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// ==========================
// BLUEPRINT
// ==========================

void drawBlueprint(float x, float y)
{
    float z = -17.55f;

    // frame
    glColor3f(0.14f, 0.07f, 0.035f);

    drawWallBox(
        x,
        y,
        z,
        2.55f,
        2.05f,
        0.12f
    );

    // paper
    glColor3f(0.84f, 0.80f, 0.68f);

    drawWallBox(
        x,
        y,
        z + 0.08f,
        2.18f,
        1.65f,
        0.04f
    );

    // technical lines
    glDisable(GL_LIGHTING);

    glColor3f(0.10f, 0.10f, 0.10f);

    float frontZ = z + 0.13f;

    // outer diamond
    glBegin(GL_LINE_LOOP);
    glVertex3f(x, y + 0.65f, frontZ);
    glVertex3f(x + 0.65f, y, frontZ);
    glVertex3f(x, y - 0.65f, frontZ);
    glVertex3f(x - 0.65f, y, frontZ);
    glEnd();

    // inner diamond
    glBegin(GL_LINE_LOOP);
    glVertex3f(x, y + 0.38f, frontZ);
    glVertex3f(x + 0.38f, y, frontZ);
    glVertex3f(x, y - 0.38f, frontZ);
    glVertex3f(x - 0.38f, y, frontZ);
    glEnd();

    // axis lines
    glBegin(GL_LINES);

    glVertex3f(x - 0.95f, y, frontZ);
    glVertex3f(x + 0.95f, y, frontZ);

    glVertex3f(x, y - 0.80f, frontZ);
    glVertex3f(x, y + 0.80f, frontZ);

    glVertex3f(x - 0.80f, y - 0.55f, frontZ);
    glVertex3f(x + 0.80f, y + 0.55f, frontZ);

    glVertex3f(x - 0.80f, y + 0.55f, frontZ);
    glVertex3f(x + 0.80f, y - 0.55f, frontZ);

    glEnd();

    // small labels
    glRasterPos3f(x - 0.85f, y + 0.68f, frontZ);
    const char* t1 = "GEAR PLAN";
    while (*t1)
    {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *t1);
        t1++;
    }

    glRasterPos3f(x - 0.38f, y - 0.88f, frontZ);
    const char* t2 = "AXIS 12";
    while (*t2)
    {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *t2);
        t2++;
    }

    glEnable(GL_LIGHTING);
}

// ==========================
// BOOK
// ==========================

void drawBook(float x, float y, float z, float r, float g, float b)
{
    glColor3f(r, g, b);

    drawWallBox(
        x,
        y,
        z,
        0.22f,
        0.72f,
        0.18f
    );
}

// ==========================
// SHELF LEFT
// ==========================

void drawLeftShelf()
{
    float z = -17.45f;

    glColor3f(0.28f, 0.16f, 0.07f);

    drawWallBox(
        -6.0f,
        0.30f,
        z,
        2.8f,
        0.15f,
        0.32f
    );

    drawBook(-6.75f, 0.75f, z + 0.12f, 0.22f, 0.08f, 0.04f);
    drawBook(-6.45f, 0.72f, z + 0.12f, 0.08f, 0.10f, 0.20f);
    drawBook(-6.15f, 0.78f, z + 0.12f, 0.30f, 0.20f, 0.06f);
    drawBook(-5.85f, 0.70f, z + 0.12f, 0.14f, 0.06f, 0.04f);

    // small brass gear
    glColor3f(0.76f, 0.55f, 0.16f);

    glPushMatrix();

    glTranslatef(
        -5.15f,
        0.78f,
        z + 0.14f
    );

    glutSolidTorus(
        0.04,
        0.30,
        18,
        40
    );

    glPopMatrix();
}

// ==========================
// SHELF RIGHT
// ==========================

void drawRightShelf()
{
    float z = -17.45f;

    glColor3f(0.28f, 0.16f, 0.07f);

    drawWallBox(
        6.0f,
        0.30f,
        z,
        2.8f,
        0.15f,
        0.32f
    );

    // hourglass body
    glColor3f(0.70f, 0.50f, 0.15f);

    drawWallBox(
        5.35f,
        0.82f,
        z + 0.12f,
        0.35f,
        0.75f,
        0.16f
    );

    // gear group
    glColor3f(0.76f, 0.55f, 0.16f);

    glPushMatrix();
    glTranslatef(6.15f, 0.75f, z + 0.12f);
    glutSolidTorus(0.04, 0.26, 18, 40);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(6.75f, 0.75f, z + 0.12f);
    glutSolidTorus(0.04, 0.34, 18, 40);
    glPopMatrix();
}

// ==========================
// MAIN
// ==========================

void renderWallArt()
{
    drawSign();

    drawLamp(-5.2f);
    drawLamp(5.2f);

    drawBlueprint(-6.0f, 2.05f);
    drawBlueprint(6.0f, 2.05f);

    drawLeftShelf();
    drawRightShelf();
}