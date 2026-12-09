#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <math.h>

#pragma comment(lib, "OpenGL32.lib")
#pragma comment(lib, "GLU32.lib")

void drawSword(bool useBladeTexture = false);
void drawSpear();
void cycleSpearTexture();
void cycleSwordTexture();
extern bool orbitingSword;

void drawHead();

void drawBody();

void drawArms();

void drawLegs();

void drawCharacter();
void drawScene(float cameraRotation);
enum class SkyTime { Day, Dusk, Night };
void setSkyTime(SkyTime time);
void updateAnimation();
struct JumpPose {
    float thigh, knee, lean, armSwing, armSpread;
};
void startJump();
const JumpPose& getJumpPose();
float getJumpHeight();
void startBow();
bool isBowing();
float getBowLean();
float getBowHeadTilt();
float getBowArmTurn();
float getBowElbowTurn();
float getCameraRotationAngle();
void setCameraRotationHeld(bool held);
float getAnimationTime();
struct SwordArmPose {
    float shoulderTurn;
    float shoulderSweep;
    float elbowTurn;
};
void startSwordSwing();
void startSwordBlock();
SwordArmPose getSwordArmPose();
float getSpearThrustAngle();
float getSwordBlockAmount();
void drawOrbitingSwords();
void resizeViewport(int width, int height);
void toggleProjectionMode();
void applyViewportProjection();
void applyViewportCamera();
bool usesPerspectiveProjection();
void initializeLighting();
void applyLighting();
void setLightingTime(SkyTime time);
void scaleModel(float x, float y, float z);
void pushModel();
void popModel();
void rotateModel(float degrees, float x, float y, float z);
void beginSurface(GLenum mode);
void endSurface();
void surfaceNormal(float x, float y, float z);
void surfaceColor(float r, float g, float b);
void applyQuadricLight();
bool isModelLightingEnabled();
void setModelLightingEnabled(bool enabled);
void setFaceShading(bool enabled);
void toggleLighting();
void adjustLightPosition(float x, float y, float z);

extern bool holdSword;
extern bool holdSpear;
extern float headUpDown;
extern float headLeftRight;
extern float leftArmTurn;
extern float leftLowerArmTurn;
extern float rightArmTurn;
extern float rightLowerArmTurn;
