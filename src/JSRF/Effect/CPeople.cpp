/* JSRF Decompilation: JSRF/Effect/CPeople.cpp
Object 0x000C2010-0x000C23CF: the effect class CPeopleBird (vtable 0x001CDC60), which derives from CPeople
(PeopleStates).
*/

#include "CPeople.hpp"
#include "../Sound/TrtSoundXbox.hpp"

float __cdecl fmin(float x, float y);
float __cdecl fmax(float x, float y);

// Address: 0x000C2010
// Status: matching
CPeopleBird::CPeopleBird(BYTE * record)
	: CPeople(record) {
}

// Address: 0x000C2030
// Status: matching
CPeopleBird::~CPeopleBird() {
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		manager->DeleteEffect(this->handle);
	}
}

// Address: 0x000C20A0
// Status: matching
void CPeopleBird::TryFlee() {
	if (this->state > 1 && this->state != 6) {
		if (this->IsTriggered()) {
			this->state = 5;
		}
	}
}

// Address: 0x000C20D0
// Status: matching
// State 5: starts the animation, turns the direction by the angles and makes the effect.
void CPeopleBird::StartFleeing() {
	this->frame = 0.0f;
	this->state = 6;
	this->animation = g_playerSnapshot->sharedAnimations[3];
	this->speed = 0.6944444f;
	g_missionGeometry->DirectionFromAngles(&this->angles.x, &this->direction.x);
	CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		int effect = (this->kind == 0x21) + 0x5C;
		PaddedVector inverse;
		vInverse(&inverse, &this->direction);
		this->handle = manager->CreateEffect(effect, &this->position, &inverse);
		if (!IsSoundOfBankPlaying(0x34, g_peopleSounds[this->kind].soundID)) {
			playSound(eSFXFILE_SE_STG01_2, g_peopleSounds[this->kind].soundID, &this->position);
		}
	} else {
		this->handle = -1;
	}
}

// Address: 0x000C21B0
// Status: matching
// State 6: moves the object and keeps its effect with it.
void CPeopleBird::Flee() {
	if (!(this->flags & 1)) {
		this->state = 0;
		if (this->handle != -1) {
			CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
			if (manager != NULL) {
				manager->DeleteEffect(this->handle);
				this->handle = -1;
			}
		}
		return;
	}
	this->vy += 0.1388889f;
	if (this->vy >= 0.9259259f) {
		this->vy = 0.9259259f;
	}
	this->position.x = this->speed * this->direction.x + this->position.x;
	this->position.y = this->vy + this->position.y;
	this->position.z = this->direction.z * this->speed + this->position.z;
	this->StepFrame(this->animation, &this->frame);
	if (this->handle != -1) {
		CEffectManager * manager = (CEffectManager *)g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
		if (manager != NULL) {
			manager->SetDirection(this->handle, &this->position);
			PaddedVector inverse;
			vInverse(&inverse, &this->direction);
			manager->SetNormal(this->handle, &inverse);
		}
	}
}

// Address: 0x000C22C0
// Status: matching
// Whether the nearest player is close enough, in front of the object and
// quick enough (a player standing within 12 always counts).
BOOL CPeopleBird::IsTriggered() {
	float strength = g_playerSnapshot->speeds[this->nearest];
	if (strength == 0.0f) {
		return FALSE;
	}
	if (!(this->distance > 12.0f)) {
		return TRUE;
	}
	PaddedVector toObject;
	vDiff(&toObject, &this->position, &g_playerSnapshot->positions[this->nearest]);
	vNormalized(&toObject, &toObject);
	double distance = this->distance;
	if (distance > (g_playerSnapshot->random.get() + 0.3f) * strength * 30.0) {
		return FALSE;
	}
	if (vDot(&toObject, (D3DVECTOR *)g_playerSnapshot->directions[this->nearest]) < 0.866f) {
		return FALSE;
	}
	vVecProd(&toObject, &toObject, (D3DVECTOR *)g_playerSnapshot->directions[this->nearest]);
	this->nearestSide = toObject.y;
	return TRUE;
}

// Address: 0x000C23B0
// Status: matching
// CPeopleBird::`scalar_deleting_destructor', generated with the vtable.
