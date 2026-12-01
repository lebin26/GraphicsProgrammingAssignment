#include "main.hpp"

int swordCount = 6;
float swordScale = 0.48f;
float swordCenterRadius = 5.57f * 0.24f * swordScale;
float swordRingAngle = 0.0f;
float swordCenterY = 0.80f;
float swordCenterZ = -0.42f;
static DWORD previousFrameTime = 0;
static bool hasPreviousFrameTime = false;
static float rotationAngle = 0.0f;

void updateAnimation()
{
	const DWORD currentFrameTime = GetTickCount();
	float elapsedSeconds = 0.0f;
	if (hasPreviousFrameTime) {
		elapsedSeconds = (currentFrameTime - previousFrameTime) / 1000.0f;
	}
	previousFrameTime = currentFrameTime;
	hasPreviousFrameTime = true;

	swordRingAngle = fmodf(swordRingAngle + 42.0f * elapsedSeconds, 360.0f);
	rotationAngle = fmodf(rotationAngle + 20.0f * elapsedSeconds, 360.0f);
}

float getRotationAngle()
{
	return rotationAngle;
}

void drawOrbitingSwords()
{
	orbitingSword = true;
	for (int swordNumber = 0; swordNumber < swordCount; ++swordNumber) {
		float swordAngle = swordRingAngle + swordNumber * (360.0f / swordCount);
		float swordRadians = swordAngle * 3.14159265f / 180.0f;
		float swordX = swordCenterRadius * cosf(swordRadians);
		float swordY = swordCenterY + swordCenterRadius * sinf(swordRadians);

		glPushMatrix();
		glTranslatef(swordX, swordY, swordCenterZ);
		glRotatef(swordAngle, 0.0f, 0.0f, 1.0f);
		glScalef(swordScale, swordScale, swordScale);
		drawSword();
		glPopMatrix();
	}
	orbitingSword = false;
}
