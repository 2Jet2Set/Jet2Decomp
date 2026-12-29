/* JSRF Decompilation: JSRF/Actor/CFireKaijin.hpp
Declarations for the object at 0x000D7CF0 (see CFireKaijin.cpp): the state
machine CFireKaijin (vtable 0x001CE63C, 0x1D0 bytes) of a mission object that
follows a list of points, derived from the abstract base CMissionComponent.
*/

#ifndef CFIREKAIJIN_HPP
#define CFIREKAIJIN_HPP

#include "CRouteWalker.hpp" // CMissionComponent, CMissionObject, CollisionQuery
#include "CSquadEnemy.hpp" // EnemyModel, AnimationTable, PoseTreeAtTime, AddMapObject
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "CFlameJet.hpp" // CFlameJet
#include "../Stage/CSysTagManager.hpp" // TagData, CEffectManager
#include "../Stage/CPointRegistry.hpp" // DistanceXZ
#include "../../MUSASHI/MMatrix.hpp"

struct Motion;
Motion * NewAnimation(Motion * anim, UINT frames);

// The action CFlameJet that MakeFlameJet makes is declared in CFlameJet.hpp
int __cdecl MakeFlameJet(D3DVECTOR * position, D3DVECTOR * velocity);

// A point of the list that the machine follows (0x18 bytes)
struct RoutePoint {
	D3DVECTOR   position; // 0x00
	float       length;   // 0x0C, the distance to the next point
	UINT        targetCount;   // 0x10, how many places the flame is aimed at from the stop
	D3DVECTOR * targets;    // 0x14, the places of the stop
};

// What the machine reads of the file FileGet(eFILETYPE_ENEMY, eENEMY_FIREKAIJIN, 0, 0) returns
struct RouteFile {
	EnemyModel * *  models;       // 0x00
	BYTE                   pad_0x04[0x14];
	AnimationTable *         animations;   // 0x18
};

struct CFireKaijin;
typedef void (CFireKaijin::*RouteState)();

struct CFireKaijin : CMissionComponent {
	CMissionObject *      owner; // 0x04
	int                 state;       // 0x08
	BYTE                pad_0x0C[4];
	int                 counter;     // 0x10
	D3DVECTOR           position;    // 0x14
	BYTE                pad_0x20[0x0C];
	float               light;       // 0x2C, from LightStack::LightValue
	D3DVECTOR           lastOwnerPosition;    // 0x30, the position of the owner
	UINT                count;       // 0x3C, the points
	RoutePoint * points;      // 0x40
	UINT                nearest;     // 0x44
	int                 current;     // 0x48
	int                 step;        // 0x4C
	UINT                targetIndex;       // 0x50
	int                 aimPitch;
	D3DVECTOR           direction;   // 0x58
	int                 angle;       // 0x64
	D3DVECTOR           groundNormal;    // 0x68, the normal of the ground
	D3DVECTOR4          viewSphere;      // 0x74
	int                 pickupSpawned;    // 0x84
	int                 visibility;  // 0x88, how visible the model is (GetVisibility)
	UINT                blinkCount;      // 0x8C
	float               blink;        // 0x90
	float               fadeLevel;    // 0x94
	int                 flameAction;    // 0x98, -1 for none
	int                 effectHandle;    // 0x9C
	int                 flameOn;    // 0xA0
	EnemyModel * * models;    // 0xA4
	EnemyModel * shadowModel; // 0xA8, NULL for none
	int                 index;       // 0xAC, the model that the file's animations use
	AnimationTable *      file;        // 0xB0
	Motion *             animation;   // 0xB4
	Motion *              blend;       // 0xB8, a second animation or pose to blend with, NULL for none
	Motion *             overlay1;    // 0xBC, NULL for none
	Motion *              pose1;       // 0xC0
	Motion *              pose2;       // 0xC4
	void *              pose3;       // 0xC8
	float               frame_animation; // 0xCC
	float               frame_blend; // 0xD0
	float               weight_overlay1;// 0xD4
	float               weight_blend; // 0xD8
	float               blendLeft;    // 0xDC
	int                 animationState;    // 0xE0
	int                 lastAnimationState;    // 0xE4
	int                 animationPhase;    // 0xE8
	Motion *             overlay2;    // 0xEC, NULL for none
	float               weight_overlay2; // 0xF0
	float               frame_walk;  // 0xF4
	float               walkBlend;    // 0xF8
	CollisionQuery      floor;       // 0xFC
	CollisionQuery      around;      // 0x140
	ColliderSphereQuery sphereQuery; // 0x184, the collider is at 0x18C
	BYTE                pad_0x1A8[0x0C];
	float               sphereRadius;         // 0x1B4
	int                 tag;         // 0x1B8, -1 for none
	float               tagFraction;         // 0x1BC
	float               tagOffset;         // 0x1C0
	int                 point;       // 0x1C4
	int                 releasePoint; // 0x1C8
	int                 handle;      // 0x1CC, the sound that RunCallback started, -1 for none

	CFireKaijin(CMissionObject * owner);          // 0x000D8A40
	virtual ~CFireKaijin();                             // 0x000D8CA0, scalar deleting destructor 0x000D9410
	virtual void Update();                             // 0x000D8D80
	virtual void LateUpdate();                                   // 0x000D8E90
	virtual void Draw(unsigned phase);             // 0x000D7EC0
	virtual void DrawFreezeCam(unsigned phase);               // 0x000D8130

	// States, by number in g_fireKaijinStates
	void PlaceAtStart();
	void WalkToStop();
	void AimFlame();
	void SprayFlame();
	void LowerFlame();
	void GetUpLeft();
	void GetUpRight();
	void FlyRight();
	void LandRight();
	void FlyLeft();
	void LandLeft();
	void FadeOut();

	// Not virtual
	void ChooseNextPoint();
	BOOL TurnToPoint();
	BOOL WalkToPoint();
	void QueueQueries();
	void DropToGround();
	void LocateNozzle(D3DVECTOR * out1, D3DVECTOR * out2);
	void ReactToBodyHit();
	void UpdateAnimation();
	void UpdateWalk();

	// Animation states, by number in g_fireKaijinAnimationStates
	void SetTurnOverlay();
	void PlayStand();
	void PlayWalk();
	void PlayRaise();
	void PlaySpray();
	void PlayLower();
	void PlayGetUpLeft();
	void PlayGetUpRight();
	void PlayFlyRight();
	void PlayLandRight();
	void PlayFlyLeft();
	void PlayLandLeft();
	void PlayTagged();
	void HoldLastFrame();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayFireKaijinSound(int event, D3DVECTOR * soundPosition);

// Makes the machine of a mission object
void __cdecl MakeFireKaijin(CMissionObject * owner, MissionRecord * record);

#endif
