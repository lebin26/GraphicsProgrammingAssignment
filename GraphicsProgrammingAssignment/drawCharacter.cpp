#include "main.hpp"
#include "textureManager.hpp"

bool swordsOrbit = false;
static ManagedTextureSlot swordTexture = TEXTURE_SWORD_1;
static bool redOutfit = false;
static const float characterScale = 0.75f;
static const float bodyScaleX = 0.72f;
static const float bodyScaleY = 0.65f;
static const float bodyScaleZ = 0.76f;
static const float textureCoordinateCenter = 0.5f;
static const float characterTextureHeight = 1.4f;
static const float swordShoulderTextureHeight = 0.8f;
const float skinR = 0.96f, skinG = 0.86f, skinB = 0.74f;

const float hairBaseR = 0.52f, hairBaseG = 0.32f, hairBaseB = 0.18f;

const float earInnerR = 0.94f, earInnerG = 0.82f, earInnerB = 0.70f;
const float earOuterR = 0.52f, earOuterG = 0.32f, earOuterB = 0.18f;

const float bandR = 0.15f, bandG = 0.55f, bandB = 0.55f;

const float eyeScleraR = 1.00f, eyeScleraG = 1.00f, eyeScleraB = 1.00f;
const float eyeIrisR = 0.46f, eyeIrisG = 0.24f, eyeIrisB = 0.10f;
const float eyePupilR = 0.08f, eyePupilG = 0.04f, eyePupilB = 0.04f;
const float eyeLashR = 0.12f, eyeLashG = 0.08f, eyeLashB = 0.06f;
const float browR = 0.34f, browG = 0.18f, browB = 0.08f;
const float noseR = 0.20f, noseG = 0.10f, noseB = 0.08f;
const float mouthR = 0.35f, mouthG = 0.12f, mouthB = 0.10f;
const float whiskerR = 0.60f, whiskerG = 0.38f, whiskerB = 0.22f;

const float bodySkinR = 0.96f, bodySkinG = 0.86f, bodySkinB = 0.74f;

const float innerWhiteR = 0.94f, innerWhiteG = 0.95f, innerWhiteB = 0.97f;

const float robeTealR = 0.18f, robeTealG = 0.54f, robeTealB = 0.52f;

const float redTrimR = 0.78f, redTrimG = 0.20f, redTrimB = 0.18f;

const float leatherR = 0.36f, leatherG = 0.20f, leatherB = 0.12f;
const float goldR = 0.88f, goldG = 0.72f, goldB = 0.28f;

const float tabardTealR = 0.14f, tabardTealG = 0.48f, tabardTealB = 0.46f;
const float tabardBorderR = 0.78f, tabardBorderG = 0.22f, tabardBorderB = 0.18f;

const float tailOrangeR = 0.88f, tailOrangeG = 0.46f, tailOrangeB = 0.16f;
const float tailWhiteR = 0.95f, tailWhiteG = 0.92f, tailWhiteB = 0.88f;


void toggleClothingSet()
{
	redOutfit = !redOutfit;
}

ManagedTextureSlot outfitTexture()
{
	if (redOutfit) return TEXTURE_CLOTH_RED_OUTFIT;
	return TEXTURE_CLOTH_BLUE_OUTFIT;
}

ManagedTextureSlot limbTexture()
{
	if (redOutfit) return TEXTURE_CLOTH_RED_ARMS_LEGS;
	return TEXTURE_CLOTH_BLUE_ARMS_LEGS;
}

bool beginClothTexture(ManagedTextureSlot texture)
{
	if (isModelLightingEnabled()) {
		unbindTexture();
		return false;
	}
	if (!bindTexture(texture)) return false;
	return true;
}


static void setFaceNormal(float x1, float y1, float z1,
    float x2, float y2, float z2,
    float x3, float y3, float z3)
{
    const float firstX = x2 - x1, firstY = y2 - y1, firstZ = z2 - z1;
    const float secondX = x3 - x1, secondY = y3 - y1, secondZ = z3 - z1;
    glNormal3f(firstY * secondZ - firstZ * secondY,
        firstZ * secondX - firstX * secondZ,
        firstX * secondY - firstY * secondX);
}
void drawTri(float x1, float y1, float z1,
	float x2, float y2, float z2,
	float x3, float y3, float z3,
	float r, float g, float b)
{
	setFaceNormal(x1, y1, z1, x2, y2, z2, x3, y3, z3);
	if (glIsEnabled(GL_TEXTURE_2D)) {
		surfaceColor(1.0f, 1.0f, 1.0f);
	}
	else {
		surfaceColor(r, g, b);
	}
	glBegin(GL_TRIANGLES);
	glTexCoord2f(x1 + textureCoordinateCenter, y1 / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(x1, y1, z1);
	glTexCoord2f(x2 + textureCoordinateCenter, y2 / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(x2, y2, z2);
	glTexCoord2f(x3 + textureCoordinateCenter, y3 / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(x3, y3, z3);
	glEnd();
}


void cycleSwordTexture()
{
	if (isHoldingSpear) {
		cycleSpearTexture();
		return;
	}
	if (swordTexture == TEXTURE_SWORD_4) {
		swordTexture = TEXTURE_SWORD_1;
	}
	else {
		swordTexture = static_cast<ManagedTextureSlot>(swordTexture + 1);
	}
}

static void setSwordColor(float red, float green, float blue)
{
	if (swordsOrbit) {
		surfaceColor(0.58f, 0.91f, 0.94f);
	}
	else {
		surfaceColor(red, green, blue);
	}
}
static void drawBlade(bool useBladeTexture)
{
	unbindTexture();
	float red = 0.78f, green = 0.80f, blue = 0.84f;
	if (swordsOrbit) {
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
	surfaceColor(red, green, blue);

	// Tip
	glBegin(GL_TRIANGLES);
	setFaceNormal(0.0f, tipY, bladeTipZ, -bladeWidth, shoulderY, bladeEdgeZ,
		0.0f, shoulderY, bladeRidgeZ);
	glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, tipY, bladeTipZ);
	glTexCoord2f(0.0f, swordShoulderTextureHeight); glVertex3f(-bladeWidth, shoulderY, bladeEdgeZ);
	glTexCoord2f(0.5f, swordShoulderTextureHeight); glVertex3f(0.0f, shoulderY, bladeRidgeZ);

	setFaceNormal(0.0f, tipY, bladeTipZ, 0.0f, shoulderY, bladeRidgeZ,
		bladeWidth, shoulderY, bladeEdgeZ);
	glTexCoord2f(0.5f, 1.0f); glVertex3f(0.0f, tipY, bladeTipZ);
	glTexCoord2f(0.5f, swordShoulderTextureHeight); glVertex3f(0.0f, shoulderY, bladeRidgeZ);
	glTexCoord2f(1.0f, swordShoulderTextureHeight); glVertex3f(bladeWidth, shoulderY, bladeEdgeZ);
	glEnd();

	// Main blade panels
	glBegin(GL_QUADS);
	setFaceNormal(-bladeWidth, baseY, bladeEdgeZ, 0.0f, baseY, bladeRidgeZ,
		0.0f, shoulderY, bladeRidgeZ);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(-bladeWidth, baseY, bladeEdgeZ);
	glTexCoord2f(0.5f, 0.0f); glVertex3f(0.0f, baseY, bladeRidgeZ);
	glTexCoord2f(0.5f, swordShoulderTextureHeight); glVertex3f(0.0f, shoulderY, bladeRidgeZ);
	glTexCoord2f(0.0f, swordShoulderTextureHeight); glVertex3f(-bladeWidth, shoulderY, bladeEdgeZ);

	setFaceNormal(0.0f, baseY, bladeRidgeZ, bladeWidth, baseY, bladeEdgeZ,
		bladeWidth, shoulderY, bladeEdgeZ);
	glTexCoord2f(0.5f, 0.0f); glVertex3f(0.0f, baseY, bladeRidgeZ);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(bladeWidth, baseY, bladeEdgeZ);
	glTexCoord2f(1.0f, swordShoulderTextureHeight); glVertex3f(bladeWidth, shoulderY, bladeEdgeZ);
	glTexCoord2f(0.5f, swordShoulderTextureHeight); glVertex3f(0.0f, shoulderY, bladeRidgeZ);
	glEnd();
	unbindTexture();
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
	setFaceNormal(0.0f, 3.45f, tipZ, -bladeWidth, 2.70f, frontZ, -bladeWidth, 2.70f, backZ);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f, 3.45f, tipZ); glVertex3f(-bladeWidth, 2.70f, frontZ); glVertex3f(-bladeWidth, 2.70f, backZ);
	glEnd();
	setFaceNormal(0.0f, 3.45f, tipZ, bladeWidth, 2.70f, backZ, bladeWidth, 2.70f, frontZ);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f, 3.45f, tipZ); glVertex3f(bladeWidth, 2.70f, backZ); glVertex3f(bladeWidth, 2.70f, frontZ);
	glEnd();

	// Side edges
	setFaceNormal(-bladeWidth, 2.70f, frontZ, -bladeWidth, -1.00f, frontZ, -bladeWidth, -1.00f, backZ);
	glBegin(GL_QUADS);
	glVertex3f(-bladeWidth, 2.70f, frontZ); glVertex3f(-bladeWidth, -1.00f, frontZ);
	glVertex3f(-bladeWidth, -1.00f, backZ); glVertex3f(-bladeWidth, 2.70f, backZ);
	glEnd();
	setFaceNormal(bladeWidth, 2.70f, frontZ, bladeWidth, 2.70f, backZ, bladeWidth, -1.00f, backZ);
	glBegin(GL_QUADS);
	glVertex3f(bladeWidth, 2.70f, frontZ); glVertex3f(bladeWidth, 2.70f, backZ);
	glVertex3f(bladeWidth, -1.00f, backZ); glVertex3f(bladeWidth, -1.00f, frontZ);
	glEnd();

	// Bottom edge
	setFaceNormal(-bladeWidth, -1.00f, frontZ, 0.0f, -1.00f, frontRidgeZ, 0.0f, -1.00f, backRidgeZ);
	glBegin(GL_QUADS);
	glVertex3f(-bladeWidth, -1.00f, frontZ); glVertex3f(0.0f, -1.00f, frontRidgeZ);
	glVertex3f(0.0f, -1.00f, backRidgeZ); glVertex3f(-bladeWidth, -1.00f, backZ);
	glEnd();
	setFaceNormal(0.0f, -1.00f, frontRidgeZ, bladeWidth, -1.00f, frontZ, bladeWidth, -1.00f, backZ);
	glBegin(GL_QUADS);
	glVertex3f(0.0f, -1.00f, frontRidgeZ); glVertex3f(bladeWidth, -1.00f, frontZ);
	glVertex3f(bladeWidth, -1.00f, backZ); glVertex3f(0.0f, -1.00f, backRidgeZ);
	glEnd();
}

static void drawGuardWing(float side)
{
	glPushMatrix();
	if (side < 0.0f) glScalef(-1.0f, 1.0f, 1.0f);

	// Left upper wing.
	setFaceNormal(-0.18f, -1.0f, 0.07f, -0.35f, -1.0f, 0.07f, -0.35f, -1.08f, 0.08f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f, -1.0f, 0.07f); glVertex3f(-0.35f, -1.0f, 0.07f); glVertex3f(-0.35f, -1.08f, 0.08f);
	glEnd();
	setFaceNormal(-0.35f, -1.0f, 0.07f, -0.50f, -0.92f, 0.05f, -0.35f, -1.08f, 0.08f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f, -1.0f, 0.07f); glVertex3f(-0.50f, -0.92f, 0.05f); glVertex3f(-0.35f, -1.08f, 0.08f);
	glEnd();

	// Left lower wing.
	setFaceNormal(-0.35f, -1.08f, 0.08f, -0.50f, -0.92f, 0.05f, -0.50f, -1.05f, 0.05f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f, -1.08f, 0.08f); glVertex3f(-0.50f, -0.92f, 0.05f); glVertex3f(-0.50f, -1.05f, 0.05f);
	glEnd();
	setFaceNormal(-0.35f, -1.08f, 0.08f, -0.50f, -1.05f, 0.05f, -0.32f, -1.22f, 0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f, -1.08f, 0.08f); glVertex3f(-0.50f, -1.05f, 0.05f); glVertex3f(-0.32f, -1.22f, 0.06f);
	glEnd();
	setFaceNormal(-0.18f, -1.0f, 0.07f, -0.35f, -1.08f, 0.08f, -0.32f, -1.22f, 0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f, -1.0f, 0.07f); glVertex3f(-0.35f, -1.08f, 0.08f); glVertex3f(-0.32f, -1.22f, 0.06f);
	glEnd();
	setFaceNormal(-0.18f, -1.0f, 0.07f, -0.32f, -1.22f, 0.06f, -0.18f, -1.22f, 0.07f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f, -1.0f, 0.07f); glVertex3f(-0.32f, -1.22f, 0.06f); glVertex3f(-0.18f, -1.22f, 0.07f);
	glEnd();
	glPopMatrix();
}

void drawGuard() {
	setSwordColor(0.50f, 0.52f, 0.56f);
	// Center guard.
	setFaceNormal(-0.18f, -1.0f, 0.09f, 0.18f, -1.0f, 0.09f, 0.18f, -1.22f, 0.09f);
	glBegin(GL_QUADS);
	glVertex3f(-0.18f, -1.0f, 0.09f); glVertex3f(0.18f, -1.0f, 0.09f);
	glVertex3f(0.18f, -1.22f, 0.09f); glVertex3f(-0.18f, -1.22f, 0.09f);
	glEnd();

	for (float side = 1.0f; side >= -1.0f; side -= 2.0f) {
		drawGuardWing(side);
	}
}

void drawHandleDecoration()
{
	setSwordColor(0.70f, 0.72f, 0.76f);
	const float vShapeTop1 = -1.22f;
	const float vShapeTop2 = -1.445f;
	const float vShapeTop3 = -1.67f;
	const float vShapeTop4 = -1.895f;
	const float vShapeHeight = 0.225f;

	setFaceNormal(-0.11f, vShapeTop1, 0.065f, 0.0f, vShapeTop1 - vShapeHeight, 0.075f, -0.11f, vShapeTop1 - vShapeHeight, 0.065f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f, vShapeTop1, 0.065f); glVertex3f(0.0f, vShapeTop1 - vShapeHeight, 0.075f); glVertex3f(-0.11f, vShapeTop1 - vShapeHeight, 0.065f);
	glEnd();
	setFaceNormal(0.11f, vShapeTop1, 0.065f, 0.11f, vShapeTop1 - vShapeHeight, 0.065f, 0.0f, vShapeTop1 - vShapeHeight, 0.075f);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f, vShapeTop1, 0.065f); glVertex3f(0.11f, vShapeTop1 - vShapeHeight, 0.065f); glVertex3f(0.0f, vShapeTop1 - vShapeHeight, 0.075f);
	glEnd();
	setFaceNormal(-0.11f, vShapeTop2, 0.065f, 0.0f, vShapeTop2 - vShapeHeight, 0.075f, -0.11f, vShapeTop2 - vShapeHeight, 0.065f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f, vShapeTop2, 0.065f); glVertex3f(0.0f, vShapeTop2 - vShapeHeight, 0.075f); glVertex3f(-0.11f, vShapeTop2 - vShapeHeight, 0.065f);
	glEnd();
	setFaceNormal(0.11f, vShapeTop2, 0.065f, 0.11f, vShapeTop2 - vShapeHeight, 0.065f, 0.0f, vShapeTop2 - vShapeHeight, 0.075f);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f, vShapeTop2, 0.065f); glVertex3f(0.11f, vShapeTop2 - vShapeHeight, 0.065f); glVertex3f(0.0f, vShapeTop2 - vShapeHeight, 0.075f);
	glEnd();
	setFaceNormal(-0.11f, vShapeTop3, 0.065f, 0.0f, vShapeTop3 - vShapeHeight, 0.075f, -0.11f, vShapeTop3 - vShapeHeight, 0.065f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f, vShapeTop3, 0.065f); glVertex3f(0.0f, vShapeTop3 - vShapeHeight, 0.075f); glVertex3f(-0.11f, vShapeTop3 - vShapeHeight, 0.065f);
	glEnd();
	setFaceNormal(0.11f, vShapeTop3, 0.065f, 0.11f, vShapeTop3 - vShapeHeight, 0.065f, 0.0f, vShapeTop3 - vShapeHeight, 0.075f);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f, vShapeTop3, 0.065f); glVertex3f(0.11f, vShapeTop3 - vShapeHeight, 0.065f); glVertex3f(0.0f, vShapeTop3 - vShapeHeight, 0.075f);
	glEnd();
	setFaceNormal(-0.11f, vShapeTop4, 0.065f, 0.0f, vShapeTop4 - vShapeHeight, 0.075f, -0.11f, vShapeTop4 - vShapeHeight, 0.065f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f, vShapeTop4, 0.065f); glVertex3f(0.0f, vShapeTop4 - vShapeHeight, 0.075f); glVertex3f(-0.11f, vShapeTop4 - vShapeHeight, 0.065f);
	glEnd();
	setFaceNormal(0.11f, vShapeTop4, 0.065f, 0.11f, vShapeTop4 - vShapeHeight, 0.065f, 0.0f, vShapeTop4 - vShapeHeight, 0.075f);
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f, vShapeTop4, 0.065f); glVertex3f(0.11f, vShapeTop4 - vShapeHeight, 0.065f); glVertex3f(0.0f, vShapeTop4 - vShapeHeight, 0.075f);
	glEnd();
}
static void drawGuardWingSides(float side)
{
	glPushMatrix();
	if (side < 0.0f) glScalef(-1.0f, 1.0f, 1.0f);

	// Left wing sides
	setFaceNormal(-0.35f, -1.0f, 0.06f, -0.50f, -0.92f, 0.06f, -0.50f, -0.92f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f, -1.0f, 0.06f); glVertex3f(-0.50f, -0.92f, 0.06f); glVertex3f(-0.50f, -0.92f, -0.06f);
	glEnd();
	setFaceNormal(-0.35f, -1.0f, 0.06f, -0.50f, -0.92f, -0.06f, -0.35f, -1.0f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f, -1.0f, 0.06f); glVertex3f(-0.50f, -0.92f, -0.06f); glVertex3f(-0.35f, -1.0f, -0.06f);
	glEnd();
	setFaceNormal(-0.50f, -0.92f, 0.06f, -0.50f, -1.05f, 0.06f, -0.50f, -1.05f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f, -0.92f, 0.06f); glVertex3f(-0.50f, -1.05f, 0.06f); glVertex3f(-0.50f, -1.05f, -0.06f);
	glEnd();
	setFaceNormal(-0.50f, -0.92f, 0.06f, -0.50f, -1.05f, -0.06f, -0.50f, -0.92f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f, -0.92f, 0.06f); glVertex3f(-0.50f, -1.05f, -0.06f); glVertex3f(-0.50f, -0.92f, -0.06f);
	glEnd();
	setFaceNormal(-0.50f, -1.05f, 0.06f, -0.32f, -1.22f, 0.06f, -0.32f, -1.22f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f, -1.05f, 0.06f); glVertex3f(-0.32f, -1.22f, 0.06f); glVertex3f(-0.32f, -1.22f, -0.06f);
	glEnd();
	setFaceNormal(-0.50f, -1.05f, 0.06f, -0.32f, -1.22f, -0.06f, -0.50f, -1.05f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f, -1.05f, 0.06f); glVertex3f(-0.32f, -1.22f, -0.06f); glVertex3f(-0.50f, -1.05f, -0.06f);
	glEnd();

	// Left wing bottom
	setFaceNormal(-0.32f, -1.22f, 0.06f, -0.18f, -1.22f, 0.06f, -0.18f, -1.22f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.32f, -1.22f, 0.06f); glVertex3f(-0.18f, -1.22f, 0.06f); glVertex3f(-0.18f, -1.22f, -0.06f);
	glEnd();
	setFaceNormal(-0.32f, -1.22f, 0.06f, -0.18f, -1.22f, -0.06f, -0.32f, -1.22f, -0.06f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.32f, -1.22f, 0.06f); glVertex3f(-0.18f, -1.22f, -0.06f); glVertex3f(-0.32f, -1.22f, -0.06f);
	glEnd();

	glPopMatrix();
}

void drawGuardSides() {
	setSwordColor(0.35f, 0.38f, 0.42f);

	for (float side = 1.0f; side >= -1.0f; side -= 2.0f) {
		drawGuardWingSides(side);
	}

	// Guard center sides
	setFaceNormal(-0.18f, -1.0f, 0.09f, 0.18f, -1.0f, 0.09f, 0.18f, -1.0f, -0.09f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f, -1.0f, 0.09f); glVertex3f(0.18f, -1.0f, 0.09f); glVertex3f(0.18f, -1.0f, -0.09f);
	glEnd();
	setFaceNormal(-0.18f, -1.0f, 0.09f, 0.18f, -1.0f, -0.09f, -0.18f, -1.0f, -0.09f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f, -1.0f, 0.09f); glVertex3f(0.18f, -1.0f, -0.09f); glVertex3f(-0.18f, -1.0f, -0.09f);
	glEnd();
	setFaceNormal(-0.18f, -1.22f, -0.09f, 0.18f, -1.22f, -0.09f, 0.18f, -1.22f, 0.09f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f, -1.22f, -0.09f); glVertex3f(0.18f, -1.22f, -0.09f); glVertex3f(0.18f, -1.22f, 0.09f);
	glEnd();
	setFaceNormal(-0.18f, -1.22f, -0.09f, 0.18f, -1.22f, 0.09f, -0.18f, -1.22f, 0.09f);
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f, -1.22f, -0.09f); glVertex3f(0.18f, -1.22f, 0.09f); glVertex3f(-0.18f, -1.22f, 0.09f);
	glEnd();

	// Wing edge lines
	glLineWidth(1.8f);
	for (float side = 1.0f; side >= -1.0f; side -= 2.0f) {
		glBegin(GL_LINES);
		glVertex3f(side * 0.50f, -0.92f, 0.06f);
		glVertex3f(side * 0.50f, -0.92f, -0.06f);
		glVertex3f(side * 0.50f, -1.05f, 0.06f);
		glVertex3f(side * 0.50f, -1.05f, -0.06f);
		glEnd();
	}

}

void drawHandle() {
	GLUquadricObj* quadric = gluNewQuadric();
	// Handle core
	glPushMatrix();
	glTranslatef(0.0f, -1.22f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	setSwordColor(0.24f, 0.24f, 0.26f);
	gluCylinder(quadric, 0.08, 0.075, 0.90, 32, 1);
	glPopMatrix();

	// Pommel collar
	glPushMatrix();
	glTranslatef(0.0f, -2.12f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	setSwordColor(0.50f, 0.54f, 0.60f);
	gluCylinder(quadric, 0.075, 0.12, 0.08, 32, 1);
	glPopMatrix();

	// Pommel
	glPushMatrix();
	setSwordColor(0.55f, 0.58f, 0.65f);
	glTranslatef(0.0f, -2.36f, 0.0f);
	glScalef(1.0f, 1.0f, 0.75f);
	gluSphere(quadric, 0.20, 32, 24);
	glPopMatrix();

	// bottom ring
	glPushMatrix();
	glTranslatef(0.0f, -2.52f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	setSwordColor(0.35f, 0.38f, 0.44f);
	gluCylinder(quadric, 0.08, 0.05, 0.08, 32, 1);

	// End cap
	glTranslatef(0.0f, 0.0f, 0.08f);
	gluDisk(quadric, 0.0, 0.05, 32, 1);

	glPopMatrix();
	gluDeleteQuadric(quadric);
}

void drawSwordOutline()
{
	GLUquadricObj* circleLine = gluNewQuadric();
	glPushMatrix();
	glTranslatef(0.0f, -0.05f, 0.0f);
	glScalef(0.24f, 0.24f, 0.24f);
	surfaceColor(0.08f, 0.08f, 0.08f);
	glLineWidth(1.2f);

	glBegin(GL_LINE_STRIP);
	glVertex3f(0.0f, 3.45f, 0.0f);
	glVertex3f(0.35f, 2.70f, 0.06f);
	glVertex3f(0.35f, -1.0f, 0.06f);
	glVertex3f(-0.35f, -1.0f, 0.06f);
	glVertex3f(-0.35f, 2.70f, 0.06f);
	glVertex3f(0.0f, 3.45f, 0.0f);
	glEnd();

	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.18f, -1.0f, 0.10f);
	glVertex3f(-0.50f, -0.92f, 0.06f);
	glVertex3f(-0.50f, -1.05f, 0.06f);
	glVertex3f(-0.32f, -1.22f, 0.06f);
	glVertex3f(0.32f, -1.22f, 0.06f);
	glVertex3f(0.50f, -1.05f, 0.06f);
	glVertex3f(0.50f, -0.92f, 0.06f);
	glVertex3f(0.18f, -1.0f, 0.10f);
	glVertex3f(-0.18f, -1.0f, 0.10f);
	glEnd();

	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.11f, -1.22f, 0.07f);
	glVertex3f(-0.11f, -2.12f, 0.07f);
	glVertex3f(0.11f, -2.12f, 0.07f);
	glVertex3f(0.11f, -1.22f, 0.07f);
	glVertex3f(-0.11f, -1.22f, 0.07f);
	glEnd();

	glPushMatrix();
	glTranslatef(0.0f, -2.52f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	gluQuadricDrawStyle(circleLine, GLU_LINE);
	gluCylinder(circleLine, 0.08f, 0.05f, 0.08f, 24, 1);
	gluDisk(circleLine, 0.0f, 0.05f, 24, 1);
	glPopMatrix();
	glPopMatrix();
	gluDeleteQuadric(circleLine);
}

void drawSword(bool useBladeTexture)
{
	const float guardZScale = 0.16f / 0.09f;
	glPushMatrix();
	glTranslatef(0.0f, -0.05f, 0.0f);
	glScalef(0.24f, 0.24f, 0.24f);

	// Front side
	drawBlade(useBladeTexture);
	glPushMatrix();
	glScalef(1.0f, 1.0f, guardZScale);
	drawGuard();
	glPopMatrix();
	drawHandleDecoration();

	// Back
	glPushMatrix();
	glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
	drawBlade(useBladeTexture);
	glPushMatrix();
	glScalef(1.0f, 1.0f, guardZScale);
	drawGuard();
	glPopMatrix();
	drawHandleDecoration();
	glPopMatrix();

	drawBladeSides();
	glPushMatrix();
	glScalef(1.0f, 1.0f, guardZScale);
	drawGuardSides();
	glPopMatrix();
	drawHandle();
	glPopMatrix();
	if (!swordsOrbit) drawSwordOutline();
}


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

void drawHead()
{
	GLUquadricObj* quadric = gluNewQuadric();
	if (quadric == NULL) {
		return;
	}

	glPushMatrix();
	glTranslatef(0.0f, -0.25f, 0.0f);
	glScalef(0.55f, 0.55f, 0.55f);

	// Hair
	glPushMatrix();
	glTranslatef(0.0f, 0.20f, -0.02f);
	glScalef(0.44f, 0.48f, 0.44f);
	surfaceColor(hairBaseR, hairBaseG, hairBaseB);
	gluSphere(quadric, 1.0, 20, 16);
	glPopMatrix();

	// Face
	glPushMatrix();
	glTranslatef(0.0f, 0.14f, 0.08f);
	glScalef(0.40f, 0.44f, 0.40f);
	surfaceColor(skinR, skinG, skinB);
	gluSphere(quadric, 1.0, 24, 18);
	glPopMatrix();

	// Chin
	glPushMatrix();
	glTranslatef(0.0f, 0.02f, 0.16f);
	glRotatef(98.0f, 1.0f, 0.0f, 0.0f);
	surfaceColor(skinR, skinG, skinB);
	gluCylinder(quadric, 0.26, 0.08, 0.22, 20, 4);
	glPopMatrix();

	// Chin tip
	glPushMatrix();
	glTranslatef(0.0f, -0.19f, 0.19f);
	glScalef(0.09f, 0.07f, 0.09f);
	surfaceColor(skinR * 0.98f, skinG * 0.98f, skinB * 0.98f);
	gluSphere(quadric, 1.0, 14, 10);
	glPopMatrix();

	// Neck
	glPushMatrix();
	glTranslatef(0.0f, -0.05f, 0.02f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	surfaceColor(skinR, skinG, skinB);
	gluCylinder(quadric, 0.18, 0.20, 0.26, 18, 2);
	glPopMatrix();

	for (float sign = 1.0f; sign >= -1.0f; sign -= 2.0f) {

		// Brow
		float browInnerX = 0.06f * sign, browInnerY = 0.25f, browInnerZ = 0.485f;
		float browPeakX = 0.14f * sign, browPeakY = 0.27f, browPeakZ = 0.475f;
		float browOuterX = 0.22f * sign, browOuterY = 0.23f, browOuterZ = 0.450f;
		float browThickness = 0.024f;

		drawTri(browInnerX, browInnerY, browInnerZ,
		browPeakX, browPeakY + browThickness, browPeakZ,
		browPeakX, browPeakY, browPeakZ,
		browR, browG, browB);
		drawTri(browInnerX, browInnerY, browInnerZ,
		browInnerX, browInnerY + browThickness * 0.8f, browInnerZ,
		browPeakX, browPeakY + browThickness, browPeakZ,
		browR, browG, browB);
		drawTri(browPeakX, browPeakY, browPeakZ,
		browPeakX, browPeakY + browThickness, browPeakZ,
		browOuterX, browOuterY, browOuterZ,
		browR, browG, browB);

		// Eye
		float eyeInnerX = 0.06f * sign, eyeInnerY = 0.16f, eyeInnerZ = 0.490f;
		float eyeTopX = 0.14f * sign, eyeTopY = 0.22f, eyeTopZ = 0.485f;
		float eyeOuterX = 0.22f * sign, eyeOuterY = 0.18f, eyeOuterZ = 0.460f;
		float eyeBottomX = 0.14f * sign, eyeBottomY = 0.12f, eyeBottomZ = 0.490f;

		drawTri(eyeInnerX, eyeInnerY, eyeInnerZ,
		eyeTopX, eyeTopY, eyeTopZ,
		eyeBottomX, eyeBottomY, eyeBottomZ,
		eyeScleraR, eyeScleraG, eyeScleraB);
		drawTri(eyeTopX, eyeTopY, eyeTopZ,
		eyeOuterX, eyeOuterY, eyeOuterZ,
		eyeBottomX, eyeBottomY, eyeBottomZ,
		eyeScleraR, eyeScleraG, eyeScleraB);

		// Iris
		float irisInnerX = 0.10f * sign, irisInnerY = 0.165f, irisInnerZ = 0.494f;
		float irisTopX = 0.14f * sign, irisTopY = 0.215f, irisTopZ = 0.492f;
		float irisOuterX = 0.18f * sign, irisOuterY = 0.170f, irisOuterZ = 0.480f;
		float irisBottomX = 0.14f * sign, irisBottomY = 0.125f, irisBottomZ = 0.494f;

		drawTri(irisInnerX, irisInnerY, irisInnerZ,
		irisTopX, irisTopY, irisTopZ,
		irisBottomX, irisBottomY, irisBottomZ,
		eyeIrisR, eyeIrisG, eyeIrisB);
		drawTri(irisTopX, irisTopY, irisTopZ,
		irisOuterX, irisOuterY, irisOuterZ,
		irisBottomX, irisBottomY, irisBottomZ,
		eyeIrisR, eyeIrisG, eyeIrisB);

		// Pupil
		float pupilInnerX = 0.12f * sign, pupilInnerY = 0.17f, pupilInnerZ = 0.497f;
		float pupilTopX = 0.14f * sign, pupilTopY = 0.19f, pupilTopZ = 0.496f;
		float pupilOuterX = 0.16f * sign, pupilOuterY = 0.17f, pupilOuterZ = 0.488f;
		float pupilBottomX = 0.14f * sign, pupilBottomY = 0.15f, pupilBottomZ = 0.497f;

		drawTri(pupilInnerX, pupilInnerY, pupilInnerZ,
		pupilTopX, pupilTopY, pupilTopZ,
		pupilBottomX, pupilBottomY, pupilBottomZ,
		eyePupilR, eyePupilG, eyePupilB);
		drawTri(pupilTopX, pupilTopY, pupilTopZ,
		pupilOuterX, pupilOuterY, pupilOuterZ,
		pupilBottomX, pupilBottomY, pupilBottomZ,
		eyePupilR, eyePupilG, eyePupilB);

		// Highlight
		float highlightX = 0.13f * sign, highlightY = 0.195f, highlightZ = 0.499f;
		drawTri(highlightX, highlightY, highlightZ,
		highlightX + 0.02f * sign, highlightY, highlightZ,
		highlightX, highlightY + 0.02f, highlightZ,
		1.0f, 1.0f, 1.0f);

		// Eyelash
		float eyelashHeight = 0.025f;
		drawTri(eyeInnerX, eyeInnerY, eyeInnerZ,
		eyeTopX, eyeTopY + eyelashHeight, eyeTopZ,
		eyeTopX, eyeTopY, eyeTopZ,
		eyeLashR, eyeLashG, eyeLashB);
		drawTri(eyeInnerX, eyeInnerY, eyeInnerZ,
		eyeInnerX, eyeInnerY + eyelashHeight * 0.7f, eyeInnerZ,
		eyeTopX, eyeTopY + eyelashHeight, eyeTopZ,
		eyeLashR, eyeLashG, eyeLashB);
		drawTri(eyeTopX, eyeTopY, eyeTopZ,
		eyeTopX, eyeTopY + eyelashHeight, eyeTopZ,
		eyeOuterX + 0.02f * sign, eyeOuterY + eyelashHeight * 0.8f, eyeOuterZ,
		eyeLashR, eyeLashG, eyeLashB);
		drawTri(eyeTopX, eyeTopY, eyeTopZ,
		eyeOuterX + 0.02f * sign, eyeOuterY + eyelashHeight * 0.8f, eyeOuterZ,
		eyeOuterX, eyeOuterY, eyeOuterZ,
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

	// Nose
	drawTri(0.00f, 0.22f, 0.490f, -0.04f, 0.12f, 0.495f, 0.00f, 0.10f, 0.525f, skinR * 0.99f, skinG * 0.99f, skinB * 0.99f);
	drawTri(0.00f, 0.22f, 0.490f, 0.00f, 0.10f, 0.525f, 0.04f, 0.12f, 0.495f, skinR * 0.99f, skinG * 0.99f, skinB * 0.99f);

	drawTri(0.00f, 0.10f, 0.528f,
		-0.035f, 0.078f, 0.518f,
		0.035f, 0.078f, 0.518f,
		noseR, noseG, noseB);
	drawTri(0.00f, 0.070f, 0.515f,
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

	// Hairline
	drawTri(0.00f, 0.62f, 0.28f, -0.18f, 0.54f, 0.34f, 0.00f, 0.50f, 0.42f, hairBaseR, hairBaseG, hairBaseB);
	drawTri(0.00f, 0.62f, 0.28f, 0.00f, 0.50f, 0.42f, 0.18f, 0.54f, 0.34f, hairBaseR, hairBaseG, hairBaseB);

	// Left bang
	drawHairLock(0.00f, 0.50f, 0.42f,
		-0.12f, 0.46f, 0.40f,
		-0.05f, 0.29f, 0.47f,
		-0.08f, 0.38f, 0.49f,
		hairBaseR, hairBaseG, hairBaseB);

	// Right bang
	drawHairLock(0.12f, 0.46f, 0.40f,
		0.00f, 0.50f, 0.42f,
		0.05f, 0.30f, 0.47f,
		0.08f, 0.39f, 0.49f,
		hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);

	drawHairLock(-0.12f, 0.46f, 0.40f,
		-0.24f, 0.42f, 0.34f,
		-0.19f, 0.24f, 0.43f,
		-0.22f, 0.34f, 0.46f,
		hairBaseR, hairBaseG, hairBaseB);

	drawHairLock(0.24f, 0.42f, 0.34f,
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
	drawHairLock(0.34f, 0.30f, 0.26f,
		0.24f, 0.42f, 0.34f,
		0.38f, 0.08f, 0.33f,
		0.36f, 0.20f, 0.36f,
		hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);

	drawHairLock(0.30f, 0.12f, 0.22f,
		0.34f, 0.30f, 0.26f,
		0.44f, 0.00f, 0.28f,
		0.38f, 0.08f, 0.31f,
		hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);

	for (float sign = 1.0f; sign >= -1.0f; sign -= 2.0f) {
		float earOuterTipX = 0.55f * sign, earOuterTipY = 1.12f, earOuterTipZ = -0.04f;
		float earOuterBottomX = 0.48f * sign, earOuterBottomY = 0.44f, earOuterBottomZ = -0.02f;
		float earInnerBottomX = 0.16f * sign, earInnerBottomY = 0.62f, earInnerBottomZ = 0.02f;
		float earInnerFrontX = 0.26f * sign, earInnerFrontY = 0.48f, earInnerFrontZ = 0.12f;
		float earOuterMiddleX = 0.62f * sign, earOuterMiddleY = 0.76f, earOuterMiddleZ = -0.01f;
		float earInnerMiddleX = 0.34f * sign, earInnerMiddleY = 0.78f, earInnerMiddleZ = 0.08f;
		float earBackMiddleX = 0.38f * sign, earBackMiddleY = 0.75f, earBackMiddleZ = -0.16f;

		// Inside
		drawTri(earInnerFrontX, earInnerFrontY, earInnerFrontZ, earInnerBottomX, earInnerBottomY, earInnerBottomZ, earInnerMiddleX, earInnerMiddleY, earInnerMiddleZ, earInnerR * 0.95f, earInnerG * 0.95f, earInnerB * 0.95f);
		drawTri(earInnerBottomX, earInnerBottomY, earInnerBottomZ, earOuterTipX, earOuterTipY, earOuterTipZ, earInnerMiddleX, earInnerMiddleY, earInnerMiddleZ, earInnerR, earInnerG, earInnerB);
		drawTri(earInnerFrontX, earInnerFrontY, earInnerFrontZ, earInnerMiddleX, earInnerMiddleY, earInnerMiddleZ, earOuterBottomX, earOuterBottomY, earOuterBottomZ, earInnerR * 0.90f, earInnerG * 0.90f, earInnerB * 0.90f);

		// Outside
		drawTri(earOuterBottomX, earOuterBottomY, earOuterBottomZ, earOuterMiddleX, earOuterMiddleY, earOuterMiddleZ, earInnerMiddleX, earInnerMiddleY, earInnerMiddleZ, earOuterR * 0.88f, earOuterG * 0.88f, earOuterB * 0.88f);
		drawTri(earOuterMiddleX, earOuterMiddleY, earOuterMiddleZ, earOuterTipX, earOuterTipY, earOuterTipZ, earInnerMiddleX, earInnerMiddleY, earInnerMiddleZ, earOuterR, earOuterG, earOuterB);

		// Back
		drawTri(earOuterBottomX, earOuterBottomY, earOuterBottomZ, earBackMiddleX, earBackMiddleY, earBackMiddleZ, earOuterMiddleX, earOuterMiddleY, earOuterMiddleZ, hairBaseR, hairBaseG, hairBaseB);
		drawTri(earOuterMiddleX, earOuterMiddleY, earOuterMiddleZ, earBackMiddleX, earBackMiddleY, earBackMiddleZ, earOuterTipX, earOuterTipY, earOuterTipZ, hairBaseR, hairBaseG, hairBaseB);
		drawTri(earInnerBottomX, earInnerBottomY, earInnerBottomZ, earOuterTipX, earOuterTipY, earOuterTipZ, earBackMiddleX, earBackMiddleY, earBackMiddleZ, hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);
		drawTri(earInnerBottomX, earInnerBottomY, earInnerBottomZ, earBackMiddleX, earBackMiddleY, earBackMiddleZ, earOuterBottomX, earOuterBottomY, earOuterBottomZ, hairBaseR * 0.90f, hairBaseG * 0.90f, hairBaseB * 0.90f);

	}

	// Band
	glPushMatrix();
	glTranslatef(0.0f, 0.60f, -0.06f);
	glRotatef(-70.0f, 1.0f, 0.0f, 0.0f);
	surfaceColor(bandR, bandG, bandB);
	gluCylinder(quadric, 0.16, 0.16, 0.10, 16, 2);
	gluDisk(quadric, 0.10, 0.16, 16, 2);
	glPopMatrix();

	// Bun
	glPushMatrix();
	glTranslatef(0.0f, 0.68f, -0.08f);
	glScalef(0.18f, 0.18f, 0.18f);
	surfaceColor(hairBaseR, hairBaseG, hairBaseB);
	gluSphere(quadric, 1.0, 12, 10);
	glPopMatrix();

	// Ponytail
	glPushMatrix();
	glTranslatef(0.0f, 0.62f, -0.14f);
	glRotatef(40.0f, 1.0f, 0.0f, 0.0f);
	glScalef(0.14f, 0.22f, 0.12f);
	surfaceColor(hairBaseR, hairBaseG, hairBaseB);
	gluSphere(quadric, 1.0, 10, 8);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0f, 0.38f, -0.28f);
	glRotatef(25.0f, 1.0f, 0.0f, 0.0f);
	glScalef(0.13f, 0.28f, 0.11f);
	surfaceColor(hairBaseR, hairBaseG, hairBaseB);
	gluSphere(quadric, 1.0, 10, 8);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0f, 0.08f, -0.34f);
	glRotatef(10.0f, 1.0f, 0.0f, 0.0f);
	glScalef(0.09f, 0.20f, 0.08f);
	surfaceColor(hairBaseR * 0.9f, hairBaseG * 0.9f, hairBaseB * 0.9f);
	gluSphere(quadric, 1.0, 8, 6);
	glPopMatrix();

	glPopMatrix();

	gluDeleteQuadric(quadric);
}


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

void drawWatertightNeck()
{
	drawTri(-0.16f, 0.66f, 0.140f, 0.16f, 0.66f, 0.140f, 0.00f, 0.66f, 0.000f, bodySkinR, bodySkinG, bodySkinB);
	drawTri(-0.16f, 0.66f, 0.140f, 0.00f, 0.66f, 0.000f, -0.16f, 0.66f, -0.140f, bodySkinR, bodySkinG, bodySkinB);
	drawTri(0.16f, 0.66f, 0.140f, 0.16f, 0.66f, -0.140f, 0.00f, 0.66f, 0.000f, bodySkinR, bodySkinG, bodySkinB);
	drawTri(-0.16f, 0.66f, -0.140f, 0.00f, 0.66f, 0.000f, 0.16f, 0.66f, -0.140f, bodySkinR, bodySkinG, bodySkinB);

	// Collar notch
	drawTri(0.00f, 0.50f, 0.188f,
		-0.16f, 0.66f, 0.140f,
		0.16f, 0.66f, 0.140f,
		bodySkinR, bodySkinG, bodySkinB);

	// White collar
	drawTriRelief3(0.00f, 0.50f, 0.190f,
		-0.16f, 0.66f, 0.140f,
		0.00f, 0.66f, 0.155f,
		0.0f, 0.0f, 0.012f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.00f, 0.50f, 0.190f,
		0.00f, 0.66f, 0.155f,
		0.16f, 0.66f, 0.140f,
		0.0f, 0.0f, 0.012f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	// Red lapel
	drawTriRelief3(0.08f, 0.66f, 0.152f,
		0.16f, 0.66f, 0.140f,
		0.08f, 0.48f, 0.195f,
		0.005f, 0.0f, 0.010f,
		redTrimR, redTrimG, redTrimB);

	drawTriRelief3(0.08f, 0.48f, 0.195f,
		0.16f, 0.66f, 0.140f,
		-0.04f, 0.34f, 0.228f,
		0.008f, 0.0f, 0.012f,
		redTrimR, redTrimG, redTrimB);
}
void drawWatertightTorso()
{
	// Left shoulder
	drawTriRelief3(-0.16f, 0.66f, 0.140f,
		-0.32f, 0.58f, 0.100f,
		0.00f, 0.50f, 0.190f,
		-0.01f, 0.01f, 0.018f,
		robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);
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
	drawTriRelief3(-0.32f, 0.58f, 0.100f,
		-0.50f, 0.62f, 0.000f,
		-0.42f, 0.34f, 0.140f,
		-0.010f, 0.0f, 0.018f,
		robeTealR, robeTealG, robeTealB);

	// Right shoulder
	drawTriRelief3(0.16f, 0.66f, 0.140f,
		0.00f, 0.50f, 0.190f,
		0.32f, 0.58f, 0.100f,
		0.01f, 0.01f, 0.018f,
		robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);
	drawTriRelief3(0.16f, 0.66f, 0.140f,
		0.32f, 0.58f, 0.100f,
		0.50f, 0.62f, 0.000f,
		0.010f, 0.0f, 0.020f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.32f, 0.58f, 0.100f,
		0.20f, 0.42f, 0.245f,
		0.50f, 0.62f, 0.000f,
		0.015f, 0.01f, 0.020f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.32f, 0.58f, 0.100f,
		0.00f, 0.50f, 0.190f,
		0.20f, 0.42f, 0.245f,
		0.005f, 0.005f, 0.022f,
		robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

	drawTriRelief3(0.50f, 0.62f, 0.000f,
		0.20f, 0.42f, 0.245f,
		0.42f, 0.34f, 0.140f,
		0.018f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.32f, 0.58f, 0.100f,
		0.42f, 0.34f, 0.140f,
		0.50f, 0.62f, 0.000f,
		0.010f, 0.0f, 0.018f,
		robeTealR, robeTealG, robeTealB);

	// Chest center
	drawTriRelief3(0.00f, 0.50f, 0.190f,
		-0.20f, 0.42f, 0.245f,
		0.00f, 0.34f, 0.250f,
		-0.005f, 0.0f, 0.025f,
		robeTealR * 1.1f, robeTealG * 1.1f, robeTealB * 1.1f);

	drawTriRelief3(0.00f, 0.50f, 0.190f,
		0.00f, 0.34f, 0.250f,
		0.20f, 0.42f, 0.245f,
		0.005f, 0.0f, 0.025f,
		robeTealR * 1.1f, robeTealG * 1.1f, robeTealB * 1.1f);

	drawTriRelief3(-0.20f, 0.42f, 0.245f,
		-0.18f, 0.34f, 0.220f,
		0.00f, 0.34f, 0.250f,
		-0.008f, 0.0f, 0.018f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.20f, 0.42f, 0.245f,
		0.00f, 0.34f, 0.250f,
		0.18f, 0.34f, 0.220f,
		0.008f, 0.0f, 0.018f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.42f, 0.34f, 0.140f,
		-0.18f, 0.34f, 0.220f,
		-0.20f, 0.42f, 0.245f,
		-0.015f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.42f, 0.34f, 0.140f,
		0.20f, 0.42f, 0.245f,
		0.18f, 0.34f, 0.220f,
		0.015f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);

	// Abdomen folds
	drawTriRelief3(0.00f, 0.34f, 0.250f,
		-0.18f, 0.34f, 0.220f,
		-0.10f, 0.24f, 0.235f,
		-0.006f, 0.0f, 0.018f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.00f, 0.34f, 0.250f,
		-0.10f, 0.24f, 0.235f,
		0.00f, 0.24f, 0.240f,
		0.0f, 0.0f, 0.020f,
		robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

	drawTriRelief3(0.00f, 0.34f, 0.250f,
		0.00f, 0.24f, 0.240f,
		0.10f, 0.24f, 0.235f,
		0.0f, 0.0f, 0.020f,
		robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

	drawTriRelief3(0.00f, 0.34f, 0.250f,
		0.10f, 0.24f, 0.235f,
		0.18f, 0.34f, 0.220f,
		0.006f, 0.0f, 0.018f,
		robeTealR, robeTealG, robeTealB);

	// Lower abdomen
	drawTriRelief3(0.00f, 0.24f, 0.240f,
		-0.10f, 0.24f, 0.235f,
		0.00f, 0.14f, 0.200f,
		0.0f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.00f, 0.24f, 0.240f,
		0.00f, 0.14f, 0.200f,
		0.10f, 0.24f, 0.235f,
		0.0f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.10f, 0.24f, 0.235f,
		-0.18f, 0.14f, 0.180f,
		0.00f, 0.14f, 0.200f,
		-0.005f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.10f, 0.24f, 0.235f,
		0.00f, 0.14f, 0.200f,
		0.18f, 0.14f, 0.180f,
		0.005f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.18f, 0.34f, 0.220f,
		-0.18f, 0.14f, 0.180f,
		-0.10f, 0.24f, 0.235f,
		-0.008f, 0.0f, 0.012f,
		robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);

	drawTriRelief3(0.18f, 0.34f, 0.220f,
		0.10f, 0.24f, 0.235f,
		0.18f, 0.14f, 0.180f,
		0.008f, 0.0f, 0.012f,
		robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);

	drawTriRelief3(-0.18f, 0.34f, 0.220f,
		-0.34f, 0.14f, 0.100f,
		-0.18f, 0.14f, 0.180f,
		-0.012f, 0.0f, 0.010f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.18f, 0.34f, 0.220f,
		0.18f, 0.14f, 0.180f,
		0.34f, 0.14f, 0.100f,
		0.012f, 0.0f, 0.010f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.42f, 0.34f, 0.140f,
		-0.34f, 0.14f, 0.100f,
		-0.18f, 0.34f, 0.220f,
		-0.015f, 0.0f, 0.012f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.42f, 0.34f, 0.140f,
		0.18f, 0.34f, 0.220f,
		0.34f, 0.14f, 0.100f,
		0.015f, 0.0f, 0.012f,
		robeTealR, robeTealG, robeTealB);

	// Shoulders and sides
	drawTriRelief3(-0.16f, 0.66f, 0.140f, -0.16f, 0.66f, -0.140f, -0.34f, 0.64f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(-0.16f, 0.66f, -0.140f, -0.50f, 0.62f, 0.000f, -0.34f, 0.64f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);
	drawTriRelief3(-0.16f, 0.66f, 0.140f, -0.34f, 0.64f, 0.000f, -0.50f, 0.62f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.16f, 0.66f, 0.140f, 0.34f, 0.64f, 0.000f, 0.16f, 0.66f, -0.140f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.16f, 0.66f, -0.140f, 0.34f, 0.64f, 0.000f, 0.50f, 0.62f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);
	drawTriRelief3(0.16f, 0.66f, 0.140f, 0.50f, 0.62f, 0.000f, 0.34f, 0.64f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.50f, 0.62f, 0.000f, -0.34f, 0.34f, -0.060f, -0.42f, 0.34f, 0.140f, -0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.50f, 0.62f, 0.000f, 0.42f, 0.34f, 0.140f, 0.34f, 0.34f, -0.060f, 0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.42f, 0.34f, 0.140f, -0.34f, 0.34f, -0.060f, -0.34f, 0.14f, 0.100f, -0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(-0.34f, 0.34f, -0.060f, -0.30f, 0.14f, -0.080f, -0.34f, 0.14f, 0.100f, -0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.42f, 0.34f, 0.140f, 0.34f, 0.14f, 0.100f, 0.34f, 0.34f, -0.060f, 0.01f, 0.0f, 0.0f, robeTealR, robeTealG, robeTealB);
	drawTri(0.34f, 0.34f, -0.060f, 0.34f, 0.14f, 0.100f, 0.30f, 0.14f, -0.080f, robeTealR, robeTealG, robeTealB);

	// Back
	// Back folds extend toward -Z
	drawTriRelief3(-0.16f, 0.66f, -0.140f, 0.00f, 0.66f, -0.155f, 0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.015f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.00f, 0.66f, -0.155f, 0.16f, 0.66f, -0.140f, 0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.015f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.16f, 0.66f, -0.140f, 0.00f, 0.34f, -0.160f, -0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.16f, 0.66f, -0.140f, 0.34f, 0.34f, -0.060f, 0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.50f, 0.62f, 0.000f, -0.16f, 0.66f, -0.140f, -0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.50f, 0.62f, 0.000f, 0.34f, 0.34f, -0.060f, 0.16f, 0.66f, -0.140f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.00f, 0.34f, -0.160f, -0.18f, 0.24f, -0.150f, 0.00f, 0.14f, -0.140f, 0.0f, 0.0f, -0.012f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);
	drawTriRelief3(0.00f, 0.34f, -0.160f, 0.00f, 0.14f, -0.140f, 0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.012f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);

	drawTriRelief3(0.00f, 0.34f, -0.160f, -0.34f, 0.34f, -0.060f, -0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.00f, 0.34f, -0.160f, 0.18f, 0.24f, -0.150f, 0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.18f, 0.24f, -0.150f, -0.30f, 0.14f, -0.080f, 0.00f, 0.14f, -0.140f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);
	drawTriRelief3(0.18f, 0.24f, -0.150f, 0.00f, 0.14f, -0.140f, 0.30f, 0.14f, -0.080f, 0.0f, 0.0f, -0.010f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.34f, 0.34f, -0.060f, -0.30f, 0.14f, -0.080f, -0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.008f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);
	drawTriRelief3(0.34f, 0.34f, -0.060f, 0.18f, 0.24f, -0.150f, 0.30f, 0.14f, -0.080f, 0.0f, 0.0f, -0.008f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);
}
void drawWatertightBelt()
{
	// Belt front
	float midY = 0.08f;
	drawTri(-0.18f, 0.14f, 0.180f, 0.18f, 0.14f, 0.180f, 0.00f, midY, 0.190f, leatherR * 1.05f, leatherG * 1.05f, leatherB * 1.05f);
	drawTri(-0.18f, 0.14f, 0.180f, 0.00f, midY, 0.190f, -0.18f, 0.02f, 0.180f, leatherR, leatherG, leatherB);
	drawTri(0.18f, 0.14f, 0.180f, 0.18f, 0.02f, 0.180f, 0.00f, midY, 0.190f, leatherR, leatherG, leatherB);
	drawTri(-0.18f, 0.02f, 0.180f, 0.00f, midY, 0.190f, 0.18f, 0.02f, 0.180f, leatherR, leatherG, leatherB);

	// Belt corners
	drawQuadPyramid4(-0.34f, 0.14f, 0.100f, -0.18f, 0.14f, 0.180f,
		-0.18f, 0.02f, 0.180f, -0.34f, 0.02f, 0.100f,
		-0.005f, 0.0f, 0.012f,
		leatherR * 0.95f, leatherG * 0.95f, leatherB * 0.95f);

	drawQuadPyramid4(0.18f, 0.14f, 0.180f, 0.34f, 0.14f, 0.100f,
		0.34f, 0.02f, 0.100f, 0.18f, 0.02f, 0.180f,
		0.005f, 0.0f, 0.012f,
		leatherR * 0.95f, leatherG * 0.95f, leatherB * 0.95f);

	// Belt sides
	drawQuadPyramid4(-0.34f, 0.14f, 0.100f, -0.34f, 0.02f, 0.100f,
		-0.30f, 0.02f, -0.080f, -0.30f, 0.14f, -0.080f,
		-0.012f, 0.0f, 0.005f,
		leatherR * 0.85f, leatherG * 0.85f, leatherB * 0.85f);

	drawQuadPyramid4(0.34f, 0.14f, 0.100f, 0.30f, 0.14f, -0.080f,
		0.30f, 0.02f, -0.080f, 0.34f, 0.02f, 0.100f,
		0.012f, 0.0f, 0.005f,
		leatherR * 0.85f, leatherG * 0.85f, leatherB * 0.85f);

	// Belt back
	drawQuadPyramid4(-0.30f, 0.14f, -0.080f, 0.00f, 0.14f, -0.140f,
		0.00f, 0.02f, -0.140f, -0.30f, 0.02f, -0.080f,
		0.0f, 0.0f, -0.010f,
		leatherR * 0.80f, leatherG * 0.80f, leatherB * 0.80f);

	drawQuadPyramid4(0.00f, 0.14f, -0.140f, 0.30f, 0.14f, -0.080f,
		0.30f, 0.02f, -0.080f, 0.00f, 0.02f, -0.140f,
		0.0f, 0.0f, -0.010f,
		leatherR * 0.80f, leatherG * 0.80f, leatherB * 0.80f);

	// Gold trim
	drawQuadPyramid4(-0.342f, 0.145f, 0.102f, 0.342f, 0.145f, 0.102f,
		0.342f, 0.135f, 0.102f, -0.342f, 0.135f, 0.102f,
		0.0f, 0.0f, 0.006f,
		goldR, goldG, goldB);

	drawQuadPyramid4(-0.342f, 0.025f, 0.102f, 0.342f, 0.025f, 0.102f,
		0.342f, 0.015f, 0.102f, -0.342f, 0.015f, 0.102f,
		0.0f, 0.0f, 0.006f,
		goldR, goldG, goldB);

	// Gold buckle
	drawQuadPyramid4(-0.10f, 0.160f, 0.190f, 0.10f, 0.160f, 0.190f,
		0.10f, 0.000f, 0.190f, -0.10f, 0.000f, 0.190f,
		0.0f, 0.0f, 0.018f,
		goldR, goldG, goldB);

	drawQuadPyramid4(-0.07f, 0.138f, 0.195f, 0.07f, 0.138f, 0.195f,
		0.07f, 0.022f, 0.195f, -0.07f, 0.022f, 0.195f,
		0.0f, 0.0f, -0.006f,
		goldR, goldG, goldB);
}
void drawWatertightRobeSkirt()
{
	// Inner skirt
	// Upper pleats
	drawTriRelief3(0.00f, 0.02f, 0.180f,
		-0.10f, -0.34f, 0.225f,
		0.00f, -0.34f, 0.205f,
		-0.005f, 0.0f, 0.015f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.00f, 0.02f, 0.180f,
		0.00f, -0.34f, 0.205f,
		0.10f, -0.34f, 0.225f,
		0.005f, 0.0f, 0.015f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(-0.18f, 0.02f, 0.180f,
		-0.20f, -0.34f, 0.200f,
		-0.10f, -0.34f, 0.225f,
		-0.010f, 0.0f, 0.012f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(-0.18f, 0.02f, 0.180f,
		-0.10f, -0.34f, 0.225f,
		0.00f, 0.02f, 0.180f,
		-0.005f, 0.0f, 0.014f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.18f, 0.02f, 0.180f,
		0.00f, 0.02f, 0.180f,
		0.10f, -0.34f, 0.225f,
		0.005f, 0.0f, 0.014f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.18f, 0.02f, 0.180f,
		0.10f, -0.34f, 0.225f,
		0.20f, -0.34f, 0.200f,
		0.010f, 0.0f, 0.012f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	// Lower pleats
	drawTriRelief3(0.00f, -0.34f, 0.205f,
		-0.10f, -0.34f, 0.225f,
		-0.11f, -0.70f, 0.240f,
		-0.006f, 0.0f, 0.018f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.00f, -0.34f, 0.205f,
		-0.11f, -0.70f, 0.240f,
		0.00f, -0.70f, 0.220f,
		0.0f, 0.0f, 0.012f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.00f, -0.34f, 0.205f,
		0.00f, -0.70f, 0.220f,
		0.11f, -0.70f, 0.240f,
		0.0f, 0.0f, 0.012f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.00f, -0.34f, 0.205f,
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

	drawTriRelief3(0.10f, -0.34f, 0.225f,
		0.11f, -0.70f, 0.240f,
		0.22f, -0.70f, 0.220f,
		0.008f, 0.0f, 0.018f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	drawTriRelief3(0.10f, -0.34f, 0.225f,
		0.22f, -0.70f, 0.220f,
		0.20f, -0.34f, 0.200f,
		0.012f, 0.0f, 0.015f,
		innerWhiteR, innerWhiteG, innerWhiteB);

	// Outer robe
	// Left flap
	drawTriRelief3(-0.18f, 0.02f, 0.180f,
		-0.36f, -0.36f, 0.190f,
		-0.22f, -0.70f, 0.220f,
		-0.010f, 0.0f, 0.020f,
		robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

	drawTriRelief3(-0.18f, 0.02f, 0.180f,
		-0.54f, -0.42f, 0.140f,
		-0.36f, -0.36f, 0.190f,
		-0.025f, 0.0f, 0.025f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.18f, 0.02f, 0.180f,
		-0.34f, 0.02f, 0.100f,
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

	// Left side
	drawTriRelief3(-0.34f, 0.02f, 0.100f,
		-0.30f, 0.02f, -0.080f,
		-0.54f, -0.42f, 0.140f,
		-0.025f, 0.0f, 0.010f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.30f, 0.02f, -0.080f,
		-0.34f, -0.70f, -0.100f,
		-0.54f, -0.42f, 0.140f,
		-0.025f, 0.0f, 0.0f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(-0.54f, -0.42f, 0.140f,
		-0.34f, -0.70f, -0.100f,
		-0.42f, -0.70f, 0.100f,
		-0.020f, 0.0f, 0.010f,
		robeTealR, robeTealG, robeTealB);

	// Right flap
	drawTriRelief3(0.18f, 0.02f, 0.180f,
		0.22f, -0.70f, 0.220f,
		0.36f, -0.36f, 0.190f,
		0.010f, 0.0f, 0.020f,
		robeTealR * 1.05f, robeTealG * 1.05f, robeTealB * 1.05f);

	drawTriRelief3(0.18f, 0.02f, 0.180f,
		0.36f, -0.36f, 0.190f,
		0.54f, -0.42f, 0.140f,
		0.025f, 0.0f, 0.025f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.18f, 0.02f, 0.180f,
		0.54f, -0.42f, 0.140f,
		0.34f, 0.02f, 0.100f,
		0.020f, 0.0f, 0.015f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.54f, -0.42f, 0.140f,
		0.36f, -0.36f, 0.190f,
		0.42f, -0.70f, 0.100f,
		0.022f, 0.0f, 0.018f,
		robeTealR * 0.95f, robeTealG * 0.95f, robeTealB * 0.95f);

	drawTriRelief3(0.36f, -0.36f, 0.190f,
		0.22f, -0.70f, 0.220f,
		0.42f, -0.70f, 0.100f,
		0.010f, 0.0f, 0.018f,
		robeTealR, robeTealG, robeTealB);

	// Right side
	drawTriRelief3(0.34f, 0.02f, 0.100f,
		0.54f, -0.42f, 0.140f,
		0.30f, 0.02f, -0.080f,
		0.025f, 0.0f, 0.010f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.30f, 0.02f, -0.080f,
		0.54f, -0.42f, 0.140f,
		0.34f, -0.70f, -0.100f,
		0.025f, 0.0f, 0.0f,
		robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.54f, -0.42f, 0.140f,
		0.42f, -0.70f, 0.100f,
		0.34f, -0.70f, -0.100f,
		0.020f, 0.0f, 0.010f,
		robeTealR, robeTealG, robeTealB);

	// Robe back
	drawTriRelief3(-0.30f, 0.02f, -0.080f, 0.00f, 0.02f, -0.140f, 0.00f, -0.34f, -0.165f, 0.0f, 0.0f, -0.015f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);
	drawTriRelief3(-0.30f, 0.02f, -0.080f, 0.00f, -0.34f, -0.165f, -0.34f, -0.70f, -0.100f, -0.01f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.00f, 0.02f, -0.140f, 0.30f, 0.02f, -0.080f, 0.00f, -0.34f, -0.165f, 0.0f, 0.0f, -0.015f, robeTealR * 0.9f, robeTealG * 0.9f, robeTealB * 0.9f);
	drawTriRelief3(0.30f, 0.02f, -0.080f, 0.34f, -0.70f, -0.100f, 0.00f, -0.34f, -0.165f, 0.01f, 0.0f, -0.012f, robeTealR, robeTealG, robeTealB);

	drawTriRelief3(0.00f, -0.34f, -0.165f, 0.00f, -0.70f, -0.180f, -0.34f, -0.70f, -0.100f, 0.0f, 0.0f, -0.015f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);
	drawTriRelief3(0.00f, -0.34f, -0.165f, 0.34f, -0.70f, -0.100f, 0.00f, -0.70f, -0.180f, 0.0f, 0.0f, -0.015f, robeTealR * 0.85f, robeTealG * 0.85f, robeTealB * 0.85f);

	// Skirt underside
	glNormal3f(0, -1, 0);
	if (glIsEnabled(GL_TEXTURE_2D)) {
		surfaceColor(1.0f, 1.0f, 1.0f);
	}
	else {
		surfaceColor(innerWhiteR * 0.85f, innerWhiteG * 0.85f, innerWhiteB * 0.85f);
	}
	glBegin(GL_TRIANGLE_FAN);
	glTexCoord2f(0.50f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.00f, -0.70f, 0.00f);
	glTexCoord2f(0.72f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.22f, -0.70f, 0.22f);
	glTexCoord2f(0.61f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.11f, -0.70f, 0.24f);
	glTexCoord2f(0.50f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.00f, -0.70f, 0.22f);
	glTexCoord2f(0.39f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(-0.11f, -0.70f, 0.24f);
	glTexCoord2f(0.28f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(-0.22f, -0.70f, 0.22f);
	glTexCoord2f(0.08f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(-0.42f, -0.70f, 0.10f);
	glTexCoord2f(0.16f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(-0.34f, -0.70f, -0.10f);
	glTexCoord2f(0.50f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.00f, -0.70f, -0.18f);
	glTexCoord2f(0.84f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.34f, -0.70f, -0.10f);
	glTexCoord2f(0.92f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.42f, -0.70f, 0.10f);
	glTexCoord2f(0.72f, -0.70f / characterTextureHeight + textureCoordinateCenter);
	glVertex3f(0.22f, -0.70f, 0.22f);
	glEnd();
}
void drawFrontTabard()
{
	float topY = 0.02f, bottomY = -0.60f;
	float halfW = 0.11f;
	const float rootZ = 0.205f;
	float z = rootZ;

	// Tabard hangs below the belt
	glPushMatrix();
	glTranslatef(0.0f, topY, rootZ);
	glRotatef(-18.0f, 1.0f, 0.0f, 0.0f);
	glTranslatef(0.0f, -topY, -rootZ);

	// Red border
	drawQuadPyramid4(-halfW - 0.015f, topY, z, halfW + 0.015f, topY, z,
		halfW + 0.015f, bottomY + 0.07f, z, -halfW - 0.015f, bottomY + 0.07f, z,
		0.0f, 0.0f, 0.008f,
		tabardBorderR, tabardBorderG, tabardBorderB);

	drawTriRelief3(-halfW - 0.015f, bottomY + 0.07f, z,
		halfW + 0.015f, bottomY + 0.07f, z,
		0.00f, bottomY, z,
		0.0f, 0.0f, 0.008f,
		tabardBorderR, tabardBorderG, tabardBorderB);

	// Teal center
	drawQuadPyramid4(-halfW, topY, z + 0.004f, halfW, topY, z + 0.004f,
		halfW, bottomY + 0.08f, z + 0.004f, -halfW, bottomY + 0.08f, z + 0.004f,
		0.0f, 0.0f, 0.006f,
		tabardTealR, tabardTealG, tabardTealB);

	drawTriRelief3(-halfW, bottomY + 0.08f, z + 0.004f,
		halfW, bottomY + 0.08f, z + 0.004f,
		0.00f, bottomY + 0.018f, z + 0.004f,
		0.0f, 0.0f, 0.006f,
		tabardTealR, tabardTealG, tabardTealB);

	// Gold pattern
	for (int i = 0; i < 4; ++i)
	{
		float segmentTop = topY - 0.04f - i * 0.115f;
		float segmentMiddle = segmentTop - 0.055f;
		float segmentBottom = segmentTop - 0.115f;

		drawTriRelief3(0.00f, segmentTop, z + 0.008f, -0.08f, segmentMiddle, z + 0.006f, 0.00f, segmentMiddle, z + 0.010f, 0.0f, 0.0f, 0.005f, goldR, goldG, goldB);
		drawTriRelief3(0.00f, segmentTop, z + 0.008f, 0.00f, segmentMiddle, z + 0.010f, 0.08f, segmentMiddle, z + 0.006f, 0.0f, 0.0f, 0.005f, goldR, goldG, goldB);
		drawTriRelief3(0.00f, segmentBottom, z + 0.008f, 0.00f, segmentMiddle, z + 0.010f, -0.08f, segmentMiddle, z + 0.006f, 0.0f, 0.0f, 0.005f, goldR * 0.9f, goldG * 0.9f, goldB * 0.9f);
		drawTriRelief3(0.00f, segmentBottom, z + 0.008f, 0.08f, segmentMiddle, z + 0.006f, 0.00f, segmentMiddle, z + 0.010f, 0.0f, 0.0f, 0.005f, goldR * 0.9f, goldG * 0.9f, goldB * 0.9f);
	}

	glPopMatrix();
}
void drawFoxTail(GLUquadricObj* quadric)
{
	glPushMatrix();
	glTranslatef(0.0f, -0.10f, -0.22f);
	glRotatef(30.0f * sinf(getAnimationTime() * 2.4f), 0.0f, 1.0f, 0.0f);
	glTranslatef(0.0f, 0.10f, 0.22f);

	// Tail base
	glPushMatrix();
	glTranslatef(0.0f, -0.10f, -0.22f);
	glRotatef(50.0f, 1.0f, 0.0f, 0.0f);
	glScalef(0.12f, 0.12f, 0.16f);
	surfaceColor(tailOrangeR, tailOrangeG, tailOrangeB);
	gluSphere(quadric, 1.0, 14, 10);
	glPopMatrix();

	// Tail middle
	glPushMatrix();
	glTranslatef(0.08f, -0.26f, -0.44f);
	glRotatef(35.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(15.0f, 0.0f, 1.0f, 0.0f);
	glScalef(0.18f, 0.22f, 0.32f);
	surfaceColor(tailOrangeR, tailOrangeG, tailOrangeB);
	gluSphere(quadric, 1.0, 16, 12);
	glPopMatrix();

	// Tail bend
	glPushMatrix();
	glTranslatef(0.16f, -0.22f, -0.70f);
	glRotatef(15.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(25.0f, 0.0f, 1.0f, 0.0f);
	glScalef(0.17f, 0.20f, 0.28f);
	surfaceColor(tailOrangeR * 1.05f, tailOrangeG * 1.05f, tailOrangeB * 1.05f);
	gluSphere(quadric, 1.0, 16, 12);
	glPopMatrix();

	// White tail tip
	glPushMatrix();
	glTranslatef(0.24f, -0.06f, -0.92f);
	glRotatef(-15.0f, 1.0f, 0.0f, 0.0f);
	glRotatef(35.0f, 0.0f, 1.0f, 0.0f);
	glScalef(0.13f, 0.15f, 0.24f);
	surfaceColor(tailWhiteR, tailWhiteG, tailWhiteB);
	gluSphere(quadric, 1.0, 14, 10);
	glPopMatrix();
	glPopMatrix();
}

void renderBodyGeometry(GLUquadricObj* quadric)
{
	drawWatertightNeck();
	if (beginClothTexture(outfitTexture())) {
		drawWatertightTorso();
		unbindTexture();
	}
	else {
		drawWatertightTorso();
	}
	drawWatertightBelt();
	if (beginClothTexture(outfitTexture())) {
		drawWatertightRobeSkirt();
		drawFrontTabard();
		unbindTexture();
	}
	else {
		drawWatertightRobeSkirt();
		drawFrontTabard();
	}
	drawFoxTail(quadric);
}
void drawBody()
{
	GLUquadricObj* quadric = gluNewQuadric();
	if (quadric == NULL) {
		return;
	}

	glPushMatrix();
	glTranslatef(0.0f, 0.05f, 0.0f);
	glScalef(0.72f, 0.65f, 0.78f);

	renderBodyGeometry(quadric);
	glPopMatrix();

	gluDeleteQuadric(quadric);

}


void drawRock(GLUquadricObj* quadric, float wristX, float wristY, float wristZ, float side)
{
	glPushMatrix();
	glTranslatef(wristX + side * 0.018f, wristY - 0.010f, wristZ + 0.010f);
	glScalef(0.085f, 0.075f, 0.070f);
	surfaceColor(0.96f, 0.86f, 0.74f);
	gluSphere(quadric, 1.0, 12, 8);
	glPopMatrix();
}

static void drawArm(GLUquadricObj* quadric,
	float side, const SwordArmPose& pose, bool drawHeldSword, bool drawHeldSpear)
{
	const float shoulderX = 0.38f * side;
	const float shoulderY = 0.45f;
	const float shoulderZ = 0.0f;
	const float elbowX = 0.52f * side;
	const float elbowY = 0.10f;
	const float elbowZ = 0.10f;
	const float wristX = 0.46f * side;
	const float wristY = -0.07f;
	const float wristZ = 0.56f;
	const bool clothTextureActive = beginClothTexture(limbTexture());
	gluQuadricTexture(quadric, GL_TRUE);

	glPushMatrix();
	glTranslatef(shoulderX - side * 0.020f, shoulderY, shoulderZ);
	if (clothTextureActive) surfaceColor(1.0f, 1.0f, 1.0f);
	else surfaceColor(0.24f, 0.62f, 0.60f);
	gluSphere(quadric, 0.105, 12, 8);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(shoulderX, shoulderY, shoulderZ);
	glRotatef(-getJumpPose().armSwingAngle, 1, 0, 0);
	glRotatef(side * getJumpPose().armSpreadAngle, 0, 0, 1);
	glRotatef(pose.shoulderSweepAngle, 0.0f, 1.0f, 0.0f);
	glRotatef(pose.shoulderTurnAngle + getBowArmTurn(), 0.0f, 0.0f, 1.0f);
	if (drawHeldSword) {
		glRotatef(-(16.0f / 75.0f) * getSwordBlockAngle(), 1.0f, 0.0f, 0.0f);
	}
	glTranslatef(-shoulderX, -shoulderY, -shoulderZ);

	glPushMatrix();
	glTranslatef(shoulderX, shoulderY, shoulderZ);
	glRotatef(75.5f, 0.35f, side * 0.14f, 0.0f);
	if (clothTextureActive) surfaceColor(1.0f, 1.0f, 1.0f);
	else surfaceColor(0.18f, 0.54f, 0.52f);
	gluCylinder(quadric, 0.105, 0.11, 0.39, 12, 1);
	glTranslatef(0.0f, 0.0f, 0.39f);
	gluDisk(quadric, 0.0, 0.11, 12, 1);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(elbowX, elbowY, elbowZ);
	if (clothTextureActive) surfaceColor(1.0f, 1.0f, 1.0f);
	else surfaceColor(0.24f, 0.62f, 0.60f);
	gluSphere(quadric, 0.115, 12, 8);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(elbowX, elbowY, elbowZ);
	glRotatef(pose.elbowTurnAngle + getBowElbowTurn(), 1.0f, 0.0f, 0.0f);
	glTranslatef(-elbowX, -elbowY, -elbowZ);

	glPushMatrix();
	glTranslatef(elbowX, elbowY, elbowZ);
	glRotatef(21.4f, 0.17f, -side * 0.06f, 0.0f);
	if (clothTextureActive) surfaceColor(1.0f, 1.0f, 1.0f);
	else surfaceColor(0.12f, 0.40f, 0.38f);
	gluCylinder(quadric, 0.105, 0.08, 0.494, 12, 1);
	glTranslatef(0.0f, 0.0f, 0.494f);
	gluDisk(quadric, 0.0, 0.08, 12, 1);
	glPopMatrix();

	if (clothTextureActive) unbindTexture();
	gluQuadricTexture(quadric, GL_FALSE);
	drawRock(quadric, wristX, wristY, wristZ, side);
	if (drawHeldSword || drawHeldSpear) {
		// Weapon follows the hand
		glPushMatrix();
		glTranslatef(wristX + side * 0.018f, wristY - 0.030f, wristZ + 0.010f);
		glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
		if (drawHeldSpear) {
			glRotatef(getSpearThrustAngle(), 1.0f, 0.0f, 0.0f);
			glRotatef(-(45.0f / 75.0f) * getSwordBlockAngle(), 0.0f, 0.0f, 1.0f);
			glRotatef(side * 90.0f, 0.0f, 1.0f, 0.0f);
		}
		else {
			glRotatef(-(85.0f / 75.0f) * getSwordBlockAngle(), 0.0f, 0.0f, 1.0f);
			glRotatef(side * 90.0f + (90.0f / 75.0f) * getSwordBlockAngle(), 0.0f, 1.0f, 0.0f);
		}
		glTranslatef(0.0f, 0.361f, 0.0f);
		glScalef(0.80f, 0.80f, 0.80f);
		if (drawHeldSpear) {
			drawSpear();
		}
		else {
			drawSword(true);
		}
		glPopMatrix();
	}
	glPopMatrix();
	glPopMatrix();
}

static void drawArmsWithEquipment(bool drawHeldSword, bool drawHeldSpear)
{
	GLUquadricObj* quadric = gluNewQuadric();
	if (quadric == NULL) return;

	drawArm(quadric,
		-1.0f, getSwordArmPose(), drawHeldSword, drawHeldSpear);
	drawArm(quadric,
		1.0f, getOtherArmPose(), false, false);
	gluDeleteQuadric(quadric);
}

void drawBoot(GLUquadricObj* quadric,
	float ankleX, float ankleY, float ankleZ)
{
	const float bootR = 0.20f, bootG = 0.29f, bootB = 0.30f;
	const float trimR = 0.42f, trimG = 0.52f, trimB = 0.53f;

	// Boot shaft
	glPushMatrix();
	glTranslatef(ankleX, ankleY + 0.045f, ankleZ);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	surfaceColor(bootR, bootG, bootB);
	gluCylinder(quadric, 0.100, 0.115, 0.160, 12, 1);
	glTranslatef(0.0f, 0.0f, 0.160f);
	gluDisk(quadric, 0.0, 0.115, 12, 1);
	glPopMatrix();

	// Boot cuff
	glPushMatrix();
	glTranslatef(ankleX, ankleY + 0.055f, ankleZ);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
	surfaceColor(trimR, trimG, trimB);
	gluCylinder(quadric, 0.115, 0.115, 0.050, 12, 1);
	glTranslatef(0.0f, 0.0f, 0.050f);
	gluDisk(quadric, 0.0, 0.115, 12, 1);
	glPopMatrix();

	// Boot front
	glPushMatrix();
	glTranslatef(ankleX, ankleY - 0.125f, ankleZ + 0.125f);
	glScalef(0.135f, 0.085f, 0.220f);
	surfaceColor(bootR, bootG, bootB);
	gluSphere(quadric, 1.0, 12, 8);
	glPopMatrix();
}

static void drawLeg(GLUquadricObj* quadric, float side)
{
	const float legX = 0.18f * side;
	const float hipY = 0.62f;
	const float hipZ = 0.0f;
	const float kneeY = 0.08f;
	const float kneeZ = 0.04f;
	const float ankleY = -0.58f;
	const float ankleZ = 0.10f;
	const bool clothTextureActive = beginClothTexture(limbTexture());
	gluQuadricTexture(quadric, GL_TRUE);

	glPushMatrix();
	glTranslatef(legX, hipY, hipZ);
	glRotatef(-getJumpPose().thighAngle, 1, 0, 0);
	glTranslatef(-legX, -hipY, -hipZ);
	glPushMatrix();
	glTranslatef(legX, hipY, hipZ);
	glRotatef(85.8f, 1.0f, 0.0f, 0.0f);
	if (clothTextureActive) surfaceColor(1.0f, 1.0f, 1.0f);
	else surfaceColor(0.16f, 0.48f, 0.46f);
	gluCylinder(quadric, 0.17, 0.13, 0.541, 12, 1);
	glTranslatef(0.0f, 0.0f, 0.541f);
	gluDisk(quadric, 0.0, 0.13, 12, 1);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(legX, kneeY, kneeZ);
	if (clothTextureActive) surfaceColor(1.0f, 1.0f, 1.0f);
	else surfaceColor(0.22f, 0.58f, 0.56f);
	gluSphere(quadric, 0.13, 12, 8);
	glPopMatrix();

	glTranslatef(legX, kneeY, kneeZ);
	glRotatef(getJumpPose().kneeAngle, 1, 0, 0);
	glTranslatef(-legX, -kneeY, -kneeZ);
	glPushMatrix();
	glTranslatef(legX, kneeY, kneeZ);
	glRotatef(84.8f, 1.0f, 0.0f, 0.0f);
	if (clothTextureActive) surfaceColor(1.0f, 1.0f, 1.0f);
	else surfaceColor(0.10f, 0.36f, 0.34f);
	gluCylinder(quadric, 0.115, 0.085, 0.663, 12, 1);
	glTranslatef(0.0f, 0.0f, 0.663f);
	gluDisk(quadric, 0.0, 0.085, 12, 1);
	glPopMatrix();

	// 踝部抵消大腿和小腿的合成转角，保持鞋底水平。
	if (clothTextureActive) unbindTexture();
	gluQuadricTexture(quadric, GL_FALSE);
	glTranslatef(legX, ankleY, ankleZ);
	glRotatef(getJumpPose().thighAngle - getJumpPose().kneeAngle, 1, 0, 0);
	glTranslatef(-legX, -ankleY, -ankleZ);
	drawBoot(quadric, legX, ankleY, ankleZ);
	glPopMatrix();
}

void drawLegs()
{
	GLUquadricObj* quadric = gluNewQuadric();
	if (quadric == NULL) return;

	drawLeg(quadric, -1.0f);
	drawLeg(quadric, 1.0f);
	gluDeleteQuadric(quadric);
}


void drawCharacter()
{
	const float animationTime = getAnimationTime();
	glPushMatrix();
	glTranslatef(0, getJumpHeight(), 0);
	glScalef(characterScale, characterScale, characterScale);
	const JumpingPose& jumpingPose = getJumpPose();
	// 用髋到膝、膝到踝的原始向量抵消屈膝产生的脚底位移。
	const float degreesToRadians = 0.01745329252f;
	auto adjustLegPosition = [](float y, float z, float angle) {
		glTranslatef(0, bodyScaleY * (y * (1 - cosf(angle)) + z * sinf(angle)),
			bodyScaleZ * (z * (1 - cosf(angle)) - y * sinf(angle)));
		};
	adjustLegPosition(-0.54f, 0.04f, -jumpingPose.thighAngle * degreesToRadians);
	adjustLegPosition(-0.66f, 0.06f, (jumpingPose.kneeAngle - jumpingPose.thighAngle) * degreesToRadians);
	glPushMatrix();
	const float hipY = -0.80f + bodyScaleY * 0.62f;
	glTranslatef(0, hipY, 0);
	glRotatef(jumpingPose.bodyLeanAngle + getBowLean(), 1, 0, 0);
	glTranslatef(0, -hipY, 0);
	drawBody();
	drawArmsWithEquipment(isHoldingSword, isHoldingSpear);

	glPushMatrix();
	glTranslatef(0.0f, 0.48f, 0.0f);
	glRotatef(headTurn + 8.0f * sinf(animationTime * 1.7f), 0.0f, 1.0f, 0.0f);
	float idleHeadTilt = 0.0f;
	if (!bowActive) idleHeadTilt = 5.0f * sinf(animationTime * 2.0f);
	glRotatef(headTilt + getBowHeadTilt() + idleHeadTilt, 1.0f, 0.0f, 0.0f);
	glTranslatef(0.0f, 0.40f, 0.0f);
	drawHead();
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.0f, -0.80f, 0.0f);
	glScalef(bodyScaleX, bodyScaleY, bodyScaleZ);
	drawLegs();
	glPopMatrix();

	glPopMatrix();
}
