/* JSRF Decompilation: JSRF/Player/PlayerItems.cpp
The player's victory, death and defeat, the use of an item, and the constructor of CPointSprite (vtable
0x001CD4A8).
*/

#include "PlayerItems.hpp"
#include "../Event/PlayerCameraModes.hpp" // TurnAngle

#define ABS(x) ((x) < 0 ? -(x) : (x))
void __stdcall UpdatePointSprite(int point);

// Address: 0x0009C3C0
// Status: matching
CPointSprite::CPointSprite(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int point) : CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_SORTED2);
	this->point = point;
}

// Address: 0x0009C400
// Status: matching
CPointSprite::~CPointSprite() {
}

// Address: 0x0009C410
// Status: matching
void __stdcall UpdatePointSprite(int point) {
	if (point != -1) {
		eACTID drawing = g_lpActMan->m_CurrentDrawActID;
		RegisteredPoint * p = g_pointRegistry.FindPoint(point);
		UINT i;
		if (p->enabled != 0) {
			i = 0;
			if (p->hitCount > 0) {
				DWORD * cursor = &p->hitValues[0];
				do {
					if (drawing == *cursor) {
						UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_ADD);
						UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_FAST);
						return;
					}
					i++;
					cursor++;
				} while (i < p->hitCount);
			}
		}
		if (p->enabled != 0) {
			i = 0;
			if (p->pickCount > 0) {
				DWORD * cursor = &p->pickValues[0];
				do {
					if (drawing == *cursor) {
						UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_SLOW);
						UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_ADD);
						return;
					}
					i++;
					cursor++;
				} while (i < p->pickCount);
			}
		}
		UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_SLOW);
		UpdatePlayerWindowSprite(drawing, point, eWINDOWSPRITE_REMOVE);
	}
}

// Address: 0x0009C4D0
// Status: matching
void CPlayer::victory() {
	this->movementState = MOVESTATE_VICTORY;
	this->layersDisabled = 1;
	this->flashTimer = 0;
	this->boostTimer = 0;
	this->heldItem = ITEM_NONE;
	this->opacity = 1.0f;
	this->invisible = 0;
	this->invincible = 0;
	StopLoopSounds();
	this->cameraMode = CAMMODE_VICTORY;
	this->requestedAnimation = ePLAYERANIMATION_VICTORY;
	ClearOverlayState();
	((CPlayerInput *)getParentAction())->state = ePLAYERINPUT_VICTORY;
}

// Address: 0x0009C550
// Status: matching
void CPlayer::die(int animation) {
	this->movementState = MOVESTATE_DEAD;
	if (this->cameraActID > 0) {
		PlayDefeatVoice();
	}
	this->layersDisabled = 1;
	this->flashTimer = 0;
	this->boostTimer = 0;
	this->heldItem = ITEM_NONE;
	this->opacity = 1.0f;
	this->invisible = 0;
	this->invincible = 0;
	StopLoopSounds();
	((CPlayerInput *)getParentAction())->state = ePLAYERINPUT_DEAD;
	this->cameraMode = CAMMODE_GAMEOVER;
	this->requestedAnimation = animation;
	dropBall();
	ClearOverlayState();
	if (this->hasBackTag != 0) {
		g_lpTagManager.SetTagActive(this->backTagId, 0);
	}
}

// Address: 0x0009C600
// Status: matching
void CPlayer::lose() {
	this->movementState = MOVESTATE_LOSE;
	if (this->cameraActID > 0) {
		PlayDefeatVoice();
	}
	this->layersDisabled = 1;
	this->flashTimer = 0;
	this->boostTimer = 0;
	this->heldItem = ITEM_NONE;
	this->opacity = 1.0f;
	this->invisible = 0;
	this->invincible = 0;
	StopLoopSounds();
	this->cameraMode = CAMMODE_GAMEOVER;
	this->requestedAnimation = ePLAYERANIMATION_LOSE;
	ClearOverlayState();
	((CPlayerInput *)getParentAction())->state = ePLAYERINPUT_LOST;
}

// Without a weapon or the ball in hand, spends cans on a boost and turns towards the point locked on; else
// throws it or uses the item. No boost starts with fromButton clear. Returns whether one did.
// Address: 0x0009C690
// Status: matching
int CPlayer::useItem(int fromButton) {
	int started = 0;
	RegisteredPoint * point;
	D3DVECTOR toTarget;
	D3DVECTOR local;
	PlayerCamera * cam;
	int target;
	BOOL found;
	if (this->heldItem < ITEM_BOOSTDASH) {
		if (fromButton != 0
		    && ((GetButtons() & ePLAYERBUTTON_BOOSTPRESSED) || (IsComputerPlayer() && (UINT)this->lockOnFrames > 300 && this->autoBoostDelay == 0 && (ParentNodeFlags() & ePATHNODEFLAG_BOOST)))
		    && this->boostTimer == 0 && this->throwCooldown == 0 && cansGreaterOrEqual(this->stats->cansToBoost)) {
			subtractCans(this->stats->cansToBoost);
			this->boostTimer = this->params->boostTime;
			started = 1;
			this->sliding = 0;
			this->braking = 0;
			this->boostTargetPoint = -1;
			if (this->lockedOn != 0 && this->lockOnPointId != -1
			    && (this->movementState == MOVESTATE_SKATE || this->movementState == MOVESTATE_UNDEF)) {
				point = g_pointRegistry.FindPoint(this->lockOnPointId);
				if (point != NULL) {
					switch (point->type) {
					case 0:
						this->boostTargetPoint = this->lockOnPointId;
					case 1: {
						toTarget.x = this->lockonCamPos.x - this->position.x;
						toTarget.y = this->lockonCamPos.y - this->position.y;
						toTarget.z = this->lockonCamPos.z - this->position.z;
						PushIdentityMatrix();
						RotateX(this->angles[0]);
						RotateZ(this->angles[2]);
						TransposeMatrix();
						TransformNormal(&local.x, &toTarget.x);
						PopMatrix();
						this->angles[1] = ATan(local.x, local.z);
						this->lockDashed = 1;
						break;
					}
					}
					if (IsComputerPlayer()) {
						this->autoBoostDelay = 600;
					}
				}
			}
		}
	} else {
		found = FALSE;
		target = -1;
		if (this->heldItem == ITEM_BALL && IsComputerPlayer() && this->targeted != 0 && (ParentNodeFlags() & ePATHNODEFLAG_THROWBALL) && (UINT)this->ballHoldFrames > 0xB4) {
			for (int i = 0; i < 4; i++) {
				CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(i + eACTID_PLAYERINPUT_MIN));
				if (state != NULL) {
					CPlayer * other = (CPlayer *)g_lpActMan->GetAction(state->childActID);
					if (other != NULL && other->team == this->team && other->controllerIndex != this->controllerIndex && other->movementState != MOVESTATE_DEAD) {
						float dist = vDist(&other->position, &this->position);
						if (dist < 350.0f) {
						target = state->childActID;
						found = TRUE;
						break;
						}
					}
				}
			}
		}
		if (this->heldItem == ITEM_BALL && IsComputerPlayer() && (ParentNodeFlags() & ePATHNODEFLAG_THROWBALL) && (UINT)this->ballHoldFrames > 0xB4 && this->lockOnPointId != -1) {
			point = g_pointRegistry.FindPoint(this->lockOnPointId);
			if (point != NULL && this->team == point->team) {
				target = point->owner;
				found = TRUE;
			}
		}
		if (found) {
			if (ThrowBombOrBall(1, target)) {
				this->heldItem = ITEM_NONE;
			}
		} else if ((GetButtons() & ePLAYERBUTTON_BOOSTPRESSED) || (this->itemDelay == 0 && IsComputerPlayer() && (ParentNodeFlags() & ePATHNODEFLAG_USEITEM))) {
			if (this->vsItemPicture == 0) {
				switch (this->heldItem) {
				case ITEM_BOOSTDASH:
				case ITEM_CROSSHAIR:
					this->heldItem = ITEM_NONE;
					break;
				case ITEM_INVINCIBILITY:
					new CAttachedEffect(this, eACTID_NOTINDEXED, eACTFLAG_NONE, eEFFECT_INVINCIBILITY, ePLAYERPOINT_BODY);
					this->powerupTimer = 600;
					this->invincible = 1;
					this->invisible = 0;
					this->heldItem = ITEM_NONE;
					PlayInvincibleEnable();
					break;
				case ITEM_MINE:
					if (PlaceMine()) {
						this->heldItem = ITEM_NONE;
					}
					break;
				case ITEM_BOMB1:
					if (ThrowBombOrBall(0, -1)) {
						this->heldItem = ITEM_NONE;
					}
					break;
				case ITEM_BOMB2:
					if (ThrowBombOrBall(0, -1)) {
						this->heldItem = ITEM_BOMB1;
						if (IsComputerPlayer()) {
							this->itemDelay = 0x78;
						}
					}
					break;
				case ITEM_BOMB3:
					if (ThrowBombOrBall(0, -1)) {
						this->heldItem = ITEM_BOMB2;
						if (IsComputerPlayer()) {
							this->itemDelay = 0x78;
						}
					}
					break;
				case ITEM_INVISIBLE:
					this->powerupTimer = 600;
					this->invincible = 0;
					this->invisible = 1;
					this->heldItem = ITEM_NONE;
					PlayInvisibleEnable();
					break;
				case ITEM_CAN1: {
					cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
					if (cam != NULL) {
						UseCanPowerUp(cam->windowID, 1);
					}
					this->heldItem = ITEM_NONE;
					break;
				}
				case ITEM_CAN20: {
					cam = (PlayerCamera *)g_lpActMan->GetAction(this->cameraActID);
					if (cam != NULL) {
						UseCanPowerUp(cam->windowID, 0x14);
					}
					this->heldItem = ITEM_NONE;
					break;
				}
				case ITEM_BALL:
					if (IsComputerPlayer()) {
						break;
					}
					if (ThrowBombOrBall(1, -1)) {
						this->heldItem = ITEM_NONE;
					}
					break;
				}
			}
		}
	}
	return started;
}

// Address: 0x0009CBC0
// Status: matching
