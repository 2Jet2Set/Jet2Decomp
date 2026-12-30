/* JSRF Decompilation: JSRF/Player/CPeopleShared.cpp
CPeopleShared: what the people of the stage share, taken over once a frame by CMissionObjectManager.
*/

#include <string.h>
#include "CPeopleShared.hpp"
#include "../Files/Files.hpp"
#include "../Files/EnemyFile.hpp" // PeopleFile
#include "../../MUSASHI/MMath.hpp"

// Address: 0x000C3B60
// Status: matching
CPeopleShared::CPeopleShared() {
	PeopleFile * file = (PeopleFile *)FileGet(eFILETYPE_PEOPLE, 0, 0, 0);
	this->models = file->models;
	this->variantAnimations = file->variantAnimations;
	this->sharedAnimations = file->sharedAnimations;
	this->count = 0;
	memset(this->positions, 0, sizeof(this->positions));
	memset(this->speeds, 0, sizeof(this->speeds));
	memset(this->angles, 0, sizeof(this->angles));
	this->random.seed(0x7B);
}

// Address: 0x000C3BE0
// Status: matching
// Takes the position, speed and angles of the first four players, and the direction each faces.
void CPeopleShared::CopyPlayers() {
	this->count = 0;
	eACTID ActID = eACTID_PLAYER_MIN;
	do {
		CPlayer * player = (CPlayer *)g_lpActMan->GetAction(ActID);
		if (player != NULL) {
			this->positions[this->count] = player->position;
			this->speeds[this->count] = player->speedForwards;
			memcpy(&this->angles[this->count], player->angles, sizeof(player->angles));
			PushIdentityMatrix();
			D3DVECTOR4 forward;
			forward.x = 0.0f;
			forward.y = 0.0f;
			forward.z = 1.0f;
			forward.w = 0.0f;
			RotateX(player->angles[0]);
			RotateZ(player->angles[2]);
			RotateY(player->angles[1]);
			TransformNormal((D3DVECTOR *)&this->directions[this->count], (D3DVECTOR *)&forward);
			PopMatrix();
		}
		this->count++;   // a defect: a missing player counts too, as one that stands at the origin or where it was last
	} while ((UINT)this->count < 4 && (ActID = (eACTID)(ActID + 1)) <= eACTID_PLAYER_MAX);
}

// Address: 0x000C3CF0
// Status: matching
// The heading the sun's shadows fall in, from the part of g_lightStack in use.
void CPeopleShared::SetShadowAngle() {
	if (g_lightStack.currentPart->rotationDirection.z != 0.0f) {
		this->shadowAngle = ATan(g_lightStack.currentPart->rotationDirection.x, g_lightStack.currentPart->rotationDirection.z) + DEG(180);
	} else if (g_lightStack.currentPart->rotationDirection.x > 0.0f) {
		this->shadowAngle = -DEG(90);
	} else if (g_lightStack.currentPart->rotationDirection.x < 0.0f) {
		this->shadowAngle = DEG(90);
	} else {
		this->shadowAngle = 0;
	}
}

inline CPeopleShared::~CPeopleShared() {
}

// Address: 0x000C3D70
// Status: matching
// CPeopleShared::`scalar_deleting_destructor', generated with the vtable.
