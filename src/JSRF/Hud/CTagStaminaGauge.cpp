/* JSRF Decompilation: JSRF/Hud/CTagStaminaGauge.cpp
Object 0x00104E00-0x001052B0: the action CTagStaminaGauge (vtable 0x001D1F58, 16 slots; the
exception handler 0x00189978 serves its constructor).

The gauge is drawn at the screen position of the tag the player is on (projected by CMGameGL slot 0x90), moved by the same placement as CPlayerBubble (whole screen, two halves, or quarters). Its bar shrinks with the stamina that is left, and the material of its texture is tinted (0xFFB40000) when 0.3 or less is left.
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
		this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0xFB + i);
		if (this->sprites[i] != NULL) {
			this->sprites[i]->flags &= ~1;
			this->sprites[i]->drawMode = 5;
		}
	}
	this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x2C);
	this->unused_0x44 = 0;
	this->player = 0;
}

// Address: 0x00105050
// Status: matching
// CTagStaminaGauge::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00105070
// Status: matching
// Frame 0x14: the 0xFFB40000 tint is a second dword of the `material` array, stored between the
// two CMGameGL calls. `material` is declared at function scope: declared in the `front` block,
// the second +0x1B8 call loads parent->lastTagKind before g_pMGameGLInterface and the tint store.
// Passes 0, 3, 5 and 8 draw the gauge at the projected place of the tag when the owner shows it (bit 0x200 of its word at 0x16AC) and the tag is in front of the camera;
// passes 2 and 7 sort the action in front.
void CTagStaminaGauge::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)this->getParentAction();
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
	DWORD material[2];
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (owner->partFlags & 0x200) {
			this->player = camera->GetViewportIndex();
			CPlayer * parent = (CPlayer *)camera->m_lpParent;
			if (parent != NULL && parent->onExcludedTag != 0) {
				BOOL front = FALSE;
				float position[3];
				PushIdentityMatrix();
				g_pMGameGLInterface->SetProjection(camera->finalFov, 1.0f, 4000.0f);
				LookAt(camera->cameraPosition, camera->cameraTarget, camera->cameraRoll);
				TransformVertex(position, &parent->excludedTagPoint.x);
				if (position[2] > 1.0f) {
					front = TRUE;
				}
				g_pMGameGLInterface->ProjectToScreen(this->screen, (D3DVECTOR *)position);
				g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
				PopMatrix();
				if (front) {
					g_pMGameGLInterface->SetDepthBias(-25.0f);
					PushIdentityMatrix();
					TranslateCoord(&this->offset.x);
					this->PlaceSprite(position);
					position[2] = 0.0f;
					TranslateCoord(position);
					float ratio = 1.0f - parent->lastTagStamina / parent->lastTagStaminaMax;
					if (ratio >= 0.7f) {
						g_pMGameGLInterface->GetMaterialPart(this->sprites[parent->lastTagKind]->wholeMesh->parts[0].texture, eMATERIALPART_DIFFUSE, &material[0]);
						material[1] = 0xFFB40000;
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
// Not declared in the original: the implicit destructor (the vtable store and the base destructor).
CTagStaminaGauge::~CTagStaminaGauge() {
}

// Address: 0x00104EF0
// Status: matching
// Where the sprite goes, from the place of the tag on the screen (screen) in the
// 640x480 frame: the offset to the middle of the player's own view with one to
// four cameras, scaled to the draw space (the same as CPlayerBubble::PlaceSprite).
// out[2] is cleared once after the switch; VC7 copies that store into every
// return path. Writing it in each path (or gotos to shared tails) makes VC7
// keep the zero in edx and store and compare through it.
void CTagStaminaGauge::PlaceSprite(float * out) {
	switch (g_lpActMan->GetGlobal((eGLOBAL)12)) {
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

// 0x00105050 is the scalar deleting destructor (slot 0), generated with the destructor.
