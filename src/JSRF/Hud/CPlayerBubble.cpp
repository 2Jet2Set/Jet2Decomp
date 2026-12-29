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
	this->state = STATE_NEW;
	this->unused_0x80 = 0;
	this->unused_0x84 = 0;
	this->unused_0x88 = 0;
	this->offset.x = -32.0f;
	this->offset.y = 24.0f;
	this->offset.z = 1220.0f;
	this->unused_0x68 = 0;
	switch (this->kind) {
	case KIND_START_BUTTON:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xFE);
		this->openAnimation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2D);
		this->loopAnimation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x2E);
		this->animation = this->openAnimation;
		break;
	case KIND_TALK:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x7B);
		this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x13);
		break;
	case KIND_TAG_SIZE:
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
	if ((camera == NULL || camera->mode != CAMMODE_FIRSTPERSON) && (this->kind != KIND_TAG_SIZE || (UINT)owner->GetPlayerWord(ePLAYERWORD_CANS) > 0)) {
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			if (this->shown != 0 && this->sprite != NULL) {
				CActBase * parent = camera->m_lpParent;
				BOOL front = FALSE;
				if (parent != NULL) {
					D3DVECTOR position;
					PushIdentityMatrix();
					g_pMGameGLInterface->SetProjection(camera->finalFov, 1.0f, 4000.0f);
					LookAt(&camera->cameraPosition.x, &camera->cameraTarget.x, camera->cameraRoll);
					TransformVertex(&position.x, &((CPlayer *)parent)->attachPointsWorld[ePLAYERPOINT_BUBBLE].x);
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
	if (this->kind == KIND_START_BUTTON) {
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
// Kind 0, the size of the tag (lastTagType of the player, 5 shown as 2). The animation plays once the
// owner's flag is set, stays on its last frame and runs backwards when the flag is clear.
void CPlayerBubble::StepTagSize() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case STATE_NEW:
		this->player = owner->GetViewportIndex();
		this->frame = 0.0f;
		this->state = STATE_HIDDEN;
	// the test of the flag stands here and in STATE_CLOSES: as one, it compiles differently
	case STATE_HIDDEN:
		if (owner->playerBubbleFlags & CMissionWindow::BUBBLE_TAGSIZE) {
			CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
			if (parent != NULL) {
				int pick = ((CPlayer *)parent)->lastTagType;
				if (pick == eTAGTYPE_GRAFFITISTOP) {
					pick = eTAGTYPE_M;
				}
				this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
			}
			this->shown = 1;
			this->state = STATE_OPENS;
		}
		break;
	case STATE_OPENS: {
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = last;
			this->state = STATE_OPEN;
		}
		if (!(owner->playerBubbleFlags & CMissionWindow::BUBBLE_TAGSIZE)) {
			this->state = STATE_CLOSES;
		}
		CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
		if (parent != NULL) {
			int pick = ((CPlayer *)parent)->lastTagType;
			if (pick == eTAGTYPE_GRAFFITISTOP) {
				pick = eTAGTYPE_M;
			}
			this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
		}
		return;
	}
	case STATE_OPEN: {
		CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
		if (parent != NULL) {
			int pick = ((CPlayer *)parent)->lastTagType;
			if (pick == eTAGTYPE_GRAFFITISTOP) {
				pick = eTAGTYPE_M;
			}
			this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
		}
		if (!(owner->playerBubbleFlags & CMissionWindow::BUBBLE_TAGSIZE)) {
			this->state = STATE_CLOSES;
		}
		return;
	}
	case STATE_CLOSES:
		this->frame -= 2.0f;
		if (this->frame <= 0.0f) {
			this->frame = 0.0f;
			this->shown = 0;
			this->state = STATE_HIDDEN;
		}
		if (owner->playerBubbleFlags & CMissionWindow::BUBBLE_TAGSIZE) {
			CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
			if (parent != NULL) {
				int pick = ((CPlayer *)parent)->lastTagType;
				if (pick == eTAGTYPE_GRAFFITISTOP) {
					pick = eTAGTYPE_M;
				}
				this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, pick);
			}
			this->shown = 1;
			this->state = STATE_OPENS;
		}
		break;
	}
}

// Address: 0x00100AB0
// Status: matching
// Kind 1, the talking face: the same with BUBBLE_TALK.
void CPlayerBubble::StepTalk() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case STATE_NEW:
		this->player = owner->GetViewportIndex();
		this->frame = 0.0f;
		this->state = STATE_HIDDEN;
	case STATE_HIDDEN:
		if (owner->playerBubbleFlags & CMissionWindow::BUBBLE_TALK) {
			this->shown = 1;
			this->state = STATE_OPENS;
		}
		break;
	case STATE_OPENS: {
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = last;
			this->state = STATE_OPEN;
		}
		if (!(owner->playerBubbleFlags & CMissionWindow::BUBBLE_TALK)) {
			this->state = STATE_CLOSES;
		}
		break;
	}
	case STATE_OPEN:
		if (!(owner->playerBubbleFlags & CMissionWindow::BUBBLE_TALK)) {
			this->state = STATE_CLOSES;
		}
		break;
	case STATE_CLOSES:
		this->frame -= 2.0f;
		if (this->frame <= 0.0f) {
			this->frame = 0.0f;
			this->shown = 0;
			this->state = STATE_HIDDEN;
		}
		if (owner->playerBubbleFlags & CMissionWindow::BUBBLE_TALK) {
			this->shown = 1;
			this->state = STATE_OPENS;
		}
		break;
	}
}

// Address: 0x00100BB0
// Status: matching
// Kind 2, the START button. ePAUSEMENU_CITYFULL is set meanwhile.
void CPlayerBubble::StepStartButton() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case STATE_NEW:
		this->player = owner->GetViewportIndex();
		this->animation = this->openAnimation;
		this->frame = 0.0f;
		this->state = STATE_HIDDEN;
	case STATE_HIDDEN:
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, FALSE);
		if (owner->playerBubbleFlags & CMissionWindow::BUBBLE_START) {
			this->shown = 1;
			this->state = STATE_OPENS;
		}
		break;
	case STATE_OPENS: {
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, TRUE);
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = 0.0f;
			this->animation = this->loopAnimation;
			this->state = STATE_OPEN;
		}
		if (!(owner->playerBubbleFlags & CMissionWindow::BUBBLE_START)) {
			this->state = STATE_CLOSES;
		}
		return;
	}
	case STATE_OPEN: {
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, TRUE);
		this->frame += 1.0f;
		float last = (float)this->animation->frames - 1.0f;
		if (this->frame > last) {
			this->frame = 0.0f;
		}
		if (!(owner->playerBubbleFlags & CMissionWindow::BUBBLE_START)) {
			this->animation = this->openAnimation;
			this->frame = (float)this->animation->frames - 1.0f;
			this->state = STATE_CLOSES;
		}
		return;
	}
	case STATE_CLOSES:
		SetPauseMenuFlag(ePAUSEMENU_CITYFULL, FALSE);
		this->frame -= 2.0f;
		if (this->frame <= 0.0f) {
			this->frame = 0.0f;
			this->shown = 0;
			this->state = STATE_HIDDEN;
		}
		if (owner->playerBubbleFlags & CMissionWindow::BUBBLE_START) {
			this->shown = 1;
			this->state = STATE_OPENS;
		}
		break;
	}
}

