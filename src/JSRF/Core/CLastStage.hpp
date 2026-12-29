/* JSRF Decompilation: JSRF/Core/CLastStage.hpp
CLastStage (vtable 0x001CECD8), the animated models and the effect of the last stage.
*/

#ifndef CLASTSTAGE_HPP
#define CLASTSTAGE_HPP

#include "../Actor/CSquadEnemy.hpp" // CModel, CEffectManager, g_lpActMan
#include "../Files/EnemyFile.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Player/Motion.hpp"

void __cdecl EndEffect(int handle);

struct CLastStage : CActBase {
	CModel ** models;       // 0x44, four
	Motion * *    animations; // 0x48, the animation of each
	float       frames[4];  // 0x4C, the frame of each
	int         effect;     // 0x5C, the handle from CEffectManager::CreateEffect

	CLastStage(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CLastStage();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

void MakeLastStage(CActBase * lpParent);

#endif
