/* JSRF Decompilation: JSRF/Mission/ModelMeshDraw.hpp
The functions that draw one mesh of a CModel, their table g_meshDrawFuncs, and IsMeshVisible, the test of a
mesh against the view.
*/

#ifndef MODELMESHDRAW_HPP
#define MODELMESHDRAW_HPP

#include "../Effect/CLensFlare.hpp"

// Whether the sphere around a mesh is in view, by CModel::flags: eMODELFLAG_CULLED asks for the test,
// eMODELFLAG_SCALED scales the radius
BOOL IsMeshVisible(DWORD flags, ModelMesh * mesh);

void DrawMeshWithMaterials(CModel * model, ModelMesh * mesh);
void DrawMeshTextured(CModel * model, ModelMesh * mesh);
void DrawMeshByMaterial(CModel * model, ModelMesh * mesh);
void DrawMeshVisibleParts(CModel * model, ModelMesh * mesh);
void DrawMeshWithShader(CModel * model, ModelMesh * mesh);
void DrawMeshByMaterialWithShader(CModel * model, ModelMesh * mesh);

// The indices of g_meshDrawFuncs (DrawMeshes, DrawMeshesAt and DrawAnimated)
enum eMESHDRAW {
	eMESHDRAW_TEXTURED,
	eMESHDRAW_WITHMATERIALS,
	eMESHDRAW_NONE,
	eMESHDRAW_BYMATERIAL,
	eMESHDRAW_VISIBLEPARTS,
	eMESHDRAW_WITHSHADER,
	eMESHDRAW_BYMATERIALWITHSHADER
};

extern void (* g_meshDrawFuncs[7])(CModel * model, ModelMesh * mesh);

// By the blend of a material
extern const DWORD g_materialTextureOps[];      // the operation of texture stage 1
extern const DWORD g_materialBlendFactors[][2];
extern const DWORD g_materialAnimPeriods[];     // how long a picture of an animated texture stays


#endif
