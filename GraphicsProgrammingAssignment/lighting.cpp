#include "main.hpp"

static bool useLighting = true;
static bool lightingEnabled = false;


static GLfloat ambientLights[3][4] = {
	{ 0.10f, 0.10f, 0.11f, 1.0f }, // Day
	{ 0.07f, 0.05f, 0.07f, 1.0f }, // Noon
	{ 0.01f, 0.02f, 0.04f, 1.0f }  // Night
};
static GLfloat diffuseLights[3][4] = {
	{ 0.85f, 0.81f, 0.72f, 1.0f }, // Day
	{ 0.88f, 0.52f, 0.32f, 1.0f }, // Noon
	{ 0.35f, 0.46f, 0.65f, 1.0f }  // Night
};
static GLfloat lightPositions[3][4] = {
	{ -0.650f, 0.8f, 0.90f, 0.0f }, // Day
	{ -1.00f, 0.35f, 0.45f, 0.0f }, // Noon
	{ 0.85f, 1.00f, 0.30f, 0.0f }   // Night
};

void surfaceColor(float red, float green, float blue)
{
	const GLfloat materialColor[4] = { red, green, blue, 1.0f };
	glColor3f(red, green, blue);
	glMaterialfv(GL_FRONT, GL_AMBIENT, materialColor);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, materialColor);
	glMaterialfv(GL_BACK, GL_AMBIENT, materialColor);
	glMaterialfv(GL_BACK, GL_DIFFUSE, materialColor);
}

bool isLightingEnabled()
{
	return lightingEnabled;
}

void setLightingEnabled(bool enabled)
{
	if (enabled) {
		glEnable(GL_LIGHTING);
	}
	else {
		glDisable(GL_LIGHTING);
	}
	lightingEnabled = enabled;
}

void applyLighting()
{
	const int lightingIndex = static_cast<int>(skyTime);
	glEnable(GL_NORMALIZE);
	glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLights[lightingIndex]);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLights[lightingIndex]);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPositions[lightingIndex]);
	setLightingEnabled(useLighting);
}


bool isModelLightingEnabled()
{
	return useLighting;
}


void toggleLighting()
{
	useLighting = !useLighting;
}

void adjustLightPosition(float x, float y, float z)
{
	const int lightingIndex = static_cast<int>(skyTime);
	lightPositions[lightingIndex][0] += x;
	lightPositions[lightingIndex][1] += y;
	lightPositions[lightingIndex][2] += z;
}