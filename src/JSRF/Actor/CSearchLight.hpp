/* JSRF Decompilation: JSRF/Actor/CSearchLight.hpp
Declarations for the object at 0x000E3720 (see CSearchLight.cpp): the mission
object CSearchLight (vtable 0x001CED20, 0x22C bytes), a member of a group that
the factory 0x000E4E10 makes for a mission object, and the machine that walks
the group (CLightBeams, its methods follow 0x000E5030).
*/

#ifndef CSEARCHLIGHT_HPP
#define CSEARCHLIGHT_HPP

#include "CSquadEnemy.hpp" // g_missionPlayer, g_missionGeometry
#include "Shot.hpp" // ColliderCylinderQuery
#include "../Files/EnemyFile.hpp"
#include "CRouteWalker.hpp" // CMissionComponent
#include "../Effect/CLensFlare.hpp" // CQuadBatch, CModel
#include "../Mission/RacePathManager.hpp" // g_lighting, g_alphaBlendEnabled
#include "../Player/CPeopleShared.hpp" // g_lightStack.currentPart
#include "../../MUSASHI/MMatrix.hpp"

void __cdecl AddMapObject(int kind, D3DVECTOR * position);
struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

// What the group reads of the entry of a member in the record of the mission
// object (0x20 bytes): where it starts, how it faces and the points that the light sweeps over
struct PathRecord {
	D3DVECTOR   position;   // 0x00
	Angles  angles;     // 0x0C
	UINT        count;      // 0x18
	D3DVECTOR * points;     // 0x1C
};
struct PathRecords {
	BYTE             pad_0x00[0x0C];
	UINT             count;     // 0x0C
	PathRecord * records;   // 0x10
};

// The machine of the group (vtable 0x001CED6C, 0x3C bytes): brightens the screen
// inside the light volumes of the group, by stencil
struct CLightBeams : CMissionComponent {
	CQuadBatch * buffer;     // 0x30
	BYTE              pad_0x34[8];

	CLightBeams();
	virtual void Update() {}
	virtual void LateUpdate() {}
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);
	virtual ~CLightBeams();
};

struct CSearchLight : CActBase, CMissionMember {
	// Bits of flags, beside eMEMBERFLAG
	enum {
		FLAG_BEAM_HIDDEN = 0x1000000 // out of view or too far away
	};

	// By g_searchLightStates
	enum {
		STATE_SWEEP,
		STATE_ENTER_AIM_AT_PLAYER,
		STATE_SHOOT_AT_PLAYER,
		STATE_ENTER_SWEEP,
		STATE_ENTER_FINISHED,
		STATE_STAY_FINISHED
	};

	int                      state;          // 0xBC, index of the state function in g_searchLightStates
	int                      counter;        // 0xC0
	int                      turn;       // 0xC4, the turn
	int                      tilt;       // 0xC8, the tilt
	D3DVECTOR                target;         // 0xCC, the point it aims at
	UINT                     index;          // 0xD8, of the point
	D3DVECTOR                probeFrom;       // 0xDC
	D3DVECTOR                probeTo;       // 0xE8
	D3DVECTOR                normal;         // 0xF4
	float                    length;         // 0x100
	float                    matrix[16];     // 0x104
	int                      turnSpeed;      // 0x144
	UINT                     cooldown;            // 0x148
	D3DVECTOR4               drawSphere;      // 0x14C
	D3DVECTOR *              points;         // 0x15C
	UINT                     pointCount;     // 0x160
	CModel **              models;           // 0x164
	Motion **            animations;           // 0x168
	Motion *           pose;           // 0x16C, the pose the model is animated with
	Motion *           startPose;      // 0x170, copy of pose that the blend at the end starts from
	float                    glowFrame;              // 0x174
	float                    finishBlend;    // 0x178, 0 to 1 once the member is finished (flag 0x2000)
	ObjectCollisionEntry entry;          // 0x17C
	BYTE                     pad_0x184[0x24];
	CollisionQuery           query;          // 0x1A8
	ColliderCylinderQuery    cylinderQuery;  // 0x1EC
	UINT                     shortRail;      // 0x210, a rail (MakeRail)
	UINT                     longRail;      // 0x214
	UINT                     tag;            // 0x218
	float                    tagFraction;            // 0x21C
	float                    tagOffset;            // 0x220
	int                      turnSound;          // 0x224
	int                      gunSound;       // 0x228

	CSearchLight(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PathRecord * record);
	virtual ~CSearchLight();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void EnterAimAtPlayer();
	void EnterSweep();
	void EnterFinished();
	void UpdateCollision();
	void UpdatePose();
	int  TurnToTarget();
	int  FindFarthestContact(SegmentHits * hits, void * * best);
	void Sweep();
	void ShootAtPlayer();
	void TraceBeam();

	// Not virtual
	void StayFinished();                                     // the empty state 5
};

// The state functions of the members, by state number (filled at start-up)
typedef void (CSearchLight::*SearchLightState)();
extern SearchLightState g_searchLightStates[];

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlaySearchLightSound(int event, D3DVECTOR * position);

// Makes the group of a mission object
void __cdecl MakeSearchLight(CMissionObject * owner, PathRecords * record);

#endif
