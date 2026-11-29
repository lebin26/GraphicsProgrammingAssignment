#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <cmath>

#pragma comment(lib, "OpenGL32.lib")
#pragma comment(lib, "GLU32.lib")

void drawSword();
extern bool orbitingSword;

void drawHead();

void drawBody();

void drawArms();

void drawLegs();

void drawCharacter();
void updateAnimation(float deltaSeconds);
void drawOrbitingSwords();

extern bool holdSword;
extern float headUpDown;
extern float headLeftRight;
extern float leftArmTurn;
extern float leftLowerArmTurn;
extern float rightArmTurn;
extern float rightLowerArmTurn;
