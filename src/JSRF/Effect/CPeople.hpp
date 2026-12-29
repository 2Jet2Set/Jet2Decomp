/* JSRF Decompilation: JSRF/Effect/CPeople.hpp
Declarations for the object at 0x000C2010 (see CPeople.cpp): the effect
classes that CPeopleList (CPeopleList) makes from the 20-byte records of a
stage table. CPeople (vtable 0x001CDCF8) is the base: an animated
object that follows a path of points through a state machine of nine
virtual functions (the state at 0x34 selects one through the table at
0x00215E50) and is drawn as one of the Progress objects of CPlayerSnapshot.
CPeopleBird (0xD0 bytes) adds a handle in the effect manager and CPeopleWalker
(0xCC bytes) adds nothing.
*/

#ifndef CPEOPLE_HPP
#define CPEOPLE_HPP

#include <string.h>
#include "../Player/PlayerHelpers.hpp" // vector helpers, CPlayer, IsSoundPlaying, CEffectManager
#include "../Player/PlayerMethodsTwo.hpp" // SegmentStageHit, SegmentObjectHit, SegmentHits
#include "../Mission/CMissionGeometry.hpp" // CMissionGeometry
#include "../Player/PlayerSnapshot.hpp" // CPlayerSnapshot
#include "CLensFlare.hpp" // Progress
#include "../../MUSASHI/MMatrix.hpp"

extern CPlayerSnapshot * g_playerSnapshot;
extern CMissionGeometry * g_missionGeometry;

#include "../../MUSASHI/PaddedVector.hpp"

// One record of the table (0x14 bytes)
struct PeoplePathRecord {
	BYTE        kind;      // 0x00, 0xFF ends the table
	BYTE        variant;   // 0x01, index into the tables of speeds and animations
	BYTE        playLandingFirst;
	BYTE        count;     // 0x03, points of the path
	D3DVECTOR * path;      // 0x04
	PlayerAngles angles; // 0x08
};

// Tables of the effects (0x00215E90: a sound per kind; 0x00216008: a speed
// per variant), and a float read by TurnToPathPoint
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
extern PeopleSpeed g_peopleSpeeds[];

// Cdecl helpers of the sound queue (IsSoundOfBankPlaying tells whether the sound
// id of the bank index is playing)
BOOL IsSoundOfBankPlaying(UINT id, UINT index);
UINT __fastcall StepRng(void * random);

struct CPeople;
typedef void (CPeople::*PeopleState)();

struct CPeople {
	virtual void Place();                          // state 0: sets the object up, 0x000C2630
	virtual void WaitUnseen();                     // state 1, 0x000C2700
	virtual void Walk();                           // state 2, 0x000C3800
	virtual void Stand();                          // state 3, 0x000C30C0
	virtual void PlayToEnd();                      // state 4, 0x000C3100
	virtual void StartFleeing();                   // state 5, 0x000C3140
	virtual void Flee();                           // state 6, 0x000C31B0
	virtual void PlayLanding();                    // state 7, 0x000C3350
	virtual void StayLanded();                     // state 8, 0x000C33C0
	virtual ~CPeople();                                      // 0x000C2470, the scalar deleting destructor is 0x000C2FC0
	virtual void Update();                         // 0x000C2480
	virtual void TryFlee();                          // 0x000C36F0
	virtual void Draw();                         // 0x000C2FE0
	virtual void DrawFaded();                         // 0x000C2500
	virtual void DrawShadow();                               // 0x000C2560
	virtual void DrawOutline();                                  // 0x000C25D0
	virtual BOOL IsTriggered();                         // 0x000C2AA0

	D3DVECTOR        position;      // 0x04
	D3DVECTOR        target;        // 0x10, where the object goes
	PlayerAngles angles;        // 0x1C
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
	short *          animation;     // 0x7C, the frame count is the word at +2
	float            frame;         // 0x80
	CollisionQuery   query;         // 0x84
	CPeople *   next;                       // 0xC8, the list of CPeopleList

	CPeople(BYTE * record);                                                      // 0x000C2420
	void QueryCollisions();
	void AlignToStageHit(SegmentStageHit * hit);
	void AlignToObjectHit(SegmentObjectHit * hit);
	int  GetVisibility(Progress * object);
	void TurnToPlayerSide(int angle);
	BOOL TurnToPathPoint();
	void StepFrame(short * animation, float * frame);
	void MoveOnGround();
	void MoveAlongPath();
};

extern PeopleState g_peopleStates[9];

struct CPeopleBird : CPeople {
	int handle;                                                          // 0xCC, in the effect manager

	CPeopleBird(BYTE * record);                                                    // 0x000C2010
	virtual ~CPeopleBird();                                                        // 0x000C2030
	virtual void StartFleeing();                                       // 0x000C20D0
	virtual void Flee();                                               // 0x000C21B0
	virtual void TryFlee();                                              // 0x000C20A0
	virtual void DrawShadow() {}                                                 // inline, folded into 0x00011C90
	virtual void DrawOutline() {}                                                    // inline, folded into 0x00011C90
	virtual BOOL IsTriggered();                                             // 0x000C22C0
};

struct CPeopleWalker : CPeople {
	CPeopleWalker(BYTE * record);                                                     // 0x000C23D0
};

#endif
