/* JSRF Decompilation: JSRF/Actor/CSearchLight.hpp
CSearchLight (vtable 0x001CED20, that of CMissionMember 0x001CED18), a search light, and CLightBeams (vtable
0x001CED6C), the machine that draws the group.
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

// A light in the record of the mission object: where it stands, how it faces and the points that it sweeps over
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

// The machine of the group: brightens the screen inside the beams, by stencil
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

	int                      state;          // 0xBC, STATE_*
	int                      counter;        // 0xC0
	int                      turn;       // 0xC4
	int                      tilt;       // 0xC8
	D3DVECTOR                target;         // 0xCC, where it aims
	UINT                     index;          // 0xD8, of the point it aims at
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
	Motion *           pose;           // 0x16C, of the model
	Motion *           startPose;      // 0x170, the pose that the blend at the end starts from
	float                    glowFrame;              // 0x174
	float                    finishBlend;    // 0x178, 0 to 1 once it is finished
	ObjectCollisionEntry entry;          // 0x17C
	BYTE                     pad_0x184[0x24];
	CollisionQuery           query;          // 0x1A8
	ColliderCylinderQuery    cylinderQuery;  // 0x1EC
	UINT                     shortRail;      // 0x210, from MakeRail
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

	void StayFinished();                                     // STATE_STAY_FINISHED
};

// By state, filled at the start of the program
typedef void (CSearchLight::*SearchLightState)();
extern SearchLightState g_searchLightStates[];

// The sound for an event of the owner
int __cdecl PlaySearchLightSound(int event, D3DVECTOR * position);

// Makes the lights of a mission object
void __cdecl MakeSearchLight(CMissionObject * owner, PathRecords * record);

#endif
