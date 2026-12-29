/* JSRF Decompilation: JSRF/Player/CCarriedBall.hpp
CCarriedBall (vtable 0x001C4540), the class of g_CarriedBall: where the ball of the versus games is, who
carries it and how far.
*/

#ifndef CCARRIEDBALL_HPP
#define CCARRIEDBALL_HPP

#include "../Event/Action.hpp"
#include "../Actor/CBall.hpp"

// A player of the team that has the ball
struct CarryEntry {
	BOOL isCarrier;        // 0x00
	UINT controllerIndex;  // 0x04
};

struct CCarriedBall {
	// ThrowBall's modes: the entry of g_ballThrowKinds
	enum {
		THROW_PASS,       // to a team mate
		THROW_LAUNCH,     // the throw ahead
		THROW_RISE,       // dropped by a hit
		THROW_HIGH_LAUNCH // lost in a crash
	};

	enum {
		STATE_FREE,
		STATE_PASSED,  // on its way to a team mate
		STATE_CARRIED
	};

	DWORD          active;          // 0x04
	int            state;           // 0x08
	D3DVECTOR      position;        // 0x0C, of the ball
	int            unused_0x18;       // 0x18
	UINT           controllerIndex; // 0x1C, of the carrier
	int            team;            // 0x20, of the carrier, -1 for none
	CarryEntry entries[4];      // 0x24, the carrier's team mates
	UINT           entryCount;      // 0x44
	int            carrierStartLap;    // 0x48, the lap in which the carrier took the ball
	int            lastMateLap;        // 0x4C, the lap of the last team mate seen
	int            carrierStartSection; // 0x50, and the section
	int            section;         // 0x54, of the carrier
	int            progress;        // 0x58, the sections the carrier has moved since then

	CCarriedBall() {
		this->active = 0;
		this->state = STATE_FREE;
		this->position.x = 0.0f;
		this->position.y = 0.0f;
		this->position.z = 0.0f;
		this->unused_0x18 = -1;
		this->controllerIndex = -1;
		this->team = -1;
		if (g_lpActMan != NULL) {
			CBall * action = (CBall *)g_lpActMan->GetAction(eACTID_BALL);
			if (action != NULL) {
				action->SetRestPosition(&this->position);
			}
		}
	}
	virtual ~CCarriedBall();

	void Reset();
	void Activate();
	DWORD IsActive();
	DWORD GetState();
	void SetState(int newState);
	BOOL GetPosition(D3DVECTOR * out);
	void SetPosition(D3DVECTOR * position);
	void SetPositionOnly(D3DVECTOR * point);
	BOOL PickUp(int controllerIndex, int team);
	BOOL GetCarrier(int * controllerIndex, int * team);
	BOOL IsCarriedBy(int controllerIndex);
	BOOL IsCarriedByTeam(int team);
	BOOL GetCarrierAfterLap(int * controllerIndex, int * team);
	int  ThrowBall(UINT controllerIndex, int receiverIndex, D3DVECTOR * position, D3DVECTOR * direction, D3DVECTOR * previousPosition, int mode);
	void MoveToSection(int section);
};

extern CCarriedBall g_CarriedBall;

#endif
