/* JSRF Decompilation: JSRF/Mission/CPaintModel.hpp
CPaintModel and CLayeredModel, two kinds of CModel that draw through the vertex and pixel shaders of CMusashi.
The loaders of the enemy, player and event files make them.
*/

#ifndef CPAINTMODEL_HPP
#define CPAINTMODEL_HPP

#include "RacePathManager.hpp" // CModel, g_lighting, g_texIndexPerStage and friends
#include <xtl.h>

extern UINT g_objectCount;
extern DWORD g_textureOps[4];

// A model that changes its look by the pass of each vertex (vtable 0x001CA5A8)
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

// A model with one or two more textures over its own (vtable 0x001CA5CC)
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
