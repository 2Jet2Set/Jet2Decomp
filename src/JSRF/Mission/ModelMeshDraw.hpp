/* JSRF Decompilation: JSRF/Mission/ModelMeshDraw.hpp
Mesh drawing functions of CModel (CLensFlare.hpp), the table
g_meshDrawFuncs that CModel::DrawMeshes and DrawMeshesAt call through, and
the visibility test they share (see ModelMeshDraw.cpp).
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
