#include "main.hpp"

bool orbitingSword = false;

void drawBlade()
{
	glColor3f(orbitingSword ? 0.58f : 0.78f, orbitingSword ? 0.91f : 0.80f, orbitingSword ? 0.94f : 0.84f);
	const float bladeEdgeZ = 0.06f;
	const float bladeRidgeZ = 0.16f;
	const float bladeTipZ = 0.0f;
	const float bladeWidth = 0.35f;

	// Blade front
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f,3.45f,bladeTipZ); glVertex3f(-bladeWidth,2.70f,bladeEdgeZ); glVertex3f(0.0f,2.70f,bladeRidgeZ);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f,3.45f,bladeTipZ); glVertex3f(0.0f,2.70f,bladeRidgeZ); glVertex3f(bladeWidth,2.70f,bladeEdgeZ);
	glEnd();

	// Blade center
	glBegin(GL_QUADS);
	glVertex3f(-bladeWidth,2.70f,bladeEdgeZ); glVertex3f(0.0f,2.70f,bladeRidgeZ);
	glVertex3f(0.0f,-1.00f,bladeRidgeZ); glVertex3f(-bladeWidth,-1.00f,bladeEdgeZ);
	glEnd();
	glBegin(GL_QUADS);
	glVertex3f(0.0f,2.70f,bladeRidgeZ); glVertex3f(bladeWidth,2.70f,bladeEdgeZ);
	glVertex3f(bladeWidth,-1.00f,bladeEdgeZ); glVertex3f(0.0f,-1.00f,bladeRidgeZ);
	glEnd();
}

void drawBladeSides()
{
	glColor3f(orbitingSword ? 0.58f : 0.78f, orbitingSword ? 0.91f : 0.80f, orbitingSword ? 0.94f : 0.84f);
		const float bladeWidth = 0.35f;
		const float frontZ = 0.06f;
		const float backZ = -0.06f;
		const float frontRidgeZ = 0.16f;
		const float backRidgeZ = -0.16f;
		const float tipZ = 0.0f;
		// Tip sides
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f,3.45f,tipZ); glVertex3f(-bladeWidth,2.70f,frontZ); glVertex3f(-bladeWidth,2.70f,backZ);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.0f,3.45f,tipZ); glVertex3f(bladeWidth,2.70f,backZ); glVertex3f(bladeWidth,2.70f,frontZ);
	glEnd();

		// Side edges
	glBegin(GL_QUADS);
	glVertex3f(-bladeWidth,2.70f,frontZ); glVertex3f(-bladeWidth,-1.00f,frontZ);
	glVertex3f(-bladeWidth,-1.00f,backZ); glVertex3f(-bladeWidth,2.70f,backZ);
	glEnd();
	glBegin(GL_QUADS);
	glVertex3f(bladeWidth,2.70f,frontZ); glVertex3f(bladeWidth,2.70f,backZ);
	glVertex3f(bladeWidth,-1.00f,backZ); glVertex3f(bladeWidth,-1.00f,frontZ);
	glEnd();

		// Bottom edge.
	glBegin(GL_QUADS);
	glVertex3f(-bladeWidth,-1.00f,frontZ); glVertex3f(0.0f,-1.00f,frontRidgeZ);
	glVertex3f(0.0f,-1.00f,backRidgeZ); glVertex3f(-bladeWidth,-1.00f,backZ);
	glEnd();
	glBegin(GL_QUADS);
	glVertex3f(0.0f,-1.00f,frontRidgeZ); glVertex3f(bladeWidth,-1.00f,frontZ);
	glVertex3f(bladeWidth,-1.00f,backZ); glVertex3f(0.0f,-1.00f,backRidgeZ);
	glEnd();
}

void drawGuard(){
	glColor3f(orbitingSword ? 0.58f : 0.50f, orbitingSword ? 0.91f : 0.52f, orbitingSword ? 0.94f : 0.56f);
	// Center guard.
	glBegin(GL_QUADS);
	glVertex3f(-0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,0.09f);
	glVertex3f(0.18f,-1.22f,0.09f); glVertex3f(-0.18f,-1.22f,0.09f);
	glEnd();

	// Left upper wing.
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.07f); glVertex3f(-0.35f,-1.0f,0.07f); glVertex3f(-0.35f,-1.08f,0.08f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.0f,0.07f); glVertex3f(-0.50f,-0.92f,0.05f); glVertex3f(-0.35f,-1.08f,0.08f);
	glEnd();

	// Left lower wing.
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.08f,0.08f); glVertex3f(-0.50f,-0.92f,0.05f); glVertex3f(-0.50f,-1.05f,0.05f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.08f,0.08f); glVertex3f(-0.50f,-1.05f,0.05f); glVertex3f(-0.32f,-1.22f,0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.07f); glVertex3f(-0.35f,-1.08f,0.08f); glVertex3f(-0.32f,-1.22f,0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.07f); glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,0.07f);
	glEnd();

	// Right upper wing.
	glBegin(GL_TRIANGLES);
	glVertex3f(0.18f,-1.0f,0.07f); glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.35f,-1.0f,0.07f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.35f,-1.0f,0.07f); glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.50f,-0.92f,0.05f);
	glEnd();

	// Right lower wing.
	glBegin(GL_TRIANGLES);
	glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.50f,-0.92f,0.05f); glVertex3f(0.50f,-1.05f,0.05f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.50f,-1.05f,0.05f); glVertex3f(0.32f,-1.22f,0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.18f,-1.0f,0.07f); glVertex3f(0.32f,-1.22f,0.06f); glVertex3f(0.18f,-1.22f,0.07f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.18f,-1.0f,0.07f); glVertex3f(0.35f,-1.08f,0.08f); glVertex3f(0.32f,-1.22f,0.06f);
	glEnd();
}

void drawHandleDecoration()
{
	glColor3f(orbitingSword ? 0.58f : 0.70f, orbitingSword ? 0.91f : 0.72f, orbitingSword ? 0.94f : 0.76f);
	const float vShapeTop1 = -1.22f;
	const float vShapeTop2 = -1.445f;
	const float vShapeTop3 = -1.67f;
	const float vShapeTop4 = -1.895f;
	const float vShapeHeight = 0.225f;

	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop1,0.065f); glVertex3f(0.0f,vShapeTop1 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop1 - vShapeHeight,0.065f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop1,0.065f); glVertex3f(0.11f,vShapeTop1 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop1 - vShapeHeight,0.075f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop2,0.065f); glVertex3f(0.0f,vShapeTop2 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop2 - vShapeHeight,0.065f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop2,0.065f); glVertex3f(0.11f,vShapeTop2 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop2 - vShapeHeight,0.075f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop3,0.065f); glVertex3f(0.0f,vShapeTop3 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop3 - vShapeHeight,0.065f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop3,0.065f); glVertex3f(0.11f,vShapeTop3 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop3 - vShapeHeight,0.075f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.11f,vShapeTop4,0.065f); glVertex3f(0.0f,vShapeTop4 - vShapeHeight,0.075f); glVertex3f(-0.11f,vShapeTop4 - vShapeHeight,0.065f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.11f,vShapeTop4,0.065f); glVertex3f(0.11f,vShapeTop4 - vShapeHeight,0.065f); glVertex3f(0.0f,vShapeTop4 - vShapeHeight,0.075f);
	glEnd();
}

void drawGuardSides(){
	glColor3f(orbitingSword ? 0.58f : 0.35f, orbitingSword ? 0.91f : 0.38f, orbitingSword ? 0.94f : 0.42f);

	// Left wing sides
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.0f,0.06f); glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-0.92f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.35f,-1.0f,0.06f); glVertex3f(-0.50f,-0.92f,-0.06f); glVertex3f(-0.35f,-1.0f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.50f,-1.05f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-1.05f,-0.06f); glVertex3f(-0.50f,-0.92f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.32f,-1.22f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.32f,-1.22f,-0.06f); glVertex3f(-0.50f,-1.05f,-0.06f);
	glEnd();

	// Right wing sides
	glBegin(GL_TRIANGLES);
	glVertex3f(0.35f,-1.0f,0.06f); glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-0.92f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.35f,-1.0f,0.06f); glVertex3f(0.50f,-0.92f,-0.06f); glVertex3f(0.35f,-1.0f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.50f,-1.05f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-1.05f,-0.06f); glVertex3f(0.50f,-0.92f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.32f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f); glVertex3f(0.50f,-1.05f,-0.06f);
	glEnd();

	// Guard center sides
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,-0.09f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.0f,0.09f); glVertex3f(0.18f,-1.0f,-0.09f); glVertex3f(-0.18f,-1.0f,-0.09f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.22f,-0.09f); glVertex3f(0.18f,-1.22f,-0.09f); glVertex3f(0.18f,-1.22f,0.09f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.18f,-1.22f,-0.09f); glVertex3f(0.18f,-1.22f,0.09f); glVertex3f(-0.18f,-1.22f,0.09f);
	glEnd();

	// Left wing bottomtom
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(-0.32f,-1.22f,0.06f); glVertex3f(-0.18f,-1.22f,-0.06f); glVertex3f(-0.32f,-1.22f,-0.06f);
	glEnd();

	// Right wing bottomtom
	glBegin(GL_TRIANGLES);
	glVertex3f(0.18f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f);
	glEnd();
	glBegin(GL_TRIANGLES);
	glVertex3f(0.18f,-1.22f,0.06f); glVertex3f(0.32f,-1.22f,-0.06f); glVertex3f(0.18f,-1.22f,-0.06f);
	glEnd();

	// Edge lines
	glLineWidth(1.8f);
	glBegin(GL_LINES);
	glVertex3f(-0.50f,-0.92f,0.06f); glVertex3f(-0.50f,-0.92f,-0.06f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(-0.50f,-1.05f,0.06f); glVertex3f(-0.50f,-1.05f,-0.06f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(0.50f,-0.92f,0.06f); glVertex3f(0.50f,-0.92f,-0.06f);
	glEnd();
	glBegin(GL_LINES);
	glVertex3f(0.50f,-1.05f,0.06f); glVertex3f(0.50f,-1.05f,-0.06f);
	glEnd();
}

void drawHandle(){
	GLUquadricObj* q = gluNewQuadric();
	// Handle core
	glPushMatrix();
		glTranslatef(0.0f, -1.22f, 0.0f);
		glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
		glColor3f(orbitingSword ? 0.58f : 0.24f, orbitingSword ? 0.91f : 0.24f, orbitingSword ? 0.94f : 0.26f);
		gluCylinder(q, 0.08, 0.075, 0.90, 32, 1);
	glPopMatrix();

	// Pommel collar
	glPushMatrix();
		glTranslatef(0.0f, -2.12f, 0.0f);
		glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
		glColor3f(orbitingSword ? 0.58f : 0.50f, orbitingSword ? 0.91f : 0.54f, orbitingSword ? 0.94f : 0.60f);
		gluCylinder(q, 0.075, 0.12, 0.08, 32, 1);
	glPopMatrix();

	// Pommel
	glPushMatrix();
		glColor3f(orbitingSword ? 0.58f : 0.55f, orbitingSword ? 0.91f : 0.58f, orbitingSword ? 0.94f : 0.65f);
		glTranslatef(0.0f, -2.36f, 0.0f);
		glScalef(1.0f, 1.0f, 0.75f);
		gluQuadricDrawStyle(q, GLU_FILL);
		gluSphere(q, 0.20, 32, 24);
	glPopMatrix();

	// bottom ring
	glPushMatrix();
		glTranslatef(0.0f, -2.52f, 0.0f);
		glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
		glColor3f(orbitingSword ? 0.58f : 0.35f, orbitingSword ? 0.91f : 0.38f, orbitingSword ? 0.94f : 0.44f);
		gluQuadricDrawStyle(q, GLU_FILL);
		gluCylinder(q, 0.08, 0.05, 0.08, 32, 1);

		// End cap
		glTranslatef(0.0f, 0.0f, 0.08f);
		gluDisk(q, 0.0, 0.05, 32, 1);



	glPopMatrix();
	gluDeleteQuadric(q);
}

void drawSwordOutline()
{
	GLUquadricObj* circleLine = gluNewQuadric();
	glPushMatrix();
	glTranslatef(0.0f, -0.05f, 0.0f);
	glScalef(0.24f, 0.24f, 0.24f);
	glColor3f(0.08f, 0.08f, 0.08f);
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

void drawSword()
{
	const float guardZScale = 0.16f / 0.09f;
	glPushMatrix();
		glTranslatef(0.0f, -0.05f, 0.0f);
		glScalef(0.24f, 0.24f, 0.24f);

		// Front side.
		drawBlade();
		glPushMatrix();
			glScalef(1.0f, 1.0f, guardZScale);
			drawGuard();
		glPopMatrix();
		drawHandleDecoration();
		
		// Back
		glPushMatrix();
			glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
			drawBlade();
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
	if (!orbitingSword) drawSwordOutline();
}


    // Skin
    const float skinR = 0.96f, skinG = 0.86f, skinB = 0.74f;
    const float skinShadowR = 0.88f, skinShadowG = 0.76f, skinShadowB = 0.64f;

    // Hair
    const float hairBaseR  = 0.52f, hairBaseG  = 0.32f, hairBaseB  = 0.18f;
    const float hairLightR = 0.62f, hairLightG = 0.39f, hairLightB = 0.22f;
    const float hairDarkR  = 0.38f, hairDarkG  = 0.22f, hairDarkB  = 0.12f;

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

    // Lines
    const float lineR = 0.12f, lineG = 0.10f, lineB = 0.08f;

    void drawTriangle(float x1, float y1, float z1,
                      float x2, float y2, float z2,
                      float x3, float y3, float z3,
                      float r, float g, float b)
    {
        glColor3f(r, g, b);
        glBegin(GL_TRIANGLES);
            glVertex3f(x1, y1, z1);
            glVertex3f(x2, y2, z2);
            glVertex3f(x3, y3, z3);
        glEnd();
    }

    // Hair lock
    void drawHairLock(float rx1, float ry1, float rz1,
                      float rx2, float ry2, float rz2,
                      float tipX, float tipY, float tipZ,
                      float ridgeX, float ridgeY, float ridgeZ,
                      float r, float g, float b)
    {
        drawTriangle(rx1, ry1, rz1, ridgeX, ridgeY, ridgeZ, tipX, tipY, tipZ, r * 1.05f, g * 1.05f, b * 1.05f);
        drawTriangle(rx2, ry2, rz2, tipX, tipY, tipZ, ridgeX, ridgeY, ridgeZ, r * 0.95f, g * 0.95f, b * 0.95f);
        drawTriangle(rx1, ry1, rz1, tipX, tipY, tipZ, rx2, ry2, rz2, r * 0.75f, g * 0.75f, b * 0.75f);
        drawTriangle(rx1, ry1, rz1, rx2, ry2, rz2, ridgeX, ridgeY, ridgeZ, r * 0.85f, g * 0.85f, b * 0.85f);
    }

    // Head base
    void drawWatertightHeadBase(GLUquadric* quadric)
    {
        // Hair
        glPushMatrix();
            glTranslatef(0.0f, 0.20f, -0.02f);
            glScalef(0.44f, 0.48f, 0.44f);
            glColor3f(hairDarkR, hairDarkG, hairDarkB);
            gluSphere(quadric, 1.0, 20, 16);
        glPopMatrix();

        // Face
        glPushMatrix();
            glTranslatef(0.0f, 0.14f, 0.08f);
            glScalef(0.40f, 0.44f, 0.40f);
            glColor3f(skinR, skinG, skinB);
            gluSphere(quadric, 1.0, 24, 18);
        glPopMatrix();

        // Chin
        glPushMatrix();
            glTranslatef(0.0f, 0.02f, 0.16f);
            glRotatef(98.0f, 1.0f, 0.0f, 0.0f);
            glColor3f(skinR, skinG, skinB);
            gluCylinder(quadric, 0.26, 0.08, 0.22, 20, 4);
        glPopMatrix();

        // Chin tip
        glPushMatrix();
            glTranslatef(0.0f, -0.19f, 0.19f);
            glScalef(0.09f, 0.07f, 0.09f);
            glColor3f(skinR * 0.98f, skinG * 0.98f, skinB * 0.98f);
            gluSphere(quadric, 1.0, 14, 10);
        glPopMatrix();

        // Neck
        glPushMatrix();
            glTranslatef(0.0f, -0.05f, 0.02f);
            glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
            glColor3f(skinShadowR, skinShadowG, skinShadowB);
            gluCylinder(quadric, 0.18, 0.20, 0.26, 18, 2);
        glPopMatrix();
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
        drawTriangle(ifx, ify, ifz, ibx, iby, ibz, midInX, midInY, midInZ, earInnerR * 0.95f, earInnerG * 0.95f, earInnerB * 0.95f);
        drawTriangle(ibx, iby, ibz, otx, oty, otz, midInX, midInY, midInZ, earInnerR, earInnerG, earInnerB);
        drawTriangle(ifx, ify, ifz, midInX, midInY, midInZ, obx, oby, obz, earInnerR * 0.90f, earInnerG * 0.90f, earInnerB * 0.90f);

        // Outside
        drawTriangle(obx, oby, obz, midOutX, midOutY, midOutZ, midInX, midInY, midInZ, earOuterR * 0.88f, earOuterG * 0.88f, earOuterB * 0.88f);
        drawTriangle(midOutX, midOutY, midOutZ, otx, oty, otz, midInX, midInY, midInZ, earOuterR, earOuterG, earOuterB);

        // Back
        drawTriangle(obx, oby, obz, backMidX, backMidY, backMidZ, midOutX, midOutY, midOutZ, hairDarkR, hairDarkG, hairDarkB);
        drawTriangle(midOutX, midOutY, midOutZ, backMidX, backMidY, backMidZ, otx, oty, otz, hairBaseR, hairBaseG, hairBaseB);
        drawTriangle(ibx, iby, ibz, otx, oty, otz, backMidX, backMidY, backMidZ, hairBaseR * 0.95f, hairBaseG * 0.95f, hairBaseB * 0.95f);
        drawTriangle(ibx, iby, ibz, backMidX, backMidY, backMidZ, obx, oby, obz, hairDarkR * 0.90f, hairDarkG * 0.90f, hairDarkB * 0.90f);
    }

    // Top hair
    void drawTopknotAndPonytail(GLUquadric* quadric)
    {
        // Band
        glPushMatrix();
            glTranslatef(0.0f, 0.60f, -0.06f);
            glRotatef(-70.0f, 1.0f, 0.0f, 0.0f);
            glColor3f(bandR, bandG, bandB);
            gluCylinder(quadric, 0.16, 0.16, 0.10, 16, 2);
            gluDisk(quadric, 0.10, 0.16, 16, 2);
        glPopMatrix();

        // Bun
        glPushMatrix();
            glTranslatef(0.0f, 0.68f, -0.08f);
            glScalef(0.18f, 0.18f, 0.18f);
            glColor3f(hairLightR, hairLightG, hairLightB);
            gluSphere(quadric, 1.0, 12, 10);
        glPopMatrix();

        // Ponytail
        glPushMatrix();
            glTranslatef(0.0f, 0.62f, -0.14f);
            glRotatef(40.0f, 1.0f, 0.0f, 0.0f);
            glScalef(0.14f, 0.22f, 0.12f);
            glColor3f(hairBaseR, hairBaseG, hairBaseB);
            gluSphere(quadric, 1.0, 10, 8);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.38f, -0.28f);
            glRotatef(25.0f, 1.0f, 0.0f, 0.0f);
            glScalef(0.13f, 0.28f, 0.11f);
            glColor3f(hairDarkR, hairDarkG, hairDarkB);
            gluSphere(quadric, 1.0, 10, 8);
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, 0.08f, -0.34f);
            glRotatef(10.0f, 1.0f, 0.0f, 0.0f);
            glScalef(0.09f, 0.20f, 0.08f);
            glColor3f(hairBaseR * 0.9f, hairBaseG * 0.9f, hairBaseB * 0.9f);
            gluSphere(quadric, 1.0, 8, 6);
        glPopMatrix();
    }

    // Front hair
    void drawHairBangs()
    {
        // Hairline
        drawTriangle( 0.00f, 0.62f, 0.28f, -0.18f, 0.54f, 0.34f,  0.00f, 0.50f, 0.42f, hairDarkR, hairDarkG, hairDarkB);
        drawTriangle( 0.00f, 0.62f, 0.28f,  0.00f, 0.50f, 0.42f,  0.18f, 0.54f, 0.34f, hairDarkR, hairDarkG, hairDarkB);

        // Left bang
        drawHairLock( 0.00f, 0.50f, 0.42f,
                     -0.12f, 0.46f, 0.40f,
                     -0.05f, 0.29f, 0.47f,
                     -0.08f, 0.38f, 0.49f,
                     hairLightR, hairLightG, hairLightB);

        // Right bang
        drawHairLock( 0.12f, 0.46f, 0.40f,
                      0.00f, 0.50f, 0.42f,
                      0.05f, 0.30f, 0.47f,
                      0.08f, 0.39f, 0.49f,
                      hairLightR * 0.95f, hairLightG * 0.95f, hairLightB * 0.95f);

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
                     hairLightR, hairLightG, hairLightB);

        drawHairLock(-0.34f, 0.30f, 0.26f,
                     -0.30f, 0.12f, 0.22f,
                     -0.44f, 0.00f, 0.28f,
                     -0.38f, 0.08f, 0.31f,
                     hairDarkR, hairDarkG, hairDarkB);

        // Right side hair
        drawHairLock( 0.34f, 0.30f, 0.26f,
                      0.24f, 0.42f, 0.34f,
                      0.38f, 0.08f, 0.33f,
                      0.36f, 0.20f, 0.36f,
                      hairLightR * 0.95f, hairLightG * 0.95f, hairLightB * 0.95f);

        drawHairLock( 0.30f, 0.12f, 0.22f,
                      0.34f, 0.30f, 0.26f,
                      0.44f, 0.00f, 0.28f,
                      0.38f, 0.08f, 0.31f,
                      hairDarkR * 0.95f, hairDarkG * 0.95f, hairDarkB * 0.95f);
    }

    // Eye and brow
    void drawEyeAndBrow(float sign)
    {
        // Brow
        float bInX   = 0.06f * sign, bInY   = 0.25f, bInZ   = 0.485f;
        float bPeakX = 0.14f * sign, bPeakY = 0.27f, bPeakZ = 0.475f;
        float bOutX  = 0.22f * sign, bOutY  = 0.23f, bOutZ  = 0.450f;
        float bThick = 0.024f;

        drawTriangle(bInX,   bInY,          bInZ,
                     bPeakX, bPeakY + bThick, bPeakZ,
                     bPeakX, bPeakY,        bPeakZ,
                     browR, browG, browB);
        drawTriangle(bInX,   bInY,          bInZ,
                     bInX,   bInY + bThick * 0.8f, bInZ,
                     bPeakX, bPeakY + bThick, bPeakZ,
                     browR, browG, browB);
        drawTriangle(bPeakX, bPeakY,        bPeakZ,
                     bPeakX, bPeakY + bThick, bPeakZ,
                     bOutX,  bOutY,         bOutZ,
                     browR, browG, browB);

        // Eye
        float eInX  = 0.06f * sign, eInY  = 0.16f, eInZ  = 0.490f;
        float eTopX = 0.14f * sign, eTopY = 0.22f, eTopZ = 0.485f;
        float eOutX = 0.22f * sign, eOutY = 0.18f, eOutZ = 0.460f;
        float eBotX = 0.14f * sign, eBotY = 0.12f, eBotZ = 0.490f;

        drawTriangle(eInX,  eInY,  eInZ,
                     eTopX, eTopY, eTopZ,
                     eBotX, eBotY, eBotZ,
                     eyeScleraR, eyeScleraG, eyeScleraB);
        drawTriangle(eTopX, eTopY, eTopZ,
                     eOutX, eOutY, eOutZ,
                     eBotX, eBotY, eBotZ,
                     eyeScleraR, eyeScleraG, eyeScleraB);

        // Iris
        float iInX  = 0.10f * sign, iInY  = 0.165f, iInZ  = 0.494f;
        float iTopX = 0.14f * sign, iTopY = 0.215f, iTopZ = 0.492f;
        float iOutX = 0.18f * sign, iOutY = 0.170f, iOutZ = 0.480f;
        float iBotX = 0.14f * sign, iBotY = 0.125f, iBotZ = 0.494f;

        drawTriangle(iInX,  iInY,  iInZ,
                     iTopX, iTopY, iTopZ,
                     iBotX, iBotY, iBotZ,
                     eyeIrisR, eyeIrisG, eyeIrisB);
        drawTriangle(iTopX, iTopY, iTopZ,
                     iOutX, iOutY, iOutZ,
                     iBotX, iBotY, iBotZ,
                     eyeIrisR, eyeIrisG, eyeIrisB);

        // Pupil
        float pInX  = 0.12f * sign, pInY  = 0.17f, pInZ  = 0.497f;
        float pTopX = 0.14f * sign, pTopY = 0.19f, pTopZ = 0.496f;
        float pOutX = 0.16f * sign, pOutY = 0.17f, pOutZ = 0.488f;
        float pBotX = 0.14f * sign, pBotY = 0.15f, pBotZ = 0.497f;

        drawTriangle(pInX,  pInY,  pInZ,
                     pTopX, pTopY, pTopZ,
                     pBotX, pBotY, pBotZ,
                     eyePupilR, eyePupilG, eyePupilB);
        drawTriangle(pTopX, pTopY, pTopZ,
                     pOutX, pOutY, pOutZ,
                     pBotX, pBotY, pBotZ,
                     eyePupilR, eyePupilG, eyePupilB);

        // Highlight
        float hx = 0.13f * sign, hy = 0.195f, hz = 0.499f;
        drawTriangle(hx, hy, hz,
                     hx + 0.02f * sign, hy, hz,
                     hx, hy + 0.02f, hz,
                     1.0f, 1.0f, 1.0f);

        // Eyelash
        float lashH = 0.025f;
        drawTriangle(eInX,  eInY,         eInZ,
                     eTopX, eTopY + lashH, eTopZ,
                     eTopX, eTopY,        eTopZ,
                     eyeLashR, eyeLashG, eyeLashB);
        drawTriangle(eInX,  eInY,         eInZ,
                     eInX,  eInY + lashH * 0.7f, eInZ,
                     eTopX, eTopY + lashH, eTopZ,
                     eyeLashR, eyeLashG, eyeLashB);
        drawTriangle(eTopX, eTopY,        eTopZ,
                     eTopX, eTopY + lashH, eTopZ,
                     eOutX + 0.02f * sign, eOutY + lashH * 0.8f, eOutZ,
                     eyeLashR, eyeLashG, eyeLashB);
        drawTriangle(eTopX, eTopY,        eTopZ,
                     eOutX + 0.02f * sign, eOutY + lashH * 0.8f, eOutZ,
                     eOutX, eOutY,        eOutZ,
                     eyeLashR, eyeLashG, eyeLashB);

        // Cheek marks
        drawTriangle(0.23f * sign, 0.11f, 0.44f,
                     0.31f * sign, 0.10f, 0.39f,
                     0.23f * sign, 0.09f, 0.44f,
                     whiskerR, whiskerG, whiskerB);
        drawTriangle(0.31f * sign, 0.10f, 0.39f,
                     0.31f * sign, 0.08f, 0.39f,
                     0.23f * sign, 0.09f, 0.44f,
                     whiskerR, whiskerG, whiskerB);

        drawTriangle(0.21f * sign, 0.065f, 0.44f,
                     0.29f * sign, 0.050f, 0.39f,
                     0.21f * sign, 0.045f, 0.44f,
                     whiskerR, whiskerG, whiskerB);
        drawTriangle(0.29f * sign, 0.050f, 0.39f,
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
        drawTriangle(0.00f, 0.22f, 0.490f, -0.04f, 0.12f, 0.495f, 0.00f, 0.10f, 0.525f, skinR * 0.99f, skinG * 0.99f, skinB * 0.99f);
        drawTriangle(0.00f, 0.22f, 0.490f,  0.00f, 0.10f, 0.525f, 0.04f, 0.12f, 0.495f, skinR * 0.99f, skinG * 0.99f, skinB * 0.99f);

        drawTriangle( 0.00f,  0.10f,  0.528f,
                     -0.035f, 0.078f, 0.518f,
                      0.035f, 0.078f, 0.518f,
                      noseR, noseG, noseB);
        drawTriangle( 0.00f,  0.070f, 0.515f,
                      0.035f, 0.078f, 0.518f,
                     -0.035f, 0.078f, 0.518f,
                      noseR * 0.85f, noseG * 0.85f, noseB * 0.85f);

        // Mouth
        drawTriangle(-0.065f, 0.025f, 0.495f,
                      0.065f, 0.025f, 0.495f,
                      0.000f, 0.012f, 0.498f,
                      mouthR, mouthG, mouthB);
        drawTriangle(-0.035f, 0.005f, 0.490f,
                      0.035f, 0.005f, 0.490f,
                      0.000f, -0.010f, 0.485f,
                      skinShadowR, skinShadowG, skinShadowB);
    }

    // Wireframe
    void renderHeadBaseWireframe(GLUquadric* quadric)
    {
        drawWatertightHeadBase(quadric);
        drawHairBangs();
        drawFacetedEar( 1.0f);
        drawFacetedEar(-1.0f);
        drawTopknotAndPonytail(quadric);
    }

    // Head
    void renderHeadGeometry(GLUquadric* quadric)
    {
        drawWatertightHeadBase(quadric);
        drawFacialFeatures();
        drawHairBangs();
        drawFacetedEar( 1.0f);
        drawFacetedEar(-1.0f);
        drawTopknotAndPonytail(quadric);
    }
void drawHead()
{
    GLUquadric* quadric = gluNewQuadric();
    if (quadric == NULL) {
        return;
    }

    const GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    const GLboolean normalizeWasEnabled = glIsEnabled(GL_NORMALIZE);
    GLint previousShadeModel = GL_SMOOTH;
    glGetIntegerv(GL_SHADE_MODEL, &previousShadeModel);

    glDisable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    gluQuadricNormals(quadric, GLU_SMOOTH);

    glPushMatrix();
        glTranslatef(0.0f, -0.25f, 0.0f);
        glScalef(0.55f, 0.55f, 0.55f);

        // Solid
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(1.0f, 1.0f);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        renderHeadGeometry(quadric);
        glDisable(GL_POLYGON_OFFSET_FILL);

        // Lines
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glLineWidth(1.6f);
        glColor3f(lineR, lineG, lineB);
        renderHeadBaseWireframe(quadric);

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glPopMatrix();

    gluDeleteQuadric(quadric);

    if (lightingWasEnabled) {
        glEnable(GL_LIGHTING);
    }
    else {
        glDisable(GL_LIGHTING);
    }

    if (!normalizeWasEnabled) {
        glDisable(GL_NORMALIZE);
    }

    glShadeModel(previousShadeModel);
}


    // Color Palette based on Gemini_Generated_Image.jpeg
    // Skin (Neck & Upper Chest)
    const float bodySkinR          = 0.96f, bodySkinG          = 0.86f, bodySkinB          = 0.74f;

    // Inner White Shirt & Pleated Under-Robe
    const float innerWhiteR    = 0.94f, innerWhiteG    = 0.95f, innerWhiteB    = 0.97f;
    const float innerWhiteHiR  = 0.98f, innerWhiteHiG  = 0.99f, innerWhiteHiB  = 1.00f;
    const float innerWhiteDarkR= 0.82f, innerWhiteDarkG= 0.85f, innerWhiteDarkB= 0.89f;

    // Teal Outer Vest & Robe Flaps
    const float robeTealR      = 0.18f, robeTealG      = 0.54f, robeTealB      = 0.52f;
    const float robeTealLightR = 0.24f, robeTealLightG = 0.62f, robeTealLightB = 0.60f;
    const float robeTealDarkR  = 0.12f, robeTealDarkG  = 0.40f, robeTealDarkB  = 0.38f;
    const float robeTealDeepR  = 0.08f, robeTealDeepG  = 0.32f, robeTealDeepB  = 0.30f;

    // Red Collar Sash / Trim
    const float redTrimR       = 0.78f, redTrimG       = 0.20f, redTrimB       = 0.18f;
    const float redTrimLightR  = 0.86f, redTrimLightG  = 0.26f, redTrimLightB  = 0.22f;
    const float redTrimDarkR   = 0.60f, redTrimDarkG   = 0.14f, redTrimDarkB   = 0.12f;

    // Leather Belt & Gold Buckle
    const float leatherR       = 0.36f, leatherG       = 0.20f, leatherB       = 0.12f;
    const float leatherDarkR   = 0.26f, leatherDarkG   = 0.14f, leatherDarkB   = 0.08f;
    const float goldR          = 0.88f, goldG          = 0.72f, goldB          = 0.28f;
    const float goldDarkR      = 0.68f, goldDarkG      = 0.52f, goldDarkB      = 0.16f;

    // Tabard Hanging Sash
    const float tabardTealR    = 0.14f, tabardTealG    = 0.48f, tabardTealB    = 0.46f;
    const float tabardBorderR  = 0.78f, tabardBorderG  = 0.22f, tabardBorderB  = 0.18f;

    // Fox Tail
    const float tailOrangeR    = 0.88f, tailOrangeG    = 0.46f, tailOrangeB    = 0.16f;
    const float tailDarkR      = 0.74f, tailDarkG      = 0.36f, tailDarkB      = 0.10f;
    const float tailWhiteR     = 0.95f, tailWhiteG     = 0.92f, tailWhiteB     = 0.88f;

    // Wireframe Line Color
    const float bodyLineR = 0.12f, bodyLineG = 0.10f, bodyLineB = 0.08f;

    // Base primitive: Colored triangle
    void drawTri(float x1, float y1, float z1,
                 float x2, float y2, float z2,
                 float x3, float y3, float z3,
                 float r, float g, float b)
    {
        glColor3f(r, g, b);
        glBegin(GL_TRIANGLES);
            glVertex3f(x1, y1, z1);
            glVertex3f(x2, y2, z2);
            glVertex3f(x3, y3, z3);
        glEnd();
    }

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

        drawTri(x1, y1, z1, x2, y2, z2, cx, cy, cz, r * 1.06f, g * 1.06f, b * 1.06f);
        drawTri(x2, y2, z2, x3, y3, z3, cx, cy, cz, r * 0.94f, g * 0.94f, b * 0.94f);
        drawTri(x3, y3, z3, x1, y1, z1, cx, cy, cz, r * 0.86f, g * 0.86f, b * 0.86f);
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

        drawTri(x1, y1, z1, x2, y2, z2, cx, cy, cz, r * 1.08f, g * 1.08f, b * 1.08f);
        drawTri(x2, y2, z2, x3, y3, z3, cx, cy, cz, r * 0.96f, g * 0.96f, b * 0.96f);
        drawTri(x3, y3, z3, x4, y4, z4, cx, cy, cz, r * 0.88f, g * 0.88f, b * 0.88f);
        drawTri(x4, y4, z4, x1, y1, z1, cx, cy, cz, r * 1.02f, g * 1.02f, b * 1.02f);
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
                        innerWhiteHiR, innerWhiteHiG, innerWhiteHiB);

        // Subdivided Red Crossing Lapel (Split into 6 3D faceted triangles)
        drawTriRelief3( 0.08f, 0.66f, 0.152f,
                        0.16f, 0.66f, 0.140f,
                        0.08f, 0.48f, 0.195f,
                        0.005f, 0.0f, 0.010f,
                        redTrimLightR, redTrimLightG, redTrimLightB);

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
                        robeTealLightR * 1.05f, robeTealLightG * 1.05f, robeTealLightB * 1.05f);

        // Front-left shoulder cap: joins the neck-front edge to the outer shoulder.
        drawTriRelief3(-0.16f, 0.66f, 0.140f,
                       -0.50f, 0.62f, 0.000f,
                       -0.32f, 0.58f, 0.100f,
                       -0.010f, 0.0f, 0.020f,
                       robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3(-0.32f, 0.58f, 0.100f,
                       -0.50f, 0.62f, 0.000f,
                       -0.20f, 0.42f, 0.245f,
                        -0.015f, 0.01f, 0.020f,
                        robeTealLightR, robeTealLightG, robeTealLightB);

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
                       robeTealDarkR, robeTealDarkG, robeTealDarkB);

        // Right Clavicle & Shoulder Lapel
        drawTriRelief3( 0.16f, 0.66f, 0.140f,
                        0.00f, 0.50f, 0.190f,
                        0.32f, 0.58f, 0.100f,
                        0.01f, 0.01f, 0.018f,
                        robeTealLightR * 1.05f, robeTealLightG * 1.05f, robeTealLightB * 1.05f);

        // Front-right shoulder cap: mirrored neck-to-outer-shoulder closure.
        drawTriRelief3( 0.16f, 0.66f, 0.140f,
                        0.32f, 0.58f, 0.100f,
                        0.50f, 0.62f, 0.000f,
                         0.010f, 0.0f, 0.020f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.32f, 0.58f, 0.100f,
                        0.20f, 0.42f, 0.245f,
                        0.50f, 0.62f, 0.000f,
                        0.015f, 0.01f, 0.020f,
                        robeTealLightR, robeTealLightG, robeTealLightB);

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
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        // --- B. STERNUM CENTRAL DIAMOND (Subdivided into faceted starburst peaks) ---
        drawTriRelief3( 0.00f, 0.50f, 0.190f,
                       -0.20f, 0.42f, 0.245f,
                        0.00f, 0.34f, 0.250f,
                        -0.005f, 0.0f, 0.025f,
                        robeTealLightR * 1.1f, robeTealLightG * 1.1f, robeTealLightB * 1.1f);

        drawTriRelief3( 0.00f, 0.50f, 0.190f,
                        0.00f, 0.34f, 0.250f,
                        0.20f, 0.42f, 0.245f,
                        0.005f, 0.0f, 0.025f,
                        robeTealLightR * 1.1f, robeTealLightG * 1.1f, robeTealLightB * 1.1f);

        drawTriRelief3(-0.20f, 0.42f, 0.245f,
                       -0.18f, 0.34f, 0.220f,
                        0.00f, 0.34f, 0.250f,
                        -0.008f, 0.0f, 0.018f,
                        robeTealLightR, robeTealLightG, robeTealLightB);

        drawTriRelief3( 0.20f, 0.42f, 0.245f,
                        0.00f, 0.34f, 0.250f,
                        0.18f, 0.34f, 0.220f,
                        0.008f, 0.0f, 0.018f,
                        robeTealLightR, robeTealLightG, robeTealLightB);

        drawTriRelief3(-0.42f, 0.34f, 0.140f,
                       -0.18f, 0.34f, 0.220f,
                       -0.20f, 0.42f, 0.245f,
                        -0.015f, 0.0f, 0.015f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.42f, 0.34f, 0.140f,
                        0.20f, 0.42f, 0.245f,
                        0.18f, 0.34f, 0.220f,
                        0.015f, 0.0f, 0.015f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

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
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.00f, 0.24f, 0.240f,
                        0.00f, 0.14f, 0.200f,
                        0.10f, 0.24f, 0.235f,
                        0.0f, 0.0f, 0.015f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3(-0.10f, 0.24f, 0.235f,
                       -0.18f, 0.14f, 0.180f,
                        0.00f, 0.14f, 0.200f,
                        -0.005f, 0.0f, 0.015f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.10f, 0.24f, 0.235f,
                        0.00f, 0.14f, 0.200f,
                        0.18f, 0.14f, 0.180f,
                        0.005f, 0.0f, 0.015f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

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
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.18f, 0.34f, 0.220f,
                        0.18f, 0.14f, 0.180f,
                        0.34f, 0.14f, 0.100f,
                        0.012f, 0.0f, 0.010f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3(-0.42f, 0.34f, 0.140f,
                       -0.34f, 0.14f, 0.100f,
                       -0.18f, 0.34f, 0.220f,
                        -0.015f, 0.0f, 0.012f,
                        robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3( 0.42f, 0.34f, 0.140f,
                        0.18f, 0.34f, 0.220f,
                        0.34f, 0.14f, 0.100f,
                        0.015f, 0.0f, 0.012f,
                        robeTealDeepR, robeTealDeepG, robeTealDeepB);

        // --- D. SHOULDER TOPS & FLANKS ---
        drawTriRelief3(-0.16f, 0.66f, 0.140f, -0.16f, 0.66f, -0.140f, -0.34f, 0.64f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealLightR, robeTealLightG, robeTealLightB);
        drawTriRelief3(-0.16f, 0.66f, -0.140f, -0.50f, 0.62f,  0.000f, -0.34f, 0.64f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealLightR * 0.95f, robeTealLightG * 0.95f, robeTealLightB * 0.95f);
        drawTriRelief3(-0.16f, 0.66f,  0.140f, -0.34f, 0.64f,  0.000f, -0.50f, 0.62f, 0.000f, 0.0f, 0.01f, 0.0f, robeTealLightR, robeTealLightG, robeTealLightB);

        drawTriRelief3( 0.16f, 0.66f, 0.140f,  0.34f, 0.64f,  0.000f,  0.16f, 0.66f, -0.140f, 0.0f, 0.01f, 0.0f, robeTealLightR, robeTealLightG, robeTealLightB);
        drawTriRelief3( 0.16f, 0.66f, -0.140f,  0.34f, 0.64f,  0.000f,  0.50f, 0.62f,  0.000f, 0.0f, 0.01f, 0.0f, robeTealLightR * 0.95f, robeTealLightG * 0.95f, robeTealLightB * 0.95f);
        drawTriRelief3( 0.16f, 0.66f,  0.140f,  0.50f, 0.62f,  0.000f,  0.34f, 0.64f,  0.000f, 0.0f, 0.01f, 0.0f, robeTealLightR, robeTealLightG, robeTealLightB);

        drawTriRelief3(-0.50f, 0.62f, 0.000f, -0.34f, 0.34f, -0.060f, -0.42f, 0.34f, 0.140f, -0.01f, 0.0f, 0.0f, robeTealDarkR, robeTealDarkG, robeTealDarkB);
        drawTriRelief3( 0.50f, 0.62f, 0.000f,  0.42f, 0.34f, 0.140f,   0.34f, 0.34f, -0.060f,  0.01f, 0.0f, 0.0f, robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3(-0.42f, 0.34f, 0.140f, -0.34f, 0.34f, -0.060f, -0.34f, 0.14f, 0.100f, -0.01f, 0.0f, 0.0f, robeTealDeepR, robeTealDeepG, robeTealDeepB);
        drawTriRelief3(-0.34f, 0.34f, -0.060f, -0.30f, 0.14f, -0.080f, -0.34f, 0.14f, 0.100f, -0.01f, 0.0f, 0.0f, robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3( 0.42f, 0.34f, 0.140f,  0.34f, 0.14f, 0.100f,   0.34f, 0.34f, -0.060f,  0.01f, 0.0f, 0.0f, robeTealDeepR, robeTealDeepG, robeTealDeepB);
        drawTri( 0.34f, 0.34f, -0.060f,  0.34f, 0.14f, 0.100f,   0.30f, 0.14f, -0.080f, robeTealDeepR, robeTealDeepG, robeTealDeepB);

        // --- E. BACK TORSO (Subdivided outward towards the back: -Z direction) ---
        // Rear facing facets must extrude outwards in -Z (e.g. -0.012f) so they don't poke forward into the body
        drawTriRelief3(-0.16f, 0.66f, -0.140f,  0.00f, 0.66f, -0.155f,  0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.015f, robeTealDarkR, robeTealDarkG, robeTealDarkB);
        drawTriRelief3( 0.00f, 0.66f, -0.155f,  0.16f, 0.66f, -0.140f,  0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.015f, robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3(-0.16f, 0.66f, -0.140f,  0.00f, 0.34f, -0.160f, -0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.012f, robeTealDeepR, robeTealDeepG, robeTealDeepB);
        drawTriRelief3( 0.16f, 0.66f, -0.140f,  0.34f, 0.34f, -0.060f,  0.00f, 0.34f, -0.160f, 0.0f, 0.0f, -0.012f, robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3(-0.50f, 0.62f,  0.000f, -0.16f, 0.66f, -0.140f, -0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.010f, robeTealDarkR, robeTealDarkG, robeTealDarkB);
        drawTriRelief3( 0.50f, 0.62f,  0.000f,  0.34f, 0.34f, -0.060f,  0.16f, 0.66f, -0.140f, 0.0f, 0.0f, -0.010f, robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.00f, 0.34f, -0.160f, -0.18f, 0.24f, -0.150f,  0.00f, 0.14f, -0.140f, 0.0f, 0.0f, -0.012f, robeTealDarkR * 0.9f, robeTealDarkG * 0.9f, robeTealDarkB * 0.9f);
        drawTriRelief3( 0.00f, 0.34f, -0.160f,  0.00f, 0.14f, -0.140f,  0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.012f, robeTealDarkR * 0.9f, robeTealDarkG * 0.9f, robeTealDarkB * 0.9f);

        drawTriRelief3( 0.00f, 0.34f, -0.160f, -0.34f, 0.34f, -0.060f, -0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.010f, robeTealDeepR, robeTealDeepG, robeTealDeepB);
        drawTriRelief3( 0.00f, 0.34f, -0.160f,  0.18f, 0.24f, -0.150f,  0.34f, 0.34f, -0.060f, 0.0f, 0.0f, -0.010f, robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3(-0.18f, 0.24f, -0.150f, -0.30f, 0.14f, -0.080f,  0.00f, 0.14f, -0.140f, 0.0f, 0.0f, -0.010f, robeTealDeepR, robeTealDeepG, robeTealDeepB);
        drawTriRelief3( 0.18f, 0.24f, -0.150f,  0.00f, 0.14f, -0.140f,  0.30f, 0.14f, -0.080f, 0.0f, 0.0f, -0.010f, robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3(-0.34f, 0.34f, -0.060f, -0.30f, 0.14f, -0.080f, -0.18f, 0.24f, -0.150f, 0.0f, 0.0f, -0.008f, robeTealDarkR * 0.85f, robeTealDarkG * 0.85f, robeTealDarkB * 0.85f);
        drawTriRelief3( 0.34f, 0.34f, -0.060f,  0.18f, 0.24f, -0.150f,  0.30f, 0.14f, -0.080f, 0.0f, 0.0f, -0.008f, robeTealDarkR * 0.85f, robeTealDarkG * 0.85f, robeTealDarkB * 0.85f);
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
        drawTri(-0.18f, 0.02f, 0.180f,  0.00f, midY, 0.190f,  0.18f, 0.02f, 0.180f, leatherDarkR, leatherDarkG, leatherDarkB);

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
                          goldDarkR, goldDarkG, goldDarkB);
    }

    // ==============================================================
    // 4. SUBDIVIDED WATERTIGHT ROBE SKIRT (Multifaceted 3D Origami Flaps & Pleats)
    // ==============================================================
    void drawWatertightRobeSkirt(GLUquadric* quadric)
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
                        innerWhiteHiR, innerWhiteHiG, innerWhiteHiB);

        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.20f, -0.34f, 0.200f,
                       -0.10f, -0.34f, 0.225f,
                        -0.010f, 0.0f, 0.012f,
                        innerWhiteDarkR, innerWhiteDarkG, innerWhiteDarkB);

        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.10f, -0.34f, 0.225f,
                        0.00f,  0.02f, 0.180f,
                        -0.005f, 0.0f, 0.014f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.00f,  0.02f, 0.180f,
                        0.10f, -0.34f, 0.225f,
                        0.005f, 0.0f, 0.014f,
                        innerWhiteHiR, innerWhiteHiG, innerWhiteHiB);

        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.10f, -0.34f, 0.225f,
                        0.20f, -0.34f, 0.200f,
                        0.010f, 0.0f, 0.012f,
                        innerWhiteDarkR, innerWhiteDarkG, innerWhiteDarkB);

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
                        innerWhiteDarkR, innerWhiteDarkG, innerWhiteDarkB);

        drawTriRelief3( 0.00f, -0.34f, 0.205f,
                        0.00f, -0.70f, 0.220f,
                        0.11f, -0.70f, 0.240f,
                        0.0f, 0.0f, 0.012f,
                        innerWhiteHiR, innerWhiteHiG, innerWhiteHiB);

        drawTriRelief3( 0.00f, -0.34f, 0.205f,
                        0.11f, -0.70f, 0.240f,
                        0.10f, -0.34f, 0.225f,
                        0.006f, 0.0f, 0.018f,
                        innerWhiteHiR, innerWhiteHiG, innerWhiteHiB);

        drawTriRelief3(-0.10f, -0.34f, 0.225f,
                       -0.20f, -0.34f, 0.200f,
                       -0.22f, -0.70f, 0.220f,
                        -0.012f, 0.0f, 0.015f,
                        innerWhiteDarkR, innerWhiteDarkG, innerWhiteDarkB);

        drawTriRelief3(-0.10f, -0.34f, 0.225f,
                       -0.22f, -0.70f, 0.220f,
                       -0.11f, -0.70f, 0.240f,
                        -0.008f, 0.0f, 0.018f,
                        innerWhiteR, innerWhiteG, innerWhiteB);

        drawTriRelief3( 0.10f, -0.34f, 0.225f,
                        0.11f, -0.70f, 0.240f,
                        0.22f, -0.70f, 0.220f,
                        0.008f, 0.0f, 0.018f,
                        innerWhiteHiR, innerWhiteHiG, innerWhiteHiB);

        drawTriRelief3( 0.10f, -0.34f, 0.225f,
                        0.22f, -0.70f, 0.220f,
                        0.20f, -0.34f, 0.200f,
                        0.012f, 0.0f, 0.015f,
                        innerWhiteDarkR, innerWhiteDarkG, innerWhiteDarkB);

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
                        robeTealLightR, robeTealLightG, robeTealLightB);

        drawTriRelief3(-0.18f,  0.02f, 0.180f,
                       -0.34f,  0.02f, 0.100f,
                       -0.54f, -0.42f, 0.140f,
                        -0.020f, 0.0f, 0.015f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3(-0.54f, -0.42f, 0.140f,
                       -0.42f, -0.70f, 0.100f,
                       -0.36f, -0.36f, 0.190f,
                        -0.022f, 0.0f, 0.018f,
                        robeTealLightR * 0.95f, robeTealLightG * 0.95f, robeTealLightB * 0.95f);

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
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3(-0.30f,  0.02f, -0.080f,
                       -0.34f, -0.70f, -0.100f,
                       -0.54f, -0.42f,  0.140f,
                        -0.025f, 0.0f, 0.0f,
                        robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3(-0.54f, -0.42f,  0.140f,
                       -0.34f, -0.70f, -0.100f,
                       -0.42f, -0.70f,  0.100f,
                        -0.020f, 0.0f, 0.010f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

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
                        robeTealLightR, robeTealLightG, robeTealLightB);

        drawTriRelief3( 0.18f,  0.02f, 0.180f,
                        0.54f, -0.42f, 0.140f,
                        0.34f,  0.02f, 0.100f,
                        0.020f, 0.0f, 0.015f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.54f, -0.42f, 0.140f,
                        0.36f, -0.36f, 0.190f,
                        0.42f, -0.70f, 0.100f,
                        0.022f, 0.0f, 0.018f,
                        robeTealLightR * 0.95f, robeTealLightG * 0.95f, robeTealLightB * 0.95f);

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
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        drawTriRelief3( 0.30f,  0.02f, -0.080f,
                        0.54f, -0.42f,  0.140f,
                        0.34f, -0.70f, -0.100f,
                        0.025f, 0.0f, 0.0f,
                        robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3( 0.54f, -0.42f,  0.140f,
                        0.42f, -0.70f,  0.100f,
                        0.34f, -0.70f, -0.100f,
                        0.020f, 0.0f, 0.010f,
                        robeTealDarkR, robeTealDarkG, robeTealDarkB);

        // --- C. BACK ROBE COAT (Subdivided with 3D dorsal spine crease) ---
        drawTriRelief3(-0.30f,  0.02f, -0.080f,  0.00f,  0.02f, -0.140f,  0.00f, -0.34f, -0.165f, 0.0f, 0.0f, -0.015f, robeTealDarkR * 0.9f, robeTealDarkG * 0.9f, robeTealDarkB * 0.9f);
        drawTriRelief3(-0.30f,  0.02f, -0.080f,  0.00f, -0.34f, -0.165f, -0.34f, -0.70f, -0.100f, -0.01f, 0.0f, -0.012f, robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3( 0.00f,  0.02f, -0.140f,  0.30f,  0.02f, -0.080f,  0.00f, -0.34f, -0.165f, 0.0f, 0.0f, -0.015f, robeTealDarkR * 0.9f, robeTealDarkG * 0.9f, robeTealDarkB * 0.9f);
        drawTriRelief3( 0.30f,  0.02f, -0.080f,  0.34f, -0.70f, -0.100f,  0.00f, -0.34f, -0.165f, 0.01f, 0.0f, -0.012f, robeTealDeepR, robeTealDeepG, robeTealDeepB);

        drawTriRelief3( 0.00f, -0.34f, -0.165f,  0.00f, -0.70f, -0.180f, -0.34f, -0.70f, -0.100f, 0.0f, 0.0f, -0.015f, robeTealDarkR * 0.85f, robeTealDarkG * 0.85f, robeTealDarkB * 0.85f);
        drawTriRelief3( 0.00f, -0.34f, -0.165f,  0.34f, -0.70f, -0.100f,  0.00f, -0.70f, -0.180f, 0.0f, 0.0f, -0.015f, robeTealDarkR * 0.85f, robeTealDarkG * 0.85f, robeTealDarkB * 0.85f);

        // --- D. SKIRT BOTTOM SEAL (Completely seals underneath the skirt - NO HOLES) ---
        glBegin(GL_TRIANGLE_FAN);
            glColor3f(innerWhiteDarkR * 0.85f, innerWhiteDarkG * 0.85f, innerWhiteDarkB * 0.85f);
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
        glEnd();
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
        glPushMatrix();
        glTranslatef(0.0f, topY, rootZ);
        glRotatef(-18.0f, 1.0f, 0.0f, 0.0f);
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
            drawTriRelief3( 0.00f, segTop, z + 0.008f,  0.00f, segMid, z + 0.010f,  0.08f, segMid, z + 0.006f, 0.0f, 0.0f, 0.005f, goldDarkR, goldDarkG, goldDarkB);
            drawTriRelief3( 0.00f, segBot, z + 0.008f,  0.00f, segMid, z + 0.010f, -0.08f, segMid, z + 0.006f, 0.0f, 0.0f, 0.005f, goldR * 0.9f, goldG * 0.9f, goldB * 0.9f);
            drawTriRelief3( 0.00f, segBot, z + 0.008f,  0.08f, segMid, z + 0.006f,  0.00f, segMid, z + 0.010f, 0.0f, 0.0f, 0.005f, goldDarkR * 0.9f, goldDarkG * 0.9f, goldDarkB * 0.9f);
        }

        glPopMatrix();
    }

    // ==============================================================
    // 6. BIG FLUFFY FOX TAIL (Anchored cleanly behind the back coat, ZERO penetration)
    // ==============================================================
    void drawFoxTail(GLUquadric* quadric)
    {
        // Root section: Back coat is at z ~ -0.165, root is placed cleanly at z = -0.22, y = -0.10
        // Angled back-downwards away from the body
        glPushMatrix();
            glTranslatef(0.0f, -0.10f, -0.22f);
            glRotatef(50.0f, 1.0f, 0.0f, 0.0f);
            glScalef(0.12f, 0.12f, 0.16f);
            glColor3f(tailDarkR, tailDarkG, tailDarkB);
            gluSphere(quadric, 1.0, 14, 10);
        glPopMatrix();

        // Thick mid-body of the tail: Extends to z = -0.44, y = -0.26
        // completely outside and behind the skirt hem (skirt back is at z = -0.18)
        glPushMatrix();
            glTranslatef(0.08f, -0.26f, -0.44f);
            glRotatef(35.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(15.0f, 0.0f, 1.0f, 0.0f);
            glScalef(0.18f, 0.22f, 0.32f);
            glColor3f(tailOrangeR, tailOrangeG, tailOrangeB);
            gluSphere(quadric, 1.0, 16, 12);
        glPopMatrix();

        // Fluffy transition segment: Sweeping back to z = -0.70
        glPushMatrix();
            glTranslatef(0.16f, -0.22f, -0.70f);
            glRotatef(15.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(25.0f, 0.0f, 1.0f, 0.0f);
            glScalef(0.17f, 0.20f, 0.28f);
            glColor3f(tailOrangeR * 1.05f, tailOrangeG * 1.05f, tailOrangeB * 1.05f);
            gluSphere(quadric, 1.0, 16, 12);
        glPopMatrix();

        // Tail Tip: White fur tip curling up at z = -0.92
        glPushMatrix();
            glTranslatef(0.24f, -0.06f, -0.92f);
            glRotatef(-15.0f, 1.0f, 0.0f, 0.0f);
            glRotatef(35.0f, 0.0f, 1.0f, 0.0f);
            glScalef(0.13f, 0.15f, 0.24f);
            glColor3f(tailWhiteR, tailWhiteG, tailWhiteB);
            gluSphere(quadric, 1.0, 14, 10);
        glPopMatrix();
    }

    // Render entire body geometry
    void renderBodyGeometry(GLUquadric* quadric)
    {
        drawWatertightNeck();
        drawWatertightTorso();
        drawWatertightBelt();
        drawWatertightRobeSkirt(quadric);
        drawFrontTabard();
        drawFoxTail(quadric);
    }
void drawBody()
{
    GLUquadric* quadric = gluNewQuadric();
    if (quadric == NULL) {
        return;
    }

    const GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    const GLboolean normalizeWasEnabled = glIsEnabled(GL_NORMALIZE);
    GLint previousShadeModel = GL_SMOOTH;
    glGetIntegerv(GL_SHADE_MODEL, &previousShadeModel);

    glDisable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    gluQuadricNormals(quadric, GLU_SMOOTH);

    glPushMatrix();
        // Body size
        glTranslatef(0.0f, 0.05f, 0.0f);
        glScalef(0.72f, 0.65f, 0.78f);

        // PASS 1: Solid Polygons with polygon offset
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(1.0f, 1.0f);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        renderBodyGeometry(quadric);
        glDisable(GL_POLYGON_OFFSET_FILL);

        // PASS 2: Crisp Polygonal Wireframe Edges
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glLineWidth(1.5f);
        glColor3f(bodyLineR, bodyLineG, bodyLineB);
        renderBodyGeometry(quadric);

        // Restore fill mode
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glPopMatrix();

    gluDeleteQuadric(quadric);

    if (lightingWasEnabled) {
        glEnable(GL_LIGHTING);
    }
    else {
        glDisable(GL_LIGHTING);
    }

    if (!normalizeWasEnabled) {
        glDisable(GL_NORMALIZE);
    }

    glShadeModel(previousShadeModel);
}

void drawRock(GLUquadric* quadric, float wristX, float wristY, float wristZ, float side)
{
    glPushMatrix();
        glTranslatef(wristX + side * 0.018f, wristY - 0.010f, wristZ + 0.010f);
        glScalef(0.085f, 0.075f, 0.070f);
        glColor3f(0.96f, 0.86f, 0.74f);
        gluSphere(quadric, 1.0, 12, 8);
    glPopMatrix();
}

// Arm
void drawArm(GLUquadric* quadric,float shoulderX, float shoulderY, float shoulderZ,float elbowX, float elbowY, float elbowZ,float wristX, float wristY, float wristZ, float side, float armTurn, float lowerArmTurn){
    glPushMatrix();
        glTranslatef(shoulderX - side * 0.020f, shoulderY, shoulderZ);
        glColor3f(0.24f, 0.62f, 0.60f);
        gluSphere(quadric, 0.105, 12, 8);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(shoulderX, shoulderY, shoulderZ);
        glRotatef(armTurn, 0.0f, 0.0f, 1.0f);
        glTranslatef(-shoulderX, -shoulderY, -shoulderZ);

    glPushMatrix();
        glTranslatef(shoulderX, shoulderY, shoulderZ);
        glRotatef(75.5f, 0.35f, side * 0.14f, 0.0f);
        glColor3f(0.18f, 0.54f, 0.52f);
        gluCylinder(quadric, 0.105, 0.11, 0.39, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.39f);
        gluDisk(quadric, 0.0, 0.11, 12, 1);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(elbowX, elbowY, elbowZ);
        glColor3f(0.24f, 0.62f, 0.60f);
        gluSphere(quadric, 0.115, 12, 8);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(elbowX, elbowY, elbowZ);
        glRotatef(lowerArmTurn, 1.0f, 0.0f, 0.0f);
        glTranslatef(-elbowX, -elbowY, -elbowZ);

    glPushMatrix();
        glTranslatef(elbowX, elbowY, elbowZ);
        glRotatef(21.4f, 0.17f, -side * 0.06f, 0.0f);
        glColor3f(0.12f, 0.40f, 0.38f);
        gluCylinder(quadric, 0.105, 0.08, 0.494, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.494f);
        gluDisk(quadric, 0.0, 0.08, 12, 1);
    glPopMatrix();

    drawRock(quadric, wristX, wristY, wristZ, side);
    glPopMatrix();
    glPopMatrix();
}

void drawLeftArm(GLUquadric* quadric)
{
    drawArm(quadric,
            -0.38f, 0.45f, 0.00f,
            -0.52f, 0.10f, 0.10f,
            -0.46f, -0.07f, 0.56f,
            -1.0f, leftArmTurn, leftLowerArmTurn);
}

void drawRightArm(GLUquadric* quadric)
{
    drawArm(quadric,
             0.38f, 0.45f, 0.00f,
             0.52f, 0.10f, 0.10f,
             0.46f, -0.07f, 0.56f,
             1.0f, rightArmTurn, rightLowerArmTurn);
}

void drawArms()
{
    GLUquadric* quadric = gluNewQuadric();
    if (quadric == NULL) return;

    gluQuadricNormals(quadric, GLU_SMOOTH);
    drawLeftArm(quadric);
    drawRightArm(quadric);
    gluDeleteQuadric(quadric);
}

void drawBoot(GLUquadric* quadric,
                     float ankleX, float ankleY, float ankleZ)
{
    const float bootR = 0.20f, bootG = 0.29f, bootB = 0.30f;
    const float bootDarkR = 0.12f, bootDarkG = 0.20f, bootDarkB = 0.22f;
    const float trimR = 0.42f, trimG = 0.52f, trimB = 0.53f;

    // Boot shaft
    glPushMatrix();
        glTranslatef(ankleX, ankleY + 0.045f, ankleZ);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(bootR, bootG, bootB);
        gluCylinder(quadric, 0.100, 0.115, 0.160, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.160f);
        gluDisk(quadric, 0.0, 0.115, 12, 1);
    glPopMatrix();

    // Boot cuff
    glPushMatrix();
        glTranslatef(ankleX, ankleY + 0.055f, ankleZ);
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glColor3f(trimR, trimG, trimB);
        gluCylinder(quadric, 0.115, 0.115, 0.050, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.050f);
        gluDisk(quadric, 0.0, 0.115, 12, 1);
    glPopMatrix();

    // Boot front
    glPushMatrix();
        glTranslatef(ankleX, ankleY - 0.125f, ankleZ + 0.125f);
        glScalef(0.135f, 0.085f, 0.220f);
        glColor3f(bootDarkR, bootDarkG, bootDarkB);
        gluSphere(quadric, 1.0, 12, 8);
    glPopMatrix();
}

// Leg
void drawLeg(GLUquadric* quadric,
                    float hipX, float hipY, float hipZ,
                    float kneeX, float kneeY, float kneeZ,
                    float ankleX, float ankleY, float ankleZ)
{
    glPushMatrix();
        glTranslatef(hipX, hipY, hipZ);
        glRotatef(85.8f, 1.0f, 0.0f, 0.0f);
        glColor3f(0.16f, 0.48f, 0.46f);
        gluCylinder(quadric, 0.17, 0.13, 0.541, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.541f);
        gluDisk(quadric, 0.0, 0.13, 12, 1);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(kneeX, kneeY, kneeZ);
        glColor3f(0.22f, 0.58f, 0.56f);
        gluSphere(quadric, 0.13, 12, 8);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(kneeX, kneeY, kneeZ);
        glRotatef(84.8f, 1.0f, 0.0f, 0.0f);
        glColor3f(0.10f, 0.36f, 0.34f);
        gluCylinder(quadric, 0.115, 0.085, 0.663, 12, 1);
        glTranslatef(0.0f, 0.0f, 0.663f);
        gluDisk(quadric, 0.0, 0.085, 12, 1);
    glPopMatrix();

    drawBoot(quadric, ankleX, ankleY, ankleZ);
}

void drawLeftLeg(GLUquadric* quadric)
{
    drawLeg(quadric,
            -0.18f, 0.62f, 0.00f,
            -0.18f, 0.08f, 0.04f,
            -0.18f, -0.58f, 0.10f);
}

void drawRightLeg(GLUquadric* quadric)
{
    drawLeg(quadric,
             0.18f, 0.62f, 0.00f,
             0.18f, 0.08f, 0.04f,
             0.18f, -0.58f, 0.10f);
}

void drawLegs()
{
    GLUquadric* quadric = gluNewQuadric();
    if (quadric == NULL) return;

    gluQuadricNormals(quadric, GLU_SMOOTH);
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
    glPushMatrix();
        glScalef(characterScale, characterScale, characterScale);
        drawBody();
        drawArms();

        glPushMatrix();
            glTranslatef(0.0f, 0.48f, 0.0f);
            glRotatef(headLeftRight, 0.0f, 1.0f, 0.0f);
            glRotatef(headUpDown, 1.0f, 0.0f, 0.0f);
            glTranslatef(0.0f, 0.40f, 0.0f);
            drawHead();
        glPopMatrix();

        glPushMatrix();
            glTranslatef(0.0f, -0.80f, 0.0f);
            glScalef(bodyScaleX, bodyScaleY, bodyScaleZ);
            drawLegs();
        glPopMatrix();

        if (holdSword) {
            glPushMatrix();
                glTranslatef(0.38f, 0.45f, 0.0f);
                glRotatef(rightArmTurn, 0.0f, 0.0f, 1.0f);
                glTranslatef(-0.38f, -0.45f, 0.0f);
                glTranslatef(0.52f, 0.10f, 0.10f);
                glRotatef(rightLowerArmTurn, 1.0f, 0.0f, 0.0f);
                glTranslatef(-0.52f, -0.10f, -0.10f);
                glTranslatef(0.478f, -0.10f, 0.57f);
                glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
                glTranslatef(0.0f, 0.361f, 0.0f);
                glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
                glScalef(0.80f, 0.80f, 0.80f);
				glColor3f(0.78f, 0.80f, 0.84f);
                drawSword();
            glPopMatrix();
        }
    glPopMatrix();
}
