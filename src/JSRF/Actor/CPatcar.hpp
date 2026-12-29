/* JSRF Decompilation: JSRF/Actor/CPatcar.hpp
Declarations for the object at 0x000E7EC0 (see CPatcar.cpp): the sound
helper of the owner and the mission object CPatcar (vtable 0x001CEE44,
0x2E0 bytes), a copy of CBenz (CBenz.hpp) with its own fields
from 0xE8, derived from CPointWalker.
*/

#ifndef CPATCAR_HPP
#define CPATCAR_HPP

#include "CBenz.hpp" // CBenz, CPointWalker, WalkPoint, SegmentHits, FindHitWithFlags

// The sound callback that the factory stores in the owner (0x000E7EC0), the
// counterpart of PlayBenzSound
int __cdecl PlayPatcarSound(int id, D3DVECTOR * position);

void PoseTreeAdded(struct ModelMesh * root, struct Motion * dst, int frame, struct Motion * a, float timeA, struct Motion * b, float timeB);

struct CPatcar : CPointWalker {
	BYTE                    pad_0x78[0x30];
	float                   cornerFalls[4];    // 0xA8
	BYTE                    pad_0xB8[0x10];
	int                     lastYaw;    // 0xC8
	BYTE                    pad_0xCC[4];
	D3DVECTOR4              viewSphere;     // 0xD0, the model's place in view space
	int                     visibility;     // 0xE0
	float                   lastSpeed;       // 0xE4, the speed of the owner in the last frame
	CModel * *            models;           // 0xE8
	Motion * *               animations;     // 0xEC
	Motion *                  pose;           // 0xF0
	float                   frame;          // 0xF4
	float                   accelFrame;      // 0xF8, the frame of animation 1 (the change of the speed), 0 to 2, 1 at rest
	float                   turnFrame;       // 0xFC, the frame of animation 2 (the turn), 0 to 2, 1 at rest
	float                   lightFrame;           // 0x100
	ColliderSphere *        collider;       // 0x104
	ColliderSphere *        shape;          // 0x108
	ObjectCollisionNode *                  collision;      // 0x10C
	CollisionQuery          queries[4];     // 0x110
	ColliderSphereQuery     body;           // 0x220
	D3DVECTOR               bounds[8];      // 0x244
	ObjectCollisionEntry entry;         // 0x2A4
	int                     tag;            // 0x2AC
	float                   tagFraction;      // 0x2B0
	float                   tagOffset;            // 0x2B4
	int                     point;          // 0x2B8
	int                     cornerEffects[4];     // 0x2BC
	int                     sound;         // 0x2CC
	int                     cornerSounds[4];      // 0x2D0

	CPatcar(CMissionObject * owner);                 // 0x000E7F50
	virtual ~CPatcar();                                    // 0x000E8170, scalar deleting destructor 0x000E91E0
	virtual void Draw(unsigned phase);                    // 0x000E8280
	virtual void DrawFreezeCam(unsigned phase);                      // 0x000E8500
	virtual void PlaceAtStart();                              // 0x000E86F0
	virtual void WaitForPlayer();                             // folded into 0x000D6A00
	virtual void Patrol();                                    // folded into 0x000D7950
	virtual void UpdatePose();                                       // 0x000E9200
	virtual void UpdateContacts();                                  // 0x000E92B0

	void SlideAway();
	void BlowUp();
	void Remove();                                              // folded into 0x000D6C50
	void QueueCollision();
	void SettleCorners();
	void WalkToPlayer();                                        // 0x000E90A0
	BOOL IsPlayerNearRoute(BOOL updateIndex);                   // folded into 0x000D7540
	void ChasePlayer();
	void BlendAnimations();
};

// The factory (0x000E9150): makes the object for a mission object
void __cdecl MakePatcar(CMissionObject * object, MissionRecord * record);

#endif
