#include "main.hpp"

int swordCount = 6;
float swordScale = 0.48f;
float swordCenterRadius = 5.57f * 0.24f * swordScale;
float swordRingAngle = 0.0f;
float swordCenterY = 0.80f;
float swordCenterZ = -0.42f;

void updateAnimation(float elapsedSeconds)
{
	swordRingAngle = std::fmod(swordRingAngle + 42.0f * elapsedSeconds, 360.0f);
}

void drawOrbitingSwords()
{
	orbitingSword = true;
	for (int swordNumber = 0; swordNumber < swordCount; ++swordNumber) {
		float swordAngle = swordRingAngle + swordNumber * (360.0f / swordCount);
		float swordRadians = swordAngle * 3.14159265f / 180.0f;
		float swordX = swordCenterRadius * std::cos(swordRadians);
		float swordY = swordCenterY + swordCenterRadius * std::sin(swordRadians);

		glPushMatrix();
		glTranslatef(swordX, swordY, swordCenterZ);
		glRotatef(swordAngle, 0.0f, 0.0f, 1.0f);
		glScalef(swordScale, swordScale, swordScale);
		drawSword();
		glPopMatrix();
	}
	orbitingSword = false;
}
