/* JSRF Decompilation: JSRF/Effect/CLightingAction.cpp
CLightingAction, the colour and the direction of the light.
*/

#include "../Mission/CGizaModel.hpp"
#include "../Files/MotionFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../CMusashi.hpp"
#include "../../MUSASHI/MMath.hpp"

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
	TransformNormal(&this->lightDirectionTransformed, &this->lightDirectionRaw);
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
		angleXY = -DEG(90);
	} else if (lightDirectionRaw->x < 0.0f) {
		angleXY = DEG(90);
	} else {
		angleXY = 0;
	}
	RotateZ(-angleXY);
	TransformNormal((D3DVECTOR *)&lightDirectionTransformed, lightDirectionRaw);
	if (lightDirectionTransformed.z != 0.0f) {
		angleXZ = ATan(lightDirectionTransformed.x, lightDirectionTransformed.z);
	} else if (lightDirectionTransformed.x > 0.0f) {
		angleXZ = DEG(90);
	} else if (lightDirectionTransformed.x < 0.0f) {
		angleXZ = -DEG(90);
	} else {
		angleXZ = 0;
	}
	RotateY(-angleXZ);
	TransformNormal((D3DVECTOR *)&lightDirectionTransformed, (D3DVECTOR *)&lightDirectionTransformed);
	if (lightDirectionTransformed.z != 0.0f) {
		angleYZ = ATan(lightDirectionTransformed.y, FAbs(lightDirectionTransformed.z));
	} else if (lightDirectionTransformed.y > 0.0f) {
		angleYZ = DEG(90);
	} else if (lightDirectionTransformed.y < 0.0f) {
		angleYZ = -DEG(90);
	} else {
		angleYZ = 0;
	}
	PopMatrix();
	PushMatrix();
	RotateZ(angleXY);
	RotateY(angleXZ);
	RotateX(angleYZ);
	TransformNormal((D3DVECTOR *)&g_lpMusashi->lightAxisX, (D3DVECTOR *)&g_lightAxisX);
	TransformNormal((D3DVECTOR *)&g_lpMusashi->lightAxisDown, (D3DVECTOR *)&g_lightAxisDown);
	PopMatrix();
}

// Address: 0x001F8B9C
// The axes that SetLightVectors turns into the MUSASHI light vectors
D3DVECTOR4 g_lightAxisX = { 1.0f, 0.0f, 0.0f, 0.0f };

// Address: 0x001F8BAC
D3DVECTOR4 g_lightAxisDown = { 0.0f, -1.0f, 0.0f, 0.0f };

