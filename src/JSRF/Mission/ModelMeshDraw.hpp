/* JSRF Decompilation: JSRF/Mission/ModelMeshDraw.hpp
The functions that draw one mesh of a CModel, their table g_meshDrawFuncs, and IsMeshVisible, the test of a
mesh against the view.
*/

#ifndef MODELMESHDRAW_HPP
#define MODELMESHDRAW_HPP

#include "../Effect/CLensFlare.hpp"

// Frustum test of the bounding sphere of a mesh (CModel::flags, 0x08: test, 0x80: scale
// the radius)
BOOL IsMeshVisible(DWORD flags, ModelMesh * mesh);

// Mesh functions of g_meshDrawFuncs, called with the CModel and one mesh
void DrawMeshWithMaterials(CModel * model, ModelMesh * mesh);
void DrawMeshTextured(CModel * model, ModelMesh * mesh);
void DrawMeshByMaterial(CModel * model, ModelMesh * mesh);
void DrawMeshVisibleParts(CModel * model, ModelMesh * mesh);
void DrawMeshWithShader(CModel * model, ModelMesh * mesh);
void DrawMeshByMaterialWithShader(CModel * model, ModelMesh * mesh);

// By drawing kind; entry 2 does nothing
extern void (* g_meshDrawFuncs[7])(CModel * model, ModelMesh * mesh);

#endif
