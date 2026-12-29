/* JSRF Decompilation: JSRF/Mission/CPaintModel.hpp
Types of the object at 0x00040540: two CModel classes that draw a model with the vertex and pixel
shader contexts of CMusashi, CPaintModel and CLayeredModel. Both are created
by the file manager (ParseEnemyDat, FileManager::ParsePlayerDat,
parseEventDatModels).

Their destructors are implicit: the scalar
deleting destructor 0x0003E210 is shared by both and lies in another object.
*/

#ifndef CPAINTMODEL_HPP
#define CPAINTMODEL_HPP

#include "RacePathManager.hpp" // CModel, g_lighting, g_texIndexPerStage and friends
#include <xtl.h>

extern UINT g_objectCount;
extern DWORD g_textureOps[4];

// A CModel with two sets of five values for the vertex shader (vtable
// 0x001CA5A8, 0xA0 bytes)
struct CPaintModel : CModel {
	float paintAmount[5];     // constant 0 of the vertex shader, per pass
	float paintOffset[5];     // constant 2 of the vertex shader, per pass
	DWORD stage2Key;     // texture key of stage 2

	CPaintModel();

	virtual void Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes);
	virtual void Draw(Motion * anim, float frame);
	virtual void DrawAt(CModel * other);

	void CreateMesh(CMGameGL * gl, ModelNode * node, ModelMesh * mesh);
	void DrawParts(ModelMatrix * matrices);
	void DrawPartsByMaterial(ModelMatrix * matrices);
};

// A CModel with a second texture and two constants (vtable 0x001CA5CC, 0x8C
// bytes)
struct CLayeredModel : CModel {
	float layerAlpha[2];    // of the textures of stage 2 and 3: w of pixel constants 0 and 1
	float layerV[2];        // their v offsets
	DWORD stage23Key;    // texture key of stage 2 and 3
	DWORD useStage3;        // 1 uses stage 3

	CLayeredModel();

	virtual void Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes);
	virtual void Draw(Motion * anim, float frame);
	virtual void DrawAt(CModel * other);

	void DrawParts(ModelMatrix * matrices, CModel * other);
	void DrawPartsByMaterial(ModelMatrix * matrices, CModel * other);
};

#endif
