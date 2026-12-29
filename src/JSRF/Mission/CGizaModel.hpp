/* JSRF Decompilation: JSRF/Mission/CGizaModel.hpp
CGizaModel, a CModel with a lit look that fades with the camera's distance: the big graffiti models that the
loader of the Misc file makes.
*/

#ifndef CGIZAMODEL_HPP
#define CGIZAMODEL_HPP

#include "RacePathManager.hpp" // CModel, GraphicsSettings
#include <xtl.h>

// vtable 0x001CA490. Draws with CMusashi::gizaShaders, scaled by the distance from the camera and a flicker
struct CGizaModel : CModel {
	float baseAlpha;         // 0.94
	float fogFade;         // 0.6
	float scale;      // 0x7C, 20, times the flicker
	float meshScale;
	D3DVECTOR direction; // 0x84, constant 5 of the vertex shader
	DWORD unused_0x90;
	float meshBlend;
	float flicker;    // 0x98, 0 to 1, new at every third draw
	UINT  frame;      // 0x9C, the draws since then

	CGizaModel();

	virtual void Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes);
	virtual void DrawAt(CModel * other);

	void DrawPartsByMaterial(CModel * other);
	void MakeWholeBuffer(ModelNode * node, ModelMesh * mesh);
};

#include "../Effect/CLightingAction.hpp"

#endif
