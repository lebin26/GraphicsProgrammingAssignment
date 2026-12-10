#include "main.hpp"

#include <algorithm>

int swordCount = 6;
float swordScale = 0.48f;
float swordOrbitRadius = 5.57f * 0.24f * swordScale;
float swordRingAngle = 0.0f;
float swordOrbitCenterY = 0.80f;
float swordOrbitCenterZ = -0.42f;
static double lastFrameTime = 0.0;
static bool hasLastFrameTime = false;
static float elapsedAnimationTime = 0.0f;
static float cameraAngle = 0.0f;
static float cameraPitchAngle = 20.0f;
static double swordSwingStart = 0.0;
static float swordSwingTime = 0.0f;
static bool swordSwingActive = false;
static bool swingStartedWithWeapon = false;
static double swordBlockStart = 0.0;
static float swordBlockTime = 0.0f;
static bool swordBlockActive = false;
static double bowStart = 0.0;
static float bowTime = 0.0f;
bool bowActive = false;
static const float swordWindUpTime = 0.18f;
static const float swordHitTime = 0.32f;
static const float swordReturnTime = 0.65f;
static const float blockStartTime = 0.18f;
static const float blockStayTime = 0.55f;
static const float blockReturnTime = 0.90f;
static const float weaponArmResetTime = 0.15f;
static float weaponArmResetDuration = 0.0f;
static SwordArmPose weaponArmStartPose{};
static SwordArmPose freeArmStartPose{};

static bool jumping = false;
static double jumpStart = 0.0;
static JumpingPose jumpPose{};
static float jumpHeight = 0;
static const float jumpSpeed = 3.5714286f;
static const float jumpGravity = 6.377551f;

static double getTimeSecond()
{
	return GetTickCount64() / 1000.0;
}

static void updateJump(double currentTimeSeconds)
{
	if (!jumping) return;
	const float jumpTimeSeconds = static_cast<float>(currentTimeSeconds - jumpStart);
	jumpHeight = jumpSpeed * jumpTimeSeconds - 0.5f * jumpGravity * jumpTimeSeconds * jumpTimeSeconds;
	jumpPose.thighAngle = 19.0f * jumpHeight;
	jumpPose.kneeAngle = 38.0f * jumpHeight;
	jumpPose.bodyLeanAngle = 5.0f * jumpHeight;
	jumpPose.armSwingAngle = 32.0f * jumpHeight;
	jumpPose.armSpreadAngle = 20.0f * jumpHeight;
	if (jumpTimeSeconds >= 1.12f) {
		jumping = false;
		jumpPose = {};
		jumpHeight = 0;
	}
}
void startJump()
{
	if (jumping || bowActive) return;
	jumpStart = getTimeSecond();
	jumping = true;
}

void startBow()
{
	if (bowActive || jumping || swordSwingActive || swordBlockActive) return;
	bowStart = getTimeSecond();
	bowTime = 0.0f;
	bowActive = true;
}

float getBowLean()
{
	if (!bowActive) return 0.0f;
	// Bow, hold, rise
	if (bowTime < 0.80f) return (30.0f / 0.80f) * bowTime;
	if (bowTime < 1.20f) return 30.0f;
	return 30.0f - (30.0f / 0.55f) * (bowTime - 1.20f);
}

float getBowHeadTilt() { return getBowLean() * (8.0f / 30.0f); }
float getBowArmTurn() { return getBowLean() * (-8.0f / 30.0f); }
float getBowElbowTurn() { return getBowLean() * (10.0f / 30.0f); }

const JumpingPose& getJumpPose() { return jumpPose; }
float getJumpHeight() { return jumpHeight; }

static void resetArmAngles()
{
	leftShoulderAngle = 0.0f;
	leftElbowAngle = 0.0f;
	rightShoulderAngle = 0.0f;
	rightElbowAngle = 0.0f;
}

static void prepareWeaponAction()
{
	weaponArmStartPose = { leftShoulderAngle, 0.0f, leftElbowAngle };
	freeArmStartPose = { rightShoulderAngle + 14.0f * sinf(elapsedAnimationTime * 1.8f), 0.0f, rightElbowAngle };
	if (leftShoulderAngle == 0.0f && leftElbowAngle == 0.0f &&
		rightShoulderAngle == 0.0f && rightElbowAngle == 0.0f) {
		weaponArmResetDuration = 0.0f;
	}
	else {
		weaponArmResetDuration = weaponArmResetTime;
	}
	resetArmAngles();
}

void startSwordSwing()
{
	if (bowActive || swordSwingActive || swordBlockActive) return;
	prepareWeaponAction();
	swordSwingStart = getTimeSecond();
	swordSwingTime = 0.0f;
	swingStartedWithWeapon = isHoldingSword || isHoldingSpear;
	swordSwingActive = true;
}

void startSwordBlock()
{
	if (bowActive || swordBlockActive || swordSwingActive) return;
	prepareWeaponAction();
	swordBlockStart = getTimeSecond();
	swordBlockTime = 0.0f;
	swordBlockActive = true;
}

static SwordArmPose moveSwordPose(const SwordArmPose& startPose, const SwordArmPose& endPose, float deltaTime, float durationSeconds)
{
	const float shoulderTurnSpeed = (endPose.shoulderTurnAngle - startPose.shoulderTurnAngle) / durationSeconds;
	const float shoulderSweepSpeed = (endPose.shoulderSweepAngle - startPose.shoulderSweepAngle) / durationSeconds;
	const float elbowTurnSpeed = (endPose.elbowTurnAngle - startPose.elbowTurnAngle) / durationSeconds;
	return {
		startPose.shoulderTurnAngle + shoulderTurnSpeed * deltaTime,
		startPose.shoulderSweepAngle + shoulderSweepSpeed * deltaTime,
		startPose.elbowTurnAngle + elbowTurnSpeed * deltaTime
	};
}

SwordArmPose getSwordArmPose()
{
	if (swordBlockActive) {
		// Block pose
		const SwordArmPose resting = {};
		if (swordBlockTime < weaponArmResetDuration) {
			return moveSwordPose(weaponArmStartPose, resting, swordBlockTime, weaponArmResetDuration);
		}
		const float blockTime = swordBlockTime - weaponArmResetDuration;
		SwordArmPose blockPose;
		if (isHoldingSpear) {
			blockPose = { -4.0f, 0.0f, 5.0f };
		}
		else {
			blockPose = { 10.0f, 0.0f, -10.0f };
		}
		if (blockTime < blockStartTime) return moveSwordPose(resting, blockPose, blockTime, blockStartTime);
		if (blockTime < blockStayTime) return blockPose;
		return moveSwordPose(blockPose, resting, blockTime - blockStayTime, blockReturnTime - blockStayTime);
	}
	if (!swordSwingActive) return { leftShoulderAngle, 0.0f, leftElbowAngle };
	// Swing pose
	const SwordArmPose resting = {};
	if (swordSwingTime < weaponArmResetDuration) {
		return moveSwordPose(weaponArmStartPose, resting, swordSwingTime, weaponArmResetDuration);
	}
	const float swingTime = swordSwingTime - weaponArmResetDuration;
	SwordArmPose windup;
	SwordArmPose attack;
	if (isHoldingSpear) {
		windup = { -8.0f, -10.0f, -12.0f };
		attack = { -10.0f, 18.0f, -20.0f };
	}
	else {
		windup = { -12.0f, -52.0f, -55.0f };
		attack = { -42.0f, 70.0f, -5.0f };
	}
	if (swingTime < swordWindUpTime) return moveSwordPose(resting, windup, swingTime, swordWindUpTime);
	if (swingTime < swordHitTime) return moveSwordPose(windup, attack, swingTime - swordWindUpTime, swordHitTime - swordWindUpTime);
	return moveSwordPose(attack, resting, swingTime - swordHitTime, swordReturnTime - swordHitTime);
}

SwordArmPose getOtherArmPose()
{
	float actionTime;
	if (swordSwingActive) {
		actionTime = swordSwingTime;
	}
	else {
		actionTime = swordBlockTime;
	}
	if ((swordSwingActive || swordBlockActive) && actionTime < weaponArmResetDuration) {
		return moveSwordPose(freeArmStartPose, {}, actionTime, weaponArmResetDuration);
	}
	// Spear block and idle
	const float idleArmAngle = 14.0f * sinf(elapsedAnimationTime * 1.8f);
	float blockTurnAngle = 0.0f;
	if (isHoldingSpear) blockTurnAngle = getSwordBlockAngle();
	const float blockSweepAngle = blockTurnAngle * (-60.0f / 75.0f);
	return {
		rightShoulderAngle + blockTurnAngle,
		idleArmAngle + blockSweepAngle,
		rightElbowAngle
	};
}

float getSpearThrustAngle()
{
	if (!isHoldingSpear || !swordSwingActive) return 0.0f;
	if (swordSwingTime < weaponArmResetDuration) return 0.0f;
	const float swingTime = swordSwingTime - weaponArmResetDuration;
	if (swingTime < swordWindUpTime) return (-8.0f / swordWindUpTime) * swingTime;
	if (swingTime < swordHitTime) return -8.0f + (78.0f / (swordHitTime - swordWindUpTime)) * (swingTime - swordWindUpTime);
	return 70.0f - (70.0f / (swordReturnTime - swordHitTime)) * (swingTime - swordHitTime);
}

void updateAnimation()
{
	const double currentFrameTime = getTimeSecond();
	updateJump(currentFrameTime);
	// Frame time
	float deltaTime = 0.0f;
	if (hasLastFrameTime) deltaTime = static_cast<float>(currentFrameTime - lastFrameTime);
	lastFrameTime = currentFrameTime;
	hasLastFrameTime = true;
	elapsedAnimationTime += deltaTime;

	swordRingAngle += 42.0f * deltaTime;
	if (swordRingAngle >= 360.0f) {
		swordRingAngle -= 360.0f;
	}
	if (swordSwingActive) {
		swordSwingTime = static_cast<float>(currentFrameTime - swordSwingStart);
		const bool weaponWasUnequipped = swingStartedWithWeapon && !isHoldingSword && !isHoldingSpear;
		if (weaponWasUnequipped || swordSwingTime >= weaponArmResetDuration + swordReturnTime) {
			swordSwingActive = false;
			resetArmAngles();
		}
	}
	if (swordBlockActive) {
		swordBlockTime = static_cast<float>(currentFrameTime - swordBlockStart);
		if ((!isHoldingSword && !isHoldingSpear) || swordBlockTime >= weaponArmResetDuration + blockReturnTime) {
			swordBlockActive = false;
			resetArmAngles();
		}
	}
	if (bowActive) {
		bowTime = static_cast<float>(currentFrameTime - bowStart);
		bowActive = bowTime < 1.75f;
	}
}

float getCameraRotationAngle()
{
	return cameraAngle;
}

float getCameraPitchAngle()
{
	return cameraPitchAngle;
}

void adjustCameraRotation(float amount)
{
	cameraAngle += amount;
	if (cameraAngle < 0.0f) cameraAngle += 360.0f;
	if (cameraAngle >= 360.0f) cameraAngle -= 360.0f;
}

void adjustCameraPitch(float amount)
{
	// Keep the near plane above the ground at the lowest viewing angle.
	cameraPitchAngle = std::clamp(cameraPitchAngle + amount, -5.0f, 85.0f);
}

float getAnimationTime()
{
	return elapsedAnimationTime;
}

float getSwordBlockAngle()
{
	if (!swordBlockActive || swordBlockTime < weaponArmResetDuration) return 0.0f;
	const float blockTime = swordBlockTime - weaponArmResetDuration;
	const float maximumBlockAngle = 75.0f;

	if (blockTime < blockStartTime) return (maximumBlockAngle / blockStartTime) * blockTime;
	if (blockTime < blockStayTime) return maximumBlockAngle;
	const float returnTime = blockTime - blockStayTime;
	return maximumBlockAngle - (maximumBlockAngle / (blockReturnTime - blockStayTime)) * returnTime;
}

void drawOrbitingSwords()
{
	swordsOrbit = true;
	const float radius = swordOrbitRadius * (1.0f + 0.08f * sinf(elapsedAnimationTime * 2.0f));
	const float centerY = swordOrbitCenterY + 0.06f * sinf(elapsedAnimationTime * 1.6f);
	const float bodyAngle = (getJumpPose().bodyLeanAngle + getBowLean()) * 3.14159265f / 180.0f;
	const float bodyPivotY = 0.75f * (-0.80f + 0.65f * 0.62f);
	const float bodyHeightOffset = (centerY - bodyPivotY) * (cosf(bodyAngle) - 1.0f) - swordOrbitCenterZ * sinf(bodyAngle);

	const float verticalMovement = getJumpHeight() + bodyHeightOffset;
	for (int swordNumber = 0; swordNumber < swordCount; ++swordNumber) {
		float swordAngle = swordRingAngle + swordNumber * (360.0f / swordCount);
		float swordRadians = swordAngle * 3.14159265f / 180.0f;

		glPushMatrix();
		glTranslatef(radius * cosf(swordRadians), centerY + radius * sinf(swordRadians) + verticalMovement, swordOrbitCenterZ);
		glRotatef(swordAngle, 0.0f, 0.0f, 1.0f);
		glScalef(swordScale, swordScale, swordScale);
		drawSword();
		glPopMatrix();
	}
	swordsOrbit = false;
}
