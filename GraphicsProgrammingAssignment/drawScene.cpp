#include "main.hpp"
#include "textureManager.hpp"

static SkyTime skyTime = SkyTime::Day;

static const ManagedTextureSlot skyFaces[][6] = {
        {TEXTURE_SKY_BACK, TEXTURE_SKY_FRONT, TEXTURE_SKY_LEFT,
         TEXTURE_SKY_RIGHT, TEXTURE_SKY_TOP, TEXTURE_SKY_BOTTOM},
        {TEXTURE_SKY_DUSK_BACK, TEXTURE_SKY_DUSK_FRONT, TEXTURE_SKY_DUSK_LEFT,
         TEXTURE_SKY_DUSK_RIGHT, TEXTURE_SKY_DUSK_TOP, TEXTURE_SKY_DUSK_BOTTOM},
        {TEXTURE_SKY_NIGHT_BACK, TEXTURE_SKY_NIGHT_FRONT, TEXTURE_SKY_NIGHT_LEFT,
         TEXTURE_SKY_NIGHT_RIGHT, TEXTURE_SKY_NIGHT_TOP, TEXTURE_SKY_NIGHT_BOTTOM},
    };

    static void drawSkyFace(ManagedTextureSlot slot, const GLfloat (&corners)[4][3])
    {
        // Sample the edge texels without wrapping to the opposite edge of a face.
        const float edge = 0.5f / 512.0f;
        const GLfloat uv[4][2] = {
            {edge, edge}, {1.0f - edge, edge},
            {1.0f - edge, 1.0f - edge}, {edge, 1.0f - edge}
        };

        bindTexture(slot);
        const GLboolean surfaceLightingEnabled_1 = glIsEnabled(GL_LIGHTING);
        glDisable(GL_LIGHTING);
        glBegin(GL_QUADS);
        for (int i = 0; i < 4; ++i) {
            glTexCoord2f(uv[i][0], uv[i][1]);
            glVertex3f(corners[i][0], corners[i][1], corners[i][2]);
        }
        glEnd();
        if (surfaceLightingEnabled_1) glEnable(GL_LIGHTING);
    }

    static void drawSky(float cameraAngle)
    {
        const float s = 10.0f;
        const bool lightingWasEnabled = isModelLightingEnabled();

        glDisable(GL_DEPTH_TEST);
        setModelLightingEnabled(false);
        surfaceColor(1.0f, 1.0f, 1.0f);

        // In orthographic mode, select the inward faces visible along the view axis.
        const bool perspective = usesPerspectiveProjection();
        const float radians = cameraAngle * 3.14159265f / 180.0f;
        const float frontToBack = cosf(radians);
        const float leftToRight = sinf(radians);
        const auto& faces = skyFaces[static_cast<int>(skyTime)];
        if (perspective || frontToBack > 0.0f) {
            drawSkyFace(faces[0], {{-s,-s,-s}, { s,-s,-s}, { s, s,-s}, {-s, s,-s}});
        }
        if (perspective || frontToBack < 0.0f) {
            drawSkyFace(faces[1], {{ s,-s, s}, {-s,-s, s}, {-s, s, s}, { s, s, s}});
        }
        if (perspective || leftToRight < 0.0f) {
            drawSkyFace(faces[2], {{-s,-s, s}, {-s,-s,-s}, {-s, s,-s}, {-s, s, s}});
        }
        if (perspective || leftToRight > 0.0f) {
            drawSkyFace(faces[3], {{ s,-s,-s}, { s,-s, s}, { s, s, s}, { s, s,-s}});
        }
        if (perspective) {
            drawSkyFace(faces[4], {{-s, s,-s}, { s, s,-s}, { s, s, s}, {-s, s, s}});
            drawSkyFace(faces[5], {{-s,-s, s}, { s,-s, s}, { s,-s,-s}, {-s,-s,-s}});
        } else if (getCameraPitchAngle() > 0.0f) {
            drawSkyFace(faces[5], {{-s,-s, s}, { s,-s, s}, { s,-s,-s}, {-s,-s,-s}});
        } else if (getCameraPitchAngle() < 0.0f) {
            drawSkyFace(faces[4], {{-s, s,-s}, { s, s,-s}, { s, s, s}, {-s, s, s}});
        }

        unbindTexture();
		if (skyTime == SkyTime::Night) {
			glPointSize(3.0f);
			surfaceColor(1.0f, 0.96f, 0.78f);
			const GLboolean surfaceLightingEnabled_2 = glIsEnabled(GL_LIGHTING);
			glDisable(GL_LIGHTING);
			glBegin(GL_POINTS);
				glVertex3f(-7.0f, 6.0f, -9.9f);
				glVertex3f(-4.2f, 7.5f, -9.9f);
				glVertex3f(-1.0f, 5.2f, -9.9f);
				glVertex3f(2.5f, 7.0f, -9.9f);
				glVertex3f(6.4f, 4.8f, -9.9f);
				glVertex3f(0.8f, 2.8f, -9.9f);
			glEnd();
			if (surfaceLightingEnabled_2) glEnable(GL_LIGHTING);
			glPointSize(1.0f);
		}
        glEnable(GL_DEPTH_TEST);
        if (lightingWasEnabled) {
            setModelLightingEnabled(true);
        }
    }

    static void drawFloor()
    {
        const float floorY = -0.98f;
        const float floorExtent = 100.0f;

        // Draw an opaque ground plane large enough to fill the camera view.
        if (bindTexture(TEXTURE_GRASS_TILE)) {
            surfaceColor(1.0f, 1.0f, 1.0f);
        } else {
            surfaceColor(0.28f, 0.42f, 0.22f);
        }
        surfaceNormal(0.0f, 1.0f, 0.0f);
        const GLboolean surfaceLightingEnabled_3 = glIsEnabled(GL_LIGHTING);
        glDisable(GL_LIGHTING);
        glBegin(GL_QUADS);
            glTexCoord2f(0.0f, 0.0f);
            glVertex3f(-floorExtent, floorY, -floorExtent);
            glTexCoord2f(0.0f, 100.0f);
            glVertex3f(-floorExtent, floorY,  floorExtent);
            glTexCoord2f(100.0f, 100.0f);
            glVertex3f( floorExtent, floorY,  floorExtent);
            glTexCoord2f(100.0f, 0.0f);
            glVertex3f( floorExtent, floorY, -floorExtent);
        glEnd();
        if (surfaceLightingEnabled_3) glEnable(GL_LIGHTING);
        unbindTexture();
    }

    static void drawStone(float x, float z, float size, float height, float angle)
    {
        const GLfloat edge[6][2] = {
            {-0.8f, -0.1f}, {-0.4f, -0.7f}, {0.5f, -0.6f},
            {0.9f, 0.0f}, {0.5f, 0.7f}, {-0.5f, 0.6f}
        };

        glPushMatrix();
        glTranslatef(x, -0.98f, z);
        glRotatef(angle, 0.0f, 1.0f, 0.0f);
        glScalef(size, height, size * 0.85f);
        surfaceColor(0.55f, 0.53f, 0.49f);

        surfaceNormal(0.0f, 1.0f, 0.0f);
        const GLboolean surfaceLightingEnabled_4 = glIsEnabled(GL_LIGHTING);
        glDisable(GL_LIGHTING);
        glBegin(GL_POLYGON);
        for (int i = 5; i >= 0; --i) {
            glVertex3f(edge[i][0], 0.5f, edge[i][1]);
        }
        glEnd();
        if (surfaceLightingEnabled_4) glEnable(GL_LIGHTING);

        for (int i = 0; i < 6; ++i) {
            int next = (i + 1) % 6;
            surfaceNormal(edge[next][1] - edge[i][1], 0.0f,
                       -(edge[next][0] - edge[i][0]));
            const GLboolean surfaceLightingEnabled_5 = glIsEnabled(GL_LIGHTING);
            glDisable(GL_LIGHTING);
            glBegin(GL_POLYGON);
                glVertex3f(edge[i][0], 0.5f, edge[i][1]);
                glVertex3f(edge[next][0], 0.5f, edge[next][1]);
                glVertex3f(edge[next][0] * 1.15f, 0.0f, edge[next][1] * 1.15f);
                glVertex3f(edge[i][0] * 1.15f, 0.0f, edge[i][1] * 1.15f);
            glEnd();
            if (surfaceLightingEnabled_5) glEnable(GL_LIGHTING);
        }

        surfaceColor(0.35f, 0.34f, 0.32f);
        glLineWidth(1.0f);
        const GLboolean surfaceLightingEnabled_6 = glIsEnabled(GL_LIGHTING);
        glDisable(GL_LIGHTING);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 6; ++i) {
            glVertex3f(edge[i][0], 0.51f, edge[i][1]);
        }
        glEnd();
        if (surfaceLightingEnabled_6) glEnable(GL_LIGHTING);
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
        surfaceNormal(0.25f, 0.95f, 0.0f);
        for (int blade = 0; blade < 2; ++blade) {
            const GLboolean surfaceLightingEnabled_7 = glIsEnabled(GL_LIGHTING);
            glDisable(GL_LIGHTING);
            glBegin(GL_TRIANGLES);
                glVertex3f(-0.08f, 0.0f, 0.0f);
                glVertex3f(0.08f, 0.0f, 0.0f);
                glVertex3f(0.0f, 0.38f, 0.0f);
            glEnd();
            if (surfaceLightingEnabled_7) glEnable(GL_LIGHTING);
            glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        }
        glPopMatrix();
    }

    static void drawPathEdge()
    {
        surfaceColor(0.48f, 0.44f, 0.37f);
        surfaceNormal(0.0f, 1.0f, 0.0f);
        const GLboolean surfaceLightingEnabled_8 = glIsEnabled(GL_LIGHTING);
        glDisable(GL_LIGHTING);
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
        if (surfaceLightingEnabled_8) glEnable(GL_LIGHTING);
    }
void setSkyTime(SkyTime time)
{
    skyTime = time;
    setLightingTime(time);
}

void drawScene(float cameraAngle)
{
	drawSky(cameraAngle);
	glPushMatrix();
	drawFloor();
	drawPathEdge();
	for (int i = 0; i < 160; ++i) {
		float x = ((i * 37) % 163 - 81) * 0.11f;
		float z = ((i * 53 + i * i * 7) % 163 - 81) * 0.11f;
		float size = 0.17f + (i % 6) * 0.035f;
		float height = size * (0.65f + (i % 5) * 0.13f);
		if (x < -0.8f || x > 0.8f || z < -0.8f || z > 0.8f) {
		drawStone(x, z, size, height, (i * 47) % 360);
		}
	}
	for (int i = 0; i < 420; ++i) {
		float x = ((i * 71 + i * i * 3) % 421 - 210) * 0.043f;
		float z = ((i * 47 + i * i * 11) % 421 - 210) * 0.043f;
		float size = 0.65f + (i % 7) * 0.12f;
		drawGrassBlade(x, z, (i * 43) % 180, size);
	}
	glPopMatrix();
}
