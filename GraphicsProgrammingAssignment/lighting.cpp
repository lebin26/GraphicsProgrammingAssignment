#include "main.hpp"

static bool useLighting = true;
static SkyTime currentLightingTime = SkyTime::Day;
static bool shading = true;
static bool isDrawingFace = false;

static GLfloat ambientLights[3][4] = {
    {0.07f, 0.07f, 0.08f, 1},
    {0.07f, 0.05f, 0.07f, 1},
    {0.01f, 0.02f, 0.04f, 1}
};
static GLfloat diffuseLights[3][4] = {
    {0.85f, 0.81f, 0.72f, 1},
    {0.88f, 0.52f, 0.32f, 1},
    {0.35f, 0.46f, 0.65f, 1}
};
static GLfloat lightPositions[3][4] = {
    {-0.80f, 1.20f, 0.90f, 0},
    {-1.00f, 0.35f, 0.45f, 0},
    { 0.85f, 1.00f, 0.30f, 0}
};

struct LightingVector { float x, y, z; };
static LightingVector lightDirection{}, normal{0,0,1}, color{1,1,1};

static LightingVector unit(LightingVector v)
{
    const float length = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
    if (length == 0) return {};
    return {v.x/length, v.y/length, v.z/length};
}

static void submitColor()
{
    const int lightingIndex = static_cast<int>(currentLightingTime);
    if (isDrawingFace && useLighting) {
        glColor3f(color.x * (0.50f + 0.50f * diffuseLights[lightingIndex][0]),
                  color.y * (0.50f + 0.50f * diffuseLights[lightingIndex][1]),
                  color.z * (0.50f + 0.50f * diffuseLights[lightingIndex][2]));
        return;
    }
    if (!shading) {
        glColor3f(color.x, color.y, color.z);
        return;
    }
    const LightingVector direction = unit(lightDirection);
    const float diffuse = fmaxf(0, normal.x*direction.x + normal.y*direction.y + normal.z*direction.z);
    auto brightness = [&](int channel) {
        return 0.2f + ambientLights[lightingIndex][channel] + diffuse * diffuseLights[lightingIndex][channel];
    };
    glColor3f(color.x*brightness(0), color.y*brightness(1), color.z*brightness(2));
}
void surfaceColor(float r, float g, float b)
{
    color = {r,g,b};
    submitColor();
}

void surfaceNormal(float x, float y, float z)
{
    normal = unit({x,y,z});
    submitColor();
}

void applyQuadricLight()
{
    if (!shading) {
        submitColor();
        return;
    }
    const GLfloat materialColor[4] = {color.x, color.y, color.z, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialColor);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialColor);
    glMaterialfv(GL_BACK, GL_AMBIENT, materialColor);
    glMaterialfv(GL_BACK, GL_DIFFUSE, materialColor);
}
void applyLighting()
{
    const int lightingIndex = static_cast<int>(currentLightingTime);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLights[lightingIndex]);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLights[lightingIndex]);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPositions[lightingIndex]);
    lightDirection = unit({lightPositions[lightingIndex][0], lightPositions[lightingIndex][1], lightPositions[lightingIndex][2]});
    shading = useLighting;
    if (useLighting) {
        glEnable(GL_LIGHTING);
    } else {
        glDisable(GL_LIGHTING);
    }
}

void setLightingTime(SkyTime time)
{
    currentLightingTime = time;
}

bool isModelLightingEnabled()
{
    return useLighting;
}

void setModelLightingEnabled(bool enabled)
{
    shading = enabled;
    if (enabled) {
        glEnable(GL_LIGHTING);
    } else {
        glDisable(GL_LIGHTING);
    }
}

void toggleLighting()
{
    useLighting = !useLighting;
}

void setFaceShading(bool enabled)
{
    isDrawingFace = enabled;
    setModelLightingEnabled(useLighting && !enabled);
}

void adjustLightPosition(float x, float y, float z)
{
    const int lightingIndex = static_cast<int>(currentLightingTime);
    lightPositions[lightingIndex][0] += x;
    lightPositions[lightingIndex][1] += y;
    lightPositions[lightingIndex][2] += z;
}
