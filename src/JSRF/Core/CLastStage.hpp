/* JSRF Decompilation: JSRF/Core/CLastStage.hpp
Declarations for the object at 0x000E34F0 (see CLastStage.cpp): the action
CLastStage (vtable 0x001CECD8, 0x60 bytes) that plays four animations.
*/

#ifndef CLASTSTAGE_HPP
#define CLASTSTAGE_HPP

#include "../Actor/CPathEnemy.hpp" // Progress, CEffectManager, g_lpActMan
#include "../Effect/CMotionTrail.hpp" // EnemyFile
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

void __cdecl EndEffect(int handle);

struct CLastStage : CActBase {
	Progress ** models;     // 0x44, four models
	Motion * *    animations; // 0x48, the animation of each
	float       frames[4];  // 0x4C, the frame of each
	int         effect;     // 0x5C, the handle of the effect that CEffectManager::CreateEffect started

	CLastStage(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);   // 0x000E34F0
	virtual ~CLastStage();                                       // 0x000E35A0, scalar deleting destructor 0x000E3700
	virtual void Exec0Default();                                   // 0x000E3600
	virtual void DrawListDefault(unsigned phase);                // 0x000E3640
	virtual void DrawListFreezeCam(unsigned phase);              // inline, folded into 0x000B3DE0
	virtual void DrawListUncoveredPause(unsigned phase);         // inline, folded into 0x000B3DE0
};

// Makes the action
void MakeLastStage(CActBase * lpParent);

#endif
