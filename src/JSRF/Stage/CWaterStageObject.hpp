/* JSRF Decompilation: JSRF/Stage/CWaterStageObject.hpp
CWaterStageObject (vtable 0x001CDB20): a sheet of water that bobs under a moving bump map and may have a
collision object. While a player touches one of its boxes, up to six, it shows a reflection, which its camera,
CReflectionCamera, draws into a texture.
*/

#ifndef CWATERSTAGEOBJECT_HPP
#define CWATERSTAGEOBJECT_HPP

#include "CMotionStageObjects.hpp" // ObjectCollisionNode, ObjectCollisionEntry, StageObjectPlacement
#include "../Actor/TrackCarGroup.hpp" // ColliderBox
#include "../Player/CPlayer.hpp" // ColliderSphereQuery, ColliderResult
#include "../Core/CBatchBuffer.hpp" // g_texIndexPerStage, g_lighting
#include "../Player/PlayerHelpers.hpp" // Sin
#include "../../MUSASHI/MMatrix.hpp"

extern BOOL g_alphaBlendEnabled;
extern int g_texIndex;

#include "../../MUSASHI/CVertexShader.hpp"
#include "../../MUSASHI/CPixelShader.hpp"
#include "../../MUSASHI/CVertexBuffer.hpp"

// The record of the stage object file that the placement selects
struct WaterRecord {
	DWORD unused_0x00;
	int   modelKey;       // 0x04
	int   collisionKey;   // 0x08, -1 for none
	UINT  kind;           // 0x0C, not 0: with a reflection; 1: with boxes too
	int   boxCount;       // 0x10
	int   boxKey;         // 0x14
	float tuning[5];    // bumpScaleX to reflectionHeight of the object
	DWORD unused_0x2C;
	DWORD unused_0x30;
};


// The camera of the reflection (vtable 0x001CDB60): takes the reflection's place from its parent and draws
// the scene from under the surface into its texture.
struct CReflectionCamera : CDrawBase {
	inline CReflectionCamera(CActBase * lpParent, eACTID ActID, eACTFLAG Flags);
	virtual ~CReflectionCamera();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
};

struct CWaterStageObject : CActBase {
	StageObjectPlacement    placement;     // 0x44
	CModel *      model;           // 0x6C
	UINT *                   modelTextureKeys;      // the model's
	UINT                     stage1Key;      // modelTextureKeys[1]
	UINT                     stage0Key;      // modelTextureKeys[2]
	float                    textureTransform[5];
	float                    phase;      // 0 to 1
	CBufferEntryList *     entryList;      // the model's
	ModelMesh *       mesh;         // the model's
	StageObjectPlacement *  placementPtr;      // &placement
	void *                   recordTable;      // entry 0xF
	int                      regionHandle;
	D3DVECTOR                position;      // 0xA8
	int                      angles[3];     // 0xB4
	float                    scale[3];      // 0xC0
	float                    bumpScaleX;
	float                    bumpScaleY;
	float                    phaseStep;      // a frame
	float                    bobAmplitude;      // how far the object bobs
	float                    reflectionHeight;
	DWORD                    textureKeys[3];
	int                      playerCount;
	D3DVECTOR                playerPositions[4]; // 0xF0
	float                    playerDistances[4]; // 0x120
	float                    matrix[16];    // 0x130
	CBufferEntryList *           reflectionEntries;
	BufferEntry *        reflectionEntry;
	CollisionTreeNode *                   collisionTree;
	ObjectCollisionNode *  collisionObject;
	ObjectCollisionEntry collisionEntry;
	ColliderBoxPart *        boxPart;
	ColliderBoxQuery         boxQueries[6]; // 0x18C
	ColliderBox          boxes[6];      // 0x264
	int                      boxCount;     // of boxes in use
	int                      boxTouched;     // by a player
	UINT                     playersFound;     // players found
	D3DVECTOR                reflectionPosition;
	UINT                     reflectionTexture; // from CreateRenderTargetKey
	int                      hasReflection; // the record's kind
	D3DVECTOR                cameraAt;

	CWaterStageObject(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, StageObjectPlacement * placement);
	virtual ~CWaterStageObject();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned phase);
	virtual void DrawListFreezeCam(unsigned phase);
};

#endif
