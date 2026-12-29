/* JSRF Decompilation: JSRF/Graffiti/CRobo.hpp
Declarations for the object at 0x000E96E0 (see CRobo.cpp): the
component CRobo (vtable 0x001CEE78, 0x1F4 bytes) of a mission object, a
state machine that plays a route of points with a model, four collider spheres
and a helper object, derived from CMissionComponent.
*/

#ifndef CROBO_HPP
#define CROBO_HPP

#include "../Actor/CSquadEnemy.hpp" // EnemyModel, ColliderResult, AddMapObject
#include "../Actor/CRouteWalker.hpp" // CMissionComponent, CMissionObject
#include "../Mission/MissionObjectManager.hpp" // MissionRecord, g_missionPlayer, g_missionGeometry
#include "../Stage/CSysTagManager.hpp" // CEffectManager
#include "../Actor/CArmKaijin.hpp" // NewAnimation
#include "../Player/CPlayer.hpp" // ColliderSphereQuery
#include "../Player/PlayerHelpers.hpp" // vDiff, g_pointRegistry
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// The helper object that sits at 0x30 of the component (0x6C bytes; its
// constructor is 0x000EB830, and its other methods are in the range after
// CRobo). Only what the component reads is named; the constructor
// writes -1 over the first six words.
struct CRoboBase {
	DWORD roboKind;
	UINT  rails[5];
	int   sounds[8];       // 0x18, two groups of four sound handles
	int   chargeSound;     // 0x38, the sound of the charge
	UINT  tags[4];         // 0x3C, the ids of the tags that RegisterTags registers
	float tagFraction[4];
	float tagOffset[4];

	CRoboBase(DWORD kind);                 // 0x000EB830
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

// The file FileGet(eFILETYPE_ENEMY, eENEMY_ROBO, 0, 0) returns: the models at 0x00,
// the table of the animations at 0x18 and the collisions at 0x20
struct RoboFile {
	CModel * *  models;         // 0x00
	BYTE          pad_0x04[0x14];
	Motion * * animations;  // 0x18
	BYTE          pad_0x1C[4];
	CollisionTreeNode * *      collisions;   // 0x20
};

// The fields from 0x04 to 0x2F. The component derives from CMissionComponent, from
// these and from the helper (CRoboBase) at 0x30: the original constructor
// stores the vtable of CMissionComponent and runs the helper's constructor before
// it stores its own vtable (a member would be constructed after the vtable
// store), and the state table has 8-byte entries (pointers to members of a
// class with multiple inheritance) and a dynamic initializer.
// Layout: stand-in (members of the base class as a struct of their own, which puts CRoboBase at 0x30)
struct RoboFields {
	CMissionObject *      owner; // 0x04
	int                 state;       // 0x08, index in g_roboStates
	BYTE                pad_0x0C[4];
	int                 counter;     // 0x10
	D3DVECTOR           position;    // 0x14
	BYTE                pad_0x20[0xC];
	float               light;       // 0x2C, from LightStack::LightValue
};

struct CRobo : CMissionComponent, RoboFields, CRoboBase {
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

	CRobo(CMissionObject * owner);                 // 0x000EA3B0
	virtual ~CRobo();                                    // 0x000EA570, scalar deleting destructor 0x000EACB0
	virtual void Update();                                    // 0x000EA6A0
	virtual void LateUpdate();                                          // 0x000E96E0
	virtual void Draw(unsigned phase);                    // 0x000E97F0
	virtual void DrawFreezeCam(unsigned phase);                      // 0x000E9A40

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
	void RunPhase();                                        // 0x000ED010, in RoboPhases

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

// Called by the states with a place (0x000EB160), and the sound callback that
// the factory stores in the owner (0x000EB750)
void __cdecl MakeShockRing(CMissionObject * object, D3DVECTOR * position);
int __cdecl PlayRoboSound(int id, D3DVECTOR * position);

// The factory (0x000EAC20): makes the component of a mission object
void __cdecl MakeRobo(CMissionObject * object, MissionRecord * record);

#endif
