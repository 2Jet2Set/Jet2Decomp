/* JSRF Decompilation: JSRF/Hud/CDirectionArrow.cpp
Object 0x001022C0-0x001028F5: the action CDirectionArrow (vtable 0x001D1DD0, 16
slots; the exception handler 0x001898BE serves its constructor).

An arrow in the upper middle of the screen that turns towards the target (in mode 1 also up and down): it fades in (states 0, 1, 6), stays (2), fades out for good (3, 7) and in mode 1 stays hidden while the owner shows the name of an exit (4, 5).
*/

#include "CDirectionArrow.hpp"
#include "../Files/Files.hpp"
#include "../Event/PlayerCamera.hpp"
#include "../Player/CPlayer.hpp"
// Address: 0x001022C0
// Status: matching
// Makes the arrow (mode 0: the model 0x78 with the caption of the kind captionKind; mode 1: 0x79 with the kind 0x27) and the CCaption that tells the end in captionDone.
CDirectionArrow::CDirectionArrow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int mode, UINT captionKind, D3DVECTOR * target) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->mode = mode;
	this->captionKind = captionKind;
	if (mode == 0) {
		if (target != NULL) {
			this->target.x = target->x;
			this->target.y = target->y;
			this->target.z = target->z;
		} else {
			this->target.x = 0.0f;
			this->target.y = 0.0f;
			this->target.z = 0.0f;
		}
	} else if (!CurrentFlagPosition(&this->target)) {
		this->target.x = 0.0f;
		this->target.y = 0.0f;
		this->target.z = 0.0f;
	}
	this->targetCopy.x = this->target.x;
	this->targetCopy.y = this->target.y;
	this->targetCopy.z = this->target.z;
	this->angleX = 0;
	this->angleY = 0;
	this->unused_0x80[0] = 0;
	this->unused_0x80[1] = 0;
	this->unused_0x80[2] = 0;
	this->unused_0x80[3] = 0;
	this->unused_0x80[4] = 0;
	this->unused_0x80[5] = 0;
	this->unused_0x80[6] = 0;
	this->unused_0x44 = 0;
	this->origin.x = g_spriteOrigins[1][0].x;
	this->origin.y = g_spriteOrigins[1][0].y;
	this->origin.z = g_spriteOrigins[1][0].z;
	this->state = 0;
	this->unused_0xA8 = 0;
	this->captionDone = 0;
	this->captionId = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
	switch (this->mode) {
	case 0:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x78);
		new CCaption(this, this->captionId, eACTFLAG_SORTED2, this->captionKind, &this->captionDone, 0, -1);
		break;
	case 1:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x79);
		new CCaption(this, this->captionId, eACTFLAG_SORTED2, 0x27, &this->captionDone, 0, -1);
		break;
	}
}

// Address: 0x001026E0
// Status: matching
// CDirectionArrow::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00102700
// Status: matching
// States: 0 starts (falls into 1), 1 and 6 fade in (+1/30 per frame), 2 waits for
// bit 0x20000000 of the owner's flags (mode 1) and starts the caption fading out,
// 3 and 4 fade out, 5 waits for the bit to be cleared, 7 deletes when the caption is done. Every path ends by turning the arrow (PointAtTarget).
void CDirectionArrow::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (this->mode == 1) {
		CurrentFlagPosition(&this->target);
	}
	switch (this->state) {
	case 0:
		this->alpha = 0.0f;
		this->state = 1;
	case 1:
	case 6:
		this->alpha += 1.0f / 30.0f;
		if (this->alpha >= 1.0f) {
			this->alpha = 1.0f;
			this->state = 2;
			PointAtTarget();
			return;
		}
		break;
	case 2:
		if (this->mode == 1 && owner != NULL && (owner->windowFlags & 0x20000000)) {
			this->state = 4;
			CCaption * caption = (CCaption *)g_lpActMan->GetAction(this->captionId);
			if (caption != NULL) {
				caption->SetFlagBits(0x20000000, TRUE);
				PointAtTarget();
				return;
			}
		}
		break;
	case 3:
		this->alpha -= 1.0f / 30.0f;
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
			this->state = 7;
			PointAtTarget();
			return;
		}
		break;
	case 4:
		this->alpha -= 1.0f / 30.0f;
		if (this->alpha <= 0.0f) {
			this->alpha = 0.0f;
			this->state = 5;
			PointAtTarget();
			return;
		}
		break;
	case 5:
		if (this->mode == 1 && owner != NULL && !(owner->windowFlags & 0x20000000)) {
			this->state = 6;
			CCaption * caption = (CCaption *)g_lpActMan->GetAction(this->captionId);
			if (caption != NULL) {
				caption->SetFlagBits(0x20000000, FALSE);
				caption->SetFlagBits(0x10000000, TRUE);
				PointAtTarget();
				return;
			}
		}
		break;
	case 7:
		if (this->captionDone != 0) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		break;
	}
	PointAtTarget();
}

// 0x001026E0 is the scalar deleting destructor (slot 0), generated here.

// Address: 0x00102480
// Status: matching
CDirectionArrow::~CDirectionArrow() {
}

// Address: 0x00102490
// Status: matching
// Passes 0, 3, 5 and 8 draw the model, at 32 right and 12 below the origin, turned
// by the two angles (the second only in mode 1), with the alpha as its own alpha
// while it is below 1; pass 7 sorts the action in front.
void CDirectionArrow::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (this->alpha > 0.0f) {
			g_pMGameGLInterface->SetDepthBias(-24.9f);
			PushIdentityMatrix();
			TranslateCoord((float *)&this->origin);
			TranslateX(32.0f);
			TranslateY(-12.0f);
			RotateY(this->angleY);
			if (this->mode == 1) {
				RotateX(this->angleX);
			}
			if (this->sprite != NULL) {
				if (this->alpha < 1.0f) {
					this->sprite->alphaOverride = this->alpha;
				}
				this->sprite->Draw(NULL, 0.0f);
				if (this->alpha < 1.0f) {
					this->sprite->alphaOverride = 1.0f;
				}
			}
			PopMatrix();
			g_pMGameGLInterface->SetDepthBias(0.0f);
		}
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x001025B0
// Status: matching
// Turns the arrow towards the target: angleY from the
// direction from the player to the target minus the heading of the camera, and
// in mode 1 angleX from the height.
void CDirectionArrow::PointAtTarget() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	if (owner != NULL) {
		PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
		if (camera != NULL && camera->m_lpParent != NULL) {
			CPlayer * parent = (CPlayer *)camera->m_lpParent;
			D3DVECTOR delta;
			delta.x = this->target.x - parent->position.x;
			delta.y = this->target.y - parent->position.y;
			delta.z = this->target.z - parent->position.z;
			this->angleY = ATan(delta.x, delta.z);
			this->angleY -= ATan(camera->target.x - camera->pos.x, camera->target.z - camera->pos.z);
			if (this->mode == 1) {
				D3DVECTOR flat;
				flat.x = delta.x;
				flat.y = 0.0f;
				flat.z = delta.z;
				float length = vNorm(&flat);
				this->angleX = ATan(-delta.y, length);
			}
		}
	}
}

// Address: 0x001026B0
// Status: matching
// Starts the fade out and tells the caption to end (state 6).
void CDirectionArrow::StartFadeOut() {
	this->state = 3;
	CCaption * caption = (CCaption *)g_lpActMan->GetAction(this->captionId);
	if (caption != NULL) {
		caption->SetState(6);
	}
}
