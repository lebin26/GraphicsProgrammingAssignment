#include "main.hpp"

static bool lightingEnabled = true;
static SkyTime lightingTime = SkyTime::Day;

struct LightPreset {
    GLfloat ambient[4];
    GLfloat diffuse[4];
    GLfloat direction[4];
};

// 依次对应白天、傍晚和黑夜。方向的第四项为 0，表示平行光。
static LightPreset presets[] = {
    {{0.07f, 0.07f, 0.08f, 1}, {0.85f, 0.81f, 0.72f, 1}, {-0.80f, 1.20f, 0.90f, 0}},
    {{0.07f, 0.05f, 0.07f, 1}, {0.88f, 0.52f, 0.32f, 1}, {-1.00f, 0.35f, 0.45f, 0}},
    {{0.01f, 0.02f, 0.04f, 1}, {0.35f, 0.46f, 0.65f, 1}, { 0.85f, 1.00f, 0.30f, 0}}
};
namespace {
    struct Vector { float x, y, z; };
    Vector unit(Vector v)
    {
        const float length = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
        if (length == 0) return {};
        return {v.x/length, v.y/length, v.z/length};
    }

    Vector lightDirection{}, normal{0,0,1}, color{1,1,1};
    bool surfaceActive = false;
    bool shading = true;
    bool drawingFace = false;

    void submitColor()
    {
        if (drawingFace && lightingEnabled) {
            // Give the skin and its painted features the same soft daylight, dusk or night tint.
            const auto& light = presets[static_cast<int>(lightingTime)];
            glColor3f(color.x * (0.50f + 0.50f * light.diffuse[0]),
                      color.y * (0.50f + 0.50f * light.diffuse[1]),
                      color.z * (0.50f + 0.50f * light.diffuse[2]));
            return;
        }
        if (!shading) {
            glColor3f(color.x, color.y, color.z);
            return;
        }
        const auto& light = presets[static_cast<int>(lightingTime)];
        const Vector d = unit(lightDirection);
        const float diffuse = fmaxf(0, normal.x*d.x + normal.y*d.y + normal.z*d.z);
        auto brightness = [&](int channel) {
            return 0.2f + light.ambient[channel] + diffuse * light.diffuse[channel];
        };
        glColor3f(color.x*brightness(0), color.y*brightness(1), color.z*brightness(2));
    }
}

void surfaceColor(float r, float g, float b)
{
    color = {r,g,b};
    if (surfaceActive) submitColor();
}

void surfaceNormal(float x, float y, float z)
{
    normal = unit({x,y,z});
    if (surfaceActive) submitColor();
}

void beginSurface(GLenum mode)
{
    glDisable(GL_LIGHTING);
    surfaceActive = true;
    submitColor();
    glBegin(mode);
}

void endSurface()
{
    glEnd();
    surfaceActive = false;
    if (shading) glEnable(GL_LIGHTING);
}

// 同步保存局部光方向，直接用教材的矩阵调用绘制模型。
void pushModel()
{
    glPushMatrix();
}

void popModel()
{
    glPopMatrix();
}

void rotateModel(float degrees, float x, float y, float z)
{
    glRotatef(degrees, x, y, z);
}

void scaleModel(float x, float y, float z)
{
    const GLfloat matrix[16] = {x,0,0,0, 0,y,0,0, 0,0,z,0, 0,0,0,1};
    glMultMatrixf(matrix);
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
void initializeLighting()
{
    glEnable(GL_LIGHT0);
}

void applyLighting()
{
    const LightPreset& light = presets[static_cast<int>(lightingTime)];
    glLightfv(GL_LIGHT0, GL_AMBIENT, light.ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light.diffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, light.direction);
    lightDirection = unit({light.direction[0], light.direction[1], light.direction[2]});
    shading = lightingEnabled;
    if (lightingEnabled) {
        glEnable(GL_LIGHTING);
    } else {
        glDisable(GL_LIGHTING);
    }
}

void setLightingTime(SkyTime time)
{
    lightingTime = time;
}

bool isModelLightingEnabled()
{
    return lightingEnabled;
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
    lightingEnabled = !lightingEnabled;
}

void setFaceShading(bool enabled)
{
    drawingFace = enabled;
    setModelLightingEnabled(lightingEnabled && !enabled);
}

void adjustLightPosition(float x, float y, float z)
{
    const int i = static_cast<int>(lightingTime);
    presets[i].direction[0] += x;
    presets[i].direction[1] += y;
    presets[i].direction[2] += z;
}
