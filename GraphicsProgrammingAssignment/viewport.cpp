#include "main.hpp"

static bool perspectiveMode = true;
static int viewportWidth = 800;
static int viewportHeight = 800;

static constexpr float targetFrameHeight = 2.55f;
static constexpr float verticalFovDegrees = 38.0f;

void resizeViewport(int width, int height)
{
    viewportWidth = width > 0 ? width : 1;
    viewportHeight = height > 0 ? height : 1;

    glViewport(0, 0, viewportWidth, viewportHeight);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    const float aspect = static_cast<float>(viewportWidth) / viewportHeight;
    if (perspectiveMode) {
        const float halfFovRadians = verticalFovDegrees * 0.5f * 3.1415926535f / 180.0f;
        const float cameraDistance = (targetFrameHeight * 0.94f) / (2.0f * tanf(halfFovRadians));
        gluPerspective(verticalFovDegrees, aspect, 0.1, cameraDistance + 20.0f);
    } else {
        const float halfHeight = targetFrameHeight * 0.5f;
        const float halfWidth = halfHeight * aspect;
        glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -20.0, 20.0);
    }
    glMatrixMode(GL_MODELVIEW);
}

void applyViewportCamera()
{
    if (perspectiveMode) {
        const float halfFovRadians = verticalFovDegrees * 0.5f * 3.1415926535f / 180.0f;
        const float cameraDistance = (targetFrameHeight * 0.94f) / (2.0f * tanf(halfFovRadians));
        glTranslatef(0.0f, 0.0f, -cameraDistance);
    }
}

void toggleProjectionMode()
{
    perspectiveMode = !perspectiveMode;
    resizeViewport(viewportWidth, viewportHeight);
}
