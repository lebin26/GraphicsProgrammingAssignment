#pragma once
#include <Windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>
#include <math.h>

#pragma comment(lib, "OpenGL32.lib")
#pragma comment(lib, "GLU32.lib")

extern bool swordsOrbit;
extern bool isHoldingSword;
extern bool isHoldingSpear;
extern bool bowActive;
extern float headTilt;
extern float headTurn;
extern float leftShoulderAngle;
extern float leftElbowAngle;
extern float rightShoulderAngle;
extern float rightElbowAngle;

void drawSword(bool useBladeTexture = false);
void drawSpear();
void cycleSpearTexture();
void cycleSwordTexture();


void drawHead();

void drawBody();
void drawArmsWithEquipment(bool drawHeldSword, bool drawHeldSpear);


void drawLegs();

void drawCharacter();
void toggleClothingSet();
void drawScene(float cameraAngle);
enum class SkyTime { Day, Dusk, Night };
extern SkyTime skyTime;
void updateAnimation();
struct JumpingPose {
    float thighAngle, kneeAngle, bodyLeanAngle, armSwingAngle, armSpreadAngle;
};
void startJump();
const JumpingPose& getJumpPose();
float getJumpHeight();
void startBow();
float getBowLean();
float getBowHeadTilt();
float getBowArmTurn();
float getBowElbowTurn();
float getCameraRotationAngle();
float getCameraPitchAngle();
void adjustCameraRotation(float amount);
float getAnimationTime();
struct SwordArmPose {
    float shoulderTurnAngle;
    float shoulderSweepAngle;
    float elbowTurnAngle;
};
void startSwordSwing();
void startSwordBlock();
SwordArmPose getSwordArmPose();
SwordArmPose getOtherArmPose();
float getSpearThrustAngle();
float getSwordBlockAngle();
void drawOrbitingSwords();
void resizeViewport(int width, int height);
void adjustCameraZoom(float amount);
void toggleProjectionMode();
void applyViewportProjection();
void applyViewportCamera();
bool usesPerspectiveProjection();
void applyLighting();
bool isLightingEnabled();
void setLightingEnabled(bool enabled);
void surfaceColor(float r, float g, float b);
bool isModelLightingEnabled();
void toggleLighting();
void adjustLightPosition(float x, float y, float z);
