#include "main.hpp"
#include "textureManager.hpp"

namespace {
	bool ironSpear = false;

	void drawSpearRing(GLUquadricObj* quadric, float y, float length, float radius, float red, float green, float blue, bool useTexture = false, ManagedTextureSlot texture = TEXTURE_SPEAR_WOOD)
	{
		pushModel();
		glTranslatef(0.0f, y, 0.0f);
		rotateModel(-90.0f, 1.0f, 0.0f, 0.0f);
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
		popModel();
	}

	void drawSpearHead()
	{
		// Two raised steel faces meet along the center ridge.
		bindTexture(TEXTURE_SPEAR_METAL);
		beginSurface(GL_TRIANGLES);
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
		endSurface();

		// Small swept side blades give the head a fantasy silhouette.
		beginSurface(GL_TRIANGLES);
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
		endSurface();
		unbindTexture();
	}

	void drawRibbon(float time, float phase, bool acrossDepth, float red, float green, float blue)
	{
		const int sections = 10;
		const float length = 0.62f;
		const float width = 0.10f;
		const float wave = time * 6.0f + phase;

		beginSurface(GL_QUAD_STRIP);
		surfaceColor(red, green, blue);
		for (int section = 0; section <= sections; ++section) {
			const float t = static_cast<float>(section) / sections;
			const float y = 1.30f - length * t;
			const float sway = sinf(wave - t * 3.0f) * 0.13f * t;
			const float flutter = cosf(wave * 0.8f - t * 4.0f) * 0.045f * t;
			const float x = acrossDepth ? sway : flutter;
			const float z = acrossDepth ? flutter : sway;
			surfaceNormal(0.0f, 0.2f, 1.0f);
			glVertex3f(x - (acrossDepth ? 0.0f : width), y, z - (acrossDepth ? width : 0.0f));
			glVertex3f(x + (acrossDepth ? 0.0f : width), y, z + (acrossDepth ? width : 0.0f));
		}
		endSurface();
	}
}

void cycleSpearTexture()
{
	ironSpear = !ironSpear;
}

void drawSpear()
{
	GLUquadricObj* quadric = gluNewQuadric();
	if (quadric == NULL) return;

	// The shaft texture switches between wood and metal; collars stay gold.
	const ManagedTextureSlot shaftTexture = ironSpear ? TEXTURE_SPEAR_METAL : TEXTURE_SPEAR_WOOD;
	drawSpearRing(quadric, -1.55f, 2.92f, 0.035f, 1.0f, 1.0f, 1.0f, true, shaftTexture);
	drawSpearRing(quadric, 1.26f, 0.12f, 0.065f, 0.72f, 0.50f, 0.18f);
	drawSpearRing(quadric, 1.12f, 0.06f, 0.052f, 0.82f, 0.66f, 0.30f);

	drawSpearHead();

	// A small cyan gem adds a restrained fantasy accent beneath the blade.
	pushModel();
	glTranslatef(0.0f, 1.33f, 0.075f);
	scaleModel(0.075f, 0.09f, 0.055f);
	surfaceColor(0.18f, 0.82f, 0.90f);
	applyQuadricLight();
	gluSphere(quadric, 1.0, 12, 8);
	popModel();

	const float time = getAnimationTime();
	drawRibbon(time, 0.0f, false, 0.72f, 0.08f, 0.12f);
	drawRibbon(time, 2.2f, true, 0.92f, 0.20f, 0.18f);

	gluDeleteQuadric(quadric);
}
