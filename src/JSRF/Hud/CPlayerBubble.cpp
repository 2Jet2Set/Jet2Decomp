/* JSRF Decompilation: JSRF/Hud/CPlayerBubble.cpp
CPlayerBubble, the speech bubble of a player.
*/

#include "CPlayerBubble.hpp"
#include "../Event/PlayerCamera.hpp"
#include "../Player/CPlayer.hpp"
#include "../Files/Files.hpp"

// The state functions of the three kinds
// Address: 0x0021FF88
static PlayerBubbleState g_playerBubbleStates[3] = {
	&CPlayerBubble::StepTagSize,
	&CPlayerBubble::StepTalk,
	&CPlayerBubble::StepStartButton,
};

// Address: 0x001005F0
// Status: matching
// Makes the sprite of kind `kind` for the owner ownerId.
CPlayerBubble::CPlayerBubble(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId, int kind) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->kind = kind;
	this->sprite = NULL;
	this->animation = NULL;
	this->frame = 0.0f;
	this->unused_0x64 = -1;
	this->shown = 0;
	this->state = 0;
	this->unused_0x80 = 0;
	this->unused_0x84 = 0;
	this->unused_0x88 = 0;
	this->offset.x = -32.0f;
	this->offset.y = 24.0f;
	this->offset.z = 1220.0f;
	this->unused_0x68 = 0;
	switch (this->kind) {
	case 2:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xFE);
		this->openAnimation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2D);
		this->loopAnimation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2E);
		this->animation = this->openAnimation;
		break;
	case 1:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x7B);
		this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x13);
		break;
	case 0:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x39);
		this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0);
		break;
	}
}

// Address: 0x00100D60
// Status: matching
// CPlayerBubble::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00100D80
// Status: matching
// Draws the sprite at the player's point when it is in front of the camera, but not in the first-person view.
void CPlayerBubble::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
	if ((camera == NULL || camera->mode != CAMMODE_FIRSTPERSON) && (this->kind != 0 || (UINT)owner->GetPlayerWord(5) > 0)) {
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			if (this->shown != 0 && this->sprite != NULL) {
				CActBase * parent = camera->m_lpParent;
				BOOL front = FALSE;
				if (parent != NULL) {
					float position[3];
					PushIdentityMatrix();
					g_pMGameGLInterface->SetProjection(camera->finalFov, 1.0f, 4000.0f);
					LookAt(camera->cameraPosition, camera->cameraTarget, camera->cameraRoll);
					TransformVertex(position, &((CPlayer *)parent)->attachPointsWorld[ePLAYERPOINT_BUBBLE].x);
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
						this->sprite->Draw(this->animation, this->frame);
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
}

// Address: 0x00100710
// Status: matching
CPlayerBubble::~CPlayerBubble() {
	if (this->kind == 2) {
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, FALSE);
	}
}

// Address: 0x00100770
// Status: matching
void CPlayerBubble::Exec0Default() {
	(this->*g_playerBubbleStates[this->kind])();
}

// Address: 0x00100780
// Status: matching
// Where the sprite goes: the player's point on the 640x480 screen as an offset from the middle of the
// player's view (one to four cameras), in the units of the sprites.
void CPlayerBubble::PlaceSprite(float * out) {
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

// Address: 0x001008E0
// Status: matching
// Kind 0, the size of the tag (lastTagType of the player, 5 shown as 2). State 1 waits for the owner's flag,
// 2 plays the animation, 3 stays on its last frame, 5 runs it backwards once the flag is clear.
void CPlayerBubble::StepTagSize() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case 0:
		this->player = owner->GetViewportIndex();
		this->frame = 0.0f;
		this->state = 1;
	// the test of the flag stands here and in state 5: as one, it compiles differently
	case 1:
		if (owner->playerBubbleFlags & 0x80000000) {
			CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
			if (parent != NULL) {
				int pick = ((CPlayer *)parent)->lastTagType;
				if (pick == 5) {
					pick = 2;
				}
				this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
			}
			this->shown = 1;
			this->state = 2;
		}
		break;
	case 2: {
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = last;
			this->state = 3;
		}
		if (!(owner->playerBubbleFlags & 0x80000000)) {
			this->state = 5;
		}
		CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
		if (parent != NULL) {
			int pick = ((CPlayer *)parent)->lastTagType;
			if (pick == 5) {
				pick = 2;
			}
			this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
		}
		return;
	}
	case 3: {
		CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
		if (parent != NULL) {
			int pick = ((CPlayer *)parent)->lastTagType;
			if (pick == 5) {
				pick = 2;
			}
			this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
		}
		if (!(owner->playerBubbleFlags & 0x80000000)) {
			this->state = 5;
		}
		return;
	}
	case 5:
		this->frame -= 2.0f;
		if (this->frame <= 0.0f) {
			this->frame = 0.0f;
			this->shown = 0;
			this->state = 1;
		}
		if (owner->playerBubbleFlags & 0x80000000) {
			CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
			if (parent != NULL) {
				int pick = ((CPlayer *)parent)->lastTagType;
				if (pick == 5) {
					pick = 2;
				}
				this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
			}
			this->shown = 1;
			this->state = 2;
		}
		break;
	}
}

// Address: 0x00100AB0
// Status: matching
// Kind 1, the talking face: the same states with the flag 0x40000000.
void CPlayerBubble::StepTalk() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case 0:
		this->player = owner->GetViewportIndex();
		this->frame = 0.0f;
		this->state = 1;
	case 1:
		if (owner->playerBubbleFlags & 0x40000000) {
			this->shown = 1;
			this->state = 2;
		}
		break;
	case 2: {
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = last;
			this->state = 3;
		}
		if (!(owner->playerBubbleFlags & 0x40000000)) {
			this->state = 5;
		}
		break;
	}
	case 3:
		if (!(owner->playerBubbleFlags & 0x40000000)) {
			this->state = 5;
		}
		break;
	case 5:
		this->frame -= 2.0f;
		if (this->frame <= 0.0f) {
			this->frame = 0.0f;
			this->shown = 0;
			this->state = 1;
		}
		if (owner->playerBubbleFlags & 0x40000000) {
			this->shown = 1;
			this->state = 2;
		}
		break;
	}
}

// Address: 0x00100BB0
// Status: matching
// Kind 2, the START button: opens (2), loops (3), closes (5). Flag 1 of the pause menu is set meanwhile.
void CPlayerBubble::StepStartButton() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case 0:
		this->player = owner->GetViewportIndex();
		this->animation = this->openAnimation;
		this->frame = 0.0f;
		this->state = 1;
	case 1:
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, FALSE);
		if (owner->playerBubbleFlags & 0x20000000) {
			this->shown = 1;
			this->state = 2;
		}
		break;
	case 2: {
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, TRUE);
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = 0.0f;
			this->animation = this->loopAnimation;
			this->state = 3;
		}
		if (!(owner->playerBubbleFlags & 0x20000000)) {
			this->state = 5;
		}
		return;
	}
	case 3: {
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, TRUE);
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = 0.0f;
		}
		if (!(owner->playerBubbleFlags & 0x20000000)) {
			this->animation = this->openAnimation;
			this->frame = (float)this->animation->frames - 1.0f;
			this->state = 5;
		}
		return;
	}
	case 5:
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, FALSE);
		this->frame -= 2.0f;
		if (this->frame <= 0.0f) {
			this->frame = 0.0f;
			this->shown = 0;
			this->state = 1;
		}
		if (owner->playerBubbleFlags & 0x20000000) {
			this->shown = 1;
			this->state = 2;
		}
		break;
	}
}

