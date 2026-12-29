/* JSRF Decompilation: JSRF/Actor/TrackCarGroup.cpp
Object 0x000ACDB0-0x000ACFAF: three state functions of
CTrackCar (vtable 0x001CD6E8, a car that follows a track of its owner) that
work with the owner. They are an object of their own: two of them call
RollWheels, which lies behind them, without having waited for it, so it is
not defined in their object. The class itself is the next object
(CTrackCar.cpp).
*/

#include "TrackCarMethods.hpp"

// Address: 0x000ACDB0
// Status: matching
// The car brakes: its body (partAngles[1][0]) dips while the car has speed left (speed, which deceleration eats) and unwinds
// when it has none, clearing BRAKES once it is straight.
void CTrackCar::Brake(CCarGroup * owner) {
	owner->MoveAlongTrack(this);
	this->drive.speed = this->drive.speed - this->deceleration;
	if (this->drive.speed > 0.0f && this->deceleration > 0.0f) {
		this->partAngles[1][0] += -0x5B;
		if (this->partAngles[1][0] <= -0x222) {
			this->partAngles[1][0] = -0x222;
		}
	} else {
		this->drive.speed = 0.0f;
		this->partAngles[1][0] += 0x24;
		if (this->partAngles[1][0] >= 0) {
			this->partAngles[1][0] = 0;
			this->drive.flags &= ~CarDrive::BRAKES;
		}
	}
	this->drive.distance = this->drive.speed + this->drive.distance;
}

// Address: 0x000ACE60
// Status: matching
// Speeds the car up by 0.02 a frame until it reaches its speed (spec.speed),
// then clears ACCELERATES.
void CTrackCar::Accelerate(CCarGroup * owner) {
	owner->MoveAlongTrack(this);
	if (this->drive.distance == 0.0f) {
		this->previous.x = this->position.x;
		this->previous.y = this->position.y;
		this->previous.z = this->position.z;
	}
	this->drive.speed = this->drive.speed + 0.02f;
	if (this->drive.speed >= this->spec.speed) {
		this->drive.speed = this->spec.speed;
		this->drive.flags &= ~CarDrive::ACCELERATES;
	}
	this->drive.distance = this->drive.speed + this->drive.distance;
	this->RollWheels();
}

// Address: 0x000ACEF0
// Status: matching
// Moves the car from its lane to the other and counts the two blend values up
// (frontBlend always, rearBlend once the car is past blendStartDistance); CHANGES_LANE
// is cleared when both have reached 1.
void CTrackCar::ChangeLane(CCarGroup * owner) {
	owner->MoveAlongBlendedTrack(this);
	// The comparison in a local fixes the order of the float loads.
	int stopped = this->drive.distance == 0.0f;
	if (stopped) {
		this->previous.x = this->position.x;
		this->previous.y = this->position.y;
		this->previous.z = this->position.z;
	}
	float distance = this->drive.speed + this->drive.distance;
	this->drive.distance = distance;
	float fade = this->drive.frontBlend + this->drive.blendStep;
	this->drive.frontBlend = fade;
	if (this->drive.blendStartDistance < distance) {
		this->drive.rearBlend = this->drive.rearBlend + this->drive.blendStep;
	}
	if (fade >= 1.0f && this->drive.rearBlend >= 1.0f) {
		this->drive.flags &= ~CarDrive::CHANGES_LANE;
	}
	this->RollWheels();
}
