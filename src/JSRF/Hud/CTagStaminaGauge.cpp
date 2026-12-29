/* JSRF Decompilation: JSRF/Hud/CTagStaminaGauge.cpp
CTagStaminaGauge, the gauge at the tag a player is on.
*/

#include <string.h>
#include "CTagStaminaGauge.hpp"
#include "../Files/Files.hpp"
#include "../Player/CPlayer.hpp"

// Address: 0x00104E00
// Status: matching
CTagStaminaGauge::CTagStaminaGauge(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->getParentAction();
	memset(this->sprites, 0, sizeof(this->sprites));
	this->animation = NULL;
	this->unused_0x68.x = 0.0f;
	this->unused_0x68.y = 0.0f;
	this->unused_0x68.z = 0.0f;
	this->offset.x = -32.0f;
	this->offset.y = 24.0f;
	this->offset.z = 1220.0f;
	for (int i = 0; i < 3; i++) {
		this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xFB + i);
		if (this->sprites[i] != NULL) {
			SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_LIT, FALSE);
			this->sprites[i]->drawMode = eMODELDRAW_WHOLEBYMATERIAL;
		}
	}
	this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2C);
	this->unused_0x44 = 0;
	this->player = 0;
}

// Address: 0x00105050
// Status: matching
// CTagStaminaGauge::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00105070
// Status: matching
// Draws the gauge at the tag when it is in front of the camera; red once 70 percent are spent.
void CTagStaminaGauge::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)this->getParentAction();
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
	DWORD material[2];
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (owner->partFlags & eWINDOWPART_TAGSTAMINA) {
			this->player = camera->GetViewportIndex();
			CPlayer * parent = (CPlayer *)camera->m_lpParent;
			if (parent != NULL && parent->onExcludedTag != 0) {
				BOOL front = FALSE;
				D3DVECTOR position;
				PushIdentityMatrix();
				g_pMGameGLInterface->SetProjection(camera->finalFov, 1.0f, 4000.0f);
				LookAt(&camera->cameraPosition.x, &camera->cameraTarget.x, camera->cameraRoll);
				TransformVertex(&position.x, &parent->excludedTagPoint.x);
				if (position.z > 1.0f) {
					front = TRUE;
				}
				g_pMGameGLInterface->ProjectToScreen(this->screen, &position);
				g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
				PopMatrix();
				if (front) {
					g_pMGameGLInterface->SetDepthBias(-25.0f);
					PushIdentityMatrix();
					TranslateCoord(&this->offset.x);
					this->PlaceSprite(&position.x);
					position.z = 0.0f;
					TranslateCoord(&position.x);
					float ratio = 1.0f - parent->lastTagStamina / parent->lastTagStaminaMax;
					if (ratio >= 0.7f) {
						g_pMGameGLInterface->GetMaterialPart(this->sprites[parent->lastTagKind]->wholeMesh->parts[0].texture, eMATERIALPART_DIFFUSE, &material[0]);
						material[1] = 0xFFB40000;   // not in the call: there it compiles differently
						g_pMGameGLInterface->SetMaterialPart(this->sprites[parent->lastTagKind]->wholeMesh->parts[0].texture, eMATERIALPART_DIFFUSE, material[1]);
					}
					this->sprites[parent->lastTagKind]->Draw(this->animation, ratio);
					if (ratio >= 0.7f) {
						g_pMGameGLInterface->SetMaterialPart(this->sprites[parent->lastTagKind]->wholeMesh->parts[0].texture, eMATERIALPART_DIFFUSE, material[0]);
					}
					PopMatrix();
					g_pMGameGLInterface->SetDepthBias(0.0f);
				}
			}
		}
		break;
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x00104EE0
// Status: matching
// Not declared in the original: the implicit destructor.
CTagStaminaGauge::~CTagStaminaGauge() {
}

// Address: 0x00104EF0
// Status: matching
// Where the sprite goes, as CPlayerBubble::PlaceSprite: the tag's point on the 640x480 screen as an offset
// from the middle of the player's view.
void CTagStaminaGauge::PlaceSprite(float * out) {
	switch (g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED)) {
	case 4:
		switch (this->player) {
		case 0:
			out[0] = this->screen[0] * 0.2f;
			out[1] = this->screen[1] * -0.2f;
			break;
		case 1:
			out[0] = (this->screen[0] - 320.0f) * 0.2f;
			out[1] = this->screen[1] * -0.2f;
			break;
		case 2:
			out[0] = this->screen[0] * 0.2f;
			out[1] = (this->screen[1] - 240.0f) * -0.2f;
			break;
		case 3:
			out[0] = (this->screen[0] - 320.0f) * 0.2f;
			out[1] = (this->screen[1] - 240.0f) * -0.2f;
			break;
		}
		break;
	case 3:
		switch (this->player) {
		case 0:
			out[0] = this->screen[0] * 0.2f;
			out[1] = this->screen[1] * -0.2f;
			break;
		case 1:
			out[0] = (this->screen[0] - 320.0f) * 0.2f;
			out[1] = this->screen[1] * -0.2f;
			break;
		case 2:
			out[0] = (this->screen[0] - 160.0f) * 0.2f;
			out[1] = (this->screen[1] - 240.0f) * -0.2f;
			break;
		}
		break;
	case 2:
		switch (this->player) {
		case 0:
			out[0] = this->screen[0] * 0.2f;
			break;
		case 1:
			out[0] = (this->screen[0] - 320.0f) * 0.2f;
			break;
		}
		if (this->screen[1] < 240.0f) {
			out[1] = (this->screen[1] + this->screen[1] - 240.0f) * -0.1f;
		} else {
			out[1] = ((this->screen[1] - 240.0f) + (this->screen[1] - 240.0f) + 240.0f) * -0.1f;
		}
		break;
	default:
		out[0] = this->screen[0] * 0.1f;
		out[1] = this->screen[1] * -0.1f;
		break;
	}
	out[2] = 0.0f;
}
