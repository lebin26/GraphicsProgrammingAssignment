#include "main.hpp"
#include "textureManager.hpp"

bool orbitingSword = false;
static ManagedTextureSlot swordTexture = TEXTURE_SWORD_1;

void cycleSwordTexture()
{
	if (holdSpear) {
		cycleSpearTexture();
		return;
	}
	if (swordTexture == TEXTURE_SWORD_4) {
		swordTexture = TEXTURE_SWORD_1;
	} else {
		swordTexture = static_cast<ManagedTextureSlot>(swordTexture + 1);
	}
}

static void setSwordColor(float red, float green, float blue)
{
	if (orbitingSword) {
		surfaceColor(0.58f, 0.91f, 0.94f);
	} else {
		surfaceColor(red, green, blue);
	}
}

static void colorFace(float x1, float y1, float z1,
                      float x2, float y2, float z2,
                      float x3, float y3, float z3,
                      float red, float green, float blue)
{
	const float ax = x2 - x1, ay = y2 - y1, az = z2 - z1;
	const float bx = x3 - x1, by = y3 - y1, bz = z3 - z1;
	surfaceNormal(ay*bz - az*by, az*bx - ax*bz, ax*by - ay*bx);
	surfaceColor(red, green, blue);
}

static void drawBlade(bool useBladeTexture)
{
	unbindTexture();
	float red = 0.78f, green = 0.80f, blue = 0.84f;
	if (orbitingSword) {
		red = 0.58f; green = 0.91f; blue = 0.94f;
	}
	if (useBladeTexture) {
		if (bindTexture(swordTexture)) {
			red = 1.0f; green = 1.0f; blue = 1.0f;
		}
	}

	const float bladeEdgeZ = 0.06f;
	const float bladeRidgeZ = 0.16f;
	const float bladeTipZ = 0.0f;
	const float bladeWidth = 0.35f;
	const float tipY = 3.45f;
	const float shoulderY = 2.70f;
	const float baseY = -1.00f;

	// Use one continuous image across the tip and both sides of the ridge.
	const auto bladeVertex = [=](float x, float y, float z) {
		const float u = (x + bladeWidth) / (2.0f * bladeWidth);
		const float v = (y - baseY) / (tipY - baseY);
		glTexCoord2f(0.001f + 0.998f * u, 0.001f + 0.998f * v);
		glVertex3f(x, y, z);
	};

	// Tip
	beginSurface(GL_TRIANGLES);
	colorFace(0.0f, tipY, bladeTipZ, -bladeWidth, shoulderY, bladeEdgeZ,
	          0.0f, shoulderY, bladeRidgeZ, red, green, blue);
	bladeVertex(0.0f, tipY, bladeTipZ);
	bladeVertex(-bladeWidth, shoulderY, bladeEdgeZ);
	bladeVertex(0.0f, shoulderY, bladeRidgeZ);

	colorFace(0.0f, tipY, bladeTipZ, 0.0f, shoulderY, bladeRidgeZ,
	          bladeWidth, shoulderY, bladeEdgeZ, red, green, blue);
	bladeVertex(0.0f, tipY, bladeTipZ);
	bladeVertex(0.0f, shoulderY, bladeRidgeZ);
	bladeVertex(bladeWidth, shoulderY, bladeEdgeZ);
	endSurface();

	// Main blade panels
	beginSurface(GL_QUADS);
	colorFace(-bladeWidth, baseY, bladeEdgeZ, 0.0f, baseY, bladeRidgeZ,
	          0.0f, shoulderY, bladeRidgeZ, red, green, blue);
	bladeVertex(-bladeWidth, baseY, bladeEdgeZ);
	bladeVertex(0.0f, baseY, bladeRidgeZ);
	bladeVertex(0.0f, shoulderY, bladeRidgeZ);
	bladeVertex(-bladeWidth, shoulderY, bladeEdgeZ);

	colorFace(0.0f, baseY, bladeRidgeZ, bladeWidth, baseY, bladeEdgeZ,
	          bladeWidth, shoulderY, bladeEdgeZ, red, green, blue);
	bladeVertex(0.0f, baseY, bladeRidgeZ);
	bladeVertex(bladeWidth, baseY, bladeEdgeZ);
	bladeVertex(bladeWidth, shoulderY, bladeEdgeZ);
	bladeVertex(0.0f, shoulderY, bladeRidgeZ);
	endSurface();
	unbindTexture();
}

// 用三点叉积计算手绘剑面的朝向，供单灯漫反射着色使用。
static void swordFaceNormal(float ax,float ay,float az, float bx,float by,float bz,
                            float cx,float cy,float cz)
{
    bx -= ax; by -= ay; bz -= az;
    cx -= ax; cy -= ay; cz -= az;
    surfaceNormal(by*cz-bz*cy, bz*cx-bx*cz, bx*cy-by*cx);
}

void drawBladeSides()
{
	setSwordColor(0.78f, 0.80f, 0.84f);
		const float bladeWidth = 0.35f;
		const float frontZ = 0.06f;
		const float backZ = -0.06f;
		const float frontRidgeZ = 0.16f;
		const float backRidgeZ = -0.16f;
		const float tipZ = 0.0f;
		// Tip sides
	swordFaceNormal(0.0f,3.45f,tipZ, -bladeWidth,2.70f,frontZ, -bladeWidth,2.70f,backZ);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.0f,3.45f,tipZ); glVertex3f(-bladeWidth,2.70f,frontZ); glVertex3f(-bladeWidth,2.70f,backZ);
	endSurface();
	swordFaceNormal(0.0f,3.45f,tipZ, bladeWidth,2.70f,backZ, bladeWidth,2.70f,frontZ);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.0f,3.45f,tipZ); glVertex3f(bladeWidth,2.70f,backZ); glVertex3f(bladeWidth,2.70f,frontZ);
	endSurface();

		// Side edges
	swordFaceNormal(-bladeWidth,2.70f,frontZ, -bladeWidth,-1.00f,frontZ, -bladeWidth,-1.00f,backZ);
	beginSurface(GL_QUADS);
	glVertex3f(-bladeWidth,2.70f,frontZ); glVertex3f(-bladeWidth,-1.00f,frontZ);
	glVertex3f(-bladeWidth,-1.00f,backZ); glVertex3f(-bladeWidth,2.70f,backZ);
	endSurface();
	swordFaceNormal(bladeWidth,2.70f,frontZ, bladeWidth,2.70f,backZ, bladeWidth,-1.00f,backZ);
	beginSurface(GL_QUADS);
	glVertex3f(bladeWidth,2.70f,frontZ); glVertex3f(bladeWidth,2.70f,backZ);
	glVertex3f(bladeWidth,-1.00f,backZ); glVertex3f(bladeWidth,-1.00f,frontZ);
	endSurface();

		// Bottom edge
	swordFaceNormal(-bladeWidth,-1.00f,frontZ, 0.0f,-1.00f,frontRidgeZ, 0.0f,-1.00f,backRidgeZ);
	beginSurface(GL_QUADS);
	glVertex3f(-bladeWidth,-1.00f,frontZ); glVertex3f(0.0f,-1.00f,frontRidgeZ);
	glVertex3f(0.0f,-1.00f,backRidgeZ); glVertex3f(-bladeWidth,-1.00f,backZ);
	endSurface();
	swordFaceNormal(0.0f,-1.00f,frontRidgeZ, bladeWidth,-1.00f,frontZ, bladeWidth,-1.00f,backZ);
	beginSurface(GL_QUADS);
	glVertex3f(0.0f,-1.00f,frontRidgeZ); glVertex3f(bladeWidth,-1.00f,frontZ);
	glVertex3f(bladeWidth,-1.00f,backZ); glVertex3f(0.0f,-1.00f,backRidgeZ);
	endSurface();
}

void drawGuard(){
	setSwordColor(0.50f, 0.52f, 0.56f);
	// Center guard.
	swordFaceNormal(-0.18f,-1.0f,0.09f, 0.18f,-1.0f,0.09f, 0.18f,-1.22f,0.09f);
	beginSurface(GL_QUADS);
	glVertex3f(-0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,0.09f);
	glVertex3f(0.18f,-1.22f,0.09f); glVertex3f(-0.18f,-1.22f,0.09f);
	endSurface();

	// Left upper wing.
	swordFaceNormal(-0.18f,-1.0f,0.07f, -0.35f,-1.0f,0.07f, -0.35f,-1.08f,0.08f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.07f); glVertex3f(-0.35f,-1.0f,0.07f); glVertex3f(-0.35f,-1.08f,0.08f);
	endSurface();
	swordFaceNormal(-0.35f,-1.0f,0.07f, -0.50f,-0.92f,0.05f, -0.35f,-1.08f,0.08f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.0f,0.07f); glVertex3f(-0.50f,-0.92f,0.05f); glVertex3f(-0.35f,-1.08f,0.08f);
	endSurface();

	// Left lower wing.
	swordFaceNormal(-0.35f,-1.08f,0.08f, -0.50f,-0.92f,0.05f, -0.50f,-1.05f,0.05f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.08f,0.08f); glVertex3f(-0.50f,-0.92f,0.05f); glVertex3f(-0.50f,-1.05f,0.05f);
	endSurface();
	swordFaceNormal(-0.35f,-1.08f,0.08f, -0.50f,-1.05f,0.05f, -0.32f,-1.22f,0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.08f,0.08f); glVertex3f(-0.50f,-1.05f,0.05f); glVertex3f(-0.32f,-1.22f,0.06f);
	endSurface();
	swordFaceNormal(-0.18f,-1.0f,0.07f, -0.35f,-1.08f,0.08f, -0.32f,-1.22f,0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.07f); glVertex3f(-0.35f,-1.08f,0.08f); glVertex3f(-0.32f,-1.22f,0.06f);
	endSurface();
	swordFaceNormal(-0.18f,-1.0f,0.07f, -0.32f,-1.22f,0.06f, -0.18f,-1.22f,0.07f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.07f); glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,0.07f);
	endSurface();

	// Right upper wing.
	swordFaceNormal(0.18f,-1.0f,0.07f, 0.35f,-1.08f,0.08f, 0.35f,-1.0f,0.07f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.18f,-1.0f,0.07f); glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.35f,-1.0f,0.07f);
	endSurface();
	swordFaceNormal(0.35f,-1.0f,0.07f, 0.35f,-1.08f,0.08f, 0.50f,-0.92f,0.05f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.35f,-1.0f,0.07f); glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.50f,-0.92f,0.05f);
	endSurface();

	// Right lower wing.
	swordFaceNormal(0.35f,-1.08f,0.08f, 0.50f,-0.92f,0.05f, 0.50f,-1.05f,0.05f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.50f,-0.92f,0.05f); glVertex3f(0.50f,-1.05f,0.05f);
	endSurface();
	swordFaceNormal(0.35f,-1.08f,0.08f, 0.50f,-1.05f,0.05f, 0.32f,-1.22f,0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.50f,-1.05f,0.05f); glVertex3f(0.32f,-1.22f,0.06f);
	endSurface();
	swordFaceNormal(0.18f,-1.0f,0.07f, 0.32f,-1.22f,0.06f, 0.18f,-1.22f,0.07f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.18f,-1.0f,0.07f); glVertex3f(0.32f,-1.22f,0.06f); glVertex3f(0.18f,-1.22f,0.07f);
	endSurface();
	swordFaceNormal(0.18f,-1.0f,0.07f, 0.35f,-1.08f,0.08f, 0.32f,-1.22f,0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.18f,-1.0f,0.07f); glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.32f,-1.22f,0.06f);
	endSurface();
}

void drawHandleDecoration()
{
	setSwordColor(0.70f, 0.72f, 0.76f);
	const float vShapeTop1 = -1.22f;
	const float vShapeTop2 = -1.445f;
	const float vShapeTop3 = -1.67f;
	const float vShapeTop4 = -1.895f;
	const float vShapeHeight = 0.225f;

	swordFaceNormal(-0.11f,vShapeTop1,0.065f, 0.0f,vShapeTop1 - vShapeHeight,0.075f, -0.11f,vShapeTop1 - vShapeHeight,0.065f);

	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop1,0.065f); glVertex3f(0.0f,vShapeTop1 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop1 - vShapeHeight,0.065f);
	endSurface();
	swordFaceNormal(0.11f,vShapeTop1,0.065f, 0.11f,vShapeTop1 - vShapeHeight,0.065f, 0.0f,vShapeTop1 - vShapeHeight,0.075f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop1,0.065f); glVertex3f(0.11f,vShapeTop1 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop1 - vShapeHeight,0.075f);
	endSurface();
	swordFaceNormal(-0.11f,vShapeTop2,0.065f, 0.0f,vShapeTop2 - vShapeHeight,0.075f, -0.11f,vShapeTop2 - vShapeHeight,0.065f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop2,0.065f); glVertex3f(0.0f,vShapeTop2 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop2 - vShapeHeight,0.065f);
	endSurface();
	swordFaceNormal(0.11f,vShapeTop2,0.065f, 0.11f,vShapeTop2 - vShapeHeight,0.065f, 0.0f,vShapeTop2 - vShapeHeight,0.075f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop2,0.065f); glVertex3f(0.11f,vShapeTop2 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop2 - vShapeHeight,0.075f);
	endSurface();
	swordFaceNormal(-0.11f,vShapeTop3,0.065f, 0.0f,vShapeTop3 - vShapeHeight,0.075f, -0.11f,vShapeTop3 - vShapeHeight,0.065f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop3,0.065f); glVertex3f(0.0f,vShapeTop3 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop3 - vShapeHeight,0.065f);
	endSurface();
	swordFaceNormal(0.11f,vShapeTop3,0.065f, 0.11f,vShapeTop3 - vShapeHeight,0.065f, 0.0f,vShapeTop3 - vShapeHeight,0.075f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop3,0.065f); glVertex3f(0.11f,vShapeTop3 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop3 - vShapeHeight,0.075f);
	endSurface();
	swordFaceNormal(-0.11f,vShapeTop4,0.065f, 0.0f,vShapeTop4 - vShapeHeight,0.075f, -0.11f,vShapeTop4 - vShapeHeight,0.065f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop4,0.065f); glVertex3f(0.0f,vShapeTop4 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop4 - vShapeHeight,0.065f);
	endSurface();
	swordFaceNormal(0.11f,vShapeTop4,0.065f, 0.11f,vShapeTop4 - vShapeHeight,0.065f, 0.0f,vShapeTop4 - vShapeHeight,0.075f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop4,0.065f); glVertex3f(0.11f,vShapeTop4 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop4 - vShapeHeight,0.075f);
	endSurface();
}

void drawGuardSides(){
	setSwordColor(0.35f, 0.38f, 0.42f);

	// Left wing sides
	swordFaceNormal(-0.35f,-1.0f,0.06f, -0.50f,-0.92f,0.06f, -0.50f,-0.92f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.0f,0.06f); glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-0.92f,-0.06f);
	endSurface();
	swordFaceNormal(-0.35f,-1.0f,0.06f, -0.50f,-0.92f,-0.06f, -0.35f,-1.0f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.0f,0.06f); glVertex3f(-0.50f,-0.92f,-0.06f); glVertex3f(-0.35f,-1.0f,-0.06f);
	endSurface();
	swordFaceNormal(-0.50f,-0.92f,0.06f, -0.50f,-1.05f,0.06f, -0.50f,-1.05f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.50f,-1.05f,-0.06f);
	endSurface();
	swordFaceNormal(-0.50f,-0.92f,0.06f, -0.50f,-1.05f,-0.06f, -0.50f,-0.92f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-1.05f,-0.06f); glVertex3f(-0.50f,-0.92f,-0.06f);
	endSurface();
	swordFaceNormal(-0.50f,-1.05f,0.06f, -0.32f,-1.22f,0.06f, -0.32f,-1.22f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.32f,-1.22f,-0.06f);
	endSurface();
	swordFaceNormal(-0.50f,-1.05f,0.06f, -0.32f,-1.22f,-0.06f, -0.50f,-1.05f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.32f,-1.22f,-0.06f); glVertex3f(-0.50f,-1.05f,-0.06f);
	endSurface();

	// Right wing sides
	swordFaceNormal(0.35f,-1.0f,0.06f, 0.50f,-0.92f,0.06f, 0.50f,-0.92f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.35f,-1.0f,0.06f); glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-0.92f,-0.06f);
	endSurface();
	swordFaceNormal(0.35f,-1.0f,0.06f, 0.50f,-0.92f,-0.06f, 0.35f,-1.0f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.35f,-1.0f,0.06f); glVertex3f(0.50f,-0.92f,-0.06f); glVertex3f(0.35f,-1.0f,-0.06f);
	endSurface();
	swordFaceNormal(0.50f,-0.92f,0.06f, 0.50f,-1.05f,0.06f, 0.50f,-1.05f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.50f,-1.05f,-0.06f);
	endSurface();
	swordFaceNormal(0.50f,-0.92f,0.06f, 0.50f,-1.05f,-0.06f, 0.50f,-0.92f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-1.05f,-0.06f); glVertex3f(0.50f,-0.92f,-0.06f);
	endSurface();
	swordFaceNormal(0.50f,-1.05f,0.06f, 0.32f,-1.22f,0.06f, 0.32f,-1.22f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.32f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f);
	endSurface();
	swordFaceNormal(0.50f,-1.05f,0.06f, 0.32f,-1.22f,-0.06f, 0.50f,-1.05f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f); glVertex3f(0.50f,-1.05f,-0.06f);
	endSurface();

	// Guard center sides
	swordFaceNormal(-0.18f,-1.0f,0.09f, 0.18f,-1.0f,0.09f, 0.18f,-1.0f,-0.09f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,-0.09f);
	endSurface();
	swordFaceNormal(-0.18f,-1.0f,0.09f, 0.18f,-1.0f,-0.09f, -0.18f,-1.0f,-0.09f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,-0.09f); glVertex3f(-0.18f,-1.0f,-0.09f);
	endSurface();
	swordFaceNormal(-0.18f,-1.22f,-0.09f, 0.18f,-1.22f,-0.09f, 0.18f,-1.22f,0.09f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.22f,-0.09f); glVertex3f(0.18f,-1.22f,-0.09f); glVertex3f(0.18f,-1.22f,0.09f);
	endSurface();
	swordFaceNormal(-0.18f,-1.22f,-0.09f, 0.18f,-1.22f,0.09f, -0.18f,-1.22f,0.09f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.22f,-0.09f); glVertex3f(0.18f,-1.22f,0.09f); glVertex3f(-0.18f,-1.22f,0.09f);
	endSurface();

	// Left wing bottomtom
	swordFaceNormal(-0.32f,-1.22f,0.06f, -0.18f,-1.22f,0.06f, -0.18f,-1.22f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,-0.06f);
	endSurface();
	swordFaceNormal(-0.32f,-1.22f,0.06f, -0.18f,-1.22f,-0.06f, -0.32f,-1.22f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,-0.06f); glVertex3f(-0.32f,-1.22f,-0.06f);
	endSurface();

	// Right wing bottomtom
	swordFaceNormal(0.18f,-1.22f,0.06f, 0.32f,-1.22f,0.06f, 0.32f,-1.22f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.18f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f);
	endSurface();
	swordFaceNormal(0.18f,-1.22f,0.06f, 0.32f,-1.22f,-0.06f, 0.18f,-1.22f,-0.06f);
	beginSurface(GL_TRIANGLES);
	glVertex3f(0.18f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f); glVertex3f(0.18f,-1.22f,-0.06f);
	endSurface();

	// Edge lines
	glLineWidth(1.8f);
	beginSurface(GL_LINES);
	glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-0.92f,-0.06f);
	endSurface();
	beginSurface(GL_LINES);
	glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.50f,-1.05f,-0.06f);
	endSurface();
	beginSurface(GL_LINES);
	glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-0.92f,-0.06f);
	endSurface();
	beginSurface(GL_LINES);
	glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.50f,-1.05f,-0.06f);
	endSurface();
}

void drawHandle(){
	GLUquadricObj* q = gluNewQuadric();
	// Handle core
	pushModel();
		glTranslatef(0.0f, -1.22f, 0.0f);
		rotateModel(90.0f, 1.0f, 0.0f, 0.0f);
		setSwordColor(0.24f, 0.24f, 0.26f);
		applyQuadricLight();
		gluCylinder(q, 0.08, 0.075, 0.90, 32, 1);
	popModel();

	// Pommel collar
	pushModel();
		glTranslatef(0.0f, -2.12f, 0.0f);
		rotateModel(90.0f, 1.0f, 0.0f, 0.0f);
		setSwordColor(0.50f, 0.54f, 0.60f);
		applyQuadricLight();
		gluCylinder(q, 0.075, 0.12, 0.08, 32, 1);
	popModel();

	// Pommel
	pushModel();
		setSwordColor(0.55f, 0.58f, 0.65f);
		glTranslatef(0.0f, -2.36f, 0.0f);
		scaleModel(1.0f, 1.0f, 0.75f);
        applyQuadricLight();
        gluSphere(q, 0.20, 32, 24);
	popModel();

	// bottom ring
	pushModel();
		glTranslatef(0.0f, -2.52f, 0.0f);
		rotateModel(90.0f, 1.0f, 0.0f, 0.0f);
		setSwordColor(0.35f, 0.38f, 0.44f);
		applyQuadricLight();
		gluCylinder(q, 0.08, 0.05, 0.08, 32, 1);

		// End cap
		glTranslatef(0.0f, 0.0f, 0.08f);
		applyQuadricLight();
		gluDisk(q, 0.0, 0.05, 32, 1);



	popModel();
	gluDeleteQuadric(q);
}

void drawSwordOutline()
{
	GLUquadricObj* circleLine = gluNewQuadric();
	pushModel();
	glTranslatef(0.0f, -0.05f, 0.0f);
	scaleModel(0.24f, 0.24f, 0.24f);
	surfaceColor(0.08f, 0.08f, 0.08f);
	glLineWidth(1.2f);

	beginSurface(GL_LINE_STRIP);
	glVertex3f(0.0f, 3.45f, 0.0f);
	glVertex3f(0.35f, 2.70f, 0.06f);
	glVertex3f(0.35f, -1.0f, 0.06f);
	glVertex3f(-0.35f, -1.0f, 0.06f);
	glVertex3f(-0.35f, 2.70f, 0.06f);
	glVertex3f(0.0f, 3.45f, 0.0f);
	endSurface();

	beginSurface(GL_LINE_STRIP);
	glVertex3f(-0.18f, -1.0f, 0.10f);
	glVertex3f(-0.50f, -0.92f, 0.06f);
	glVertex3f(-0.50f, -1.05f, 0.06f);
	glVertex3f(-0.32f, -1.22f, 0.06f);
	glVertex3f(0.32f, -1.22f, 0.06f);
	glVertex3f(0.50f, -1.05f, 0.06f);
	glVertex3f(0.50f, -0.92f, 0.06f);
	glVertex3f(0.18f, -1.0f, 0.10f);
	glVertex3f(-0.18f, -1.0f, 0.10f);
	endSurface();

	beginSurface(GL_LINE_STRIP);
	glVertex3f(-0.11f, -1.22f, 0.07f);
	glVertex3f(-0.11f, -2.12f, 0.07f);
	glVertex3f(0.11f, -2.12f, 0.07f);
	glVertex3f(0.11f, -1.22f, 0.07f);
	glVertex3f(-0.11f, -1.22f, 0.07f);
	endSurface();

	pushModel();
	glTranslatef(0.0f, -2.52f, 0.0f);
	rotateModel(90.0f, 1.0f, 0.0f, 0.0f);
	gluQuadricDrawStyle(circleLine, GLU_LINE);
	applyQuadricLight();
	gluCylinder(circleLine, 0.08f, 0.05f, 0.08f, 24, 1);
	applyQuadricLight();
	gluDisk(circleLine, 0.0f, 0.05f, 24, 1);
	popModel();
	popModel();
	gluDeleteQuadric(circleLine);
}

void drawSword(bool useBladeTexture)
{
	const float guardZScale = 0.16f / 0.09f;
	pushModel();
		glTranslatef(0.0f, -0.05f, 0.0f);
		scaleModel(0.24f, 0.24f, 0.24f);

		// Front side.
		drawBlade(useBladeTexture);
		pushModel();
			scaleModel(1.0f, 1.0f, guardZScale);
			drawGuard();
		popModel();
		drawHandleDecoration();
		
		// Back
		pushModel();
			rotateModel(180.0f, 0.0f, 1.0f, 0.0f);
			drawBlade(useBladeTexture);
			pushModel();
				scaleModel(1.0f, 1.0f, guardZScale);
				drawGuard();
			popModel();
			drawHandleDecoration();
			
		popModel();

		drawBladeSides();
		pushModel();
			scaleModel(1.0f, 1.0f, guardZScale);
			drawGuardSides();
		popModel();
		drawHandle();
	popModel();
	if (!orbitingSword) drawSwordOutline();
}


    // Skin
    const float skinR = 0.96f, skinG = 0.86f, skinB = 0.74f;

    // Hair
    const float hairBaseR  = 0.52f, hairBaseG  = 0.32f, hairBaseB  = 0.18f;

    // Ear inside
    const float earInnerR = 0.94f, earInnerG = 0.82f, earInnerB = 0.70f;
    // Ear outside
    const float earOuterR = 0.52f, earOuterG = 0.32f, earOuterB = 0.18f;

    // Hair band
    const float bandR = 0.15f, bandG = 0.55f, bandB = 0.55f;

    // Face colors
    const float eyeScleraR = 1.00f, eyeScleraG = 1.00f, eyeScleraB = 1.00f;
    const float eyeIrisR   = 0.46f, eyeIrisG   = 0.24f, eyeIrisB   = 0.10f;
    const float eyePupilR  = 0.08f, eyePupilG  = 0.04f, eyePupilB  = 0.04f;
    const float eyeLashR   = 0.12f, eyeLashG   = 0.08f, eyeLashB   = 0.06f;
    const float browR      = 0.34f, browG      = 0.18f, browB      = 0.08f;
    const float noseR      = 0.20f, noseG      = 0.10f, noseB      = 0.08f;
    const float mouthR     = 0.35f, mouthG     = 0.12f, mouthB     = 0.10f;
    const float whiskerR   = 0.60f, whiskerG   = 0.38f, whiskerB   = 0.22f;

    void drawTri(float x1, float y1, float z1,
                 float x2, float y2, float z2,
                 float x3, float y3, float z3,
                 float r, float g, float b)
    {
        colorFace(x1, y1, z1, x2, y2, z2, x3, y3, z3, r, g, b);
        beginSurface(GL_TRIANGLES);
            glVertex3f(x1, y1, z1);
            glVertex3f(x2, y2, z2);
            glVertex3f(x3, y3, z3);
        endSurface();
    }

    // Hair lock
    void drawHairLock(float rx1, float ry1, float rz1,
                      float rx2, float ry2, float rz2,
                      float tipX, float tipY, float tipZ,
                      float ridgeX, float ridgeY, float ridgeZ,
                      float r, float g, float b)
    {
        drawTri(rx1, ry1, rz1, ridgeX, ridgeY, ridgeZ, tipX, tipY, tipZ, r, g, b);
        drawTri(rx2, ry2, rz2, tipX, tipY, tipZ, ridgeX, ridgeY, ridgeZ, r, g, b);
        drawTri(rx1, ry1, rz1, tipX, tipY, tipZ, rx2, ry2, rz2, r, g, b);
        drawTri(rx1, ry1, rz1, rx2, ry2, rz2, ridgeX, ridgeY, ridgeZ, r, g, b);
    }

    // Head base
    void drawHairBase(GLUquadricObj* quadric)
    {
        // Hair
        pushModel();
            glTranslatef(0.0f, 0.20f, -0.02f);
            scaleModel(0.44f, 0.48f, 0.44f);
            surfaceColor(hairBaseR, hairBaseG, hairBaseB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 20, 16);
        popModel();

    }

    void drawWatertightHeadBase(GLUquadricObj* quadric)
    {
        // Face
        pushModel();
            glTranslatef(0.0f, 0.14f, 0.08f);
            scaleModel(0.40f, 0.44f, 0.40f);
            surfaceColor(skinR, skinG, skinB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 24, 18);
        popModel();

        // Chin
        pushModel();
            glTranslatef(0.0f, 0.02f, 0.16f);
            rotateModel(98.0f, 1.0f, 0.0f, 0.0f);
            surfaceColor(skinR, skinG, skinB);
            applyQuadricLight();
            gluCylinder(quadric, 0.26, 0.08, 0.22, 20, 4);
        popModel();

        // Chin tip
        pushModel();
            glTranslatef(0.0f, -0.19f, 0.19f);
            scaleModel(0.09f, 0.07f, 0.09f);
            surfaceColor(skinR * 0.98f, skinG * 0.98f, skinB * 0.98f);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 14, 10);
        popModel();

        // Neck
        pushModel();
            glTranslatef(0.0f, -0.05f, 0.02f);
            rotateModel(90.0f, 1.0f, 0.0f, 0.0f);
            surfaceColor(skinR, skinG, skinB);
            applyQuadricLight();
            gluCylinder(quadric, 0.18, 0.20, 0.26, 18, 2);
        popModel();
    }

    // Ear
    void drawFacetedEar(float sign)
    {
        float otx = 0.55f * sign, oty = 1.12f, otz = -0.04f;
        float obx = 0.48f * sign, oby = 0.44f, obz = -0.02f;
        float ibx = 0.16f * sign, iby = 0.62f, ibz = 0.02f;
        float ifx = 0.26f * sign, ify = 0.48f, ifz = 0.12f;
        float midOutX = 0.62f * sign, midOutY = 0.76f, midOutZ = -0.01f;
        float midInX  = 0.34f * sign, midInY  = 0.78f, midInZ  = 0.08f;
        float backMidX= 0.38f * sign, backMidY= 0.75f, backMidZ= -0.16f;

        // Inside
        drawTri(ifx, ify, ifz, ibx, iby, ibz, midInX, midInY, midInZ, earInnerR * 0.95f, earInnerG * 0.95f, earInnerB * 0.95f);
        drawTri(ibx, iby, ibz, otx, oty, otz, midInX, midInY, midInZ, earInnerR, earInnerG, earInnerB);
        drawTri(ifx, ify, ifz, midInX, midInY, midInZ, obx, oby, obz, earInnerR * 0.90f, earInnerG * 0.90f, earInnerB * 0.90f);

        // Outside
        drawTri(obx, oby, obz, midOutX, midOutY, midOutZ, midInX, midInY, midInZ, earOuterR * 0.88f, earOuterG * 0.88f, earOuterB * 0.88f);
        drawTri(midOutX, midOutY, midOutZ, otx, oty, otz, midInX, midInY, midInZ, earOuterR, earOuterG, earOuterB);

        // Back
        drawTri(obx, oby, obz, backMidX, backMidY, backMidZ, midOutX, midOutY, midOutZ, hairBaseR, hairBaseG, hairBaseB);
        drawTri(midOutX, midOutY, midOutZ, backMidX, backMidY, backMidZ, otx, oty, otz, hairBaseR, hairBaseG, hairBaseB);
        drawTri(ibx, iby, ibz, otx, oty, otz, backMidX, backMidY, backMidZ, hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);
        drawTri(ibx, iby, ibz, backMidX, backMidY, backMidZ, obx, oby, obz, hairBaseR * 0.90f, hairBaseG * 0.90f, hairBaseB * 0.90f);
    }

    // Top hair
    void drawTopknotAndPonytail(GLUquadricObj* quadric)
    {
        // Band
        pushModel();
            glTranslatef(0.0f, 0.60f, -0.06f);
            rotateModel(-70.0f, 1.0f, 0.0f, 0.0f);
            surfaceColor(bandR, bandG, bandB);
            applyQuadricLight();
            gluCylinder(quadric, 0.16, 0.16, 0.10, 16, 2);
            applyQuadricLight();
            gluDisk(quadric, 0.10, 0.16, 16, 2);
        popModel();

        // Bun
        pushModel();
            glTranslatef(0.0f, 0.68f, -0.08f);
            scaleModel(0.18f, 0.18f, 0.18f);
            surfaceColor(hairBaseR, hairBaseG, hairBaseB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 12, 10);
        popModel();

        // Ponytail
        pushModel();
            glTranslatef(0.0f, 0.62f, -0.14f);
            rotateModel(40.0f, 1.0f, 0.0f, 0.0f);
            scaleModel(0.14f, 0.22f, 0.12f);
            surfaceColor(hairBaseR, hairBaseG, hairBaseB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 10, 8);
        popModel();

        pushModel();
            glTranslatef(0.0f, 0.38f, -0.28f);
            rotateModel(25.0f, 1.0f, 0.0f, 0.0f);
            scaleModel(0.13f, 0.28f, 0.11f);
            surfaceColor(hairBaseR, hairBaseG, hairBaseB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 10, 8);
        popModel();

        pushModel();
            glTranslatef(0.0f, 0.08f, -0.34f);
            rotateModel(10.0f, 1.0f, 0.0f, 0.0f);
            scaleModel(0.09f, 0.20f, 0.08f);
            surfaceColor(hairBaseR * 0.9f, hairBaseG * 0.9f, hairBaseB * 0.9f);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 8, 6);
        popModel();
    }

    // Front hair
    void drawHairBangs()
    {
        // Hairline
        drawTri( 0.00f, 0.62f, 0.28f, -0.18f, 0.54f, 0.34f,  0.00f, 0.50f, 0.42f, hairBaseR, hairBaseG, hairBaseB);
        drawTri( 0.00f, 0.62f, 0.28f,  0.00f, 0.50f, 0.42f,  0.18f, 0.54f, 0.34f, hairBaseR, hairBaseG, hairBaseB);

        // Left bang
        drawHairLock( 0.00f, 0.50f, 0.42f,
                     -0.12f, 0.46f, 0.40f,
                     -0.05f, 0.29f, 0.47f,
                     -0.08f, 0.38f, 0.49f,
                     hairBaseR, hairBaseG, hairBaseB);

        // Right bang
        drawHairLock( 0.12f, 0.46f, 0.40f,
                      0.00f, 0.50f, 0.42f,
                      0.05f, 0.30f, 0.47f,
                      0.08f, 0.39f, 0.49f,
                      hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);

        drawHairLock(-0.12f, 0.46f, 0.40f,
                     -0.24f, 0.42f, 0.34f,
                     -0.19f, 0.24f, 0.43f,
                     -0.22f, 0.34f, 0.46f,
                     hairBaseR, hairBaseG, hairBaseB);

        drawHairLock( 0.24f, 0.42f, 0.34f,
                      0.12f, 0.46f, 0.40f,
                      0.19f, 0.24f, 0.43f,
                      0.22f, 0.34f, 0.46f,
                      hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);

        // Left side hair
        drawHairLock(-0.24f, 0.42f, 0.34f,
                     -0.34f, 0.30f, 0.26f,
                     -0.38f, 0.08f, 0.33f,
                     -0.36f, 0.20f, 0.36f,
                     hairBaseR, hairBaseG, hairBaseB);

        drawHairLock(-0.34f, 0.30f, 0.26f,
                     -0.30f, 0.12f, 0.22f,
                     -0.44f, 0.00f, 0.28f,
                     -0.38f, 0.08f, 0.31f,
                     hairBaseR, hairBaseG, hairBaseB);

        // Right side hair
        drawHairLock( 0.34f, 0.30f, 0.26f,
                      0.24f, 0.42f, 0.34f,
                      0.38f, 0.08f, 0.33f,
                      0.36f, 0.20f, 0.36f,
                      hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);

        drawHairLock( 0.30f, 0.12f, 0.22f,
                      0.34f, 0.30f, 0.26f,
                      0.44f, 0.00f, 0.28f,
                      0.38f, 0.08f, 0.31f,
                      hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);
    }

    // Eye and brow
    void drawEyeAndBrow(float sign)
    {

        // Brow
        float bInX   = 0.06f * sign, bInY   = 0.25f, bInZ   = 0.485f;
        float bPeakX = 0.14f * sign, bPeakY = 0.27f, bPeakZ = 0.475f;
        float bOutX  = 0.22f * sign, bOutY  = 0.23f, bOutZ  = 0.450f;
        float bThick = 0.024f;

        drawTri(bInX,   bInY,          bInZ,
                     bPeakX, bPeakY + bThick, bPeakZ,
                     bPeakX, bPeakY,        bPeakZ,
                     browR, browG, browB);
        drawTri(bInX,   bInY,          bInZ,
                     bInX,   bInY + bThick * 0.8f, bInZ,
                     bPeakX, bPeakY + bThick, bPeakZ,
                     browR, browG, browB);
        drawTri(bPeakX, bPeakY,        bPeakZ,
                     bPeakX, bPeakY + bThick, bPeakZ,
                     bOutX,  bOutY,         bOutZ,
                     browR, browG, browB);

        // Eye
        float eInX  = 0.06f * sign, eInY  = 0.16f, eInZ  = 0.490f;
        float eTopX = 0.14f * sign, eTopY = 0.22f, eTopZ = 0.485f;
        float eOutX = 0.22f * sign, eOutY = 0.18f, eOutZ = 0.460f;
        float eBotX = 0.14f * sign, eBotY = 0.12f, eBotZ = 0.490f;

        drawTri(eInX,  eInY,  eInZ,
                     eTopX, eTopY, eTopZ,
                     eBotX, eBotY, eBotZ,
                     eyeScleraR, eyeScleraG, eyeScleraB);
        drawTri(eTopX, eTopY, eTopZ,
                     eOutX, eOutY, eOutZ,
                     eBotX, eBotY, eBotZ,
                     eyeScleraR, eyeScleraG, eyeScleraB);

        // Iris
        float iInX  = 0.10f * sign, iInY  = 0.165f, iInZ  = 0.494f;
        float iTopX = 0.14f * sign, iTopY = 0.215f, iTopZ = 0.492f;
        float iOutX = 0.18f * sign, iOutY = 0.170f, iOutZ = 0.480f;
        float iBotX = 0.14f * sign, iBotY = 0.125f, iBotZ = 0.494f;

        drawTri(iInX,  iInY,  iInZ,
                     iTopX, iTopY, iTopZ,
                     iBotX, iBotY, iBotZ,
                     eyeIrisR, eyeIrisG, eyeIrisB);
        drawTri(iTopX, iTopY, iTopZ,
                     iOutX, iOutY, iOutZ,
                     iBotX, iBotY, iBotZ,
                     eyeIrisR, eyeIrisG, eyeIrisB);

        // Pupil
        float pInX  = 0.12f * sign, pInY  = 0.17f, pInZ  = 0.497f;
        float pTopX = 0.14f * sign, pTopY = 0.19f, pTopZ = 0.496f;
        float pOutX = 0.16f * sign, pOutY = 0.17f, pOutZ = 0.488f;
        float pBotX = 0.14f * sign, pBotY = 0.15f, pBotZ = 0.497f;

        drawTri(pInX,  pInY,  pInZ,
                     pTopX, pTopY, pTopZ,
                     pBotX, pBotY, pBotZ,
                     eyePupilR, eyePupilG, eyePupilB);
        drawTri(pTopX, pTopY, pTopZ,
                     pOutX, pOutY, pOutZ,
                     pBotX, pBotY, pBotZ,
                     eyePupilR, eyePupilG, eyePupilB);

        // Highlight
        float hx = 0.13f * sign, hy = 0.195f, hz = 0.499f;
        drawTri(hx, hy, hz,
                     hx + 0.02f * sign, hy, hz,
                     hx, hy + 0.02f, hz,
                     1.0f, 1.0f, 1.0f);

        // Eyelash
        float lashH = 0.025f;
        drawTri(eInX,  eInY,         eInZ,
                     eTopX, eTopY + lashH, eTopZ,
                     eTopX, eTopY,        eTopZ,
                     eyeLashR, eyeLashG, eyeLashB);
        drawTri(eInX,  eInY,         eInZ,
                     eInX,  eInY + lashH * 0.7f, eInZ,
                     eTopX, eTopY + lashH, eTopZ,
                     eyeLashR, eyeLashG, eyeLashB);
        drawTri(eTopX, eTopY,        eTopZ,
                     eTopX, eTopY + lashH, eTopZ,
                     eOutX + 0.02f * sign, eOutY + lashH * 0.8f, eOutZ,
                     eyeLashR, eyeLashG, eyeLashB);
        drawTri(eTopX, eTopY,        eTopZ,
                     eOutX + 0.02f * sign, eOutY + lashH * 0.8f, eOutZ,
                     eOutX, eOutY,        eOutZ,
                     eyeLashR, eyeLashG, eyeLashB);

        // Cheek marks
        drawTri(0.23f * sign, 0.11f, 0.44f,
                     0.31f * sign, 0.10f, 0.39f,
                     0.23f * sign, 0.09f, 0.44f,
                     whiskerR, whiskerG, whiskerB);
        drawTri(0.31f * sign, 0.10f, 0.39f,
                     0.31f * sign, 0.08f, 0.39f,
                     0.23f * sign, 0.09f, 0.44f,
                     whiskerR, whiskerG, whiskerB);

        drawTri(0.21f * sign, 0.065f, 0.44f,
                     0.29f * sign, 0.050f, 0.39f,
                     0.21f * sign, 0.045f, 0.44f,
                     whiskerR, whiskerG, whiskerB);
        drawTri(0.29f * sign, 0.050f, 0.39f,
                     0.29f * sign, 0.030f, 0.39f,
                     0.21f * sign, 0.045f, 0.44f,
                     whiskerR, whiskerG, whiskerB);

    }

    // Face details
    void drawFacialFeatures()
    {
        drawEyeAndBrow( 1.0f);
        drawEyeAndBrow(-1.0f);

        // Nose
        drawTri(0.00f, 0.22f, 0.490f, -0.04f, 0.12f, 0.495f, 0.00f, 0.10f, 0.525f, skinR * 0.99f, skinG * 0.99f, skinB * 0.99f);
        drawTri(0.00f, 0.22f, 0.490f,  0.00f, 0.10f, 0.525f, 0.04f, 0.12f, 0.495f, skinR * 0.99f, skinG * 0.99f, skinB * 0.99f);

        drawTri( 0.00f,  0.10f,  0.528f,
                     -0.035f, 0.078f, 0.518f,
                      0.035f, 0.078f, 0.518f,
                      noseR, noseG, noseB);
        drawTri( 0.00f,  0.070f, 0.515f,
                      0.035f, 0.078f, 0.518f,
                     -0.035f, 0.078f, 0.518f,
                      noseR * 0.85f, noseG * 0.85f, noseB * 0.85f);

        // Mouth
        drawTri(-0.065f, 0.025f, 0.495f,
                      0.065f, 0.025f, 0.495f,
                      0.000f, 0.012f, 0.498f,
                      mouthR, mouthG, mouthB);
        drawTri(-0.035f, 0.005f, 0.490f,
                      0.035f, 0.005f, 0.490f,
                      0.000f, -0.010f, 0.485f,
                      skinR, skinG, skinB);
    }

    // Head
    void renderHeadGeometry(GLUquadricObj* quadric)
    {
        drawHairBase(quadric);
        setFaceShading(true);
        drawWatertightHeadBase(quadric);
        drawFacialFeatures();
        setFaceShading(false);
        drawHairBangs();
        drawFacetedEar( 1.0f);
        drawFacetedEar(-1.0f);
        drawTopknotAndPonytail(quadric);
    }
void drawHead()
{
    GLUquadricObj* quadric = gluNewQuadric();
    if (quadric == NULL) {
        return;
    }

    pushModel();
        glTranslatef(0.0f, -0.25f, 0.0f);
        scaleModel(0.55f, 0.55f, 0.55f);

        renderHeadGeometry(quadric);

    popModel();

    gluDeleteQuadric(quadric);
}


    // Color Palette based on Gemini_Generated_Image.jpeg
    // Skin (Neck & Upper Chest)
    const float bodySkinR          = 0.96f, bodySkinG          = 0.86f, bodySkinB          = 0.74f;

    // Inner White Shirt & Pleated Under-Robe
    const float innerWhiteR    = 0.94f, innerWhiteG    = 0.95f, innerWhiteB    = 0.97f;

    // Teal Outer Vest & Robe Flaps
    const float robeTealR      = 0.18f, robeTealG      = 0.54f, robeTealB      = 0.52f;

    // Red Collar Sash / Trim
    const float redTrimR       = 0.78f, redTrimG       = 0.20f, redTrimB       = 0.18f;

    // Leather Belt & Gold Buckle
    const float leatherR       = 0.36f, leatherG       = 0.20f, leatherB       = 0.12f;
    const float goldR          = 0.88f, goldG          = 0.72f, goldB          = 0.28f;

    // Tabard Hanging Sash
    const float tabardTealR    = 0.14f, tabardTealG    = 0.48f, tabardTealB    = 0.46f;
    const float tabardBorderR  = 0.78f, tabardBorderG  = 0.22f, tabardBorderB  = 0.18f;

    // Fox Tail
    const float tailOrangeR    = 0.88f, tailOrangeG    = 0.46f, tailOrangeB    = 0.16f;
    const float tailWhiteR     = 0.95f, tailWhiteG     = 0.92f, tailWhiteB     = 0.88f;

    // Split 1 Triangle into 3 Triangles with a raised/depressed 3D apex
    // (center point has custom offset dx, dy, dz to create convex/concave relief)
    void drawTriRelief3(float x1, float y1, float z1,
                        float x2, float y2, float z2,
                        float x3, float y3, float z3,
                        float offX, float offY, float offZ,
                        float r, float g, float b)
    {
        float cx = (x1 + x2 + x3) / 3.0f + offX;
        float cy = (y1 + y2 + y3) / 3.0f + offY;
        float cz = (z1 + z2 + z3) / 3.0f + offZ;

        drawTri(x1, y1, z1, x2, y2, z2, cx, cy, cz, r, g, b);
        drawTri(x2, y2, z2, x3, y3, z3, cx, cy, cz, r, g, b);
        drawTri(x3, y3, z3, x1, y1, z1, cx, cy, cz, r, g, b);
    }

    // Split 1 Quad into 4 Triangles with an extruded/recessed 3D center pyramid apex
    // Replaces flat 2-triangle quads with a true 4-triangle faceted diamond pyramid
    void drawQuadPyramid4(float x1, float y1, float z1,
                          float x2, float y2, float z2,
                          float x3, float y3, float z3,
                          float x4, float y4, float z4,
                          float offX, float offY, float offZ,
                          float r, float g, float b)
    {
        float cx = (x1 + x2 + x3 + x4) * 0.25f + offX;
        float cy = (y1 + y2 + y3 + y4) * 0.25f + offY;
        float cz = (z1 + z2 + z3 + z4) * 0.25f + offZ;

        drawTri(x1, y1, z1, x2, y2, z2, cx, cy, cz, r, g, b);
        drawTri(x2, y2, z2, x3, y3, z3, cx, cy, cz, r, g, b);
        drawTri(x3, y3, z3, x4, y4, z4, cx, cy, cz, r, g, b);
        drawTri(x4, y4, z4, x1, y1, z1, cx, cy, cz, r, g, b);
    }

    // 1. COLLAR & INNER V-NECK (Cleanly closed, zero hidden internal cylinders)
    void drawWatertightNeck()
    {
        // Neck Top Closure / Cervical Base (Seals the entire neck/throat hole at y = 0.66)
        // Perfectly bridges the neck aperture between (-0.16, 0.66, 0.14), (0.16, 0.66, 0.14)
        // and back collar (-0.16, 0.66, -0.14), (0.16, 0.66, -0.14)
        drawTri(-0.16f, 0.66f,  0.140f,  0.16f, 0.66f,  0.140f,  0.00f, 0.66f,  0.000f, bodySkinR, bodySkinG, bodySkinB);
        drawTri(-0.16f, 0.66f,  0.140f,  0.00f, 0.66f,  0.000f, -0.16f, 0.66f, -0.140f, bodySkinR, bodySkinG, bodySkinB);
        drawTri( 0.16f, 0.66f,  0.140f,  0.16f, 0.66f, -0.140f,  0.00f, 0.66f,  0.000f, bodySkinR, bodySkinG, bodySkinB);
        drawTri(-0.16f, 0.66f, -0.140f,  0.00f, 0.66f,  0.000f,  0.16f, 0.66f, -0.140f, bodySkinR, bodySkinG, bodySkinB);

        // Exposed Clavicle / Neck Skin (V-Notch between collar lapels)
        drawTri( 0.00f, 0.50f, 0.188f,
                -0.16f, 0.66f, 0.140f,
                 0.16f, 0.66f, 0.140f,
                 bodySkinR, bodySkinG, bodySkinB);

        // White Inner V-Collar with 3D relief folds
        drawTriRelief3( 0.00f, 0.50f, 0.190f,
                       -0.16f, 0.66f, 0.140f,
                        0.00f, 0.66f, 0.155f,
                        0.0f, 0.0f, 0.012f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.00f, 0.50f, 0.190f,
                        0.00f, 0.66f, 0.155f,
                        0.16f, 0.66f, 0.140f,
                        0.0f, 0.0f, 0.012f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        // Subdivided Red Crossing Lapel (Split into 6 3D faceted triangles)
        drawTriRelief3( 0.08f, 0.66f, 0.152f,
                        0.16f, 0.66f, 0.140f,
                        0.08f, 0.48f, 0.195f,
                        0.005f, 0.0f, 0.010f,
                        redTrimR, redTrimG, redTrimB);

        drawTriRelief3( 0.08f, 0.48f, 0.195f,
                        0.16f, 0.66f, 0.140f,
                       -0.04f, 0.34f, 0.228f,
                        0.008f, 0.0f, 0.012f,
                        redTrimR, redTrimG, redTrimB);
    }

    // 2. HIGH-DENSITY FACETED TORSO (Every face subdivided with 3D peaks)
    void drawWatertightTorso()
    {
        // --- A. FRONT CHEST & LAPELS (Subdivided with 3D convex bulges) ---
        // Left Clavicle & Shoulder Lapel
        drawTriRelief3(-0.16f, 0.66f, 0.140f,
                       -0.32f, 0.58f, 0.100f,
                        0.00f, 0.50f, 0.190f,
                        -0.01f, 0.01f, 0.018f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        // Front-left shoulder cap: joins the neck-front edge to the outer shoulder.
        drawTriRelief3(-0.16f, 0.66f, 0.140f,
                       -0.50f, 0.62f, 0.000f,
                       -0.32f, 0.58f, 0.100f,
                       -0.010f, 0.0f, 0.020f,
                       robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.32f, 0.58f, 0.100f,
                       -0.50f, 0.62f, 0.000f,
                       -0.20f, 0.42f, 0.245f,
                        -0.015f, 0.01f, 0.020f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.32f, 0.58f, 0.100f,
                       -0.20f, 0.42f, 0.245f,
                        0.00f, 0.50f, 0.190f,
                        -0.005f, 0.005f, 0.022f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        drawTriRelief3(-0.50f, 0.62f, 0.000f,
                       -0.42f, 0.34f, 0.140f,
                       -0.20f, 0.42f, 0.245f,
                        -0.018f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        // Front-left shoulder bridge: closes the missing clavicle-side patch.
        drawTriRelief3(-0.32f, 0.58f, 0.100f,
                       -0.50f, 0.62f, 0.000f,
                       -0.42f, 0.34f, 0.140f,
                       -0.010f, 0.0f, 0.018f,
                       robeTealR, robeTealG, robeTealB);

        // Right Clavicle & Shoulder Lapel
        drawTriRelief3( 0.16f, 0.66f, 0.140f,
                        0.00f, 0.50f, 0.190f,
                        0.32f, 0.58f, 0.100f,
                        0.01f, 0.01f, 0.018f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        // Front-right shoulder cap: mirrored neck-to-outer-shoulder closure.
        drawTriRelief3( 0.16f, 0.66f, 0.140f,
                        0.32f, 0.58f, 0.100f,
                        0.50f, 0.62f, 0.000f,
                         0.010f, 0.0f, 0.020f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.32f, 0.58f, 0.100f,
                        0.20f, 0.42f, 0.245f,
                        0.50f, 0.62f, 0.000f,
                        0.015f, 0.01f, 0.020f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.32f, 0.58f, 0.100f,
                        0.00f, 0.50f, 0.190f,
                        0.20f, 0.42f, 0.245f,
                        0.005f, 0.005f, 0.022f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        drawTriRelief3( 0.50f, 0.62f, 0.000f,
                        0.20f, 0.42f, 0.245f,
                        0.42f, 0.34f, 0.140f,
                        0.018f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        // Front-right shoulder bridge: mirrored dark clavicle-side patch.
        drawTriRelief3( 0.32f, 0.58f, 0.100f,
                        0.42f, 0.34f, 0.140f,
                        0.50f, 0.62f, 0.000f,
                         0.010f, 0.0f, 0.018f,
                        robeTealR, robeTealG, robeTealB);

        // --- B. STERNUM CENTRAL DIAMOND (Subdivided into faceted starburst peaks) ---
        drawTriRelief3( 0.00f, 0.50f, 0.190f,
                       -0.20f, 0.42f, 0.245f,
                        0.00f, 0.34f, 0.250f,
                        -0.005f, 0.0f, 0.025f,
                        robeTealR * 1.1f, robeTealG * 1.1f, robeTealB * 1.1f);

        drawTriRelief3( 0.00f, 0.50f, 0.190f,
                        0.00f, 0.34f, 0.250f,
                        0.20f, 0.42f, 0.245f,
                        0.005f, 0.0f, 0.025f,
                        robeTealR * 1.1f, robeTealG * 1.1f, robeTealB * 1.1f);

        drawTriRelief3(-0.20f, 0.42f, 0.245f,
                       -0.18f, 0.34f, 0.220f,
                        0.00f, 0.34f, 0.250f,
                        -0.008f, 0.0f, 0.018f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.20f, 0.42f, 0.245f,
                        0.00f, 0.34f, 0.250f,
                        0.18f, 0.34f, 0.220f,
                        0.008f, 0.0f, 0.018f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.42f, 0.34f, 0.140f,
                       -0.18f, 0.34f, 0.220f,
                       -0.20f, 0.42f, 0.245f,
                        -0.015f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.42f, 0.34f, 0.140f,
                        0.20f, 0.42f, 0.245f,
                        0.18f, 0.34f, 0.220f,
                        0.015f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        // --- C. ABDOMEN CORRUGATED RELIEF FOLDS ---
        drawTriRelief3( 0.00f, 0.34f, 0.250f,
                       -0.18f, 0.34f, 0.220f,
                       -0.10f, 0.24f, 0.235f,
                        -0.006f, 0.0f, 0.018f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.00f, 0.34f, 0.250f,
                       -0.10f, 0.24f, 0.235f,
                        0.00f, 0.24f, 0.240f,
                        0.0f, 0.0f, 0.020f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        drawTriRelief3( 0.00f, 0.34f, 0.250f,
                        0.00f, 0.24f, 0.240f,
                        0.10f, 0.24f, 0.235f,
                        0.0f, 0.0f, 0.020f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        drawTriRelief3( 0.00f, 0.34f, 0.250f,
                        0.10f, 0.24f, 0.235f,
                        0.18f, 0.34f, 0.220f,
                        0.006f, 0.0f, 0.018f,
                        robeTealR, robeTealG, robeTealB);

        // Lower Abdomen into Belt
        drawTriRelief3( 0.00f, 0.24f, 0.240f,
                       -0.10f, 0.24f, 0.235f,
                        0.00f, 0.14f, 0.200f,
                        0.0f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.00f, 0.24f, 0.240f,
                        0.00f, 0.14f, 0.200f,
                        0.10f, 0.24f, 0.235f,
                        0.0f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.10f, 0.24f, 0.235f,
                       -0.18f, 0.14f, 0.180f,
                        0.00f, 0.14f, 0.200f,
                        -0.005f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.10f, 0.24f, 0.235f,
                        0.00f, 0.14f, 0.200f,
                        0.18f, 0.14f, 0.180f,
                        0.005f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.18f, 0.34f, 0.220f,
                       -0.18f, 0.14f, 0.180f,
                       -0.10f, 0.24f, 0.235f,
                        -0.008f, 0.0f, 0.012f,
                        robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);

        drawTriRelief3( 0.18f, 0.34f, 0.220f,
                        0.10f, 0.24f, 0.235f,
                        0.18f, 0.14f, 0.180f,
                        0.008f, 0.0f, 0.012f,
                        robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);

        drawTriRelief3(-0.18f, 0.34f, 0.220f,
                       -0.34f, 0.14f, 0.100f,
                       -0.18f, 0.14f, 0.180f,
                        -0.012f, 0.0f, 0.010f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.18f, 0.34f, 0.220f,
                        0.18f, 0.14f, 0.180f,
                        0.34f, 0.14f, 0.100f,
                        0.012f, 0.0f, 0.010f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.42f, 0.34f, 0.140f,
                       -0.34f, 0.14f, 0.100f,
                       -0.18f, 0.34f, 0.220f,
                        -0.015f, 0.0f, 0.012f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.42f, 0.34f, 0.140f,
                        0.18f, 0.34f, 0.220f,
                        0.34f, 0.14f, 0.100f,
                        0.015f, 0.0f, 0.012f,
                        robeTealR, robeTealG, robeTealB);

        // --- D. SHOULDER TOPS & FLANKS ---
        drawTriRelief3(-0.16f, 0.66f, 0.140f, -0.16f, 0.66f, -0.140f, -0.34f, 0.64f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3(-0.16f, 0.66f, -0.140f, -0.50f, 0.62f,  0.000f, -0.34f, 0.64f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);
        drawTriRelief3(-0.16f, 0.66f,  0.140f, -0.34f, 0.64f,  0.000f, -0.50f, 0.62f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.16f, 0.66f, 0.140f,  0.34f, 0.64f,  0.000f,  0.16f, 0.66f, -0.140f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3( 0.16f, 0.66f, -0.140f,  0.34f, 0.64f,  0.000f,  0.50f, 0.62f,  0.000f, 0.0f, 0.01f, 0.0f, robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);
        drawTriRelief3( 0.16f, 0.66f,  0.140f,  0.50f, 0.62f,  0.000f,  0.34f, 0.64f,  0.000f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.50f, 0.62f, 0.000f, -0.34f, 0.34f, -0.060f, -0.42f, 0.34f, 0.140f, -0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3( 0.50f, 0.62f, 0.000f,  0.42f, 0.34f, 0.140f,   0.34f, 0.34f, -0.060f,  0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.42f, 0.34f, 0.140f, -0.34f, 0.34f, -0.060f, -0.34f, 0.14f, 0.100f, -0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3(-0.34f, 0.34f, -0.060f, -0.30f, 0.14f, -0.080f, -0.34f, 0.14f, 0.100f, -0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.42f, 0.34f, 0.140f,  0.34f, 0.14f, 0.100f,   0.34f, 0.34f, -0.060f,  0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);
        drawTri( 0.34f, 0.34f, -0.060f,  0.34f, 0.14f, 0.100f,   0.30f, 0.14f, -0.080f, robeTealR, robeTealG, robeTealB);

        // --- E. BACK TORSO (Subdivided outward towards the back: -Z direction) ---
        // Rear facing facets must extrude outwards in -Z (e.g. -0.012f) so they don't poke forward into the body
        drawTriRelief3(-0.16f, 0.66f, -0.140f,  0.00f, 0.66f, -0.155f,  0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.015f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3( 0.00f, 0.66f, -0.155f,  0.16f, 0.66f, -0.140f,  0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.015f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.16f, 0.66f, -0.140f,  0.00f, 0.34f, -0.160f, -0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3( 0.16f, 0.66f, -0.140f,  0.34f, 0.34f, -0.060f,  0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.50f, 0.62f,  0.000f, -0.16f, 0.66f, -0.140f, -0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3( 0.50f, 0.62f,  0.000f,  0.34f, 0.34f, -0.060f,  0.16f, 0.66f, -0.140f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.00f, 0.34f, -0.160f, -0.18f, 0.24f, -0.150f,  0.00f, 0.14f, -0.140f, 0.0f, 0.0f, -0.012f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);
        drawTriRelief3( 0.00f, 0.34f, -0.160f,  0.00f, 0.14f, -0.140f,  0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.012f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);

        drawTriRelief3( 0.00f, 0.34f, -0.160f, -0.34f, 0.34f, -0.060f, -0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3( 0.00f, 0.34f, -0.160f,  0.18f, 0.24f, -0.150f,  0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.18f, 0.24f, -0.150f, -0.30f, 0.14f, -0.080f,  0.00f, 0.14f, -0.140f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);
        drawTriRelief3( 0.18f, 0.24f, -0.150f,  0.00f, 0.14f, -0.140f,  0.30f, 0.14f, -0.080f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.34f, 0.34f, -0.060f, -0.30f, 0.14f, -0.080f, -0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.008f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);
        drawTriRelief3( 0.34f, 0.34f, -0.060f,  0.18f, 0.24f, -0.150f,  0.30f, 0.14f, -0.080f, 0.0f, 0.0f, -0.008f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);
    }

    // ==============================================================
    // 3. WATERTIGHT BELT (Quads split into 4-Triangle 3D Pyramids)
    // ==============================================================
    void drawWatertightBelt()
    {
        // Front Center Belt: Beveled center ridge
        float midY = 0.08f;
        drawTri(-0.18f, 0.14f, 0.180f,  0.18f, 0.14f, 0.180f,  0.00f, midY, 0.190f, leatherR * 1.05f, leatherG * 1.05f, leatherB * 1.05f);
        drawTri(-0.18f, 0.14f, 0.180f,  0.00f, midY, 0.190f, -0.18f, 0.02f, 0.180f, leatherR, leatherG, leatherB);
        drawTri( 0.18f, 0.14f, 0.180f,  0.18f, 0.02f, 0.180f,  0.00f, midY, 0.190f, leatherR, leatherG, leatherB);
        drawTri(-0.18f, 0.02f, 0.180f,  0.00f, midY, 0.190f,  0.18f, 0.02f, 0.180f, leatherR, leatherG, leatherB);

        // Front-to-Side transitions: 4-tri pyramid bevels
        drawQuadPyramid4(-0.34f, 0.14f, 0.100f, -0.18f, 0.14f, 0.180f,
                         -0.18f, 0.02f, 0.180f, -0.34f, 0.02f, 0.100f,
                          -0.005f, 0.0f, 0.012f,
                          leatherR * 0.95f, leatherG * 0.95f, leatherB * 0.95f);

        drawQuadPyramid4( 0.18f, 0.14f, 0.180f,  0.34f, 0.14f, 0.100f,
                          0.34f, 0.02f, 0.100f,  0.18f, 0.02f, 0.180f,
                           0.005f, 0.0f, 0.012f,
                          leatherR * 0.95f, leatherG * 0.95f, leatherB * 0.95f);

        // Flank Sides: 4-tri pyramids
        drawQuadPyramid4(-0.34f, 0.14f,  0.100f, -0.34f, 0.02f,  0.100f,
                         -0.30f, 0.02f, -0.080f, -0.30f, 0.14f, -0.080f,
                          -0.012f, 0.0f, 0.005f,
                          leatherR * 0.85f, leatherG * 0.85f, leatherB * 0.85f);

        drawQuadPyramid4( 0.34f, 0.14f,  0.100f,  0.30f, 0.14f, -0.080f,
                          0.30f, 0.02f, -0.080f,  0.34f, 0.02f,  0.100f,
                           0.012f, 0.0f, 0.005f,
                          leatherR * 0.85f, leatherG * 0.85f, leatherB * 0.85f);

        // Back Sides & Center: 4-tri pyramids
        drawQuadPyramid4(-0.30f, 0.14f, -0.080f,  0.00f, 0.14f, -0.140f,
                          0.00f, 0.02f, -0.140f, -0.30f, 0.02f, -0.080f,
                          0.0f, 0.0f, -0.010f,
                          leatherR * 0.80f, leatherG * 0.80f, leatherB * 0.80f);

        drawQuadPyramid4( 0.00f, 0.14f, -0.140f,  0.30f, 0.14f, -0.080f,
                          0.30f, 0.02f, -0.080f,  0.00f, 0.02f, -0.140f,
                          0.0f, 0.0f, -0.010f,
                          leatherR * 0.80f, leatherG * 0.80f, leatherB * 0.80f);

        // Gold Trims (Upper and lower 3D ridge lines)
        drawQuadPyramid4(-0.342f, 0.145f, 0.102f,  0.342f, 0.145f, 0.102f,
                          0.342f, 0.135f, 0.102f, -0.342f, 0.135f, 0.102f,
                          0.0f, 0.0f, 0.006f,
                          goldR, goldG, goldB);

        drawQuadPyramid4(-0.342f, 0.025f, 0.102f,  0.342f, 0.025f, 0.102f,
                          0.342f, 0.015f, 0.102f, -0.342f, 0.015f, 0.102f,
                          0.0f, 0.0f, 0.006f,
                          goldR, goldG, goldB);

        // Gold Center Buckle (Pyramid extruded center)
        drawQuadPyramid4(-0.10f, 0.160f, 0.190f,  0.10f, 0.160f, 0.190f,
                          0.10f, 0.000f, 0.190f, -0.10f, 0.000f, 0.190f,
                          0.0f, 0.0f, 0.018f,
                          goldR, goldG, goldB);

        drawQuadPyramid4(-0.07f, 0.138f, 0.195f,  0.07f, 0.138f, 0.195f,
                          0.07f, 0.022f, 0.195f, -0.07f, 0.022f, 0.195f,
                          0.0f, 0.0f, -0.006f,
                          goldR, goldG, goldB);
    }

    // ==============================================================
    // 4. SUBDIVIDED WATERTIGHT ROBE SKIRT (Multifaceted 3D Origami Flaps & Pleats)
    // ==============================================================
    void drawWatertightRobeSkirt()
    {
        // --- A. INNER WHITE PLEATED SKIRT (Subdivided into 3D undulating pleat valleys & ridges) ---
        // Upper Tier Pleats (y = 0.02 to -0.34)
        drawTriRelief3( 0.00f,  0.02f, 0.180f,
                       -0.10f, -0.34f, 0.225f,
                        0.00f, -0.34f, 0.205f,
                        -0.005f, 0.0f, 0.015f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.00f,  0.02f, 0.180f,
                        0.00f, -0.34f, 0.205f,
                        0.10f, -0.34f, 0.225f,
                        0.005f, 0.0f, 0.015f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.20f, -0.34f, 0.200f,
                       -0.10f, -0.34f, 0.225f,
                        -0.010f, 0.0f, 0.012f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.10f, -0.34f, 0.225f,
                        0.00f,  0.02f, 0.180f,
                        -0.005f, 0.0f, 0.014f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.00f,  0.02f, 0.180f,
                        0.10f, -0.34f, 0.225f,
                        0.005f, 0.0f, 0.014f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.10f, -0.34f, 0.225f,
                        0.20f, -0.34f, 0.200f,
                        0.010f, 0.0f, 0.012f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        // Lower Tier Pleats (y = -0.34 to -0.70)
        drawTriRelief3( 0.00f, -0.34f, 0.205f,
                       -0.10f, -0.34f, 0.225f,
                       -0.11f, -0.70f, 0.240f,
                        -0.006f, 0.0f, 0.018f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.00f, -0.34f, 0.205f,
                       -0.11f, -0.70f, 0.240f,
                        0.00f, -0.70f, 0.220f,
                        0.0f, 0.0f, 0.012f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.00f, -0.34f, 0.205f,
                        0.00f, -0.70f, 0.220f,
                        0.11f, -0.70f, 0.240f,
                        0.0f, 0.0f, 0.012f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.00f, -0.34f, 0.205f,
                        0.11f, -0.70f, 0.240f,
                        0.10f, -0.34f, 0.225f,
                        0.006f, 0.0f, 0.018f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3(-0.10f, -0.34f, 0.225f,
                       -0.20f, -0.34f, 0.200f,
                       -0.22f, -0.70f, 0.220f,
                        -0.012f, 0.0f, 0.015f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3(-0.10f, -0.34f, 0.225f,
                       -0.22f, -0.70f, 0.220f,
                       -0.11f, -0.70f, 0.240f,
                        -0.008f, 0.0f, 0.018f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.10f, -0.34f, 0.225f,
                        0.11f, -0.70f, 0.240f,
                        0.22f, -0.70f, 0.220f,
                        0.008f, 0.0f, 0.018f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.10f, -0.34f, 0.225f,
                        0.22f, -0.70f, 0.220f,
                        0.20f, -0.34f, 0.200f,
                        0.012f, 0.0f, 0.015f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        // --- B. TEAL FLAP COATS (Flared 3D origami wings subdivided into 3-triangle facets) ---
        // Left Flap
        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.36f, -0.36f, 0.190f,
                       -0.22f, -0.70f, 0.220f,
                        -0.010f, 0.0f, 0.020f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.54f, -0.42f, 0.140f,
                       -0.36f, -0.36f, 0.190f,
                        -0.025f, 0.0f, 0.025f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.34f,  0.02f, 0.100f,
                       -0.54f, -0.42f, 0.140f,
                        -0.020f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.54f, -0.42f, 0.140f,
                       -0.42f, -0.70f, 0.100f,
                       -0.36f, -0.36f, 0.190f,
                        -0.022f, 0.0f, 0.018f,
                        robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);

        drawTriRelief3(-0.36f, -0.36f, 0.190f,
                       -0.42f, -0.70f, 0.100f,
                       -0.22f, -0.70f, 0.220f,
                        -0.010f, 0.0f, 0.018f,
                        robeTealR, robeTealG, robeTealB);

        // Left Side/Flank Coat
        drawTriRelief3(-0.34f,  0.02f,  0.100f,
                       -0.30f,  0.02f, -0.080f,
                       -0.54f, -0.42f,  0.140f,
                        -0.025f, 0.0f, 0.010f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.30f,  0.02f, -0.080f,
                       -0.34f, -0.70f, -0.100f,
                       -0.54f, -0.42f,  0.140f,
                        -0.025f, 0.0f, 0.0f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3(-0.54f, -0.42f,  0.140f,
                       -0.34f, -0.70f, -0.100f,
                       -0.42f, -0.70f,  0.100f,
                        -0.020f, 0.0f, 0.010f,
                        robeTealR, robeTealG, robeTealB);

        // Right Flap
        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.22f, -0.70f, 0.220f,
                        0.36f, -0.36f, 0.190f,
                        0.010f, 0.0f, 0.020f,
                        robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.36f, -0.36f, 0.190f,
                        0.54f, -0.42f, 0.140f,
                        0.025f, 0.0f, 0.025f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.54f, -0.42f, 0.140f,
                        0.34f,  0.02f, 0.100f,
                        0.020f, 0.0f, 0.015f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.54f, -0.42f, 0.140f,
                        0.36f, -0.36f, 0.190f,
                        0.42f, -0.70f, 0.100f,
                        0.022f, 0.0f, 0.018f,
                        robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);

        drawTriRelief3( 0.36f, -0.36f, 0.190f,
                        0.22f, -0.70f, 0.220f,
                        0.42f, -0.70f, 0.100f,
                        0.010f, 0.0f, 0.018f,
                        robeTealR, robeTealG, robeTealB);

        // Right Side/Flank Coat
        drawTriRelief3( 0.34f,  0.02f,  0.100f,
                        0.54f, -0.42f,  0.140f,
                        0.30f,  0.02f, -0.080f,
                        0.025f, 0.0f, 0.010f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.30f,  0.02f, -0.080f,
                        0.54f, -0.42f,  0.140f,
                        0.34f, -0.70f, -0.100f,
                        0.025f, 0.0f, 0.0f,
                        robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.54f, -0.42f,  0.140f,
                        0.42f, -0.70f,  0.100f,
                        0.34f, -0.70f, -0.100f,
                        0.020f, 0.0f, 0.010f,
                        robeTealR, robeTealG, robeTealB);

        // --- C. BACK ROBE COAT (Subdivided with 3D dorsal spine crease) ---
        drawTriRelief3(-0.30f,  0.02f, -0.080f,  0.00f,  0.02f, -0.140f,  0.00f, -0.34f, -0.165f, 0.0f, 0.0f, -0.015f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);
        drawTriRelief3(-0.30f,  0.02f, -0.080f,  0.00f, -0.34f, -0.165f, -0.34f, -0.70f, -0.100f, -0.01f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.00f,  0.02f, -0.140f,  0.30f,  0.02f, -0.080f,  0.00f, -0.34f, -0.165f, 0.0f, 0.0f, -0.015f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);
        drawTriRelief3( 0.30f,  0.02f, -0.080f,  0.34f, -0.70f, -0.100f,  0.00f, -0.34f, -0.165f, 0.01f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);

        drawTriRelief3( 0.00f, -0.34f, -0.165f,  0.00f, -0.70f, -0.180f, -0.34f, -0.70f, -0.100f, 0.0f, 0.0f, -0.015f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);
        drawTriRelief3( 0.00f, -0.34f, -0.165f,  0.34f, -0.70f, -0.100f,  0.00f, -0.70f, -0.180f, 0.0f, 0.0f, -0.015f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);

        // --- D. SKIRT BOTTOM SEAL (Completely seals underneath the skirt - NO HOLES) ---
        surfaceNormal(0, -1, 0);
        beginSurface(GL_TRIANGLE_FAN);
            surfaceColor(innerWhiteR * 0.85f, innerWhiteG * 0.85f, innerWhiteB * 0.85f);
            glVertex3f(0.00f, -0.70f, 0.00f);
            glVertex3f( 0.22f, -0.70f,  0.22f);
            glVertex3f( 0.11f, -0.70f,  0.24f);
            glVertex3f( 0.00f, -0.70f,  0.22f);
            glVertex3f(-0.11f, -0.70f,  0.24f);
            glVertex3f(-0.22f, -0.70f,  0.22f);
            glVertex3f(-0.42f, -0.70f,  0.10f);
            glVertex3f(-0.34f, -0.70f, -0.10f);
            glVertex3f( 0.00f, -0.70f, -0.18f);
            glVertex3f( 0.34f, -0.70f, -0.10f);
            glVertex3f( 0.42f, -0.70f,  0.10f);
            glVertex3f( 0.22f, -0.70f,  0.22f);
        endSurface();
    }

    // ==============================================================
    // 5. FRONT HANGING TABARD / SASH (Subdivided 3D Bevels)
    // ==============================================================
    void drawFrontTabard()
    {
        float topY = 0.02f, botY = -0.60f;
        float halfW = 0.11f;
        const float rootZ = 0.205f;
        float z = rootZ;

        // Attach the top edge under the belt, then tilt the lower end forward.
        // This keeps the tabard visible without making it float in front of the body.
        pushModel();
        glTranslatef(0.0f, topY, rootZ);
        rotateModel(-18.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -topY, -rootZ);

        // Red outer border: 4-tri beveled pyramid quad
        drawQuadPyramid4(-halfW - 0.015f, topY, z,          halfW + 0.015f, topY, z,
                          halfW + 0.015f, botY + 0.07f, z, -halfW - 0.015f, botY + 0.07f, z,
                          0.0f, 0.0f, 0.008f,
                          tabardBorderR, tabardBorderG, tabardBorderB);

        drawTriRelief3(-halfW - 0.015f, botY + 0.07f, z,
                        halfW + 0.015f, botY + 0.07f, z,
                        0.00f,          botY,          z,
                        0.0f, 0.0f, 0.008f,
                        tabardBorderR, tabardBorderG, tabardBorderB);

        // Teal Inner Tabard Body: 4-tri beveled pyramid quad
        drawQuadPyramid4(-halfW, topY, z + 0.004f,          halfW, topY, z + 0.004f,
                          halfW, botY + 0.08f, z + 0.004f, -halfW, botY + 0.08f, z + 0.004f,
                          0.0f, 0.0f, 0.006f,
                          tabardTealR, tabardTealG, tabardTealB);

        drawTriRelief3(-halfW, botY + 0.08f, z + 0.004f,
                        halfW, botY + 0.08f, z + 0.004f,
                        0.00f, botY + 0.018f, z + 0.004f,
                        0.0f, 0.0f, 0.006f,
                        tabardTealR, tabardTealG, tabardTealB);

        // Gold Diamond/Chevron Row (Relief pyramidal gold inlays)
        for (int i = 0; i < 4; ++i)
        {
            float segTop = topY - 0.04f - i * 0.115f;
            float segMid = segTop - 0.055f;
            float segBot = segTop - 0.115f;

            drawTriRelief3( 0.00f, segTop, z + 0.008f, -0.08f, segMid, z + 0.006f,  0.00f, segMid, z + 0.010f, 0.0f, 0.0f, 0.005f, goldR, goldG, goldB);
            drawTriRelief3( 0.00f, segTop, z + 0.008f,  0.00f, segMid, z + 0.010f,  0.08f, segMid, z + 0.006f, 0.0f, 0.0f, 0.005f, goldR, goldG, goldB);
            drawTriRelief3( 0.00f, segBot, z + 0.008f,  0.00f, segMid, z + 0.010f, -0.08f, segMid, z + 0.006f, 0.0f, 0.0f, 0.005f, goldR * 0.9f, goldG * 0.9f, goldB * 0.9f);
            drawTriRelief3( 0.00f, segBot, z + 0.008f,  0.08f, segMid, z + 0.006f,  0.00f, segMid, z + 0.010f, 0.0f, 0.0f, 0.005f, goldR * 0.9f, goldG * 0.9f, goldB * 0.9f);
        }

        popModel();
    }

    // ==============================================================
    // 6. BIG FLUFFY FOX TAIL (Anchored cleanly behind the back coat, ZERO penetration)
    // ==============================================================
    void drawFoxTail(GLUquadricObj* quadric)
    {
        pushModel();
            glTranslatef(0.0f, -0.10f, -0.22f);
            rotateModel(30.0f * sinf(getAnimationTime() * 2.4f), 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, 0.10f, 0.22f);

        // Root section: Back coat is at z ~ -0.165, root is placed cleanly at z = -0.22, y = -0.10
        // Angled back-downwards away from the body
        pushModel();
            glTranslatef(0.0f, -0.10f, -0.22f);
            rotateModel(50.0f, 1.0f, 0.0f, 0.0f);
            scaleModel(0.12f, 0.12f, 0.16f);
            surfaceColor(tailOrangeR, tailOrangeG, tailOrangeB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 14, 10);
        popModel();

        // Thick mid-body of the tail: Extends to z = -0.44, y = -0.26
        // completely outside and behind the skirt hem (skirt back is at z = -0.18)
        pushModel();
            glTranslatef(0.08f, -0.26f, -0.44f);
            rotateModel(35.0f, 1.0f, 0.0f, 0.0f);
            rotateModel(15.0f, 0.0f, 1.0f, 0.0f);
            scaleModel(0.18f, 0.22f, 0.32f);
            surfaceColor(tailOrangeR, tailOrangeG, tailOrangeB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 16, 12);
        popModel();

        // Fluffy transition segment: Sweeping back to z = -0.70
        pushModel();
            glTranslatef(0.16f, -0.22f, -0.70f);
            rotateModel(15.0f, 1.0f, 0.0f, 0.0f);
            rotateModel(25.0f, 0.0f, 1.0f, 0.0f);
            scaleModel(0.17f, 0.20f, 0.28f);
            surfaceColor(tailOrangeR * 1.05f, tailOrangeG * 1.05f, tailOrangeB * 1.05f);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 16, 12);
        popModel();

        // Tail Tip: White fur tip curling up at z = -0.92
        pushModel();
            glTranslatef(0.24f, -0.06f, -0.92f);
            rotateModel(-15.0f, 1.0f, 0.0f, 0.0f);
            rotateModel(35.0f, 0.0f, 1.0f, 0.0f);
            scaleModel(0.13f, 0.15f, 0.24f);
            surfaceColor(tailWhiteR, tailWhiteG, tailWhiteB);
            applyQuadricLight();
            gluSphere(quadric, 1.0, 14, 10);
        popModel();
        popModel();
    }

    // Render entire body geometry
    void renderBodyGeometry(GLUquadricObj* quadric)
    {
        drawWatertightNeck();
        drawWatertightTorso();
        drawWatertightBelt();
        drawWatertightRobeSkirt();
        drawFrontTabard();
        drawFoxTail(quadric);
    }
void drawBody()
{
    GLUquadricObj* quadric = gluNewQuadric();
    if (quadric == NULL) {
        return;
    }

    pushModel();
        // Body size
        glTranslatef(0.0f, 0.05f, 0.0f);
        scaleModel(0.72f, 0.65f, 0.78f);

        renderBodyGeometry(quadric);
    popModel();

    gluDeleteQuadric(quadric);

}

void drawRock(GLUquadricObj* quadric, float wristX, float wristY, float wristZ, float side)
{
    pushModel();
        glTranslatef(wristX + side * 0.018f, wristY - 0.010f, wristZ + 0.010f);
        scaleModel(0.085f, 0.075f, 0.070f);
        surfaceColor(0.96f, 0.86f, 0.74f);
        applyQuadricLight();
        gluSphere(quadric, 1.0, 12, 8);
    popModel();
}

// Arm
static void drawArm(GLUquadricObj* quadric,
                    float shoulderX, float shoulderY, float shoulderZ,
                    float elbowX, float elbowY, float elbowZ,
                    float wristX, float wristY, float wristZ,
                    float side, const SwordArmPose& pose, bool drawHeldSword, bool drawHeldSpear)
{
    pushModel();
        glTranslatef(shoulderX - side * 0.020f, shoulderY, shoulderZ);
        surfaceColor(0.24f, 0.62f, 0.60f);
        applyQuadricLight();
        gluSphere(quadric, 0.105, 12, 8);
    popModel();

    pushModel();
        glTranslatef(shoulderX, shoulderY, shoulderZ);
        rotateModel(-getJumpPose().armSwing, 1, 0, 0);
        rotateModel(side * getJumpPose().armSpread, 0, 0, 1);
        rotateModel(pose.shoulderSweep, 0.0f, 1.0f, 0.0f);
        rotateModel(pose.shoulderTurn + getBowArmTurn(), 0.0f, 0.0f, 1.0f);
        if (drawHeldSword) {
            rotateModel(-16.0f * getSwordBlockAmount(), 1.0f, 0.0f, 0.0f);
        }
        glTranslatef(-shoulderX, -shoulderY, -shoulderZ);

    pushModel();
        glTranslatef(shoulderX, shoulderY, shoulderZ);
        rotateModel(75.5f, 0.35f, side * 0.14f, 0.0f);
        surfaceColor(0.18f, 0.54f, 0.52f);
        applyQuadricLight();
        gluCylinder(quadric, 0.105, 0.11, 0.39, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.39f);
        applyQuadricLight();
        gluDisk(quadric, 0.0, 0.11, 12, 1);
    popModel();

    pushModel();
        glTranslatef(elbowX, elbowY, elbowZ);
        surfaceColor(0.24f, 0.62f, 0.60f);
        applyQuadricLight();
        gluSphere(quadric, 0.115, 12, 8);
    popModel();

    pushModel();
        glTranslatef(elbowX, elbowY, elbowZ);
        rotateModel(pose.elbowTurn + getBowElbowTurn(), 1.0f, 0.0f, 0.0f);
        glTranslatef(-elbowX, -elbowY, -elbowZ);

    pushModel();
        glTranslatef(elbowX, elbowY, elbowZ);
        rotateModel(21.4f, 0.17f, -side * 0.06f, 0.0f);
        surfaceColor(0.12f, 0.40f, 0.38f);
        applyQuadricLight();
        gluCylinder(quadric, 0.105, 0.08, 0.494, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.494f);
        applyQuadricLight();
        gluDisk(quadric, 0.0, 0.08, 12, 1);
    popModel();

    drawRock(quadric, wristX, wristY, wristZ, side);
    if (drawHeldSword || drawHeldSpear) {
        // Keep the grip in the same shoulder and elbow transforms as the hand.
        pushModel();
            glTranslatef(wristX + side * 0.018f, wristY - 0.030f, wristZ + 0.010f);
            rotateModel(20.0f, 1.0f, 0.0f, 0.0f);
            if (drawHeldSpear) {
                rotateModel(getSpearThrustAngle(), 1.0f, 0.0f, 0.0f);
                rotateModel(-90.0f * getSwordBlockAmount(), 0.0f, 0.0f, 1.0f);
                rotateModel(side * 90.0f, 0.0f, 1.0f, 0.0f);
            } else {
                rotateModel(-85.0f * getSwordBlockAmount(), 0.0f, 0.0f, 1.0f);
                rotateModel(side * 90.0f + 90.0f * getSwordBlockAmount(), 0.0f, 1.0f, 0.0f);
            }
            glTranslatef(0.0f, 0.361f, 0.0f);
            scaleModel(0.80f, 0.80f, 0.80f);
            if (drawHeldSpear) {
                drawSpear();
            } else {
                drawSword(true);
            }
        popModel();
    }
    popModel();
    popModel();
}

static void drawLeftArm(GLUquadricObj* quadric, bool drawHeldSword, bool drawHeldSpear)
{
    drawArm(quadric,
            -0.38f, 0.45f, 0.00f,
            -0.52f, 0.10f, 0.10f,
            -0.46f, -0.07f, 0.56f,
            -1.0f, getSwordArmPose(), drawHeldSword, drawHeldSpear);
}

static void drawRightArm(GLUquadricObj* quadric)
{
    const float idleSweep = 14.0f * sinf(getAnimationTime() * 1.8f);
    const float blockAmount = holdSpear ? getSwordBlockAmount() : 0.0f;
    const SwordArmPose pose = {
        rightArmTurn - 28.0f * blockAmount + getBowArmTurn(),
        idleSweep * (1.0f - blockAmount),
        rightLowerArmTurn + 35.0f * blockAmount + getBowElbowTurn()
    };
    drawArm(quadric,
             0.38f, 0.45f, 0.00f,
             0.52f, 0.10f, 0.10f,
             0.46f, -0.07f, 0.56f,
             1.0f, pose, false, false);
}

static void drawArmsWithEquipment(bool drawHeldSword, bool drawHeldSpear)
{
    GLUquadricObj* quadric = gluNewQuadric();
    if (quadric == NULL) return;

    drawLeftArm(quadric, drawHeldSword, drawHeldSpear);
    drawRightArm(quadric);
    gluDeleteQuadric(quadric);
}

void drawArms()
{
    drawArmsWithEquipment(false, false);
}

void drawBoot(GLUquadricObj* quadric,
                     float ankleX, float ankleY, float ankleZ)
{
    const float bootR = 0.20f, bootG = 0.29f, bootB = 0.30f;
    const float bootDarkR = bootR, bootDarkG = bootG, bootDarkB = bootB;
    const float trimR = 0.42f, trimG = 0.52f, trimB = 0.53f;

    // Boot shaft
    pushModel();
        glTranslatef(ankleX, ankleY + 0.045f, ankleZ);
        rotateModel(90.0f, 1.0f, 0.0f, 0.0f);
        surfaceColor(bootR, bootG, bootB);
        applyQuadricLight();
        gluCylinder(quadric, 0.100, 0.115, 0.160, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.160f);
        applyQuadricLight();
        gluDisk(quadric, 0.0, 0.115, 12, 1);
    popModel();

    // Boot cuff
    pushModel();
        glTranslatef(ankleX, ankleY + 0.055f, ankleZ);
        rotateModel(90.0f, 1.0f, 0.0f, 0.0f);
        surfaceColor(trimR, trimG, trimB);
        applyQuadricLight();
        gluCylinder(quadric, 0.115, 0.115, 0.050, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.050f);
        applyQuadricLight();
        gluDisk(quadric, 0.0, 0.115, 12, 1);
    popModel();

    // Boot front
    pushModel();
        glTranslatef(ankleX, ankleY - 0.125f, ankleZ + 0.125f);
        scaleModel(0.135f, 0.085f, 0.220f);
        surfaceColor(bootDarkR, bootDarkG, bootDarkB);
        applyQuadricLight();
        gluSphere(quadric, 1.0, 12, 8);
    popModel();
}

// Leg
void drawLeg(GLUquadricObj* quadric,
                    float hipX, float hipY, float hipZ,
                    float kneeX, float kneeY, float kneeZ,
                    float ankleX, float ankleY, float ankleZ)
{
    pushModel();
        glTranslatef(hipX, hipY, hipZ);
        rotateModel(-getJumpPose().thigh, 1, 0, 0);
        glTranslatef(-hipX, -hipY, -hipZ);
    pushModel();
        glTranslatef(hipX, hipY, hipZ);
        rotateModel(85.8f, 1.0f, 0.0f, 0.0f);
        surfaceColor(0.16f, 0.48f, 0.46f);
        applyQuadricLight();
        gluCylinder(quadric, 0.17, 0.13, 0.541, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.541f);
        applyQuadricLight();
        gluDisk(quadric, 0.0, 0.13, 12, 1);
    popModel();

    pushModel();
        glTranslatef(kneeX, kneeY, kneeZ);
        surfaceColor(0.22f, 0.58f, 0.56f);
        applyQuadricLight();
        gluSphere(quadric, 0.13, 12, 8);
    popModel();

    glTranslatef(kneeX, kneeY, kneeZ);
    rotateModel(getJumpPose().knee, 1, 0, 0);
    glTranslatef(-kneeX, -kneeY, -kneeZ);
    pushModel();
        glTranslatef(kneeX, kneeY, kneeZ);
        rotateModel(84.8f, 1.0f, 0.0f, 0.0f);
        surfaceColor(0.10f, 0.36f, 0.34f);
        applyQuadricLight();
        gluCylinder(quadric, 0.115, 0.085, 0.663, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.663f);
        applyQuadricLight();
        gluDisk(quadric, 0.0, 0.085, 12, 1);
    popModel();

    // 踝部抵消大腿和小腿的合成转角，保持鞋底水平。
    glTranslatef(ankleX, ankleY, ankleZ);
    rotateModel(getJumpPose().thigh - getJumpPose().knee, 1, 0, 0);
    glTranslatef(-ankleX, -ankleY, -ankleZ);
    drawBoot(quadric, ankleX, ankleY, ankleZ);
    popModel();
}

void drawLeftLeg(GLUquadricObj* quadric)
{
    drawLeg(quadric,
            -0.18f, 0.62f, 0.00f,
            -0.18f, 0.08f, 0.04f,
            -0.18f, -0.58f, 0.10f);
}

void drawRightLeg(GLUquadricObj* quadric)
{
    drawLeg(quadric,
             0.18f, 0.62f, 0.00f,
             0.18f, 0.08f, 0.04f,
             0.18f, -0.58f, 0.10f);
}

void drawLegs()
{
    GLUquadricObj* quadric = gluNewQuadric();
    if (quadric == NULL) return;

    drawLeftLeg(quadric);
    drawRightLeg(quadric);
    gluDeleteQuadric(quadric);
}

static const float characterScale = 0.75f;
static const float bodyScaleX = 0.72f;
static const float bodyScaleY = 0.65f;
static const float bodyScaleZ = 0.76f;

void drawCharacter()
{
    const float idleTime = getAnimationTime();
    pushModel();
        glTranslatef(0, getJumpHeight(), 0);
        scaleModel(characterScale, characterScale, characterScale);
        const JumpPose& jump = getJumpPose();
        // 用髋到膝、膝到踝的原始向量抵消屈膝产生的脚底位移。
        const float rad = 0.01745329252f;
        auto compensate = [](float y, float z, float angle) {
            glTranslatef(0, bodyScaleY * (y*(1-cosf(angle)) + z*sinf(angle)),
                            bodyScaleZ * (z*(1-cosf(angle)) - y*sinf(angle)));
        };
        compensate(-0.54f, 0.04f, -jump.thigh * rad);
        compensate(-0.66f, 0.06f, (jump.knee - jump.thigh) * rad);
        pushModel();
        const float hipY = -0.80f + bodyScaleY * 0.62f;
        glTranslatef(0, hipY, 0);
        rotateModel(jump.lean + getBowLean(), 1, 0, 0);
        glTranslatef(0, -hipY, 0);
        drawBody();
        drawArmsWithEquipment(holdSword, holdSpear);

        pushModel();
            glTranslatef(0.0f, 0.48f, 0.0f);
            rotateModel(headLeftRight + 8.0f * sinf(idleTime * 1.7f), 0.0f, 1.0f, 0.0f);
            rotateModel(headUpDown + getBowHeadTilt() + (isBowing() ? 0.0f : 5.0f * sinf(idleTime * 2.0f)), 1.0f, 0.0f, 0.0f);
            glTranslatef(0.0f, 0.40f, 0.0f);
            drawHead();
        popModel();
        popModel();

        pushModel();
            glTranslatef(0.0f, -0.80f, 0.0f);
            scaleModel(bodyScaleX, bodyScaleY, bodyScaleZ);
            drawLegs();
        popModel();

    popModel();
}
