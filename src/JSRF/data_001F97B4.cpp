/* JSRF Decompilation: JSRF/data_001F97B4.cpp
Data only: the draw function tables of CModel and the vertex shader constants behind them. In the original they
start right behind CXboxSaveManager's global, which the compiler puts last in the .data of its object, so they are
the .data of the object that follows it; the code that reads them is in CModel.
*/
// Layout: stand-in (data in a file named by its address; which object defines it is not known)

#include "Effect/CLensFlare.hpp"

// Address: 0x001F97B4
// Draw functions of CModel slot 5 by +0x10
void (CModel::* g_modelDrawFuncs[7])(Motion * anim, float frame) = {
	&CModel::DrawPlain,
	&CModel::DrawToon,
	&CModel::DrawByMaterial,
	&CModel::DrawWholeMesh,
	&CModel::DrawWholeMesh,
	&CModel::DrawWholeMeshByMaterial,
	&CModel::DrawVisibleParts,
};

// Address: 0x001F97D0
// Draw functions of CModel slot 6 by +0x10
void (CModel::* g_modelDrawAtFuncs[6])(CModel * other) = {
	&CModel::DrawPlainAt,
	&CModel::DrawToonAt,
	&CModel::DrawByMaterialAt,
	&CModel::DrawWholeMeshAt,
	&CModel::DrawWholeMeshAt,
	&CModel::DrawWholeMeshByMaterialAt,
};

// Vertex shader constants: (1024, 1, 0, 0.5)
// Address: 0x001F97E8
float g_outlineConstants[4] = { 1024.0f, 1.0f, 0.0f, 0.5f };

// Address: 0x001F97F8
// Vertex shader constants: (1024, 1, 0, 0.5), as g_outlineConstants
float g_colourShaderConstants[4] = { 1024.0f, 1.0f, 0.0f, 0.5f };
