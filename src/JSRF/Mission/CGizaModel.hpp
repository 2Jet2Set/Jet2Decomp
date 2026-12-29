/* JSRF Decompilation: JSRF/Mission/CGizaModel.hpp
CGizaModel, a CModel with a lit look that fades with the camera's distance: the big graffiti models that the
loader of the Misc file makes.
*/

#ifndef CGIZAMODEL_HPP
#define CGIZAMODEL_HPP

#include "RacePathManager.hpp" // CModel, GraphicsSettings
#include <xtl.h>

// Draws with the shaders of CMusashi::gizaShaders, scaled by the distance from the camera and a
// flicker (vtable 0x001CA490)
struct CGizaModel : CModel {
	float baseAlpha;         // 0.94
	float fogFade;         // 0.6
	float scale;      // 0x7C, 20.0, multiplied by the flicker
	float meshScale;         // 1.0
	D3DVECTOR direction; // 0x84, (0, 0, -1), vertex shader constant 5
	DWORD unused_0x90;
	float meshBlend;         // 1.0
	float flicker;    // 0x98, from g_fRng every third draw
	UINT  frame;      // 0x9C, draws since the flicker changed

	CGizaModel();

	virtual void Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes);
	virtual void DrawAt(CModel * other);

	void DrawPartsByMaterial(CModel * other);
	void MakeWholeBuffer(ModelNode * node, ModelMesh * mesh);
};

#include "../Effect/CLightingAction.hpp"

#endif
