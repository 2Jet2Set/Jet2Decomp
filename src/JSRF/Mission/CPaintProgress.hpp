/* JSRF Decompilation: JSRF/Mission/CPaintProgress.hpp
Types of the object at 0x00040540: two Progress classes that draw a model with the vertex and pixel
shader contexts of CMusashi, CPaintProgress and CLayeredProgress. Both are created
by the file manager (ReadEnemyModels, FileManager::ParsePlayerDat,
parseEventDatModels).

Their destructors are implicit: the scalar
deleting destructor 0x0003E210 is shared by both and lies in another object.
*/

#ifndef CPAINTPROGRESS_HPP
#define CPAINTPROGRESS_HPP

#include "RacePathManager.hpp" // Progress, g_lighting, g_texIndexPerStage and friends
#include <xtl.h>

extern UINT g_objectCount;
extern DWORD g_textureOps[4];

// A Progress with two sets of five values for the vertex shader (vtable
// 0x001CA5A8, 0xA0 bytes)
struct CPaintProgress : Progress {
	float paintAmount[5];     // constant 0 of the vertex shader, per pass
	float paintOffset[5];     // constant 2 of the vertex shader, per pass
	DWORD stage2Key;     // texture key of stage 2

	CPaintProgress();

	virtual void Create(CMGameGL * gl, CDrawFactory * source, ProgressNode * nodes);
	virtual void Draw(Motion * anim, float frame);
	virtual void DrawAt(Progress * other);

	void CreateMesh(CMGameGL * gl, ProgressNode * node, ProgressMesh * mesh);
	void DrawPartsWithMatrices(ProgressMatrix * matrices);
	void DrawPartsByMaterial(ProgressMatrix * matrices);
};

// A Progress with a second texture and two constants (vtable 0x001CA5CC, 0x8C
// bytes)
struct CLayeredProgress : Progress {
	float stage2Alpha;      // w of pixel constant 0
	float stage3Alpha;      // w of pixel constant 1
	float stage2V;
	float stage3V;
	DWORD stage23Key;    // texture key of stage 2 and 3
	DWORD useStage3;        // 1 uses stage 3

	CLayeredProgress();

	virtual void Create(CMGameGL * gl, CDrawFactory * source, ProgressNode * nodes);
	virtual void Draw(Motion * anim, float frame);
	virtual void DrawAt(Progress * other);

	void DrawPartsWithMatrices(ProgressMatrix * matrices, Progress * other);
	void DrawPartsByMaterial(ProgressMatrix * matrices, Progress * other);
};

#endif
