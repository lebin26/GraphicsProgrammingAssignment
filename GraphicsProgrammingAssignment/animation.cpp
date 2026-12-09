#include "main.hpp"

int swordCount = 6;
float swordScale = 0.48f;
float swordCenterRadius = 5.57f * 0.24f * swordScale;
float swordRingAngle = 0.0f;
float swordCenterY = 0.80f;
float swordCenterZ = -0.42f;
static DWORD previousFrameTime = 0;
static bool hasPreviousFrameTime = false;
static float animationTime = 0.0f;
static float cameraRotationAngle = 0.0f;
static bool cameraRotationHeld = false;
static DWORD swordSwingStart = 0;
static float swordSwingTime = 0.0f;
static bool swordSwingActive = false;
static DWORD swordBlockStart = 0;
static float swordBlockTime = 0.0f;
static bool swordBlockActive = false;
static DWORD bowStart = 0;
static float bowTime = 0.0f;
static bool bowActive = false;
static constexpr float windupTime = 0.18f;
static constexpr float strikeTime = 0.32f;
static constexpr float recoveryTime = 0.65f;
static constexpr float blockRaiseTime = 0.18f;
static constexpr float blockHoldTime = 0.55f;
static constexpr float blockRecoveryTime = 0.90f;

namespace {
	bool jumping = false;
	DWORD jumpStart = 0;
	JumpPose jumpPose{};
	float jumpHeight = 0;

	void updateJump(DWORD now)
	{
		if (!jumping) return;
		const float t = (now - jumpStart) / 1000.0f;
		float crouch = 0.0f;
		if (t < 0.18f) {
			crouch = t / 0.18f;
		} else {
			crouch = 0.0f;
		}

		float landing = 0.0f;
		if (t > 0.84f && t < 1.12f) {
			if (t < 0.94f) {
				landing = (t - 0.84f) / 0.10f;
			} else {
				landing = (1.12f - t) / 0.18f;
			}
		} else {
			landing = 0.0f;
		}

		float air = 0.0f;
		if (t >= 0.18f && t <= 0.84f) {
			air = (t - 0.18f) / 0.66f;
		} else {
			air = 0.0f;
		}
		const float crouchEase = crouch * crouch * (3.0f - 2.0f * crouch);
		const float landingEase = landing * landing * (3.0f - 2.0f * landing);
		const float airMotion = sinf(air * 3.14159265f);

		jumpPose.thigh = 35*crouchEase + 19*airMotion + 26*landingEase;
		jumpPose.knee = 62*crouchEase + 38*airMotion + 48*landingEase;
		jumpPose.lean = 12*crouchEase + 5*airMotion + 9*landingEase;
		jumpPose.armSwing = 32 - 56*crouchEase - 44*landingEase;
		jumpPose.armSpread = 6 + 14*airMotion;

		if (t >= 0.28f && t <= 0.84f) {
			const float u = (t - 0.28f) / 0.56f;
			jumpHeight = 4*u*(1-u);
		} else {
			jumpHeight = 0;
		}
		if (t >= 1.12f) {
			jumping = false;
			jumpPose = {};
			jumpHeight = 0;
		}
	}
}
void startJump()
{
	if (jumping || bowActive) return;
	jumpStart = GetTickCount();
	jumping = true;
}

void startBow()
{
	if (bowActive || jumping || swordSwingActive || swordBlockActive) return;
	bowStart = GetTickCount();
	bowTime = 0.0f;
	bowActive = true;
}

bool isBowing() { return bowActive; }

static float getBowAmount()
{
	if (!bowActive) return 0.0f;
	if (bowTime < 0.80f) {
		const float t = bowTime / 0.80f;
		return t * t * (3.0f - 2.0f * t);
	}
	if (bowTime < 1.20f) return 1.0f;
	const float t = (bowTime - 1.20f) / 0.55f;
	return 1.0f - t * t * (3.0f - 2.0f * t);
}

float getBowLean() { return 30.0f * getBowAmount(); }
float getBowHeadTilt() { return 8.0f * getBowAmount(); }
float getBowArmTurn() { return -8.0f * getBowAmount(); }
float getBowElbowTurn() { return 10.0f * getBowAmount(); }

const JumpPose& getJumpPose() { return jumpPose; }
float getJumpHeight() { return jumpHeight; }

void startSwordSwing()
{
	if (!bowActive && !swordSwingActive && !swordBlockActive) {
		swordSwingStart = GetTickCount();
		swordSwingTime = 0.0f;
		swordSwingActive = true;
	}
}

void startSwordBlock()
{
	if (!bowActive && !swordBlockActive && !swordSwingActive) {
		swordBlockStart = GetTickCount();
		swordBlockTime = 0.0f;
		swordBlockActive = true;
	}
}

static SwordArmPose blendSwordPose(const SwordArmPose& startPose, const SwordArmPose& endPose, float t)
{
	const float eased = t * t * (3.0f - 2.0f * t);
	return {
		startPose.shoulderTurn + (endPose.shoulderTurn - startPose.shoulderTurn) * eased,
		startPose.shoulderSweep + (endPose.shoulderSweep - startPose.shoulderSweep) * eased,
		startPose.elbowTurn + (endPose.elbowTurn - startPose.elbowTurn) * eased
	};
}

SwordArmPose getSwordArmPose()
{
	const SwordArmPose resting = {leftArmTurn, 0.0f, leftLowerArmTurn};
	if (swordBlockActive) {
		if (holdSpear) {
			constexpr SwordArmPose spearBlockPose = {-4.0f, 0.0f, 5.0f};
			if (swordBlockTime < blockRaiseTime) {
				return blendSwordPose(resting, spearBlockPose, swordBlockTime / blockRaiseTime);
			}
			if (swordBlockTime < blockHoldTime) return spearBlockPose;
			return blendSwordPose(spearBlockPose, resting,
				(swordBlockTime - blockHoldTime) / (blockRecoveryTime - blockHoldTime));
		}
		constexpr SwordArmPose blockPose = {10.0f, 0.0f, -10.0f};
		if (swordBlockTime < blockRaiseTime) {
			return blendSwordPose(resting, blockPose, swordBlockTime / blockRaiseTime);
		}
		if (swordBlockTime < blockHoldTime) {
			return blockPose;
		}
		return blendSwordPose(blockPose, resting,
			(swordBlockTime - blockHoldTime) / (blockRecoveryTime - blockHoldTime));
	}
	if (!swordSwingActive) {
		return resting;
	}
	if (holdSpear) {
		constexpr SwordArmPose spearWindup = {-8.0f, -10.0f, -12.0f};
		constexpr SwordArmPose spearThrust = {-10.0f, 18.0f, -20.0f};
		if (swordSwingTime < windupTime) {
			return blendSwordPose(resting, spearWindup, swordSwingTime / windupTime);
		} else if (swordSwingTime < strikeTime) {
			return blendSwordPose(spearWindup, spearThrust,
				(swordSwingTime - windupTime) / (strikeTime - windupTime));
		}
		return blendSwordPose(spearThrust, resting,
			(swordSwingTime - strikeTime) / (recoveryTime - strikeTime));
	}

	constexpr SwordArmPose windup = {-12.0f, -52.0f, -55.0f};
	constexpr SwordArmPose followThrough = {-42.0f, 70.0f, -5.0f};

	if (swordSwingTime < windupTime) {
		return blendSwordPose(resting, windup, swordSwingTime / windupTime);
	} else if (swordSwingTime < strikeTime) {
		return blendSwordPose(windup, followThrough, (swordSwingTime - windupTime) / (strikeTime - windupTime));
	} else {
		return blendSwordPose(followThrough, resting, (swordSwingTime - strikeTime) / (recoveryTime - strikeTime));
	}
}

float getSpearThrustAngle()
{
	if (!holdSpear || !swordSwingActive) return 0.0f;
	if (swordSwingTime < windupTime) {
		const float t = swordSwingTime / windupTime;
		return -8.0f * t * t * (3.0f - 2.0f * t);
	}
	if (swordSwingTime < strikeTime) {
		const float t = (swordSwingTime - windupTime) / (strikeTime - windupTime);
		const float eased = t * t * (3.0f - 2.0f * t);
		return -8.0f + 78.0f * eased;
	}
	const float t = (swordSwingTime - strikeTime) / (recoveryTime - strikeTime);
	const float eased = t * t * (3.0f - 2.0f * t);
	return 70.0f * (1.0f - eased);
}

void updateAnimation()
{
	const DWORD currentFrameTime = GetTickCount();
	updateJump(currentFrameTime);
	float elapsedSeconds = 0.0f;
	if (hasPreviousFrameTime) {
		elapsedSeconds = (currentFrameTime - previousFrameTime) / 1000.0f;
	}
	previousFrameTime = currentFrameTime;
	hasPreviousFrameTime = true;
	animationTime += elapsedSeconds;

	swordRingAngle += 42.0f * elapsedSeconds;
	if (swordRingAngle >= 360.0f) {
		swordRingAngle -= 360.0f;
	}
	if (cameraRotationHeld) {
		cameraRotationAngle += 60.0f * elapsedSeconds;
		if (cameraRotationAngle >= 360.0f) {
			cameraRotationAngle -= 360.0f;
		}
	}

	if (swordSwingActive) {
		swordSwingTime = (currentFrameTime - swordSwingStart) / 1000.0f;
	if ((!holdSword && !holdSpear) || swordSwingTime >= recoveryTime) {
			swordSwingActive = false;
		}
	}
	if (swordBlockActive) {
		swordBlockTime = (currentFrameTime - swordBlockStart) / 1000.0f;
		if ((!holdSword && !holdSpear) || swordBlockTime >= blockRecoveryTime) {
			swordBlockActive = false;
		}
	}
	if (bowActive) {
		bowTime = (currentFrameTime - bowStart) / 1000.0f;
		if (bowTime >= 1.75f) bowActive = false;
	}
}

float getCameraRotationAngle()
{
	return cameraRotationAngle;
}

void setCameraRotationHeld(bool held)
{
	cameraRotationHeld = held;
}

float getAnimationTime()
{
	return animationTime;
}

float getSwordBlockAmount()
{
	if (!swordBlockActive) {
		return 0.0f;
	}
	if (swordBlockTime < blockRaiseTime) {
		return swordBlockTime / blockRaiseTime;
	}
	if (swordBlockTime < blockHoldTime) {
		return 1.0f;
	}
	return 1.0f - (swordBlockTime - blockHoldTime) / (blockRecoveryTime - blockHoldTime);
}

void drawOrbitingSwords()
{
	orbitingSword = true;
	const float radius = swordCenterRadius * (1.0f + 0.08f * sinf(animationTime * 2.0f));
	const float centerY = swordCenterY + 0.06f * sinf(animationTime * 1.6f);
	for (int swordNumber = 0; swordNumber < swordCount; ++swordNumber) {
		float swordAngle = swordRingAngle + swordNumber * (360.0f / swordCount);
		float swordRadians = swordAngle * 3.14159265f / 180.0f;
		float swordX = radius * cosf(swordRadians);
		float swordY = centerY + radius * sinf(swordRadians);

		pushModel();
		glTranslatef(swordX, swordY, swordCenterZ);
		rotateModel(swordAngle, 0.0f, 0.0f, 1.0f);
		scaleModel(swordScale, swordScale, swordScale);
		drawSword();
		popModel();
	}
	orbitingSword = false;
}
