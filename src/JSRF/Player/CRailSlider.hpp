/* JSRF Decompilation: JSRF/Player/CRailSlider.hpp
Declarations for the object at 0x000F3E60 (see CRailSlider.cpp): the action
CRailSlider (vtable 0x001CF098), a model drawn at a place with a collider and
a sound, derived from CActBase, that follows a rail of the stage. The object
is complete (0x000F3E60-0x000F46AB).
*/

#ifndef CRAILSLIDER_HPP
#define CRAILSLIDER_HPP

#include "../Effect/CLensFlare.hpp" // CModel, CollisionQuery
#include "CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Actor/CSquadEnemy.hpp"
#include "PlayerHelpers.hpp"
#include "../Stage/CPointRegistry.hpp"
#include "../Mission/CMissionGeometry.hpp" // PathWalker, CMissionGeometry
#include "../Mission/MissionPlayerState.hpp" // MissionPlayerState, g_missionPlayer
#include "../Stage/Explosion.hpp" // MakeExplosion
#include "../Event/Action.hpp"
#include "Motion.hpp"
#include "../../MUSASHI/MMatrix.hpp"

// A rail followed by the action: the walker of WalkPath (CMissionGeometry), 0x20
// bytes. The records that CSysColiManager::FindRails finds near a segment
// have the same layout (distance from the segment at 0x1C).
struct RailWalker : PathWalker {
	float distance; // 0x1C
};
struct CRailSlider : CActBase {
	// The indices of g_railSliderStates
	enum {
		STATE_START,
		STATE_LOOK_FOR_RAIL,
		STATE_SLIDE,
		STATE_BURST,
		STATE_WAIT_FOR_DELETE
	};

	UINT                state;         // 0x44, STATE_
	D3DVECTOR           position;      // 0x48
	D3DVECTOR           target;        // 0x54, the search ahead, then the walker's place
	int                 angle;         // 0x60
	D3DVECTOR           direction;     // 0x64, normalized
	int                 counter;       // 0x70, frames in the state
	RailWalker          rail;          // 0x74, the rail it moves along
	CModel *          model;           // 0x94
	Motion *             animation;     // 0x98
	float               frame;         // 0x9C
	CollisionQuery      railQuery;     // 0xA0
	ColliderSphereQuery body;          // 0xE4
	int                 sound;         // 0x108, a sound (StopSound)

	CRailSlider(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, D3DVECTOR * position, D3DVECTOR * direction);
	virtual ~CRailSlider();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	// The five states
	void Start();
	void LookForRail();
	void Slide();
	void Burst();
	void WaitForDelete();
	void StartBurst();

	void UpdateCollider();
	void SearchRail();
	void FollowRail();
	GrindPathHit * NearestPathHit(GrindPathHits * hits);
	BOOL FindRail();
};

// Spawns the action at a position with a direction
void __cdecl MakeRailSlider(D3DVECTOR * position, D3DVECTOR * direction);

#endif
