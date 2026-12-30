/* JSRF Decompilation: JSRF/Actor/TrackCarGroup.cpp
How a car of a track brakes, speeds up and changes lanes. An object of its own.
*/

#include "TrackCarMethods.hpp"

// Address: 0x000ACDB0
// Status: matching
// The body dips while the car slows down, and comes up again once it stands.
void CTrackCar::Brake(CCarGroup * owner) {
	owner->MoveAlongTrack(this);
	this->drive.speed = this->drive.speed - this->deceleration;
	if (this->drive.speed > 0.0f && this->deceleration > 0.0f) {
		this->partAngles[1][0] += -DEG(0.5);
		if (this->partAngles[1][0] <= -DEG(3)) {
			this->partAngles[1][0] = -DEG(3);
		}
	} else {
		this->drive.speed = 0.0f;
		this->partAngles[1][0] += 36;
		if (this->partAngles[1][0] >= 0) {
			this->partAngles[1][0] = 0;
			this->drive.flags &= ~CarDrive::BRAKES;
		}
	}
	this->drive.distance = this->drive.speed + this->drive.distance;
}

// Address: 0x000ACE60
// Status: matching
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
// The front changes the lane first, the rear from blendStartDistance on.
void CTrackCar::ChangeLane(CCarGroup * owner) {
	owner->MoveAlongBlendedTrack(this);
	// in a variable of its own: in the if it compiles differently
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
