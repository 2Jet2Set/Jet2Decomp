/* JSRF Decompilation: JSRF/Graffiti/CRobo.hpp
CRobo and CRoboBase, the part that it shares with CPlacedRobo.
*/

#ifndef CROBO_HPP
#define CROBO_HPP

#include "../Actor/CSquadEnemy.hpp" // ColliderResult, AddMapObject
#include "../Actor/CRouteWalker.hpp" // CMissionComponent, CMissionObject
#include "../Mission/MissionObjectManager.hpp" // MissionRecord, g_missionPlayer, g_missionGeometry
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../Actor/CArmKaijin.hpp" // NewAnimation
#include "../Player/CPlayer.hpp" // ColliderSphereQuery
#include "../Player/PlayerHelpers.hpp" // vDiff, g_pointRegistry
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// The helper object that sits at 0x30 of the component (0x6C bytes). Only what the component reads is named; the
// constructor writes -1 over the first six words.
struct CRoboBase {
	DWORD roboKind;
	UINT  rails[5];
	int   sounds[8];       // 0x18, two groups of four sound handles
	int   chargeSound;     // 0x38, the sound of the charge
	UINT  tags[4];         // 0x3C, the ids of the tags that RegisterTags registers
	float tagFraction[4];
	float tagOffset[4];

	CRoboBase(DWORD kind);
	void MakeRails();
	void FreeRails();
	void PlaceRails(CModel * model);
	void RegisterTags(UINT actId);
	void RemoveTags();
	void RefreshTags(CModel * model);
	UINT CountPaintedTags(UINT * flags);
	void SetModelPaint(CModel * model);
	void DrawTags(CModel * model);
};

// The component derives from CMissionComponent and from the helper (CRoboBase) at 0x30: the original constructor
// stores the vtable of CMissionComponent and runs the helper's constructor before
// it stores its own vtable (a member would be constructed after the vtable
// store), and the state table has 8-byte entries (pointers to members of a
// class with multiple inheritance) and a dynamic initializer.
struct CRobo : CMissionComponent, CRoboBase {
	// Bits of the owner's flags, beside eOBJECTFLAG
	enum {
		FLAG_PAINTED = 0x2000000
	};

	// By g_roboPhases
	enum {
		PHASE_WALK,
		PHASE_KEEP_WALKING,
		PHASE_BLEND_TO_ATTACK,
		PHASE_ATTACK,
		PHASE_BLEND_TO_WALK,
		PHASE_RING_DROP,
		PHASE_POSE_WRECK
	};

	// By g_roboStates
	enum {
		STATE_PLACE_AT_START,
		STATE_WALK,
		STATE_TURN_TO_POINT,
		STATE_START_CHARGE,
		STATE_CHARGE,
		STATE_DROP_FIRST_RING,
		STATE_DROP_RINGS,
		STATE_START_WALK,
		STATE_BECOME_WRECK,
		STATE_START_WRECK_EFFECTS
	};

	BYTE                pad_0x9C[4];
	D3DVECTOR *         points;      // 0xA0
	UINT                count;       // 0xA4
	UINT                round;       // 0xA8
	UINT                index;       // 0xAC
	D3DVECTOR4          viewSphere;  // 0xB0, the model's place in view space
	BYTE                pad_0xC0[4];
	int                 ringTimer;    // 0xC4
	UINT                ringsDropped;    // 0xC8
	int                 chargeEffects[5]; // 0xCC
	int                 footEffects[4]; // 0xE0
	int                 footUp[4]; // 0xF0
	int                 topEffect;   // 0x100
	int                 wreckEffects[3]; // 0x104
	CModel * *        models;        // 0x110
	CModel *          model;         // 0x114
	Motion * *    animations;  // 0x118
	Motion *             motion;   // 0x11C
	Motion *      blendMotion;   // 0x120
	Motion *      overlayMotion;         // 0x124
	Motion *              pose;        // 0x128
	float               motionFrame;   // 0x12C, the frame of motion
	float               blendFrame;   // 0x130
	float               overlayFrame;         // 0x134
	float               idleFrame;      // 0x138
	float               glowFrame;       // 0x13C, the frame of animation 0x13
	float               blendWeight;   // 0x140
	int                 phase;       // 0x144
	int                 lastPhase;   // 0x148, the phase that RunPhase saw last
	int                 phaseStep;   // 0x14C, 0 until the phase has started
	ColliderSphereQuery bodies[4];   // 0x150
	ObjectCollisionNode *              collision;   // 0x1E0
	ObjectCollisionEntry entry;  // 0x1E4
	int                 point;       // 0x1EC
	int                 releasePoint;         // 0x1F0

	CRobo(CMissionObject * owner);
	virtual ~CRobo();
	virtual void Update();
	virtual void LateUpdate();
	virtual void Draw(unsigned phase);
	virtual void DrawFreezeCam(unsigned phase);

	// The states that g_roboStates lists by number
	void PlaceAtStart();
	void Walk();
	void TurnToPoint();
	void StartCharge();
	void Charge();
	void DropFirstRing();
	void DropRings();
	void StartWalk();
	void BecomeWreck();
	void StartWreckEffects();

	BOOL TurnToNextPoint();
	void QueueFootColliders();
	void GetChargeCentre(D3DVECTOR * out);
	void GetChargePlaces(D3DVECTOR out[5]);
	void FollowFeet();
	BOOL WalkToNextPoint();
	void RunPhase();                                        // in RoboPhases

	// The phases that g_roboPhases lists by number (RoboPhases)
	void PlayWalk();
	void KeepWalking();
	void BlendToAttack();
	void PlayAttack();
	void BlendToWalk();
	void PlayRingDrop();
	void PoseWreck();
	void Nop0Arg();
};

typedef void (CRobo::*RoboState)();
extern RoboState g_roboStates[11];
extern RoboState g_roboPhases[7];

// Called by the states with a place, and the sound callback that the factory stores in the owner
void __cdecl MakeShockRing(CMissionObject * object, D3DVECTOR * position);
int __cdecl PlayRoboSound(int id, D3DVECTOR * position);

// The factory: makes the component of a mission object
void __cdecl MakeRobo(CMissionObject * object, MissionRecord * record);

#endif
