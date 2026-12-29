/* JSRF Decompilation: JSRF/Player/HalfpipeSkateState.cpp
CPlayer methods 0x00099AA0-0x0009B4C5: the air movement. Jump starts a
jump (SetUpJump sets up the hop, the air trick, the wall jump and the
rest from a mask of flags), UpdateAir runs it every frame, and the
handlers around them react to the landing, to the contacts and to the
*/

#include "AirborneState.hpp"
#include "../Event/PlayerCameraModes.hpp" // TurnAngle

// Address: 0x00099AA0
// Status: matching
int CPlayer::ResolveHalfpipeLanding() {
	if (IsOnHalfpipe()) {
		this->speedForwards = this->verticalSpeed < 0.0f ? -this->verticalSpeed : this->verticalSpeed;
		float speed = this->verticalSpeed < 0.0f ? -this->verticalSpeed : this->verticalSpeed;
		PlayerParams * params = this->params;
		speed = speed - params->halfpipeSpeedBase - params->boostHalfpipeSpeedScale;
		if (speed < 0.0f) {
			speed = 0.0f;
		}
		StartHalfpipeSkate(1, 0, 1, speed);
		return 1;
	}
	StartLanding();
	return 1;
}

// Address: 0x00099B50
// Status: matching
void CPlayer::UpdateHalfpipeSkateFrame() {
	UpdateHalfpipeSkate();
	AddGroundStageQuery();
	UpdateTalkTrigger(0);
	QueueTagLookup();
	PlaceBackTag();
	SetupSphereQuery();
}

// Address: 0x00099B80
// Status: matching
void CPlayer::UpdateHalfpipeSkateState() {
	int side;
	float hitSpeed;
	TakePickups();
	Spray();
	FollowTagStamina();
	FindPriorityContact(&side, &hitSpeed);
	int angle = 0;
	switch (MoveStep(&angle, NULL)) {
	case ePLAYERMOVE_RAIL:
		if (GetButtons() & ePLAYERBUTTON_XTRICK) {
			handplant();
		} else {
			grind(0);
		}
		break;
	case ePLAYERMOVE_GROUND:
		if (GetButtons() & ePLAYERBUTTON_JUMPPRESSED) {
			if (IsOnHalfpipe() && this->angleFromUp > 0x2AAA && this->slopeAngle > 0x238E) {
				halfpipeAir();
				break;
			}
			Jump(0);
		} else if (IsOnHalfpipe()) {
			ContinueHalfpipeSkate();
			this->leavingHandplant = 0;
		} else {
			EnterSkate(1);
		}
		break;
	case ePLAYERMOVE_AIR:
		if (IsOnHalfpipe() && this->angleFromUp > 0x2AAA && this->slopeAngle > 0x238E) {
			halfpipeAir();
			break;
		}
		Jump(5);
		break;
	}
}
