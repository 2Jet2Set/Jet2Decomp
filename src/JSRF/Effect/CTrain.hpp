/* JSRF Decompilation: JSRF/Effect/CTrain.hpp
Declarations for the object at 0x000F0CF0 (see CTrain.cpp): the sound
callback of the owner and the class CTrain (vtable 0x001CF02C, 0x1AC
bytes), the model-posing half of a mission object with two models and the
effects, tags and sounds that go with them, derived directly from the
abstract CMissionComponent. Its factory also makes the state machine CTrainMachine
(CTrainMachine).
*/

#ifndef CTRAIN_HPP
#define CTRAIN_HPP

#include "../Actor/CTank.hpp" // CMissionComponent, g_missionPlayer, g_missionGeometry, EnemyModel, AnimationTable, ColliderSphereQuery, ObjectCollisionEntry

// What the object reads of the file FileGet(eFILETYPE_ENEMY, eENEMY_TRAIN, 0, 0)
// returns
struct TrainFile {
	EnemyModel * *  models;       // 0x00
	BYTE                   pad_0x04[0x14];
	AnimationTable *         animations;   // 0x18
	BYTE                   pad_0x1C[4];
	CollisionTreeNode * *               collisions;   // 0x20
};

struct CTrain : CMissionComponent {
	CMissionObject *           owner; // 0x04
	BYTE                     pad_0x08[0x28];
	int                      releasePoint;      // 0x30, set when the point has to be released
	float                    lastTagFractions[4]; // 0x34, the fractions of the last frame
	int sparkEffects[4];    // 0x44, the last is the one that IsOver asks about
	int trailEffects[4];   // 0x54
	int tagEffects[4];   // 0x64
	int                      trailStopped;      // 0x74
	EnemyModel *           model;         // 0x78
	EnemyModel *           model2;        // 0x7C
	EnemyModel *           wreckModel;    // 0x80, posed instead of model2 once the owner is beaten
	AnimationTable *           animations;    // 0x84
	Motion *                  clips[4];      // 0x88
	Motion *                  gunClips[2];   // 0x98
	Motion *                  secondGunClips[2]; // 0xA0
	Motion *                   pose;          // 0xA8
	Motion *                   pose2;         // 0xAC
	float baseFrame;      // 0xB0, 200.0f
	float                    frames[4];     // 0xB4, of clips
	float                    gunFrames[2];  // 0xC4, of gunClips and secondGunClips
	BYTE                     pad_0xCC[8];
	ColliderSphereQuery      queries[4];    // 0xD4, two pairs of probes
	ObjectCollisionEntry entry;         // 0x164
	UINT                     tags[4];       // 0x16C
	float                    tagFractions[4]; // 0x17C
	float                    tagOffsets[4]; // 0x18C
	int                      point;         // 0x19C
	int                      sounds[3];     // 0x1A0

	CTrain(CMissionObject * owner);          // 0x000F1820
	virtual void Update();                             // 0x000F1C30
	virtual void LateUpdate();                                   // 0x000F0DE0
	virtual void Draw(unsigned phase);             // 0x000F0F70
	virtual void DrawFreezeCam(unsigned phase);               // 0x000F1170
	virtual ~CTrain();                             // 0x000F1AE0, scalar deleting destructor 0x000F2070

	// Not virtual
	void PoseModels();
	void PlaceProbes();
	void EaseSpeed();
	void UpdateWreck();
};

// The sound for an event of the owner (stored in it by the factory)
int __cdecl PlayTrainSound(int event, D3DVECTOR * position);

// Makes the object and its state machine for a mission object
void __cdecl MakeTrain(CMissionObject * owner);

#endif
