/* JSRF Decompilation: JSRF/Effect/CLightingAction.cpp
CLightingAction, the colour and the direction of the light.
*/

#include "../Mission/CGizaModel.hpp"
#include "../Files/MotionFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../CMusashi.hpp"
#include "../../MUSASHI/MMath.hpp"

void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);
extern const DWORD g_materialTextureOps[];
extern const DWORD g_materialBlendFactors[][2];
extern const DWORD g_materialAnimPeriods[];
extern DWORD g_gizaLayouts[2];
extern BOOL g_fogEnable;
extern UINT g_objectCount;
extern DWORD g_textureOps[4];

extern D3DVECTOR4 g_lightAxisX;

extern D3DVECTOR4 g_lightAxisDown;

// Address: 0x0003E5F0
// Status: matching
CLightingAction::CLightingAction(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->lightDirectionRaw.x = -0.4163f;
	this->lightDirectionRaw.y = -0.7199f;
	this->lightDirectionRaw.z = -0.6334f;
	this->setColour(0xFFFFFF);
}

// Address: 0x0003E640
// Status: matching
// CLightingAction::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0003E420
// Status: matching
CLightingAction::~CLightingAction() {
}

// Address: 0x0003E660
// Status: matching
// Turns the light's direction into the camera's frame, hands it to the device and sets
// the MUSASHI light vectors.
void CLightingAction::DrawListDefault(unsigned phase) {
	TransformNormal(&this->lightDirectionTransformed.x, &this->lightDirectionRaw.x);
	g_pMGameGLInterface->setLightDirection(&this->lightDirectionTransformed);
	this->SetLightVectors();
}

// Address: 0x0003E430
// Status: matching
// Symbol: ?setColour@CLightingAction@@QAEXK@Z
inline void CLightingAction::setColour(D3DCOLOR col) {
	this->colour = col;
}

// Address: 0x0003E440
// Status: matching
void CLightingAction::setAmbientColour(D3DCOLOR col) {
	this->ambientColour = col;
}

// Address: 0x0003E450
// Status: matching
// Turns the two MUSASHI light vectors by the rotation that takes the axes to lightDirectionRaw, as
// LightStack::RotateLightVectors does with the direction of a part.
void CLightingAction::SetLightVectors() {
	int angleXY;
	int angleXZ;
	int angleYZ;
	D3DVECTOR4 lightDirectionTransformed;
	D3DVECTOR * lightDirectionRaw;
	PushIdentityMatrix();
	lightDirectionRaw = &this->lightDirectionRaw;
	if (this->lightDirectionRaw.y != 0.0f) {
		angleXY = -ATan(lightDirectionRaw->x, this->lightDirectionRaw.y);
	} else if (lightDirectionRaw->x > 0.0f) {
		angleXY = -0x4000;
	} else if (lightDirectionRaw->x < 0.0f) {
		angleXY = 0x4000;
	} else {
		angleXY = 0;
	}
	RotateZ(-angleXY);
	TransformNormal(&lightDirectionTransformed.x, &lightDirectionRaw->x);
	if (lightDirectionTransformed.z != 0.0f) {
		angleXZ = ATan(lightDirectionTransformed.x, lightDirectionTransformed.z);
	} else if (lightDirectionTransformed.x > 0.0f) {
		angleXZ = 0x4000;
	} else if (lightDirectionTransformed.x < 0.0f) {
		angleXZ = -0x4000;
	} else {
		angleXZ = 0;
	}
	RotateY(-angleXZ);
	TransformNormal(&lightDirectionTransformed.x, &lightDirectionTransformed.x);
	if (lightDirectionTransformed.z != 0.0f) {
		angleYZ = ATan(lightDirectionTransformed.y, FAbs(lightDirectionTransformed.z));
	} else if (lightDirectionTransformed.y > 0.0f) {
		angleYZ = 0x4000;
	} else if (lightDirectionTransformed.y < 0.0f) {
		angleYZ = -0x4000;
	} else {
		angleYZ = 0;
	}
	PopMatrix();
	PushMatrix();
	RotateZ(angleXY);
	RotateY(angleXZ);
	RotateX(angleYZ);
	TransformNormal(&g_lpMusashi->lightAxisX.x, &g_lightAxisX.x);
	TransformNormal(&g_lpMusashi->lightAxisDown.x, &g_lightAxisDown.x);
	PopMatrix();
}

// Address: 0x001F8B9C
// The axes that SetLightVectors turns into the MUSASHI light vectors
D3DVECTOR4 g_lightAxisX = { 1.0f, 0.0f, 0.0f, 0.0f };

// Address: 0x001F8BAC
D3DVECTOR4 g_lightAxisDown = { 0.0f, -1.0f, 0.0f, 0.0f };

extern DWORD g_gizaLayouts[2];

