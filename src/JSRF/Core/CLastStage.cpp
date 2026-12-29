/* JSRF Decompilation: JSRF/Core/CLastStage.cpp
CLastStage draws the four animated models of the last stage and starts the effect at the same place.
*/

#include "CLastStage.hpp"
#include "../Files/Files.hpp"
#include "KeyframeAnimation.hpp"

// Where the models and the effect stand
// Address: 0x002188D8
static D3DVECTOR g_lastStagePlace = { 144.77585f, -658.3994f, 46.67175f };

// Address: 0x000E34F0
// Status: matching
CLastStage::CLastStage(CActBase * lpParent, eACTID ActID, eACTFLAG Flags)
	: CActBase(lpParent, ActID, Flags) {
	EnemyFile * file = (EnemyFile *)FileGet(eFILETYPE_ENEMY, eENEMY_LASTSTAGE, 0, 0);
	this->models = file->models;
	this->animations = file->animations;
	for (int i = 0; i < 4; i++) {
		this->frames[i] = 0.0f;
	}
	CActBase * manager = g_lpActMan->GetAction(eACTID_EFFECTMANAGER);
	if (manager != NULL) {
		this->effect = ((CEffectManager *)manager)->CreateEffect(eEFFECT_LASTSTAGE, &g_lastStagePlace, NULL);
	}
}

// Address: 0x000E35A0
// Status: matching
CLastStage::~CLastStage() {
	EndEffect(this->effect);
}

// Address: 0x000E3600
// Status: matching
void CLastStage::Exec0Default() {
	for (UINT i = 0; i < 4; i++) {
		AdvanceMotionFrame(this->animations[i], &this->frames[i], 0.5f, FALSE);
	}
}

// Address: 0x000E3640
// Status: matching
void CLastStage::DrawListDefault(unsigned phase) {
	if (phase == eDRAWPHASE_BLENDED1) {
		TranslateCoord(&g_lastStagePlace.x);
		for (UINT i = 0; i < 4; i++) {
			this->models[i]->Draw(this->animations[i], this->frames[i]);
		}
	}
}

inline void CLastStage::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CLastStage::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000E3690
// Status: matching
void MakeLastStage(CActBase * lpParent) {
	new CLastStage(lpParent, (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOBJECT_MIN, eACTID_MISSIONOBJECT_MAX), eACTFLAG_BLENDED1);
}

// Address: 0x000E3700
// Status: matching
// CLastStage::`scalar_deleting_destructor', generated with the vtable.


