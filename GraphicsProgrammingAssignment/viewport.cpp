#include "main.hpp"

static bool usePerspective = true;
static int screenWidth = 800;
static int screenHeight = 800;
static float zoomLevel = 1.0f;

static const float viewHeight = 4.00f;
static const float verticalFieldOfView = 38.0f;
static const float viewDistance = (viewHeight * 0.94f) /
    (2.0f * tanf(verticalFieldOfView * 0.5f * 3.1415926535f / 180.0f));

void resizeViewport(int width, int height)
{
    if (width > 0) {
        screenWidth = width;
    } else {
        screenWidth = 1;
    }

    if (height > 0) {
        screenHeight = height;
    } else {
        screenHeight = 1;
    }

}

void adjustCameraZoom(float amount)
{
    zoomLevel += amount;
    if (zoomLevel < 0.5f) zoomLevel = 0.5f;
    if (zoomLevel > 2.5f) zoomLevel = 2.5f;
}

void applyViewportProjection()
{
	const float aspect = screenWidth * 1.0f / screenHeight;
    if (usePerspective) {
        gluPerspective(verticalFieldOfView / zoomLevel, aspect, 0.1, viewDistance + 20.0f);
    } else {
        const float halfHeight = viewHeight * 0.5f / zoomLevel;
        const float halfWidth = halfHeight * aspect;
        glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight, -20.0, 20.0);
    }
}

void applyViewportCamera()
{
    if (usePerspective) {
        glTranslatef(0.0f, 0.0f, -viewDistance);
    }
}

void toggleProjectionMode()
{
    usePerspective = !usePerspective;
}

bool usesPerspectiveProjection()
{
    return usePerspective;
}
