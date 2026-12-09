#include "main.hpp"

int swordCount = 6;
float swordScale = 0.48f;
float swordCenterRadius = 5.57f * 0.24f * swordScale;
float swordRingAngle = 0.0f;
float swordCenterY = 0.80f;
float swordCenterZ = -0.42f;
static double lastFrameTime = 0.0;
static bool hasLastFrameTime = false;
static float totalAnimationTime = 0.0f;
static float cameraAngle = 0.0f;
static const float cameraUpDownAngle = 20.0f;
static double swordSwingStart = 0.0;
static float swordSwingTime = 0.0f;
static bool swordSwingActive = false;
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
static JumpingPose currentJumpPose{};
static float currentJumpHeight = 0;
static const float jumpSpeed = 3.5714286f;
static const float jumpGravity = 6.377551f;

static double getTimeSecond()
{
	return GetTickCount64() / 1000.0;
}

static void updateJump(double currentTimeSeconds)
{
	if (!jumping) return;
	const float jumpTimeSeconds = currentTimeSeconds - jumpStart;
	currentJumpHeight = jumpSpeed * jumpTimeSeconds - 0.5f * jumpGravity * jumpTimeSeconds * jumpTimeSeconds;
	currentJumpPose.thighAngle = 19.0f * currentJumpHeight;
	currentJumpPose.kneeAngle = 38.0f * currentJumpHeight;
	currentJumpPose.bodyLeanAngle = 5.0f * currentJumpHeight;
	currentJumpPose.armSwingAngle = 32.0f * currentJumpHeight;
	currentJumpPose.armSpreadAngle = 20.0f * currentJumpHeight;
	if (jumpTimeSeconds >= 1.12f) {
		jumping = false;
		currentJumpPose = {};
		currentJumpHeight = 0;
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
	if (bowTime < 0.80f) return (30.0f / 0.80f) * bowTime;
	if (bowTime < 1.20f) return 30.0f;
	return 30.0f - (30.0f / 0.55f) * (bowTime - 1.20f);
}

float getBowHeadTilt() { return getBowLean() * (8.0f / 30.0f); }
float getBowArmTurn() { return getBowLean() * (-8.0f / 30.0f); }
float getBowElbowTurn() { return getBowLean() * (10.0f / 30.0f); }

const JumpingPose& getJumpPose() { return currentJumpPose; }
float getJumpHeight() { return currentJumpHeight; }

void startSwordSwing()
{
	if (bowActive || swordSwingActive || swordBlockActive) return;
	weaponArmStartPose = { leftShoulderAngle, 0.0f, leftElbowAngle };
	freeArmStartPose = { rightShoulderAngle + 14.0f * sinf(totalAnimationTime * 1.8f), 0.0f, rightElbowAngle };
	if (leftShoulderAngle == 0.0f && leftElbowAngle == 0.0f &&
		rightShoulderAngle == 0.0f && rightElbowAngle == 0.0f) {
		weaponArmResetDuration = 0.0f;
	} else {
		weaponArmResetDuration = weaponArmResetTime;
	}
	leftShoulderAngle = 0.0f;
	leftElbowAngle = 0.0f;
	rightShoulderAngle = 0.0f;
	rightElbowAngle = 0.0f;
	swordSwingStart = getTimeSecond();
	swordSwingTime = 0.0f;
	swordSwingActive = true;
}

void startSwordBlock()
{
	if (bowActive || swordBlockActive || swordSwingActive) return;
	weaponArmStartPose = { leftShoulderAngle, 0.0f, leftElbowAngle };
	freeArmStartPose = { rightShoulderAngle + 14.0f * sinf(totalAnimationTime * 1.8f), 0.0f, rightElbowAngle };
	if (leftShoulderAngle == 0.0f && leftElbowAngle == 0.0f &&
		rightShoulderAngle == 0.0f && rightElbowAngle == 0.0f) {
		weaponArmResetDuration = 0.0f;
	} else {
		weaponArmResetDuration = weaponArmResetTime;
	}
	leftShoulderAngle = 0.0f;
	leftElbowAngle = 0.0f;
	rightShoulderAngle = 0.0f;
	rightElbowAngle = 0.0f;
	swordBlockStart = getTimeSecond();
	swordBlockTime = 0.0f;
	swordBlockActive = true;
}

static SwordArmPose moveSwordPose(const SwordArmPose& startPose, const SwordArmPose& endPose, float elapsedSeconds, float durationSeconds)
{
	const float shoulderTurnSpeed = (endPose.shoulderTurnAngle - startPose.shoulderTurnAngle) / durationSeconds;
	const float shoulderSweepSpeed = (endPose.shoulderSweepAngle - startPose.shoulderSweepAngle) / durationSeconds;
	const float elbowTurnSpeed = (endPose.elbowTurnAngle - startPose.elbowTurnAngle) / durationSeconds;
	return {
		startPose.shoulderTurnAngle + shoulderTurnSpeed * elapsedSeconds,
		startPose.shoulderSweepAngle + shoulderSweepSpeed * elapsedSeconds,
		startPose.elbowTurnAngle + elbowTurnSpeed * elapsedSeconds
	};
}

SwordArmPose getSwordArmPose()
{
	if (swordBlockActive) {
		const SwordArmPose resting = {};
		if (swordBlockTime < weaponArmResetDuration) {
			return moveSwordPose(weaponArmStartPose, resting, swordBlockTime, weaponArmResetDuration);
		}
		const float blockTime = swordBlockTime - weaponArmResetDuration;
		SwordArmPose blockPose;
		if (isHoldingSpear) {
			blockPose = {-4.0f, 0.0f, 5.0f};
		} else {
			blockPose = {10.0f, 0.0f, -10.0f};
		}
		if (blockTime < blockStartTime) return moveSwordPose(resting, blockPose, blockTime, blockStartTime);
		if (blockTime < blockStayTime) return blockPose;
		return moveSwordPose(blockPose, resting, blockTime - blockStayTime, blockReturnTime - blockStayTime);
	}
	if (!swordSwingActive) return { leftShoulderAngle, 0.0f, leftElbowAngle };
	const SwordArmPose resting = {};
	if (swordSwingTime < weaponArmResetDuration) {
		return moveSwordPose(weaponArmStartPose, resting, swordSwingTime, weaponArmResetDuration);
	}
	const float swingTime = swordSwingTime - weaponArmResetDuration;
	SwordArmPose windup;
	SwordArmPose attack;
	if (isHoldingSpear) {
		windup = {-8.0f, -10.0f, -12.0f};
		attack = {-10.0f, 18.0f, -20.0f};
	} else {
		windup = {-12.0f, -52.0f, -55.0f};
		attack = {-42.0f, 70.0f, -5.0f};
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
	} else {
		actionTime = swordBlockTime;
	}
	if ((swordSwingActive || swordBlockActive) && actionTime < weaponArmResetDuration) {
		return moveSwordPose(freeArmStartPose, {}, actionTime, weaponArmResetDuration);
	}
	const float idleSweep = 14.0f * sinf(totalAnimationTime * 1.8f);
	float blockTurnAngle = 0.0f;
	float blockSweepAngle = 0.0f;
	if (isHoldingSpear && swordBlockActive && swordBlockTime >= weaponArmResetDuration) {
		const float blockTime = swordBlockTime - weaponArmResetDuration;
		const float fullBlockTurn = 75.0f;
		const float fullBlockSweep = -60.0f;
		if (blockTime < blockStartTime) {
			blockTurnAngle = (fullBlockTurn / blockStartTime) * blockTime;
			blockSweepAngle = (fullBlockSweep / blockStartTime) * blockTime;
		} else if (blockTime < blockStayTime) {
			blockTurnAngle = fullBlockTurn;
			blockSweepAngle = fullBlockSweep;
		} else {
			const float returnTime = blockTime - blockStayTime;
			blockTurnAngle = fullBlockTurn - (fullBlockTurn / (blockReturnTime - blockStayTime)) * returnTime;
			blockSweepAngle = fullBlockSweep - (fullBlockSweep / (blockReturnTime - blockStayTime)) * returnTime;
		}
	}
	return {
		rightShoulderAngle + blockTurnAngle + getBowArmTurn(),
		idleSweep + blockSweepAngle,
		rightElbowAngle + getBowElbowTurn()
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
	float elapsedSeconds = 0.0f;
	if (hasLastFrameTime) elapsedSeconds = currentFrameTime - lastFrameTime;
	lastFrameTime = currentFrameTime;
	hasLastFrameTime = true;
	totalAnimationTime += elapsedSeconds;

	swordRingAngle += 42.0f * elapsedSeconds;
	if (swordRingAngle >= 360.0f) {
		swordRingAngle -= 360.0f;
	}
	if (swordSwingActive) {
		swordSwingTime = currentFrameTime - swordSwingStart;
		if ((!isHoldingSword && !isHoldingSpear) || swordSwingTime >= weaponArmResetDuration + swordReturnTime) {
			swordSwingActive = false;
			leftShoulderAngle = 0.0f;
			leftElbowAngle = 0.0f;
			rightShoulderAngle = 0.0f;
			rightElbowAngle = 0.0f;
		}
	}
	if (swordBlockActive) {
		swordBlockTime = currentFrameTime - swordBlockStart;
		if ((!isHoldingSword && !isHoldingSpear) || swordBlockTime >= weaponArmResetDuration + blockReturnTime) {
			swordBlockActive = false;
			leftShoulderAngle = 0.0f;
			leftElbowAngle = 0.0f;
			rightShoulderAngle = 0.0f;
			rightElbowAngle = 0.0f;
		}
	}
	if (bowActive) {
		bowTime = currentFrameTime - bowStart;
		bowActive = bowTime < 1.75f;
	}
}

float getCameraRotationAngle()
{
	return cameraAngle;
}

float getCameraPitchAngle()
{
	return cameraUpDownAngle;
}

void adjustCameraRotation(float amount)
{
	cameraAngle += amount;
	if (cameraAngle < 0.0f) cameraAngle += 360.0f;
	if (cameraAngle >= 360.0f) cameraAngle -= 360.0f;
}

float getAnimationTime()
{
	return totalAnimationTime;
}

float getSwordBlockAmount()
{
	if (!swordBlockActive || swordBlockTime < weaponArmResetDuration) return 0.0f;
	const float blockTime = swordBlockTime - weaponArmResetDuration;
	if (blockTime < blockStartTime) return blockTime / blockStartTime;
	if (blockTime < blockStayTime) return 1.0f;
	return 1.0f - (blockTime - blockStayTime) / (blockReturnTime - blockStayTime);
}

void drawOrbitingSwords()
{
	swordsOrbit = true;
	const float radius = swordCenterRadius * (1.0f + 0.08f * sinf(totalAnimationTime * 2.0f));
	const float centerY = swordCenterY + 0.06f * sinf(totalAnimationTime * 1.6f);
	const float bodyAngle = (getJumpPose().bodyLeanAngle + getBowLean()) * 3.14159265f / 180.0f;
	const float bodyPivotY = 0.75f * (-0.80f + 0.65f * 0.62f);
	const float bodyHeightOffset = (centerY - bodyPivotY) * (cosf(bodyAngle) - 1.0f) - swordCenterZ * sinf(bodyAngle);
	const float verticalMovement = getJumpHeight() + bodyHeightOffset;
	for (int swordNumber = 0; swordNumber < swordCount; ++swordNumber) {
		float swordAngle = swordRingAngle + swordNumber * (360.0f / swordCount);
		float swordRadians = swordAngle * 3.14159265f / 180.0f;

		glPushMatrix();
		glTranslatef(radius * cosf(swordRadians), centerY + radius * sinf(swordRadians) + verticalMovement, swordCenterZ);
		glRotatef(swordAngle, 0.0f, 0.0f, 1.0f);
		glScalef(swordScale, swordScale, swordScale);
		drawSword();
		glPopMatrix();
	}
	swordsOrbit = false;
}
