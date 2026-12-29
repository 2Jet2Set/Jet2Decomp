/* JSRF Decompilation: JSRF/Actor/CProjectile.hpp
CProjectile and its three derived classes, the projectiles of the player's items (vtables 0x001CD120,
0x001CD170, 0x001CD1C0 and 0x001CD210).
*/

#ifndef CPROJECTILE_HPP
#define CPROJECTILE_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Effect/CLensFlare.hpp" // CModel, CollisionQuery
#include <xtl.h>

// The colliders: of one that flies, and of its blast
extern ColliderSphere g_projectileCollider;
extern ColliderSphere g_blastCollider;

// How one that is thrown flies
struct FlightParams {
	float speed;     // 0x00, along the ground
	float speedY;    // 0x04, upwards, at the start
	float gravity;   // 0x08, taken off the vertical speed each frame
	int   turnLimit; // 0x0C, the largest of a frame while homing, an angle
};
extern FlightParams g_flightParams;

// The base of the three
struct CProjectile : CActBase {
	enum {
		STATE_FLIES,
		STATE_EXPLODES,
		STATE_BLAST,
		STATE_ENDS
	};

	D3DVECTOR   prevPosition;
	D3DVECTOR   position;
	D3DVECTOR   flightDirection;       // along the ground, unit length or zero
	D3DVECTOR   moveDirection;       // of the last movement
	float       horizontalSpeed;       // along the ground
	float       verticalSpeed;
	D3DVECTOR   hitNormal;       // of the last contact
	int         rotationX;       // of the model
	int         rotationY;
	int         rotationZ;
	UINT        stateFrames;       // counts the frames of the state
	UINT        state;          // 0x98
	UINT        colliderDelay;       // frames before the collider is on
	BOOL        noDirection;       // it was made without one
	UINT        stageFrames;       // since the stage was tested
	UINT        aliveFrames;
	FlightParams * flightParams;
	CModel *  model;
	struct CGizaModel * gizaModel;
	struct CShadowModel * shadowModel;
	D3DVECTOR   worldPosition;
	float       radius;
	CollisionQuery      stageQuery;
	ColliderSphereQuery projectileQuery;
	ColliderSphereQuery blastQuery;

	CProjectile(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction);
	virtual ~CProjectile();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned);

	// In STATE_FLIES, from Exec0Default and from Exec1Default
	virtual void UpdateFlight() {}
	virtual void CheckHit() {}
	virtual void DrawGiza(unsigned phase);

	void PushOutOfStage();
	void QueryAfterDelay();
	void FlyOneFrame();
};

// A mine: it lies where it was dropped
struct CMine : CProjectile {
	CMine(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void UpdateFlight();
	virtual void CheckHit();
	virtual void DrawGiza(unsigned phase) {}
};

// Is thrown and falls, as CHomingProjectile, which homes in on a player. Both have the same CheckHit, each
// its own: no class stands between them and CProjectile, whose constructor CHomingProjectile calls directly.
struct CFallingProjectile : CProjectile {
	CFallingProjectile(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void UpdateFlight();
	virtual void CheckHit() {
		this->PushOutOfStage();
		if (this->projectileQuery.resultCnt > 0) {
			this->state = STATE_EXPLODES;
		}
	}
};

struct CHomingProjectile : CProjectile {
	eACTID targetID;
	BOOL   homing;
	BOOL   rising; // until it falls

	CHomingProjectile(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction, eACTID target);
	virtual void UpdateFlight();
	virtual void CheckHit();

	void TurnTowardsTarget(struct CPlayer * target);
};

// Makes a projectile under the mission: kind 0 a CMine, 1 a CHomingProjectile aimed at
// target, 2 a CFallingProjectile
void ThrowProjectile(D3DVECTOR * position, D3DVECTOR * direction, int target, int kind);

#endif
