/* JSRF Decompilation: JSRF/Actor/CPeople.hpp
Declarations for the object at 0x000C2010 (see CPeopleBird.cpp): the effect
classes that CPeopleList (CPeopleList) makes from the 20-byte records of a
stage table. CPeople (vtable 0x001CDCF8) is the base: an animated
object that follows a path of points through a state machine of nine
virtual functions (the state at 0x34 selects one through the table at
0x00215E50) and is drawn as one of the CModel objects of CPeopleShared.
CPeopleBird (0xD0 bytes) adds a handle in the effect manager and CPeopleWalker
(0xCC bytes) adds nothing.
*/

#ifndef CPEOPLE_HPP
#define CPEOPLE_HPP

#include <string.h>
#include "../Player/PlayerHelpers.hpp" // vector helpers, CPlayer, IsSoundPlaying, CEffectManager
#include "../Player/PlayerCollision.hpp" // SegmentStageHit, SegmentObjectHit, SegmentHits
#include "../Mission/CMissionGeometry.hpp" // CMissionGeometry
#include "../Player/CPeopleShared.hpp" // CPeopleShared
#include "../Effect/CLensFlare.hpp" // CModel
#include "../../MUSASHI/MMatrix.hpp"

extern CPeopleShared * g_peopleShared;
extern CMissionGeometry * g_missionGeometry;

#include "../../MUSASHI/PaddedVector.hpp"

// One record of the table (0x14 bytes)
struct PeoplePathRecord {
	BYTE        kind;      // 0x00, 0xFF ends the table
	BYTE        variant;   // 0x01, index into the tables of speeds and animations
	BYTE        playLandingFirst;
	BYTE        count;     // 0x03, points of the path
	D3DVECTOR * path;      // 0x04
	Angles      angles;    // 0x08
};
struct PeoplePathList {
	PeoplePathRecord * records;
	UINT               count;
};

// Tables of the effects (a sound per kind, a speed per variant), and a float read by TurnToPathPoint
struct PeopleSound {
	short unused_0x00;
	short soundID;   // 0x02
	DWORD unused_0x04;
};
extern PeopleSound g_peopleSounds[];
extern float g_pathTolerance;
struct PeopleSpeed {
	float speed;
	DWORD unused_0x04;
};
extern PeopleSpeed g_peopleSpeeds[40];

// Cdecl helpers of the sound queue (IsSoundOfBankPlaying tells whether the sound
// id of the bank index is playing)
BOOL IsSoundOfBankPlaying(UINT id, UINT index);
UINT __fastcall StepRng(void * random);

struct CPeople;
typedef void (CPeople::*PeopleState)();

struct CPeople {
	enum {
		FLAG_SEEN      = 1 <<  0, // by a camera
		FLAG_HIDDEN    = 1 <<  1, // until nobody sees where it stands
		FLAG_LOOKED_AT = 1 <<  4  // GetVisibility has run in this frame
	};

	// What GetVisibility returns
	enum {
		VISIBILITY_HIDDEN,   // out of view or beyond 400
		VISIBILITY_TOO_NEAR, // not drawn
		VISIBILITY_SHOWN,
		VISIBILITY_FADES     // with the distance
	};

	// By g_peopleStates
	enum {
		STATE_PLACE,
		STATE_WAIT_UNSEEN,
		STATE_WALK,
		STATE_STAND,
		STATE_TO_END,
		STATE_START_FLEEING,
		STATE_FLEE,
		STATE_LANDING,
		STATE_STAY_LANDED
	};

	virtual void Place();                          // state 0: sets the object up
	virtual void WaitUnseen();                     // state 1
	virtual void Walk();                           // state 2
	virtual void Stand();                          // state 3
	virtual void PlayToEnd();                      // state 4
	virtual void StartFleeing();                   // state 5
	virtual void Flee();                           // state 6
	virtual void PlayLanding();                    // state 7
	virtual void StayLanded();                     // state 8
	virtual ~CPeople();
	virtual void Update();
	virtual void TryFlee();
	virtual void Draw();
	virtual void DrawFaded();
	virtual void DrawShadow();
	virtual void DrawOutline();
	virtual BOOL IsPlayerComing();

	D3DVECTOR        position;      // 0x04
	D3DVECTOR        target;        // 0x10, where the object goes
	Angles           angles;        // 0x1C
	float            speed;         // 0x28
	float            vy;            // 0x2C
	UINT             flags;         // 0x30
	UINT             state;         // 0x34
	int              pathIndex;     // 0x38
	int              pathStep;      // 0x3C
	int              heading;       // 0x40
	float            distance;      // 0x44, to the nearest player
	float            cameraDistance;      // 0x48, distance from the camera
	int              visibility;    // 0x4C, 0 to 3
	D3DVECTOR        direction;     // 0x50
	float            nearestSide;      // 0x5C, side of the nearest player
	UINT             kind;          // 0x60, from the record
	int              variant;       // 0x64
	int              nearest;       // 0x68, index of the nearest player
	float            light;         // 0x6C
	int              lastVariant;   // 0x70
	float            duration;      // 0x74
	PeoplePathRecord * record;      // 0x78
	Motion *         animation;     // 0x7C
	float            frame;         // 0x80
	CollisionQuery   query;         // 0x84
	CPeople *   next;                       // 0xC8, the list of CPeopleList

	CPeople(PeoplePathRecord * record);
	void QueryCollisions();
	void AlignToStageHit(SegmentStageHit * hit);
	void AlignToObjectHit(SegmentObjectHit * hit);
	int  GetVisibility(CModel * object);
	void TurnToPlayerSide(int angle);
	BOOL TurnToPathPoint();
	void StepFrame(Motion * animation, float * frame);
	void MoveOnGround();
	void MoveAlongPath();
};

extern PeopleState g_peopleStates[9];

struct CPeopleBird : CPeople {
	int handle;                                                          // 0xCC, in the effect manager

	CPeopleBird(PeoplePathRecord * record);
	virtual ~CPeopleBird();
	virtual void StartFleeing();
	virtual void Flee();
	virtual void TryFlee();
	virtual void DrawShadow() {}
	virtual void DrawOutline() {}
	virtual BOOL IsPlayerComing();
};

struct CPeopleWalker : CPeople {
	CPeopleWalker(PeoplePathRecord * record);
};

#endif
