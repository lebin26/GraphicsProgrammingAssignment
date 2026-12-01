#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <math.h>

#pragma comment(lib, "OpenGL32.lib")
#pragma comment(lib, "GLU32.lib")

void drawSword();
extern bool orbitingSword;

void drawHead();

void drawBody();

void drawArms();

void drawLegs();

void drawCharacter();
void updateAnimation();
float getRotationAngle();
void drawOrbitingSwords();
void resizeViewport(int width, int height);
void toggleProjectionMode();
void applyViewportCamera();
void initializeLighting();
void applyLighting();
void toggleLighting();
void adjustLightPosition(float x, float y, float z);

extern bool holdSword;
extern float headUpDown;
extern float headLeftRight;
extern float leftArmTurn;
extern float leftLowerArmTurn;
extern float rightArmTurn;
extern float rightLowerArmTurn;
