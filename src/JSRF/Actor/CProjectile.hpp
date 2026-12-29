/* JSRF Decompilation: JSRF/Actor/CProjectile.hpp
The projectiles of the player's items (vtables 0x001CD120, 0x001CD170,
0x001CD1C0 and 0x001CD210), the object 0x000862B0-0x000870AD.

The classes are named after their vtables. The virtual
methods the base class adds (slots 0x40, 0x44 and 0x48) are UpdateFlight,
CheckHit and DrawGiza.
*/

#ifndef CPROJECTILE_HPP
#define CPROJECTILE_HPP

#include "../Event/Action.hpp"
#include "../Player/CPlayer.hpp" // ColliderSphere, ColliderSphereQuery
#include "../Effect/CLensFlare.hpp" // CModel, CollisionQuery
#include <xtl.h>

// Collider templates of the projectiles: the one tested against other
// objects (queried while flying) and the blast (queried after a hit)
extern ColliderSphere g_projectileCollider;
extern ColliderSphere g_blastCollider;

// Flight parameters of the thrown projectiles (g_flightParams)
struct FlightParams {
	float speed;     // 0x00, horizontal speed
	float speedY;    // 0x04, initial vertical speed
	float gravity;   // 0x08, subtracted from the vertical speed each frame
	int   turnLimit; // 0x0C, largest turn per frame while homing (angle)
};
extern FlightParams g_flightParams;

// Base class (vtable 0x001CD120, 0x158 bytes).
struct CProjectile : CActBase {
	enum {
		STATE_FLIES,
		STATE_EXPLODES,
		STATE_BLAST,
		STATE_ENDS
	};

	D3DVECTOR   prevPosition;       // previous position
	D3DVECTOR   position;       // position
	D3DVECTOR   flightDirection;       // horizontal direction (unit length, or zero)
	D3DVECTOR   moveDirection;       // direction of the last movement
	float       horizontalSpeed;       // horizontal speed
	float       verticalSpeed;       // vertical speed
	D3DVECTOR   hitNormal;       // normal of the last hit
	int         rotationX;       // rotation of the model (x, y, z)
	int         rotationY;
	int         rotationZ;
	UINT        stateFrames;       // frames in the state (blast: frames before the collider is queried)
	UINT        state;          // 0x98
	UINT        colliderDelay;       // frames before the collider is queried
	BOOL        noDirection;       // no direction given
	UINT        stageFrames;       // frames since the stage was tested
	UINT        aliveFrames;       // frames alive
	FlightParams * flightParams;    // flight parameters
	CModel *  model;         // FileGet(eFILETYPE_MISC, 0, 1, 0xE)
	struct CGizaModel * gizaModel;   // FileGet(eFILETYPE_MISC, 0, 2, 0)
	struct CShadowModel * shadowModel;             // FileGet(eFILETYPE_MISC, 0, 3, 0)
	D3DVECTOR   worldPosition;       // position in world space
	float       radius;       // radius
	CollisionQuery      stageQuery;  // stage query around the position
	ColliderSphereQuery projectileQuery; // the projectile
	ColliderSphereQuery blastQuery; // the blast

	CProjectile(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction);
	virtual ~CProjectile();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned);

	// Flying (Exec0Default in STATE_FLIES), and its Exec1Default; empty here
	virtual void UpdateFlight() {}
	virtual void CheckHit() {}
	// Draws the giza model (DrawListDefault phase 8)
	virtual void DrawGiza(unsigned phase);

	void PushOutOfStage();
	void QueryAfterDelay();
	void FlyOneFrame();
};

// The three projectiles: CMine lies where it was dropped (a mine),
// CFallingProjectile is thrown and falls under gravity, and CHomingProjectile is thrown
// and homes in on a player
struct CMine : CProjectile {
	CMine(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void UpdateFlight();
	virtual void CheckHit();
	virtual void DrawGiza(unsigned phase) {}
};

// CFallingProjectile and CHomingProjectile have the same CheckHit, each its own. No class stands between them and
// CProjectile: the constructor of CHomingProjectile calls CProjectile's directly.
struct CFallingProjectile : CProjectile {
	CFallingProjectile(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction);
	virtual void UpdateFlight();
	virtual void CheckHit() {
		this->PushOutOfStage();
		if (this->projectileQuery.resultCnt > 0) {
			this->state = 1;
		}
	}
};

struct CHomingProjectile : CProjectile {
	eACTID targetID; // the target player
	BOOL   homing; // homing
	BOOL   rising; // rising: turns horizontally under gravity until it starts to fall

	CHomingProjectile(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, D3DVECTOR * position, D3DVECTOR * direction, eACTID target);
	virtual void UpdateFlight();
	virtual void CheckHit();

	void TurnTowardsTarget(struct CPlayer * target);
};

// Makes a projectile of the given kind (0 CMine, 1 CHomingProjectile
// aimed at target, 2 CFallingProjectile) under the mission
void ThrowProjectile(D3DVECTOR * position, D3DVECTOR * direction, int target, int kind);

#endif
