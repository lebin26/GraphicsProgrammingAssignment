#include "main.hpp"
#include "textureManager.hpp"

SkyTime skyTime = SkyTime::Day;

static const ManagedTextureSlot skyFaces[][6] = {
		{ TEXTURE_SKY_BACK, TEXTURE_SKY_FRONT, TEXTURE_SKY_LEFT,
		 TEXTURE_SKY_RIGHT, TEXTURE_SKY_TOP, TEXTURE_SKY_BOTTOM },
		{ TEXTURE_SKY_DUSK_BACK, TEXTURE_SKY_DUSK_FRONT, TEXTURE_SKY_DUSK_LEFT,
		 TEXTURE_SKY_DUSK_RIGHT, TEXTURE_SKY_DUSK_TOP, TEXTURE_SKY_DUSK_BOTTOM },
		{ TEXTURE_SKY_NIGHT_BACK, TEXTURE_SKY_NIGHT_FRONT, TEXTURE_SKY_NIGHT_LEFT,
		 TEXTURE_SKY_NIGHT_RIGHT, TEXTURE_SKY_NIGHT_TOP, TEXTURE_SKY_NIGHT_BOTTOM },
};

static void drawSky(float cameraAngle)
{
	const bool lightingWasEnabled = isLightingEnabled();

	glDisable(GL_DEPTH_TEST);
	setLightingEnabled(false);
	surfaceColor(1.0f, 1.0f, 1.0f);

	const ManagedTextureSlot* faces = skyFaces[static_cast<int>(skyTime)];
	bindTexture(faces[0]);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(-10, -10, -10);
	glTexCoord2f(1, 0); glVertex3f(10, -10, -10);
	glTexCoord2f(1, 1); glVertex3f(10, 10, -10);
	glTexCoord2f(0, 1); glVertex3f(-10, 10, -10);
	glEnd();

	bindTexture(faces[1]);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(10, -10, 10);
	glTexCoord2f(1, 0); glVertex3f(-10, -10, 10);
	glTexCoord2f(1, 1); glVertex3f(-10, 10, 10);
	glTexCoord2f(0, 1); glVertex3f(10, 10, 10);
	glEnd();

	bindTexture(faces[2]);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(-10, -10, 10);
	glTexCoord2f(1, 0); glVertex3f(-10, -10, -10);
	glTexCoord2f(1, 1); glVertex3f(-10, 10, -10);
	glTexCoord2f(0, 1); glVertex3f(-10, 10, 10);
	glEnd();

	bindTexture(faces[3]);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(10, -10, -10);
	glTexCoord2f(1, 0); glVertex3f(10, -10, 10);
	glTexCoord2f(1, 1); glVertex3f(10, 10, 10);
	glTexCoord2f(0, 1); glVertex3f(10, 10, -10);
	glEnd();

	bindTexture(faces[4]);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(-10, 10, -10);
	glTexCoord2f(1, 0); glVertex3f(10, 10, -10);
	glTexCoord2f(1, 1); glVertex3f(10, 10, 10);
	glTexCoord2f(0, 1); glVertex3f(-10, 10, 10);
	glEnd();

	bindTexture(faces[5]);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(-10, -10, 10);
	glTexCoord2f(1, 0); glVertex3f(10, -10, 10);
	glTexCoord2f(1, 1); glVertex3f(10, -10, -10);
	glTexCoord2f(0, 1); glVertex3f(-10, -10, -10);
	glEnd();

	unbindTexture();
	if (skyTime == SkyTime::Night) {
		glPointSize(5.0f);
		surfaceColor(1.0f, 0.96f, 0.78f);
		glBegin(GL_POINTS);
		glVertex3f(-7.0f, 6.0f, -9.9f);
		glVertex3f(-4.2f, 7.5f, -9.9f);
		glVertex3f(-1.0f, 5.2f, -9.9f);
		glVertex3f(2.5f, 7.0f, -9.9f);
		glVertex3f(6.4f, 4.8f, -9.9f);
		glVertex3f(0.8f, 2.8f, -9.9f);
		glEnd();
		glPointSize(1.0f);
	}
	glEnable(GL_DEPTH_TEST);
	if (lightingWasEnabled) {
		setLightingEnabled(true);
	}
}

static void drawFloor()
{
	const float floorY = -0.98f;
	const float floorExtent = 100.0f;

	// Ground plane
	if (bindTexture(TEXTURE_GRASS_TILE)) {
		surfaceColor(1.0f, 1.0f, 1.0f);
	}
	else {
		surfaceColor(0.28f, 0.42f, 0.22f);
	}
	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_QUADS);
	glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-floorExtent, floorY, -floorExtent);
	glTexCoord2f(0.0f, 100.0f);
	glVertex3f(-floorExtent, floorY, floorExtent);
	glTexCoord2f(100.0f, 100.0f);
	glVertex3f(floorExtent, floorY, floorExtent);
	glTexCoord2f(100.0f, 0.0f);
	glVertex3f(floorExtent, floorY, -floorExtent);
	glEnd();
	unbindTexture();
}

static void drawStone(float x, float z, float size, float height, float angle)
{
	const GLfloat edge[6][2] = {
		{ -0.8f, -0.1f },{ -0.4f, -0.7f },{ 0.5f, -0.6f },
		{ 0.9f, 0.0f },{ 0.5f, 0.7f },{ -0.5f, 0.6f }
	};

	glPushMatrix();
	glTranslatef(x, -0.98f, z);
	glRotatef(angle, 0.0f, 1.0f, 0.0f);
	glScalef(size, height, size * 0.85f);
	surfaceColor(0.55f, 0.53f, 0.49f);

	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_POLYGON);
	for (int i = 5; i >= 0; --i) {
		glVertex3f(edge[i][0], 0.5f, edge[i][1]);
	}
	glEnd();

	for (int i = 0; i < 6; ++i) {
		int next = (i + 1) % 6;
		float dx = edge[next][0] - edge[i][0];
		float dz = edge[next][1] - edge[i][1];
		glNormal3f(dz, 0.0f, -dx);
		glBegin(GL_QUADS);
		glVertex3f(edge[i][0], 0.5f, edge[i][1]);
		glVertex3f(edge[next][0], 0.5f, edge[next][1]);
		glVertex3f(edge[next][0] * 1.15f, 0.0f, edge[next][1] * 1.15f);
		glVertex3f(edge[i][0] * 1.15f, 0.0f, edge[i][1] * 1.15f);
		glEnd();
	}

	surfaceColor(0.35f, 0.34f, 0.32f);
	glLineWidth(1.0f);
	const bool surfaceLightingEnabled_6 = isLightingEnabled();
	setLightingEnabled(false);
	glBegin(GL_LINE_LOOP);
	for (int i = 0; i < 6; ++i) {
		glVertex3f(edge[i][0], 0.51f, edge[i][1]);
	}
	glEnd();
	if (surfaceLightingEnabled_6) setLightingEnabled(true);
	glPopMatrix();
}

static void drawGrassBlade(float x, float z, float angle, float size)
{
	glPushMatrix();
	glTranslatef(x, -0.98f, z);
	glRotatef(angle, 0.0f, 1.0f, 0.0f);
	glRotatef(20.0f * sinf(getAnimationTime() * 2.4f + x * 1.7f + z * 1.3f),
		0.0f, 0.0f, 1.0f);
	glScalef(size, size, size);
	surfaceColor(0.33f, 0.70f, 0.20f);
	for (int blade = 0; blade < 2; ++blade) {
		if (blade == 1) glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
		glNormal3f(0.0f, 0.0f, 1.0f);
		glBegin(GL_TRIANGLES);
		glVertex3f(-0.08f, 0.0f, 0.0f);
		glVertex3f(0.08f, 0.0f, 0.0f);
		glVertex3f(0.0f, 0.38f, 0.0f);
		glEnd();
	}
	glPopMatrix();
}

static void drawPathEdge()
{
	surfaceColor(0.48f, 0.44f, 0.37f);
	glNormal3f(0.0f, 1.0f, 0.0f);
	glBegin(GL_TRIANGLE_STRIP);
	glVertex3f(-2.0f, -0.96f, -1.25f);
	glVertex3f(-2.0f, -0.96f, -1.36f);
	glVertex3f(-1.0f, -0.96f, -1.22f);
	glVertex3f(-1.0f, -0.96f, -1.33f);
	glVertex3f(0.0f, -0.96f, -1.28f);
	glVertex3f(0.0f, -0.96f, -1.39f);
	glVertex3f(1.0f, -0.96f, -1.23f);
	glVertex3f(1.0f, -0.96f, -1.34f);
	glVertex3f(2.0f, -0.96f, -1.26f);
	glVertex3f(2.0f, -0.96f, -1.37f);
	glEnd();
}

void drawScene(float cameraAngle)
{
	drawSky(cameraAngle);
	glPushMatrix();
	drawFloor();
	drawPathEdge();
	srand(1);
	const float scatterRange = 15.0f;

	const float stoneSpacing = 1.4f;
	for (float x = -scatterRange; x <= scatterRange; x += stoneSpacing) {
		for (float z = -scatterRange; z <= scatterRange; z += stoneSpacing) {
			if (x > -1.5f && x < 1.5f && z > -1.5f && z < 1.5f) continue;

			float stoneX = x + (rand() / (float)RAND_MAX - 0.5f) * stoneSpacing * 0.9f;
			float stoneZ = z + (rand() / (float)RAND_MAX - 0.5f) * stoneSpacing * 0.9f;
			float size = 0.18f + (rand() / (float)RAND_MAX) * 0.22f;
			float height = size * 0.8f;
			drawStone(stoneX, stoneZ, size, height, rand() % 360);
		}
	}

	const float grassSpacing = 0.9f;
	for (float x = -scatterRange; x <= scatterRange; x += grassSpacing) {
		for (float z = -scatterRange; z <= scatterRange; z += grassSpacing) {
			float grassX = x + (rand() / (float)RAND_MAX - 0.5f) * grassSpacing * 0.9f;
			float grassZ = z + (rand() / (float)RAND_MAX - 0.5f) * grassSpacing * 0.9f;
			float size = 0.55f + (rand() / (float)RAND_MAX) * 0.5f;
			drawGrassBlade(grassX, grassZ, rand() % 180, size);
		}
	}
	glPopMatrix();
}

