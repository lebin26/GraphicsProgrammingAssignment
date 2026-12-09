#include "main.hpp"
#include "textureManager.hpp"

	static bool useMetalSpear = false;

	static void drawSpearRing(GLUquadricObj* quadric, float y, float length, float radius, float red, float green, float blue, bool useTexture = false, ManagedTextureSlot texture = TEXTURE_SPEAR_WOOD)
	{
		glPushMatrix();
		glTranslatef(0.0f, y, 0.0f);
		glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
		surfaceColor(red, green, blue);
		applyQuadricLight();
		if (useTexture && bindTexture(texture)) {
			gluQuadricTexture(quadric, GL_TRUE);
		}
		gluCylinder(quadric, radius, radius, length, 12, 1);
		if (useTexture) {
			gluQuadricTexture(quadric, GL_FALSE);
			unbindTexture();
		}
		glPopMatrix();
	}

	static void drawSpearHead()
	{
		// Two raised steel faces meet along the center ridge.
		bindTexture(TEXTURE_SPEAR_METAL);
		const GLboolean surfaceLightingEnabled_1 = glIsEnabled(GL_LIGHTING);
		glDisable(GL_LIGHTING);
		glBegin(GL_TRIANGLES);
		surfaceColor(1.0f, 1.0f, 1.0f);
		surfaceNormal(0.0f, 0.35f, 1.0f);
		glTexCoord2f(0.5f, 1.0f);
		glVertex3f(0.0f, 2.20f, 0.0f);
		glTexCoord2f(0.0f, 0.0f);
		glVertex3f(-0.20f, 1.57f, 0.0f);
		glTexCoord2f(0.5f, 0.18f);
		glVertex3f(0.0f, 1.48f, 0.10f);

		surfaceColor(1.0f, 1.0f, 1.0f);
		surfaceNormal(0.0f, 0.35f, 1.0f);
		glTexCoord2f(0.5f, 1.0f);
		glVertex3f(0.0f, 2.20f, 0.0f);
		glTexCoord2f(0.5f, 0.18f);
		glVertex3f(0.0f, 1.48f, 0.10f);
		glTexCoord2f(1.0f, 0.0f);
		glVertex3f(0.20f, 1.57f, 0.0f);

		surfaceColor(0.8f, 0.9f, 0.95f);
		surfaceNormal(0.0f, 0.0f, -1.0f);
		glTexCoord2f(0.5f, 1.0f);
		glVertex3f(0.0f, 2.20f, 0.0f);
		glTexCoord2f(1.0f, 0.0f);
		glVertex3f(0.20f, 1.57f, 0.0f);
		glTexCoord2f(0.0f, 0.0f);
		glVertex3f(-0.20f, 1.57f, 0.0f);
		glEnd();
		if (surfaceLightingEnabled_1) glEnable(GL_LIGHTING);

		// Small swept side blades give the head a fantasy silhouette.
		const GLboolean surfaceLightingEnabled_2 = glIsEnabled(GL_LIGHTING);
		glDisable(GL_LIGHTING);
		glBegin(GL_TRIANGLES);
		surfaceColor(1.0f, 1.0f, 1.0f);
		surfaceNormal(0.0f, 0.0f, 1.0f);
		glTexCoord2f(0.0f, 0.75f);
		glVertex3f(-0.12f, 1.56f, 0.035f);
		glTexCoord2f(0.9f, 0.05f);
		glVertex3f(-0.37f, 1.31f, 0.015f);
		glTexCoord2f(1.0f, 0.55f);
		glVertex3f(-0.08f, 1.38f, 0.07f);
		glTexCoord2f(0.0f, 0.75f);
		glVertex3f(0.12f, 1.56f, 0.035f);
		glTexCoord2f(1.0f, 0.55f);
		glVertex3f(0.08f, 1.38f, 0.07f);
		glTexCoord2f(0.9f, 0.05f);
		glVertex3f(0.37f, 1.31f, 0.015f);
		glEnd();
		if (surfaceLightingEnabled_2) glEnable(GL_LIGHTING);
		unbindTexture();
	}

	static void drawRibbon(float time, float phase, bool acrossDepth, float red, float green, float blue)
	{
		const int sections = 10;
		const float length = 0.62f;
		const float width = 0.10f;
		const float wave = time * 6.0f + phase;

		const GLboolean surfaceLightingEnabled_3 = glIsEnabled(GL_LIGHTING);
		glDisable(GL_LIGHTING);
		glBegin(GL_QUAD_STRIP);
		surfaceColor(red, green, blue);
		for (int section = 0; section <= sections; ++section) {
	const float t = section / (sections * 1.0f);
			const float y = 1.30f - length * t;
			const float sway = sinf(wave - t * 3.0f) * 0.13f * t;
			const float flutter = cosf(wave * 0.8f - t * 4.0f) * 0.045f * t;
			float x;
			float z;
			float widthX;
			float widthZ;
			if (acrossDepth) {
				x = sway;
				z = flutter;
				widthX = 0.0f;
				widthZ = width;
			} else {
				x = flutter;
				z = sway;
				widthX = width;
				widthZ = 0.0f;
			}
			surfaceNormal(0.0f, 0.2f, 1.0f);
			glVertex3f(x - widthX, y, z - widthZ);
			glVertex3f(x + widthX, y, z + widthZ);
		}
		glEnd();
		if (surfaceLightingEnabled_3) glEnable(GL_LIGHTING);
	}

void cycleSpearTexture()
{
	useMetalSpear = !useMetalSpear;
}

void drawSpear()
{
	GLUquadricObj* quadric = gluNewQuadric();
	if (quadric == NULL) return;

	// The shaft texture switches between wood and metal; collars stay gold.
	ManagedTextureSlot shaftTexture;
	if (useMetalSpear) {
		shaftTexture = TEXTURE_SPEAR_METAL;
	} else {
		shaftTexture = TEXTURE_SPEAR_WOOD;
	}
	drawSpearRing(quadric, -1.55f, 2.92f, 0.035f, 1.0f, 1.0f, 1.0f, true, shaftTexture);
	drawSpearRing(quadric, 1.26f, 0.12f, 0.065f, 0.72f, 0.50f, 0.18f);
	drawSpearRing(quadric, 1.12f, 0.06f, 0.052f, 0.82f, 0.66f, 0.30f);

	drawSpearHead();

	// A small cyan gem adds a restrained fantasy accent beneath the blade.
	glPushMatrix();
	glTranslatef(0.0f, 1.33f, 0.075f);
	glScalef(0.075f, 0.09f, 0.055f);
	surfaceColor(0.18f, 0.82f, 0.90f);
	applyQuadricLight();
	gluSphere(quadric, 1.0, 12, 8);
	glPopMatrix();

	const float time = getAnimationTime();
	drawRibbon(time, 0.0f, false, 0.72f, 0.08f, 0.12f);
	drawRibbon(time, 2.2f, true, 0.92f, 0.20f, 0.18f);

	gluDeleteQuadric(quadric);
}
