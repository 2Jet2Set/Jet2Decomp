/* JSRF Decompilation: JSRF/Actor/CTrainMachine.cpp
Object 0x000F2090-0x000F37AC: the state machine CTrainMachine (vtable
0x001CF040, 0xAC bytes) of the mission object, derived from CAttackMachine
(MissionMachine).
*/

#include "CTrainMachine.hpp"
#include "../Core/KeyframeAnimation.hpp"

// The states by number
// Address: 0x0021B0F0
static TrainMachineState g_trainStates[32] = {
	&CTrainMachine::ChooseAttack,
	&CTrainMachine::Wait,
	&CTrainMachine::StartPairs,
	&CTrainMachine::WaitForPair,
	&CTrainMachine::SlowForPair,
	&CTrainMachine::PlacePairRibbons,
	&CTrainMachine::FeedPairRibbons,
	&CTrainMachine::EndPairs,
	&CTrainMachine::StartSingles,
	&CTrainMachine::WaitForSingle,
	&CTrainMachine::SlowForSingle,
	&CTrainMachine::PlaceSingleRibbon,
	&CTrainMachine::FeedSingleRibbon,
	&CTrainMachine::EndSingles,
	&CTrainMachine::StartTriples,
	&CTrainMachine::WaitForTriple,
	&CTrainMachine::SlowForTriple,
	&CTrainMachine::PlaceTripleRibbons,
	&CTrainMachine::FeedTripleRibbons,
	&CTrainMachine::EndTriples,
	&CTrainMachine::StartGuns,
	&CTrainMachine::WaitForGun,
	&CTrainMachine::SlowForGun,
	&CTrainMachine::ShootGun,
	&CTrainMachine::CloseGun,
	&CTrainMachine::EndGuns,
	&CTrainMachine::StartBothGuns,
	&CTrainMachine::WaitForBothGuns,
	&CTrainMachine::SlowForBothGuns,
	&CTrainMachine::ShootBothGuns,
	&CTrainMachine::CloseBothGuns,
	&CTrainMachine::EndBothGuns
};

// The places (on the bones of the model) of the effects, the bones, and the
// orders in which the effects run
// Address: 0x0021B170
static D3DVECTOR g_ribbonPlace = { 0.0f, 71.229f, 56.9943f };
// Address: 0x0021B17C
static int g_ribbonParts[4] = { 0x12, 0x14, 5, 7 };
// Address: 0x0021B18C
static D3DVECTOR g_shotEffectPlace = { 0.0f, 22.3439f, -82.3802f };
// Address: 0x0021B198
static D3DVECTOR g_shotOrigin = { -9.0f, 0.0f, -80.0f };
// Address: 0x0021B1A4
static int g_shotParts[2] = { 0x15, 8 };
// Address: 0x0021B1AC
static D3DVECTOR g_effectPlaceFirst = { 0.0f, 40.6981f, 70.4582f };
// Address: 0x0021B1B8
static D3DVECTOR g_effectPlaceSecond = { 0.0f, 48.7832f, 61.8721f };
// Address: 0x0021B1C4
static D3DVECTOR g_effectPlaceThird = { 0.0f, 71.229f, 56.9943f };
// Address: 0x0021B1D0
static int g_effectParts[4] = { 0x12, 0x14, 5, 7 };
// Address: 0x0021B1E0
static D3DVECTOR g_gunSoundPlace = { 0.0f, 0.0f, -80.0f };
// Address: 0x0021B1EC
static int g_gunParts[2] = { 0x15, 8 };
// Address: 0x0021B1F4
static int g_pairNextEffect[4] = { 1, 0, 3, 2 };
// Address: 0x0021B204
static int g_effectOrder[5] = { 2, 0, 3, 1, -1 };

// Address: 0x000F2090
// Status: matching
// State 0: pauses for 60 frames (state 1), then goes to the state 8 when half of the
// tags are painted, else to the state 2.
void CTrainMachine::ChooseAttack() {
	CMissionObject * owner = this->owner;
	this->state = STATE_WAIT;
	this->next = (owner->flags & eTRAINFLAG_HALFPAINTED) ? 8 : 2;
	this->counter = 0x3C;
	owner->flags &= ~eTRAINFLAG_FAR;
}

// Address: 0x000F20D0
// Status: matching
// State 1: waits for the clock, then goes to the state chosen by the one before.
void CTrainMachine::Wait() {
	this->counter--;
	if (this->counter <= 0) {
		this->state = this->next;
	}
}

// Address: 0x000F20F0
// Status: matching
void CTrainMachine::WaitForPair() {
	if (this->effectStates[this->firstEffect] == 2) {
		this->state = STATE_SLOW_FOR_PAIR;
		this->counter = 0x78;
		this->owner->flags |= eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F2120
// Status: matching
void CTrainMachine::SlowForPair() {
	this->counter--;
	if (this->counter <= 0) {
		this->state = STATE_PLACE_PAIR_RIBBONS;
		this->owner->flags &= ~eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F2140
// Status: matching
// State 7: when no effect runs and the owner is not done, starts again with the
// sequence at the state 0x14, else goes back to the state 0.
void CTrainMachine::EndPairs() {
	BOOL idle = TRUE;
	if (this->effectStates[0] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[1] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[2] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[3] == 0 && idle) {
		if ((this->owner->flags & (eTRAINFLAG_FAR | eOBJECTFLAG_BEATEN)) == 0) {
			this->state = STATE_WAIT;
			this->next = 0x14;
			this->counter = 0x78;
		} else {
			this->state = STATE_CHOOSE_ATTACK;
		}
	}
}

// Address: 0x000F21A0
// Status: matching
void CTrainMachine::WaitForSingle() {
	if (this->effectStates[this->effectIndex] == 2) {
		this->state = STATE_SLOW_FOR_SINGLE;
		this->counter = 0x3C;
		this->owner->flags |= eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F21D0
// Status: matching
void CTrainMachine::SlowForSingle() {
	this->counter--;
	if (this->counter <= 0) {
		this->state = STATE_PLACE_SINGLE_RIBBON;
		this->owner->flags &= ~eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F21F0
// Status: matching
// State 13: as state 7, starting again at the state 0xE.
void CTrainMachine::EndSingles() {
	BOOL idle = TRUE;
	if (this->effectStates[0] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[1] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[2] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[3] == 0 && idle) {
		if ((this->owner->flags & (eTRAINFLAG_FAR | eOBJECTFLAG_BEATEN)) == 0) {
			this->state = STATE_WAIT;
			this->next = 0xE;
			this->counter = 0x78;
		} else {
			this->state = STATE_CHOOSE_ATTACK;
		}
	}
}

// Address: 0x000F2250
// Status: matching
void CTrainMachine::WaitForTriple() {
	if (this->effectStates[this->effectIndex] == 2) {
		this->state = STATE_SLOW_FOR_TRIPLE;
		this->counter = 0x78;
		this->owner->flags |= eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F2280
// Status: matching
void CTrainMachine::SlowForTriple() {
	this->counter--;
	if (this->counter <= 0) {
		this->state = STATE_PLACE_TRIPLE_RIBBONS;
		this->owner->flags &= ~eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F22A0
// Status: matching
// State 19: as state 7, starting again at the state 0x1A.
void CTrainMachine::EndTriples() {
	BOOL idle = TRUE;
	if (this->effectStates[0] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[1] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[2] != 0) {
		idle = FALSE;
	}
	if (this->effectStates[3] == 0 && idle) {
		if ((this->owner->flags & (eTRAINFLAG_FAR | eOBJECTFLAG_BEATEN)) == 0) {
			this->state = STATE_WAIT;
			this->next = 0x1A;
			this->counter = 0x78;
		} else {
			this->state = STATE_CHOOSE_ATTACK;
		}
	}
}

// Address: 0x000F2300
// Status: matching
void CTrainMachine::WaitForGun() {
	if (this->gunStates[this->step] == 2) {
		this->state = STATE_SLOW_FOR_GUN;
		this->counter = 0x3C;
		this->owner->flags |= eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F2330
// Status: matching
void CTrainMachine::SlowForGun() {
	this->counter--;
	if (this->counter <= 0) {
		this->state = STATE_SHOOT_GUN;
		this->owner->flags &= ~eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F2350
// Status: matching
// State 25: when both animations are off and the owner is not done, starts again
// at the state 2, else goes back to the state 0.
void CTrainMachine::EndGuns() {
	if (this->gunStates[0] == 0 && this->gunStates[1] == 0) {
		if ((this->owner->flags & (eTRAINFLAG_FAR | eOBJECTFLAG_BEATEN)) == 0) {
			this->state = STATE_WAIT;
			this->next = 2;
			this->counter = 0xF0;
		} else {
			this->state = STATE_CHOOSE_ATTACK;
		}
	}
}

// Address: 0x000F2390
// Status: matching
void CTrainMachine::WaitForBothGuns() {
	if (this->gunStates[0] == 2) {
		this->state = STATE_SLOW_FOR_BOTH_GUNS;
		this->counter = 0x3C;
		this->owner->flags |= eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F23C0
// Status: matching
void CTrainMachine::SlowForBothGuns() {
	this->counter--;
	if (this->counter <= 0) {
		this->state = STATE_SHOOT_BOTH_GUNS;
		this->owner->flags &= ~eTRAINFLAG_SLOW;
	}
}

// Address: 0x000F23E0
// Status: matching
// State 31: as state 25, starting again at the state 8.
void CTrainMachine::EndBothGuns() {
	if (this->gunStates[0] == 0 && this->gunStates[1] == 0) {
		if ((this->owner->flags & (eTRAINFLAG_FAR | eOBJECTFLAG_BEATEN)) == 0) {
			this->state = STATE_WAIT;
			this->next = 8;
			this->counter = 0xF0;
		} else {
			this->state = STATE_CHOOSE_ATTACK;
		}
	}
}

// Address: 0x000F2420
// Status: matching
// Lays the ribbon of a part of the model: a new one (create)
// or a point on the one it made, and the sound that follows it.
void CTrainMachine::LayRibbon(int index, BOOL create) {
	D3DVECTOR position;
	PushIdentityMatrix();
	this->body->model->Animate(this->body->pose, 0.0f);
	this->body->model->LoadMeshMatrix(g_ribbonParts[index]);
	TransformVertex(&position.x, &g_ribbonPlace.x);
	PopMatrix();
	if (create == 0) {
		CRibbon * ribbon = (CRibbon *)g_lpActMan->GetAction((eACTID)this->ribbons[index]);
		if (ribbon != NULL) {
			ribbon->AddPoint(&position);
		}
	} else {
		this->ribbons[index] = CreateRibbon(&position);
	}
	if (this->owner->IsSoundHandlePlaying(this->ribbonSounds[index])) {
		this->owner->MoveSoundHandle(this->ribbonSounds[index], &position);
	} else {
		this->ribbonSounds[index] = this->owner->RunCallback(eENEMYSOUND_RIBBON, &position);
	}
}

// Address: 0x000F2500
// Status: matching
// The shot of the state 23: the place of the effect on the bones, the direction
// it flies in, and the sound.
void CTrainMachine::Shoot(int index) {
	D3DVECTOR direction;
	D3DVECTOR position;
	direction.x = 0.0f;
	direction.y = 0.0f;
	direction.z = -1.0f;
	PushIdentityMatrix();
	this->body->model->Animate(this->body->pose, 0.0f);
	this->body->model->LoadMeshMatrix(g_shotParts[index]);
	TransformVertex(&position.x, &g_shotOrigin.x);
	TransformNormal(&direction.x, &direction.x);
	MakeRailSlider(&position, &direction);
	TransformVertex(&position.x, &g_shotEffectPlace.x);
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		effects->CreateEffect(eEFFECT_TRAINSHOT, &position, &direction);
	}
	PopMatrix();
	this->owner->RunCallback(eENEMYSOUND_TRAINSHOT, &position);
}

// Address: 0x000F25E0
// Status: matching
// Moves the three effects of every kind that runs to their places and the sound
// of the kind with them.
void CTrainMachine::MoveEffects() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects == NULL) {
		return;
	}
	PushIdentityMatrix();
	for (UINT i = 0; i < 4; i++) {
		if (this->body->clips[i] != NULL) {
			D3DVECTOR position;
			this->body->model->LoadMeshMatrix(g_effectParts[i]);
			TransformVertex(&position.x, &g_effectPlaceFirst.x);
			effects->SetPosition(this->effects[i * 3], &position);
			TransformVertex(&position.x, &g_effectPlaceSecond.x);
			effects->SetPosition(this->effects[i * 3 + 1], &position);
			TransformVertex(&position.x, &g_effectPlaceThird.x);
			effects->SetPosition(this->effects[i * 3 + 2], &position);
			if (this->owner->IsSoundHandlePlaying(this->effectSounds[i])) {
				this->owner->MoveSoundHandle(this->effectSounds[i], &position);
			} else {
				this->effectSounds[i] = this->owner->RunCallback(eENEMYSOUND_TRAINEFFECT, &position);
			}
		}
	}
	PopMatrix();
}

// Address: 0x000F2710
// Status: matching
// The factory 0x000F1FC0 passes the owner and stores it (and the other half of
// the pair) itself.
CTrainMachine::CTrainMachine(CMissionObject * owner) {
	this->state = STATE_CHOOSE_ATTACK;
	memset(this->effectStates, 0, sizeof(this->effectStates));
	for (int i = 0; i < 4; i++) {
		this->ribbons[i] = -1;
		this->effectSounds[i] = -1;
		this->ribbonSounds[i] = -1;
	}
	this->gunSounds[0] = -1;
	this->gunSounds[1] = -1;
	this->firstEffect = 0;
	this->secondEffect = 2;
}

// Address: 0x000F2BF0
// Status: matching
// CTrainMachine::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000F2C10
// Status: matching
// Runs the state. When the train is beaten it drops its effects and
// sounds instead; else it advances the animations of the four effects and of the
// two others, follows them with the sounds and, after the state, brings the
// state to a resting one when the owner is far away (more than 300) and not done.
void CTrainMachine::Exec0() {
	if (this->owner->flags & eOBJECTFLAG_BEATEN) {
		CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (effects != NULL) {
			for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 3; j++) {
					effects->DeleteEffect(this->effects[i * 3 + j]);
				}
				this->owner->StopSoundHandle(&this->effectSounds[i]);
				this->owner->StopSoundHandle(&this->ribbonSounds[i]);
			}
		}
		this->owner->StopSoundHandle(&this->gunSounds[0]);
		this->owner->StopSoundHandle(&this->gunSounds[1]);
		return;
	}
	for (UINT i = 0; i < 4; i++) {
		if (this->body->clips[i] != NULL) {
			if (this->effectStates[i] == 1) {
				if (AdvanceMotionFrame(this->body->clips[i], &this->body->frames[i], 0.5f, TRUE)) {
					this->body->clips[i] = this->body->animations[i + 6];
					this->body->frames[i] = 0.0f;
					this->effectStates[i] = 2;
				}
			} else if (this->effectStates[i] == 3) {
				if (AdvanceMotionFrame(this->body->clips[i], &this->body->frames[i], -0.5f, TRUE)) {
					this->body->clips[i] = NULL;
					this->body->frames[i] = 0.0f;
					this->effectStates[i] = 0;
					CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
					if (effects != NULL) {
						effects->DeleteEffect(this->effects[i * 3]);
						effects->DeleteEffect(this->effects[i * 3 + 1]);
						effects->DeleteEffect(this->effects[i * 3 + 2]);
					}
				}
				this->owner->StopSoundHandle(&this->ribbonSounds[i]);
			}
		}
	}
	this->body->model->Animate(this->body->pose, 0.0f);
	this->MoveEffects();
	for (UINT i = 0; i < 2; i++) {
		if (this->body->gunClips[i] != NULL) {
			D3DVECTOR position;
			PushIdentityMatrix();
			this->body->model->LoadMeshMatrix(g_gunParts[i]);
			TransformVertex(&position.x, &g_gunSoundPlace.x);
			PopMatrix();
			if (this->owner->IsSoundHandlePlaying(this->gunSounds[i])) {
				this->owner->MoveSoundHandle(this->gunSounds[i], &position);
			} else {
				this->gunSounds[i] = this->owner->RunCallback(eENEMYSOUND_TRAINGUN, &position);
			}
			if (this->gunStates[i] == 1) {
				if (AdvanceMotionFrame(this->body->gunClips[i], &this->body->gunFrames[i], 0.5f, TRUE)) {
					this->body->gunClips[i] = this->body->animations[i + 12];
					this->body->secondGunClips[i] = this->body->animations[i + 16];
					this->body->gunFrames[i] = 0.0f;
					this->gunStates[i] = 2;
					this->owner->StopSoundHandle(&this->gunSounds[i]);
				}
			} else if (this->gunStates[i] == 3) {
				if (AdvanceMotionFrame(this->body->gunClips[i], &this->body->gunFrames[i], -0.5f, TRUE)) {
					this->body->gunClips[i] = NULL;
					this->body->secondGunClips[i] = NULL;
					this->body->gunFrames[i] = 0.0f;
					this->gunStates[i] = 0;
					this->owner->StopSoundHandle(&this->gunSounds[i]);
				}
			}
		}
	}
	(this->*g_trainStates[this->state])();
	UINT flags = this->owner->flags;
	if ((flags & (eTRAINFLAG_FAR | eOBJECTFLAG_BEATEN)) == 0 && this->owner->playerDistance > 300.0f) {
		this->owner->flags = flags | eTRAINFLAG_FAR;
		switch (this->state) {
		case STATE_CHOOSE_ATTACK:
		case STATE_WAIT:
			this->state = STATE_CHOOSE_ATTACK;
			return;
		case STATE_START_PAIRS:
		case STATE_WAIT_FOR_PAIR:
		case STATE_SLOW_FOR_PAIR:
		case STATE_PLACE_PAIR_RIBBONS:
		case STATE_FEED_PAIR_RIBBONS:
			this->SetEffectState(0, 1);
			this->SetEffectState(1, 1);
			this->SetEffectState(2, 1);
			this->SetEffectState(3, 1);
			this->owner->flags &= ~eTRAINFLAG_SLOW;
		case STATE_END_PAIRS:
			this->state = STATE_END_PAIRS;
			return;
		case STATE_START_SINGLES:
		case STATE_WAIT_FOR_SINGLE:
		case STATE_SLOW_FOR_SINGLE:
		case STATE_PLACE_SINGLE_RIBBON:
		case STATE_FEED_SINGLE_RIBBON:
			this->SetEffectState(0, 1);
			this->SetEffectState(1, 1);
			this->SetEffectState(2, 1);
			this->SetEffectState(3, 1);
			this->owner->flags &= ~eTRAINFLAG_SLOW;
		case STATE_END_SINGLES:
			this->state = STATE_END_SINGLES;
			return;
		case STATE_START_TRIPLES:
		case STATE_WAIT_FOR_TRIPLE:
		case STATE_SLOW_FOR_TRIPLE:
		case STATE_PLACE_TRIPLE_RIBBONS:
		case STATE_FEED_TRIPLE_RIBBONS:
			this->SetEffectState(0, 1);
			this->SetEffectState(1, 1);
			this->SetEffectState(2, 1);
			this->SetEffectState(3, 1);
			this->owner->flags &= ~eTRAINFLAG_SLOW;
		case STATE_END_TRIPLES:
			this->state = STATE_END_TRIPLES;
			return;
		case STATE_START_GUNS:
		case STATE_WAIT_FOR_GUN:
		case STATE_SLOW_FOR_GUN:
		case STATE_SHOOT_GUN:
		case STATE_CLOSE_GUN:
			this->SetGunState(0, 1);
			this->SetGunState(1, 1);
			this->owner->flags &= ~eTRAINFLAG_SLOW;
		case STATE_END_GUNS:
			this->state = STATE_END_GUNS;
			return;
		case STATE_START_BOTH_GUNS:
		case STATE_WAIT_FOR_BOTH_GUNS:
		case STATE_SLOW_FOR_BOTH_GUNS:
		case STATE_SHOOT_BOTH_GUNS:
		case STATE_CLOSE_BOTH_GUNS:
			this->SetGunState(0, 1);
			this->SetGunState(1, 1);
			this->owner->flags &= ~eTRAINFLAG_SLOW;
		case STATE_END_BOTH_GUNS:
			this->state = STATE_END_BOTH_GUNS;
		}
	}
}

// Address: 0x000F3180
// Status: matching
void CTrainMachine::StartPairs() {
	this->state = STATE_WAIT_FOR_PAIR;
	this->step = 0;
	this->effectIndex = 0;
	this->SetEffectState(this->firstEffect, 0);
	this->SetEffectState(this->secondEffect, 0);
}

// Address: 0x000F31C0
// Status: matching
void CTrainMachine::FeedPairRibbons() {
	this->counter--;
	if (this->counter <= 0) {
		this->SetEffectState(this->firstEffect, TRUE);
		this->SetEffectState(this->secondEffect, TRUE);
		this->firstEffect = g_pairNextEffect[this->firstEffect];
		this->secondEffect = g_pairNextEffect[this->secondEffect];
		this->step++;
		if (this->step < 3) {
			this->state = STATE_WAIT_FOR_PAIR;
			this->SetEffectState(this->firstEffect, 0);
			this->SetEffectState(this->secondEffect, 0);
		} else {
			this->state = STATE_END_PAIRS;
		}
	} else if (this->counter >= 0x5A) {
		this->LayRibbon(this->firstEffect, 0);
		this->LayRibbon(this->secondEffect, 0);
	}
}

// Address: 0x000F3300
// Status: matching
void CTrainMachine::StartSingles() {
	this->state = STATE_WAIT_FOR_SINGLE;
	this->step = 0;
	this->effectIndex = 2;
	this->SetEffectState(2, 0);
}

// Address: 0x000F3320
// Status: matching
void CTrainMachine::FeedSingleRibbon() {
	this->counter--;
	if (this->counter <= 0) {
		this->SetEffectState(this->effectIndex, TRUE);
		this->step++;
		this->effectIndex = g_effectOrder[this->step];
		if (this->effectIndex != -1) {
			this->state = STATE_WAIT_FOR_SINGLE;
			this->SetEffectState(this->effectIndex, 0);
		} else {
			this->state = STATE_END_SINGLES;
		}
	} else if (this->counter >= 0x1E) {
		this->LayRibbon(this->effectIndex, 0);
	}
}

// Address: 0x000F33E0
// Status: matching
void CTrainMachine::StartTriples() {
	this->state = STATE_WAIT_FOR_TRIPLE;
	this->step = 0;
	this->effectIndex = 0;
	this->SetEffectState(0, 0);
	this->SetEffectState(1, 0);
	this->SetEffectState(2, 0);
}

// Address: 0x000F3420
// Status: matching
void CTrainMachine::FeedTripleRibbons() {
	this->counter--;
	if (this->counter <= 0) {
		if (this->step == 0) {
			this->step = 1;
			this->state = STATE_WAIT_FOR_TRIPLE;
			this->effectIndex = 3;
			this->SetEffectState(0, TRUE);
			this->SetEffectState(1, TRUE);
			this->SetEffectState(2, TRUE);
			this->SetEffectState(1, 0);
			this->SetEffectState(2, 0);
			this->SetEffectState(3, 0);
		} else {
			this->state = STATE_END_TRIPLES;
			this->SetEffectState(0, TRUE);
			this->SetEffectState(1, TRUE);
			this->SetEffectState(2, TRUE);
			this->SetEffectState(3, TRUE);
		}
	} else if (this->step == 0) {
		this->LayRibbon(0, 0);
		this->LayRibbon(1, 0);
		this->LayRibbon(2, 0);
	} else {
		this->LayRibbon(1, 0);
		this->LayRibbon(2, 0);
		this->LayRibbon(3, 0);
	}
}

// Address: 0x000F36E0
// Status: matching
void CTrainMachine::StartGuns() {
	this->state = STATE_WAIT_FOR_GUN;
	this->step = 0;
	this->SetGunState(0, 0);
}

// Address: 0x000F3700
// Status: matching
void CTrainMachine::CloseGun() {
	this->counter--;
	if (this->counter <= 0) {
		this->SetGunState(this->step, 1);
		this->step++;
		if (this->step < 2) {
			this->state = STATE_WAIT_FOR_GUN;
			this->SetGunState(1, 0);
		} else {
			this->state = STATE_END_GUNS;
		}
	}
}

// Address: 0x000F3750
// Status: matching
void CTrainMachine::StartBothGuns() {
	this->state = STATE_WAIT_FOR_BOTH_GUNS;
	this->step = 0;
	this->SetGunState(0, 0);
	this->SetGunState(1, 0);
}

// Address: 0x000F3780
// Status: matching
void CTrainMachine::CloseBothGuns() {
	this->counter--;
	if (this->counter <= 0) {
		this->SetGunState(0, 1);
		this->SetGunState(1, 1);
		this->state = STATE_END_BOTH_GUNS;
	}
}

// Address: 0x000F2770
// Status: matching
CTrainMachine::~CTrainMachine() {
	CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (effects != NULL) {
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 3; j++) {
				effects->DeleteEffect(this->effects[i * 3 + j]);
			}
			this->owner->StopSoundHandle(&this->effectSounds[i]);
			this->owner->StopSoundHandle(&this->ribbonSounds[i]);
		}
	}
	this->owner->StopSoundHandle(&this->gunSounds[0]);
	this->owner->StopSoundHandle(&this->gunSounds[1]);
}

// 0x000F2BF0 is the scalar deleting destructor, made for the virtual destructor above.

// Address: 0x000F2850
// Status: matching
void CTrainMachine::PlacePairRibbons() {
	this->LayRibbon(this->firstEffect, 1);
	this->LayRibbon(this->secondEffect, 1);
	this->state = STATE_FEED_PAIR_RIBBONS;
	this->counter = 0x10E;
}

// Address: 0x000F2880
// Status: matching
void CTrainMachine::PlaceSingleRibbon() {
	this->LayRibbon(this->effectIndex, 1);
	this->state = STATE_FEED_SINGLE_RIBBON;
	this->counter = 0x96;
}

// Address: 0x000F28A0
// Status: matching
void CTrainMachine::PlaceTripleRibbons() {
	if (this->step == 0) {
		this->LayRibbon(0, 1);
		this->LayRibbon(1, 1);
		this->LayRibbon(2, 1);
	} else {
		this->LayRibbon(1, 1);
		this->LayRibbon(2, 1);
		this->LayRibbon(3, 1);
	}
	this->state = STATE_FEED_TRIPLE_RIBBONS;
	this->counter = 0x78;
}

// Address: 0x000F2900
// Status: matching
void CTrainMachine::ShootGun() {
	this->Shoot(this->step);
	this->state = STATE_CLOSE_GUN;
	this->counter = 0x78;
}

// Address: 0x000F2920
// Status: matching
void CTrainMachine::ShootBothGuns() {
	this->Shoot(0);
	this->Shoot(1);
	this->step++;
	if (this->step < 3) {
		this->state = STATE_SLOW_FOR_BOTH_GUNS;
		this->owner->flags |= eTRAINFLAG_SLOW;
		this->counter = 0x78;
	} else {
		this->state = STATE_CLOSE_BOTH_GUNS;
		this->counter = 0x78;
	}
}

// Address: 0x000F2970
// Status: matching
// Starts (finish 0) or finishes the effect of the kind: the animation of the
// model that plays while it starts or ends, three effects (the first start) and
// the sound.
inline void CTrainMachine::SetEffectState(int index, BOOL finish) {
	if (finish == 0) {
		if (this->effectStates[index] != 2) {
			this->body->clips[index] = this->body->animations[index + 2];
			if (this->effectStates[index] == 0) {
				this->body->frames[index] = 0.0f;
			}
			this->effectStates[index] = 1;
			CEffectManager * effects = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
			if (effects != NULL) {
				this->effects[index * 3] = effects->CreateEffect(0x4F, NULL, NULL);
				this->effects[index * 3 + 1] = effects->CreateEffect(0x50, NULL, NULL);
				this->effects[index * 3 + 2] = effects->CreateEffect(0x51, NULL, NULL);
			}
			this->body->model->Animate(this->body->pose, 0.0f);
			this->MoveEffects();
		}
	} else {
		if (this->effectStates[index] != 0) {
			this->body->clips[index] = this->body->animations[index + 2];
			if (this->effectStates[index] == 2) {
				this->body->frames[index] = (float)this->body->clips[index]->frames - 1.0f;
			}
			this->effectStates[index] = 3;
		}
	}
}

// Address: 0x000F2AA0
// Status: matching
void CTrainMachine::SetGunState(int index, BOOL finish) {
	D3DVECTOR position;
	if (finish == 0) {
		if (this->gunStates[index] != 2) {
			this->body->gunClips[index] = this->body->animations[index + 10];
			this->body->secondGunClips[index] = this->body->animations[index + 14];
			if (this->gunStates[index] == 0) {
				this->body->gunFrames[index] = 0.0f;
			}
			this->gunStates[index] = 1;
			this->body->model->Animate(this->body->pose, 0.0f);
			PushIdentityMatrix();
			this->body->model->LoadMeshMatrix(g_gunParts[index]);
			TransformVertex(&position.x, &g_gunSoundPlace.x);
			PopMatrix();
			this->owner->RunCallback(eENEMYSOUND_TRAINGUNOPENS, &position);
		}
	} else if (this->gunStates[index] != 0) {
		this->body->gunClips[index] = this->body->animations[index + 10];
		this->body->secondGunClips[index] = this->body->animations[index + 14];
		if (this->gunStates[index] == 2) {
			this->body->gunFrames[index] = (float)this->body->gunClips[index]->frames - 1.0f;
		}
		this->gunStates[index] = 3;
	}
}
