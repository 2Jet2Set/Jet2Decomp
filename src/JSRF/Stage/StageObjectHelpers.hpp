/* JSRF Decompilation: JSRF/Stage/StageObjectHelpers.hpp
Declarations for the object at 0x000B99D0 (see StageObjectHelpers.cpp): helpers the
stage object actions share (angle arithmetic, the contact test of a thrown
object, the cull and fade tests of a model, walks over a model's mesh tree) and
the factory SpawnStageObject for the stage objects of kinds 6 to 0x17.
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

// The mesh at a position of the tree of meshes: `index` counts down as the walk visits meshes
ModelMesh * NthMesh(ModelMesh * mesh, int * index);

// Draws the textures of a mesh and its children, the siblings after them
void SetMeshPartColour(ModelMesh * mesh, DWORD materialData);

// Makes the action for one spawn record of the stage file by its kind (6 to
// 0x17), as a child of `parent`; stageID is handed to the constructor of kind 10;
// reserved1 and reserved2 are not used
eACTID SpawnStageObject(CActBase * parent, StageObjectSpawn * spawn, int stageID, int reserved1, int reserved2);

// Called for kind 0xF with the action made for it (cdecl)
int __cdecl MakeEffectOn(eACTID id, int kind, D3DVECTOR * position, int * angles);

#include "../Files/EffectAndStageObjFiles.hpp" // StageObjFile
// Sets up the model `index` of a stage object file by the settings of its kind (cdecl)
void SetupStageObjectModel(StageObjFile * file, UINT index, ModelNode * nodes);

// Returns a handle for the argument (cdecl)
int TextureKeyForKind(int kind);

#endif
