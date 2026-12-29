/* JSRF Decompilation: JSRF/Player/CManikin.hpp
Declarations for the object at 0x000E5450 (see CManikin.cpp): the
component CManikin (vtable 0x001CED80, 0x184 bytes) of a mission object, a
state machine with a model, three collision probes and a tag, derived from
CMissionComponent. The factory 0x000E6820 makes it and stores it in the mission
object (0xD4).
*/

#ifndef CMANIKIN_HPP
#define CMANIKIN_HPP

#include "../Actor/CSquadEnemy.hpp" // ColliderResult, AddMapObject
#include "../Actor/CRouteWalker.hpp" // CMissionComponent, CMissionObject
#include "../Mission/MissionObjectManager.hpp" // MissionRecord, g_missionPlayer, g_missionGeometry
#include "../Stage/CSysTagManager.hpp" // g_lpTagManager, TagData
#include "../Effect/CLensFlare.hpp" // CollisionQuery
#include "CPlayer.hpp" // ColliderSphereQuery
#include "PlayerHelpers.hpp" // vDiff, vNorm, vVecProd, vDot, vAdd
#include "../../MUSASHI/MMatrix.hpp"
#include "Motion.hpp"

void __fastcall vProd(D3DVECTOR * out, D3DVECTOR * v, float a);
void __fastcall vNormalized(D3DVECTOR * out, D3DVECTOR * v);

struct CManikin : CMissionComponent {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_LIES    = 0x8000,   // and its tag can be painted
		FLAG_KNOCKED = 0x10000,
		FLAG_STILL   = 0x1000000 // since it landed
	};

	// By g_manikinAnimationStates
	enum {
		ANIMATION_STAND,
		ANIMATION_KNOCK_AHEAD_SLOW,
		ANIMATION_KNOCK_AHEAD_FAST,
		ANIMATION_LAND_AHEAD,
		ANIMATION_GET_UP_AHEAD,
		ANIMATION_KNOCK_BEHIND_SLOW,
		ANIMATION_KNOCK_BEHIND_FAST,
		ANIMATION_LAND_BEHIND,
		ANIMATION_GET_UP_BEHIND,
		ANIMATION_KNOCK_SIDE_BEHIND,
		ANIMATION_LAND_SIDE_BEHIND,
		ANIMATION_KNOCK_SIDE_AHEAD,
		ANIMATION_LAND_SIDE_AHEAD
	};

	// By g_manikinStateList
	enum {
		STATE_PLACE,
		STATE_STAND,
		STATE_KNOCK_AHEAD_SLOW,
		STATE_KNOCK_AHEAD_FAST,
		STATE_LAND_AHEAD,
		STATE_LIE_AHEAD,
		STATE_GET_UP_AHEAD,
		STATE_KNOCK_BEHIND_SLOW,
		STATE_KNOCK_BEHIND_FAST,
		STATE_LAND_BEHIND,
		STATE_LIE_BEHIND,
		STATE_GET_UP_BEHIND,
		STATE_KNOCK_SIDE_BEHIND,
		STATE_LAND_SIDE_BEHIND,
		STATE_KNOCK_SIDE_AHEAD,
		STATE_LAND_SIDE_AHEAD
	};

	int                 animation;   // 0x30, index in g_manikinAnimationStates
	int                 phase;       // 0x34, 0 starts the animation, 1 plays it, 2 is done
	int                 heading;     // 0x38
	int                 angle;       // 0x3C
	D3DVECTOR           velocity;    // 0x40
	int                 point;       // 0x4C
	float               distance;    // 0x50, the distance from the mission object to the component (LateUpdate)
	CLayeredModel * model;       // 0x54
	Motion * *           animations;  // 0x58
	Motion *             clip;        // 0x5C
	float               frame;       // 0x60
	ColliderSphereQuery body;        // 0x64
	CollisionQuery      queries[3];  // 0x88
	D3DVECTOR           probes[3];   // 0x154
	UINT                tag;         // 0x178
	float               tagFraction; // 0x17C, how much of the tag is sprayed (UpdateTag), drawn on the model
	float               tagOffset;         // 0x180

	CManikin(CMissionObject * owner);
	virtual ~CManikin();
	virtual void Update();
	virtual void LateUpdate();
	virtual void Draw(unsigned phase);

	// The states that g_manikinStateList lists by number
	void Place();
	void LieAhead();
	void LieBehind();
	void LandBehind();
	void LandAhead();
	// The animations that g_manikinAnimationStates lists by number
	void PlayStand();
	void PlayKnockAheadSlow();
	void PlayKnockAheadFast();
	void PlayLandAhead();
	void PlayGetUpAhead();
	void PlayKnockBehindSlow();
	void PlayKnockBehindFast();
	void PlayLandBehind();
	void PlayGetUpBehind();
	void PlayKnockSideBehind();
	void PlayLandSideBehind();
	void PlayKnockSideAhead();
	void PlayLandSideAhead();
	// The turns that pick the state from the contact
	void StartKnockAhead(ColliderResult * hit);
	void StartKnockBehind(ColliderResult * hit);
	void StartKnockSideBehind(ColliderResult * hit);
	void StartKnockSideAhead(ColliderResult * hit);
	void QueueQueries();
	BOOL PushOutOfContacts(CollisionQuery * query, D3DVECTOR * position);
	void KnockAheadSlow();
	void KnockAheadFast();
	void KnockBehindSlow();
	void KnockBehindFast();
	void KnockSideBehind();
	void KnockSideAhead();
	void ReactToContact();
	void ResolveProbes();
	void Stand();
	void GetUp();
};

typedef void (CManikin::*ManikinState)();
extern ManikinState g_manikinStateList[16];
extern ManikinState g_manikinAnimationStates[13];

// The factory: makes the component of a mission object
void __cdecl MakeManikin(CMissionObject * object, MissionRecord * record);

#endif
