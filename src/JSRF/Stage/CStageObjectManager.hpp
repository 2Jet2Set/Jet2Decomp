/* JSRF Decompilation: JSRF/Stage/CStageObjectManager.hpp
CStageSpawnGroup (vtable 0x001CDA20), the action that makes the stage objects of a list of spawn records, and
the functions that make them.
*/

#ifndef CSTAGEOBJECTMANAGER_HPP
#define CSTAGEOBJECTMANAGER_HPP

#include "CSysTagManager.hpp" // CStageObjectManager
#include "../Actor/TrackCarGroup.hpp" // CCarGroup
#include "StageObjectHelpers.hpp" // SpawnStageObject
#include "CTumblingStageObjects.hpp" // StageObjectSpawn, MakeStageObjects, g_stageObjectRng
#include "../Actor/CStageCarObject.hpp" // CStageCarObject
#include "CStageHitEffect.hpp" // CStageHitEffect
#include "CWaterStageObject.hpp" // CWaterStageObject
#include "../Actor/CKnockableObject.hpp" // CKnockableObject
#include "../../MUSASHI/MMatrix.hpp"

// empty in this build
void StageObjectManagerCreated(CStageObjectManager * manager);
void MakeUnusedObject(UINT id, D3DVECTOR * position);

// The effects and sounds that a spawn record can ask for
int __cdecl MakeEffect(int kind, D3DVECTOR * position, int * angles);
void AddSoundSource(int entry, D3DVECTOR * place, float nearDistance, float farDistance);
void __cdecl QueueStageSound(UINT sound, D3DVECTOR * position);

struct CStageSpawnGroup : CActBase {
	eACTID children[eSTAGEOBJECT_NUM];   // 0x44, the action made for each kind that MakeStageObjects makes

	CStageSpawnGroup(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectSpawn * spawns, UINT count);
	~CStageSpawnGroup();

	void MakeObjectsOfKind(UINT kind, StageObjectPlacement * placements, UINT count);
};

#endif
