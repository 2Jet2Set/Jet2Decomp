/* JSRF Decompilation: JSRF/Graffiti/CPlacedRobo.hpp
CPlacedRobo, a robo that stands on four feet and throws bombs, and the record it is made from.
*/

#ifndef CPLACEDROBO_HPP
#define CPLACEDROBO_HPP

#include "CRobo.hpp" // CRoboBase, PlayRoboSound
#include "RoboBomb.hpp" // SpawnRoboBombs
#include "../Actor/CArmKaijin.hpp" // NewAnimation
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

// The record of a mission object with robos of this kind
struct PlacedRoboRecords {
	BYTE     pad_0x00[0x0C];
	UINT     count;     // 0x0C
	DWORD *  entries;   // 0x10
};

// A robo that stands on four feet and throws bombs, a member of a mission object
struct CPlacedRobo : CActBase, CMissionMember, CRoboBase {
	// How a foot stands (footStates)
	enum {
		FOOT_STANDS,
		FOOT_LANDS,
		FOOT_IN_AIR,
		FOOT_LIFTS
	};

	// Bits of flags, beside eMEMBERFLAG
	enum {
		FLAG_PAINTED_ON = 0x2000000, // one of its tags
		FLAG_PAINTED    = 0x4000000  // all four
	};

	// By g_placedRoboStates
	enum {
		STATE_START,
		STATE_TURN_TO_NEXT_SIDE,
		STATE_LAUNCH_BOMBS,
		STATE_END_LAUNCH,
		STATE_WAIT_TO_LAUNCH,
		STATE_BECOME_WRECK
	};

	int                      state;          // 0x128, STATE_*
	int                      counter;        // 0x12C
	BYTE                     pad_0x130[4];
	int                      index;          // 0x134, 0 to 3
	UINT                     column;      // 0x138, 0 to 2
	CModel * *             models;           // 0x13C
	CModel *               model;            // 0x140
	Motion **            animations;           // 0x144
	Motion *                  animation;      // 0x148
	Motion *                  animation2;     // 0x14C
	Motion *                   pose;           // 0x150
	float                    frame;      // 0x154, of animation
	float                    frame2;      // 0x158, of animation2
	float                    idleFrame;         // 0x15C
	float                    glowFrame;          // 0x160
	int                      footEffects[4];     // 0x164, handles, by foot
	D3DVECTOR4               feet[4];        // 0x174, the place and the radius of each foot
	UINT                     footStates[4];  // 0x1B4, FOOT_
	int                      topEffect;        // 0x1C4
	ColliderSphereQuery      bodies[4];      // 0x1C8
	ObjectCollisionNode *                   collision;      // 0x258
	ObjectCollisionEntry entry;          // 0x25C
	CollisionQuery           queries[4];     // 0x264
	int                      pointSprite;      // 0x374, its point in g_pointRegistry, -1 for none

	CPlacedRobo(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, DWORD * record);
	virtual ~CPlacedRobo();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);

	void Start();
	void TurnToNextSide();
	void LaunchBombs();
	void EndLaunch();
	void WaitToLaunch();
	void BecomeWreck();
	void PoseAnimations();
	void QueueCollision();
	void UpdateFeet();
	void FollowFeet();
	void Nop0Arg();
};

// By STATE_*
typedef void (CPlacedRobo::*PlacedRoboState)();
extern PlacedRoboState g_placedRoboStates[8];

// Makes a robo for each entry of the record
void __cdecl MakePlacedRobo(CMissionObject * owner, PlacedRoboRecords * record);

#endif
