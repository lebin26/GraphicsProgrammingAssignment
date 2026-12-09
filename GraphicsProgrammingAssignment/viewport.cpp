#include "main.hpp"

static bool perspectiveMode = true;
static int viewportWidth = 800;
static int viewportHeight = 800;

static constexpr float targetFrameHeight = 4.00f;
static constexpr float verticalFovDegrees = 38.0f;
static const float cameraDistance = (targetFrameHeight * 0.94f) /
    (2.0f * tanf(verticalFovDegrees * 0.5f * 3.1415926535f / 180.0f));

void resizeViewport(int width, int height)
{
    if (width > 0) {
        viewportWidth = width;
    } else {
        viewportWidth = 1;
    }

    if (height > 0) {
        viewportHeight = height;
    } else {
        viewportHeight = 1;
    }

}

void applyViewportProjection()
{
    const float aspect = static_cast<float>(viewportWidth) / viewportHeight;
    if (perspectiveMode) {
        gluPerspective(verticalFovDegrees, aspect, 0.1, cameraDistance + 20.0f);
    } else {
        const float halfHeight = targetFrameHeight * 0.5f;
        const float halfWidth = halfHeight * aspect;
        glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -20.0, 20.0);
    }
}

void applyViewportCamera()
{
    if (perspectiveMode) {
        glTranslatef(0.0f, 0.0f, -cameraDistance);
    }
}

void toggleProjectionMode()
{
    perspectiveMode = !perspectiveMode;
}

bool usesPerspectiveProjection()
{
    return perspectiveMode;
}
