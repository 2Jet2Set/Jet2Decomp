/* JSRF Decompilation: JSRF/Actor/CBall.hpp
CBall, the ball that the player carries, throws and loses.
*/
#ifndef CBALL_HPP
#define CBALL_HPP

#include "../Event/Action.hpp"
#include "../Stage/CSysColiManager.hpp" // CollisionQuery, ColliderSphereQuery

struct CPlayer;
struct CModel;
struct BallParams;

struct CBall : CActBase {
	// The index into the four tables of functions
	enum {
		STATE_REST,        // nothing moves it
		STATE_HOMING,      // thrown at the receiver, it turns towards them in flight
		STATE_LAUNCH,
		STATE_RISE,
		STATE_HIGH_LAUNCH
	};
	// Bits of flags
	enum {
		FLAG_VISIBLE       = 0x01, // drawn, and it asks what it touches
		FLAG_NO_HEADING    = 0x02, // the throw gave no horizontal direction
		FLAG_HOMING        = 0x04, // until it ends, which CCarriedBall is told
		FLAG_RISING        = 0x08, // until it turns level, then it falls
		FLAG_POSITION_SET  = 0x20, // just now: this frame it doesn't move
		FLAG_MOVE_SKIPPED  = 0x40  // in this frame
	};

	// The subtype of its collider, which a player finds in the contact
	enum {
		CONTACT_LOOSE,
		CONTACT_PASSED,
		CONTACT_HIDDEN
	};

	int            state;         // 0x44
	D3DVECTOR      prevPosition;  // 0x48
	D3DVECTOR      position;      // 0x54
	int            pitch;         // 0x60, by the distance moved
	int            yaw;           // 0x64, from heading
	int            unused_0x68;
	D3DVECTOR      heading;       // 0x6C, horizontal (unit length, or zero)
	D3DVECTOR      moveDirection; // 0x78, of the last movement
	float          speed;         // 0x84, horizontal
	float          speedY;        // 0x88, vertical
	float          moveDistance;  // 0x8C, of the last movement
	UINT           stateFrames;   // 0x90, counted up to queryDelay
	UINT           queryDelay;    // 0x94, frames before its collider is on
	eACTID         receiver;      // 0x98, the player it homes in on, or eACTID_NOTINDEXED
	UINT           flags;         // 0x9C
	int            ribbonId;      // 0xA0, the action of its ribbon
	BallParams *   params;        // 0xA4
	DWORD          unused_0xA8[20];
	int            hitCount;
	int            lastPlayerId;
	CModel *     model;           // 0x100
	CModel *     shadowModel;
	CollisionQuery      movementQuery; // 0x108, the box of the move
	ColliderSphereQuery sphereQuery;   // 0x14C

	CBall(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CBall();

	void Throw(int stateIndex, D3DVECTOR * position, D3DVECTOR * direction, D3DVECTOR * previousPosition, eACTID receiver);
	void SetRestPosition(D3DVECTOR * position);
	void PickUp(int carrier, D3DVECTOR * position);
	void AddMovementQuery();
	void UpdateColliderQuery();
	void Bounce(void * hitInfo, BOOL isStageHit);
	void FollowPlayer(CPlayer * player);
	void EnterRest();
	void RelaxPitch();
	void Spin();
	void EnterLaunchAtPlayer();
	void MoveHoming();
	void EnterLaunch();
	void MoveAirborne();
	void UpdateQueries();
	void EnterRise();
	void EnterHighLaunch();
	void ResolveCollision();
	void ResolveMovement();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned);
	void Nop0Arg() { }   // what the table holds for a state with nothing to do
};

#endif
