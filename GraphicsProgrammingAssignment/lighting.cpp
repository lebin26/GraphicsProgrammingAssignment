#include "main.hpp"

static GLfloat lightAmbient[] = { 0.20f, 0.20f, 0.20f, 1.0f };
static GLfloat lightDiffuse[] = { 1.0f, 0.20f, 0.20f, 1.0f };
static GLfloat lightPosition[] = { 2.0f, 2.0f, 2.0f, 1.0f };

static GLfloat materialAmbient[] = { 0.25f, 0.25f, 0.25f, 1.0f };
static GLfloat materialDiffuse[] = { 0.85f, 0.85f, 0.85f, 1.0f };
static bool lightingEnabled = true;

void initializeLighting()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, materialAmbient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, materialDiffuse);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHTING);
}

void applyLighting()
{
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);
    if (lightingEnabled) {
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
    } else {
        glDisable(GL_LIGHTING);
    }
}

void toggleLighting()
{
    lightingEnabled = !lightingEnabled;
}

void adjustLightPosition(float x, float y, float z)
{
    lightPosition[0] += x;
    lightPosition[1] += y;
    lightPosition[2] += z;
}
