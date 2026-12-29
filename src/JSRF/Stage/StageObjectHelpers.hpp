/* JSRF Decompilation: JSRF/Stage/StageObjectHelpers.hpp
What the stage objects share, and the functions that make them.
*/

#ifndef STAGEOBJECTHELPERS_HPP
#define STAGEOBJECTHELPERS_HPP

#include "CMotionStageObject.hpp" // CharacterHitFromContacts, CharacterHitInfo, ColliderResult
#include "../Actor/TrackCarGroup.hpp" // GetModelVisibility (CModel), CModel, ModelMesh
#include "CShatteringStageObjects.hpp" // AddTurn, DepthFade, PickContact, PlayObjectSound
#include "CMotionStageObjects.hpp" // IsSortedModel, CMotionStageObjects
#include "CStageObjectSet.hpp" // CStageObjectSet
#include "CTumblingStageObjects.hpp" // StageObjectSpawn
#include "../Actor/CBouncingStageObjects.hpp" // CBouncingStageObjects, the class made for kind 7
#include "../../MUSASHI/MMatrix.hpp"

ModelMesh * NthMesh(ModelMesh * mesh, int * index);

// Sets the diffuse colour of all parts of the tree
void SetMeshPartColour(ModelMesh * mesh, DWORD materialData);

// Makes the action of one spawn record by its kind, 6 to 0x17; stageID is for the kind 10 only
eACTID SpawnStageObject(CActBase * parent, StageObjectSpawn * spawn, int stageID, int reserved1, int reserved2);

int __cdecl MakeEffectOn(eACTID id, int kind, D3DVECTOR * position, int * angles);

#include "../Files/EffectAndStageObjFiles.hpp" // StageObjFile
// How a model of a stage object file is made and drawn; the names are those of eMODELFLAG and eMODELDRAW
enum eSTAGEOBJMODEL {
	eSTAGEOBJMODEL_TEXTURE7     = 1 <<  4, // of the file, for the second texture
	eSTAGEOBJMODEL_TEXTURE6     = 1 <<  5,
	eSTAGEOBJMODEL_TEXTURE5     = 1 <<  6,
	eSTAGEOBJMODEL_TEXTURE4     = 1 <<  7,
	eSTAGEOBJMODEL_STAGELIGHT   = 1 << 11, // eTEXTUREKIND_STAGE
	eSTAGEOBJMODEL_OUTLINED     = 1 << 25,
	eSTAGEOBJMODEL_OWNTRANSFORM = 1 << 26, // of the second texture; without a texture above it is eTEXTUREKIND_CHARACTER
	eSTAGEOBJMODEL_NOSHADERS    = 1 << 27, // the device alone draws it
	eSTAGEOBJMODEL_BYMATERIAL   = 1 << 28,
	eSTAGEOBJMODEL_TOON         = 1 << 29,
	eSTAGEOBJMODEL_SKINNED      = 1 << 31
};

void SetupStageObjectModel(StageObjFile * file, UINT index, ModelNode * nodes);

// The key of a shared texture, by eTEXTUREKIND
int TextureKeyForKind(int kind);

#endif
