/* JSRF Decompilation: JSRF/Player/PlayerParams.cpp
Object 0x000A8740-0x000A87DF: the parameters of the players, the stats of a character without a file, the curves
with the two methods of CPlayer that make and release them, the player's cylinder collider and the lists of the
random jump animations.
*/

#include "PlayerHelpers.hpp"
#include "AirborneState.hpp"
#include "../../MUSASHI/CurveBase.hpp"

// Address: 0x00215790
PlayerParams g_playerParams = { 180, 120, 60, 0.46296296f, 60.0f, 0.9259259f, 900.0f, 0.1388889f, 180, 36.0f, 1.3888888f, 30.0f, 0.9259259f, 24.0f, 0.46296296f, 18.0f, 6.0f, 60.0f, 30.0f, 0x168, 0x2d0, DEG(30), DEG(120), 1.0f, 0x2000, DEG(170), 1.0f, 0x2000, DEG(170), 1.0f, 0.46296296f, 0.46296296f, 2.3148148f, 2.5462964f, DEG(3), 0.00046296295f, 0.2777778f, 0.0032407406f, DEG(35), 0.023148147f, DEG(35), 0.0032407406f, 0.0f, 0x638e, 0.030864198f, 30, 35.0f, 10.0f, 1.1574074f, 0x2000, DEG(60), 0.5f, 1.3888888f, 0.46296296f, 1.5431944f, 0x2000, DEG(60), 0.3f, 0.3f, 1.8518518f, 36.0f, 36.0f, 0x3f49, DEG(30), DEG(60), 120, 2.0f, 0.9259259f, 0.6944444f, 1.1574074f, 0.6944444f, 50 };

// Address: 0x002158B0
PlayerStats g_defaultStats = { 0x6e, 0x3c, 5.0f, 0x1e, 0.27f, 2.0f, 0.016f, 0.1f, 0x16, 5, 5, 0xa, 0xa, 0x19, 0xa, 0x19, 0xf, 0xa, 0xf, 0xa, 0.6944444f, 1.1574074f, 0.23148148f, 20.0f, 0x3c, 1.429f, 0.642f, 3.2407408f, 0.23148148f, 2.0f, 0.5f, 6, 2.7777777f, 0.23148148f, 0.015432099f, 0x12, 17.0f, 0x1e, 0.05787037f, 0.0037808642f, 0.9259259f, DEG(1), { { 1.8518518f, 2.7777777f, 1.6203704f, 0.11574074f, 2.3148148f, 0.1f, DEG(35), 0.6944444f, DEG(3), DEG(35), 2.3148148f, DEG(3), DEG(35), 0.9259259f, 0x8000, 0x8000, DEG(55), 1.5277778f, 0xaaaa, 0x8000, 0.23148148f, 1.8518518f, 0x638e, 0.1f, 0.6f, 0.06f, 0.3f, 0.1f, 0.4f, 0.1f, 0.2f, DEG(10), 0x5b, DEG(150), 4.0f, 7.0f, 5.0f, 7.5f }, { 7.5f, 2.7777777f, 1.6203704f, 0.23148148f, 2.3148148f, 0.1f, DEG(35), 0.046296295f, DEG(3), DEG(35), 2.3148148f, DEG(3), DEG(35), 0.9259259f, 0x8000, 0x8000, DEG(55), 1.5277778f, 0xaaaa, 0x8000, 0.23148148f, 1.8518518f, 0x638e, 0.1f, 0.6f, 0.06f, 0.3f, 0.1f, 0.4f, 0.1f, 0.2f, DEG(10), 0x6d, DEG(150), 4.0f, 7.0f, 5.0f, 7.5f } }, 7.5f, 9.0f };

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
