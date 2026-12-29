/* JSRF Decompilation: JSRF/Stage/CStage.cpp
CStage, the action that draws a loaded stage file and registers its collisions.
*/

#include "CStage.hpp"
#include "CStageRegions.hpp"
#include "../Mission/CMission.hpp" // eMISSIONEFFECT

UINT getMissionFlags5Inverted();

// Address: 0x00074BD0
// Status: matching
// Takes the stage file and hands its regions to g_stageRegions.
CStage::CStage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, StageBin * stageBin) :
	CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_OPAQUE1 | eACTFLAG_BLENDED1 | eACTFLAG_SORTED2 | eACTFLAG_SHADOW2 | eACTFLAG_NOPORTALCOPY);
	this->stageFile = stageBin;
	g_lpActMan->GetAction(eACTID_FILEMANAGER);
	g_stageRegions.SetVisuals(this->stageFile->GetVisuals());
}

// Address: 0x00074C60
// Status: matching
CStage::~CStage() {
}

// Address: 0x00074C70
// Status: matching
// Registers the collisions and rails of the stage for this frame and moves the backdrop on.
void CStage::Exec0Default() {
	this->collisions.header = this->stageFile->GetCollisions();
	g_collisionManager.registerStageCollisions(&this->collisions);
	this->grindPaths.header = this->stageFile->GetRails();
	g_collisionManager.registerStageGrindPath(&this->grindPaths);
	this->stageFile->AdvanceBackdropMotions();
}

inline void CStage::DrawListEvent(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStage::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x00074CB0
// Status: matching
void CStage::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
		this->stageFile->DrawStatic();
		break;
	case eDRAWPHASE_BLENDED1:
		this->stageFile->DrawTransparent();
		break;
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = this->stageFile->ListSorted();
		break;
	case eDRAWPHASE_SORTED2:
		this->stageFile->DrawSorted();
		break;
	case eDRAWPHASE_SHADOWINCR2:
	case eDRAWPHASE_SHADOWDECR2:
		if (getMissionFlags5Inverted() & eMISSIONEFFECT_STAGESHADOWS) {
			this->stageFile->DrawOwnMatrix();
		}
		break;
	}
}

inline void CStage::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x00074D40
// Status: matching
// CStage::`scalar_deleting_destructor', generated with the vtable.
