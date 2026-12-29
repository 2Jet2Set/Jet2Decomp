/* JSRF Decompilation: JSRF/Mission/CGizaModel.hpp
Classes of the object at 0x0003D790: CGizaModel, a CModel with a lit, camera-faded look (the big
graffiti models the Misc file loader makes), and CLightingAction, the
lighting action of the mission manager (id 0x00E7), which sets the light
direction and the MUSASHI light vectors.
*/

#ifndef CGIZAMODEL_HPP
#define CGIZAMODEL_HPP

#include "RacePathManager.hpp" // CModel, GraphicsSettings
#include <xtl.h>

// A CModel with a larger body (vtable 0x001CA490, 0xA0 bytes); the Misc
// loader makes one. It draws with the vertex shader contexts of the rows at
// CMusashi 0x378, scaled by the distance from the camera and a flicker.
struct CGizaModel : CModel {
	float baseAlpha;         // 0.94
	float fogFade;         // 0.6
	float scale;      // 0x7C, 20.0, multiplied by the flicker
	float meshScale;         // 1.0
	D3DVECTOR direction; // 0x84, (0, 0, -1), vertex shader constant 5
	DWORD unused_0x90;   // not set by the constructor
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
