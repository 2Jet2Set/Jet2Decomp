/* JSRF Decompilation: JSRF/Hud/CPlayerBubble.cpp
Object 0x001005F0-0x00100F26: the action CPlayerBubble (vtable 0x001D1D00, 16
slots; the exception handler 0x00189848 serves its constructor and its
destructor).


The bubble (a 2D model and an animation of the game files, type SPRNORM) is drawn at the screen position of a point of the owner's player (attachPointsWorld[2], projected by CMGameGL slot 0x90), moved by a placement that depends on the
number of cameras (PlaceSprite: whole screen, two halves, or quarters). Kind 0 and 1 show one animation, kind 2 two (one that opens and closes it, and a loop) and keeps the flag 1 of the pause menu set (SetPauseMenuFlag) while it is on.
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
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0xFE);
		this->openAnimation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x2D);
		this->loopAnimation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x2E);
		this->animation = this->openAnimation;
		break;
	case 1:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x7B);
		this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x13);
		break;
	case 0:
		this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x39);
		this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0);
		break;
	}
}

// Address: 0x00100D60
// Status: matching
// CPlayerBubble::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00100D80
// Status: matching
// Passes 0, 3, 5 and 8 draw the sprite at the projected point of the player when it is in front of the camera and the owner's camera is not in mode 0xE;
// passes 2 and 7 sort the action in front.
void CPlayerBubble::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
	if ((camera == NULL || camera->mode != 0xE) && (this->kind != 0 || (UINT)owner->GetPlayerWord(5) > 0)) {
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
					TransformVertex(position, &((CPlayer *)parent)->attachPointsWorld[2].x);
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
		SetPauseMenuFlag(1, FALSE);
	}
}

// Address: 0x00100770
// Status: matching
void CPlayerBubble::Exec0Default() {
	(this->*g_playerBubbleStates[this->kind])();
}

// Address: 0x00100780
// Status: matching
// Where the sprite goes, from the point of the player on the screen (screen) in the
// 640x480 frame: the offset to the middle of the player's own view with one to
// four cameras, scaled to the draw space.
// out[2] is cleared once after the switch; VC7 copies that store into every
// return path. Writing it in each path (or gotos to shared tails) makes VC7
// keep the zero in edx and store and compare through it.
void CPlayerBubble::PlaceSprite(float * out) {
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

// Address: 0x001008E0
// Status: matching
// State 0 falls into the wait of state 1, and state 5 has its own copy of the wait: VC7 merges
// that copy with state 0's from the store of the state on. The id is read where it is passed.
// Kind 0: the sprite waits (state 1) until the owner's flag word at 0x16B0 goes
// negative, plays its animation (2), stays on the last frame (3) and runs
// backwards (5) when the flag is clear again. The lastTagType of the player picks the animation (5 counts as 2).
void CPlayerBubble::StepTagSize() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case 0:
		this->player = owner->GetViewportIndex();
		this->frame = 0.0f;
		this->state = 1;
	case 1:
		if (owner->playerBubbleFlags & 0x80000000) {
			CActBase * parent = g_lpActMan->GetAction(owner->cameraId)->m_lpParent;
			if (parent != NULL) {
				int pick = ((CPlayer *)parent)->lastTagType;
				if (pick == 5) {
					pick = 2;
				}
				this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, pick);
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
			this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, pick);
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
			this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, pick);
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
				this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, pick);
			}
			this->shown = 1;
			this->state = 2;
		}
		break;
	}
}

// Address: 0x00100AB0
// Status: matching
// Kind 1: the same machine, driven by bit 0x40000000 of the owner's word.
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
// Kind 2: the opening (state 2) and the loop (3), then the opening backwards (5), driven by
// bit 0x20000000 of the owner's word; the flag of the pause menu is set while it runs.
// The idle test is written out in states 1 and 5 and VC7 merges the tails; a goto
// from state 1 into the copy in state 5 gives the same blocks with the owner in ebx.
void CPlayerBubble::StepStartButton() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (this->state) {
	case 0:
		this->player = owner->GetViewportIndex();
		this->animation = this->openAnimation;
		this->frame = 0.0f;
		this->state = 1;
	case 1:
		SetPauseMenuFlag(1, FALSE);
		if (owner->playerBubbleFlags & 0x20000000) {
			this->shown = 1;
			this->state = 2;
		}
		break;
	case 2: {
		SetPauseMenuFlag(1, TRUE);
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
		SetPauseMenuFlag(1, TRUE);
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
		SetPauseMenuFlag(1, FALSE);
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

// 0x00100D60 is the scalar deleting destructor (slot 0), generated here.


