/* JSRF Decompilation: JSRF/Actor/CPointWalker.hpp
CPointWalker (vtable 0x001CE364): the machine that moves a mission object along a list of points; the cars,
the aircraft and the tank derive from it.
*/

#ifndef CPOINTWALKER_HPP
#define CPOINTWALKER_HPP

#include "CRouteWalker.hpp" // CMissionObject, CMissionGeometry, vAddProd
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/MMath.hpp"

float       __fastcall vDist(D3DVECTOR * u, D3DVECTOR * v);
float __fastcall vDistSquared(D3DVECTOR * u, D3DVECTOR * v);

// A point of the way
struct WalkPoint {
	D3DVECTOR position;   // 0x00
	float     speed;   // 0x0C, at the point
	float     segmentLength;   // 0x10
	DWORD     heading;   // 0x14, at the point
};

struct PointWalkParams {
	float accel;           // 0x00, of the speed, in a frame
	float decel;           // 0x04, of the speed, in a frame
	float fallStep;        // 0x08, of a frame
	float nearLimit;       // 0x0C, up to here the model shows fully
	float fadeDistance;    // 0x10, from here it fades
	float goneDistance;    // 0x14, from here it is gone
	float reachDistance;   // 0x18, how near a point has to be
	int   maxTurn;         // 0x1C, of a frame
	float unused_0x20;     // 0x20
	int   turnStep;        // 0x24, how fast the turn changes
	float routeDistance;   // 0x28, how near the route has to be
};

struct CPointWalker;
typedef void (CPointWalker::*PointWalkerState)();

struct CPointWalker : CMissionComponent {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_SPEEDS_UP   = 0x40000,
		FLAG_OUT_OF_VIEW = 0x400000
	};

	enum {
		STATE_PLACE_AT_START,
		STATE_WAIT_FOR_PLAYER,
		STATE_PATROL
	};

	PointWalkParams *     params;     // 0x30
	int                 step;       // 0x34
	int                 nearest;   // 0x38
	int                 index;      // 0x3C
	float               stepDistance;   // 0x40, what the last step walked
	DWORD               soundHandle;         // 0x44
	DWORD               secondSoundHandle;         // 0x48
	BYTE                pad_0x4C[4];
	DWORD               heading;   // 0x50, at the first point
	DWORD               nextHeading;   // 0x54, at the point it walks to
	BYTE                pad_0x58[0xC];
	int                 turnSpeed;   // 0x64
	DWORD               releasePoint; // 0x68, asks the draw to release the point
	UINT                count;      // 0x6C
	WalkPoint *     points;     // 0x70
	PointWalkerState * states;     // 0x74

	virtual void  Update();
	virtual void  LateUpdate();
	virtual void  PlaceAtStart();
	virtual void  WaitForPlayer();
	virtual void  Patrol();
	virtual void  UpdatePose() = 0;
	virtual void  UpdateContacts() = 0;
	virtual float WalkTowardPoint();
	virtual float WalkTowardPointXZ();
	virtual BOOL  TurnTowardPoint(int * angles, float distance, float * direction);

	CPointWalker();
	virtual ~CPointWalker();

	void AdjustSpeed(float limit);
	void ChooseWalkDirection();
	BOOL FindHitWithFlags(SegmentHits * lists, void ** found, DWORD mask); // does not use this
	void Nop0Arg() { }   // for the states with nothing to do
};


#endif
