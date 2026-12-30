/* JSRF Decompilation: JSRF/Player/PlayerParams.cpp
Object 0x000A8740-0x000A87DF: the parameters of the players, the stats of a character without a file, the curves
with the two methods of CPlayer that make and release them, the player's cylinder collider and the lists of the
random jump animations.
*/

#include "PlayerHelpers.hpp"
#include "AirborneState.hpp"
#include "../../MUSASHI/CurveBase.hpp"

// Address: 0x00215790
PlayerParams g_playerParams = {
	180,          // invulnerableTime
	120,          // holdDamageTime
	60,           // unused_0x08
	KMH(10),      // unused_0x0C
	60.0f,        // unused_0x10
	KMH(20),      // slideMinSpeed
	900.0f,       // slideDecelFrames
	KMH(3),       // slideSpeedLoss
	180,          // boostTime
	36.0f,        // brakeDecelFrames
	KMH(30),      // brakeFastSpeed
	30.0f,        // brakeFastDecelFrames
	KMH(20),      // brakeMidSpeed
	24.0f,        // brakeMidDecelFrames
	KMH(10),      // brakeSlowSpeed
	18.0f,        // brakeSlowDecelFrames
	6.0f,         // brakeReverseDecelFrames
	60.0f,        // unused_0x44
	30.0f,        // unused_0x48
	360,          // idleTime
	720,          // longIdleTime
	DEG(30),      // unused_0x54
	DEG(120),     // unused_0x58
	1.0f,         // unused_0x5C
	DEG(45),      // turnStep
	DEG(170),     // turnLimit
	1.0f,         // turnScale
	DEG(45),      // unused_0x6C
	DEG(170),     // unused_0x70
	1.0f,         // unused_0x74
	KMH(10),      // slideUpSpeedLimit
	KMH(10),      // slideDownSpeedLimit
	KMH(50),      // speedLimit
	KMH(55),      // downSpeedLimit
	DEG(3),       // slopeLimit
	KMH(0.01),    // brakeStep
	KMH(6),       // slowSpeed
	KMH(0.07),    // slowStep
	DEG(35),      // downFullSlope
	KMH(0.5),     // downAccel
	DEG(35),      // upFullSlope
	KMH(0.07),    // upBrake
	0.0f,         // unused_0xA8
	DEG(140),     // turnBrakeAngle
	0.030864198f, // turnBrakeStep
	30,           // wallrideTime
	35.0f,        // unused_0xB8
	10.0f,        // unused_0xBC
	KMH(25),      // unused_0xC0
	DEG(45),      // unused_0xC4
	DEG(60),      // unused_0xC8
	0.5f,         // unused_0xCC
	KMH(30),      // unused_0xD0
	KMH(10),      // unused_0xD4
	KMH(33.333),  // unused_0xD8
	DEG(45),      // unused_0xDC
	DEG(60),      // unused_0xE0
	0.3f,         // unused_0xE4
	0.3f,         // unused_0xE8
	KMH(40),      // unused_0xEC
	36.0f,        // hitDecelFrames
	36.0f,        // reverseHitDecelFrames
	DEG(89),      // railHeadingLimit
	DEG(30),      // unused_0xFC
	DEG(60),      // unused_0x100
	120,          // dashTime
	2.0f,         // dashAccelScale
	KMH(20),      // halfpipeSpeedBase
	KMH(15),      // boostHalfpipeSpeedScale
	KMH(25),      // boostHalfpipeSpeedBase
	KMH(15),      // halfpipeSpeedScale
	50            // canStamina
};

// Address: 0x002158B0
PlayerStats g_defaultStats = {
	110,           // maxStamina
	60,            // weight
	5.0f,          // voiceSeconds
	30,            // maxCans
	0.27f,         // sprayDelay
	2.0f,          // dropTime
	0.016f,        // dropRate
	0.1f,          // dropRatePressed
	22,            // tiredStamina
	5,             // damageRam
	5,             // damageHold
	10,            // damageSlam
	10,            // damageBarricade
	25,            // damageFire
	10,            // damageGun
	25,            // damageExplosion
	15,            // damageFall
	10,            // damageReverseHit
	15,            // damageStageFall
	10,            // cansToBoost
	KMH(15),       // unused_0x50
	KMH(25),       // heldTopSpeed
	KMH(5),        // unused_0x58
	20.0f,         // jumpHeight
	60,            // jumpFrames
	1.429f,        // grindWallrideStartSpeedMultiplier
	0.642f,        // unused_0x68
	KMH(70),       // fallLimit
	KMH(5),        // unused_0x70
	2.0f,          // unused_0x74
	0.5f,          // riseShare
	6,             // minRiseFrames
	KMH(60),       // maxFallSpeed
	KMH(5),        // airAccel
	0.015432099f,  // airBrake
	18,            // heldRiseFrames
	17.0f,         // knockHeight
	30,            // knockFrames
	KMH(1.25),     // airTrickSpeed
	0.0037808642f, // unused_0x9C
	KMH(20),       // unused_0xA0
	DEG(1),        // unused_0xA4
	KMH(40),       // trickJumpSpeed
	{ // move
		{
			KMH(60),  // boostSpeed
			KMH(35),  // flatSkateSpeed
			KMH(2.5), // skateAccel
			KMH(50),  // maxSkateSpeed
			0.1f,     // unused_0x10
			DEG(35),  // uphillMaxSlope
			KMH(15),  // uphillSpeedLoss
			DEG(3),   // uphillStartSlope
			DEG(35),  // downhillMaxSlope
			KMH(50),  // downhillSpeedGain
			DEG(3),   // downhillStartSlope
			DEG(35),  // steerAngle
			KMH(20),  // steerMinSpeed
			DEG(180), // steerRate
			DEG(180), // unused_0x38
			DEG(55),  // sharpAngle
			KMH(33),  // sharpMinSpeed
			DEG(240), // sharpTurnRate
			DEG(180), // unused_0x48
			KMH(5),   // unused_0x4C
			KMH(40),  // unused_0x50
			DEG(140), // angleLimit
			0.1f,     // turnBase
			0.6f,     // turnSpread
			0.06f,    // boostTurnBase
			0.3f,     // boostTurnSpread
			0.1f,     // pipeTurnBase
			0.4f,     // pipeTurnSpread
			0.1f,     // pipeBoostTurnBase
			0.2f,     // pipeBoostTurnSpread
			DEG(10),  // turnDeadZone
			DEG(0.5), // cornering
			DEG(150), // brakeAngle
			4.0f,     // stepDistance
			7.0f,     // wallProbe[0]
			5.0f,     // wallProbe[1]
			7.5f,     // railSearchRadius
			7.5f      // pipeRailSearchRadius
		},
		{
			KMH(60),  // boostSpeed
			KMH(35),  // flatSkateSpeed
			KMH(5),   // skateAccel
			KMH(50),  // maxSkateSpeed
			0.1f,     // unused_0x10
			DEG(35),  // uphillMaxSlope
			KMH(1),   // uphillSpeedLoss
			DEG(3),   // uphillStartSlope
			DEG(35),  // downhillMaxSlope
			KMH(50),  // downhillSpeedGain
			DEG(3),   // downhillStartSlope
			DEG(35),  // steerAngle
			KMH(20),  // steerMinSpeed
			DEG(180), // steerRate
			DEG(180), // unused_0x38
			DEG(55),  // sharpAngle
			KMH(33),  // sharpMinSpeed
			DEG(240), // sharpTurnRate
			DEG(180), // unused_0x48
			KMH(5),   // unused_0x4C
			KMH(40),  // unused_0x50
			DEG(140), // angleLimit
			0.1f,     // turnBase
			0.6f,     // turnSpread
			0.06f,    // boostTurnBase
			0.3f,     // boostTurnSpread
			0.1f,     // pipeTurnBase
			0.4f,     // pipeTurnSpread
			0.1f,     // pipeBoostTurnBase
			0.2f,     // pipeBoostTurnSpread
			DEG(10),  // turnDeadZone
			DEG(0.6), // cornering
			DEG(150), // brakeAngle
			4.0f,     // stepDistance
			7.0f,     // wallProbe[0]
			5.0f,     // wallProbe[1]
			7.5f,     // railSearchRadius
			7.5f      // pipeRailSearchRadius
		}
	},
	9.0f  // gStamina
};

// Address: 0x00215A90
// The jump curve of the player
float g_jumpCurvePoints[13][4] = {
	{ 0, 0, 0, 0 },
	{ 0, 10.6f, 0, 0 },
	{ 0, 16.5f, 0, 0 },
	{ 0, 18.9f, 0, 0 },
	{ 0, 20.0f, 0, 0 },
	{ 0, 19.6f, 0, 0 },
	{ 0, 18.8f, 0, 0 },
	{ 0, 17.6f, 0, 0 },
	{ 0, 16.0f, 0, 0 },
	{ 0, 14.0f, 0, 0 },
	{ 0, 10.7f, 0, 0 },
	{ 0, 5.7f, 0, 0 },
	{ 0, 0, 0, 0 }
};

// Address: 0x00215B60
float g_unusedBlendCurvePoints[11][4] = {
	{ 0, 0, 0, 0 },
	{ 0, 0.015f, 0, 0 },
	{ 0, 0.058f, 0, 0 },
	{ 0, 0.125f, 0, 0 },
	{ 0, 0.214f, 0, 0 },
	{ 0, 0.32f, 0, 0 },
	{ 0, 0.441f, 0, 0 },
	{ 0, 0.572f, 0, 0 },
	{ 0, 0.712f, 0, 0 },
	{ 0, 0.855f, 0, 0 },
	{ 0, 1.0f, 0, 0 }
};

// Address: 0x00215C10
float g_blendCurvePoints[11][4] = {
	{ 0, 0, 0, 0 },
	{ 0, 0.015f, 0, 0 },
	{ 0, 0.058f, 0, 0 },
	{ 0, 0.125f, 0, 0 },
	{ 0, 0.214f, 0, 0 },
	{ 0, 0.32f, 0, 0 },
	{ 0, 0.441f, 0, 0 },
	{ 0, 0.572f, 0, 0 },
	{ 0, 0.712f, 0, 0 },
	{ 0, 0.855f, 0, 0 },
	{ 0, 1.0f, 0, 0 }
};

// Address: 0x00215CC0
ColliderCylinderPart g_playerCylinderParts[1] = {
	{ { 0.0f, 10.0f, -60.0f }, { 0.0f, 10.0f, 10.0f }, 10.0f, { 0.0f, 0.0f, 0.0f }, 0xb, 0 }
};

// Address: 0x00215CF0
ColliderCylinder g_PlayerColliderCylinderTemplate = { g_playerCylinderParts, 1, { { 0.0f, 0.0f, 0.0f }, 0.0f } };

// Address: 0x00257C68
int g_comboValues0[1] = { 0 };

// Address: 0x00257C6C
int g_comboValues1[2] = { 0 };

// Address: 0x00215D08
int g_comboValues2[2] = {
	1, 1
};

// Address: 0x00257C74
int g_comboValues3[3] = { 0 };

// Address: 0x00215D10
int g_comboValues4[3] = {
	1, 0, 1
};

// Address: 0x00215D1C
ComboList g_comboLists[5] = {
	{ g_comboValues0, 1 },
	{ g_comboValues1, 2 },
	{ g_comboValues2, 2 },
	{ g_comboValues3, 3 },
	{ g_comboValues4, 3 }
};

// Address: 0x00215D44
UINT g_comboListCount = 5;

// Address: 0x000A8740
// Status: matching
// Makes the curves of the jumps, of 13, 11 and 11 points.
void CPlayer::CreateCurves() {
	this->jumpCurveCount = 13;
	MakeCubicCurve(g_jumpCurvePoints, 16, 13, &this->jumpCurve);
	this->unusedBlendCurveCount = 11;
	MakeCubicCurve(g_unusedBlendCurvePoints, 16, 11, &this->unusedBlendCurve);
	this->blendCurveCount = 11;
	MakeCubicCurve(g_blendCurvePoints, 16, 11, &this->blendCurve);
}

// Address: 0x000A87A0
// Status: matching
void CPlayer::ReleaseCurves() {
	while (this->jumpCurve->Release() != 0) {
	}
	while (this->unusedBlendCurve->Release() != 0) {
	}
	while (this->blendCurve->Release() != 0) {
	}
}
