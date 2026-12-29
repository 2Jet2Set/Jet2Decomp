/* JSRF Decompilation: JSRF/Stage/CStage.cpp
Object 0x00074BD0-0x00074D5D: CStage, a stage object
that holds a loaded stage file. Functions are in original address order; the
scalar deleting destructor 0x00074D40 is generated with the vtable by the
constructor.
*/

#include "CStage.hpp"
#include "CStageRegions.hpp"
#include "../Mission/CMission.hpp" // eMISSIONEFFECT

UINT getMissionFlags5Inverted();

// Address: 0x00074BD0
// Status: matching
// Sets three flag bits (0x20810C) and takes the stage file; the lookup of the
// file manager (id 7) has no use, and the file's GetVisuals value goes to
// g_stageRegions.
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
// Registers the stage file's collisions and grind paths with the collision
// manager, then calls AdvanceBackdropMotions on the file.
void CStage::Exec0Default() {
	this->collisions.header = this->stageFile->GetCollisions();
	g_collisionManager.registerStageCollisions(&this->collisions);
	this->grindPaths.header = this->stageFile->GetRails();
	g_collisionManager.registerStageGrindPath(&this->grindPaths);
	this->stageFile->AdvanceBackdropMotions();
}

// Slots 6 and 12: not in this object's code; folded into the identical body
// at 0x000B3DE0 (a virtual call of slot 3), as is slot 15 below.
inline void CStage::DrawListEvent(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CStage::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x00074CB0
// Status: matching
// Draw phases (the argument) of the stage file: 0 and 1 and 8 call one
// method each, 7 stores the float ListSorted returns in m_fZ, 17 and 18
// call DrawOwnMatrix only when the mission leaves eMISSIONEFFECT_STAGESHADOWS on.
// Other values do nothing.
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

// Slot 15, folded with slots 6 and 12 into 0x000B3DE0.
inline void CStage::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x00074D40
// Status: matching
// CStage::`scalar_deleting_destructor', generated here with the vtable
// by the constructor 0x00074BD0.
