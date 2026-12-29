/* JSRF Decompilation: JSRF/Mission/CModel.hpp
CModel (vtable 0x001CAA8C), a model and how it is drawn.
*/
#ifndef CMODEL_HPP
#define CMODEL_HPP

#include <xtl.h>
#include "../../MUSASHI/MMatrix.hpp"
#include "../../MUSASHI/CMGameGL.hpp"
#include "../../MUSASHI/CDrawFactory.hpp"

struct Motion;
struct CBufferEntryList;
struct CShadowVolumeList;
struct BufferEntry;
struct CDrawFactory;
struct ModelMesh;
struct ModelMatrix;
struct ModelNode;
struct CVertexShader;

// How visible a model is (GetModelVisibility)
enum eMODELVISIBILITY {
	eMODELVISIBILITY_FULL,
	eMODELVISIBILITY_FADES, // with the distance
	eMODELVISIBILITY_FAR,   // too far to be drawn
	eMODELVISIBILITY_HIDDEN // out of view
};

// How a model is drawn (CModel::drawMode), the indices of g_modelDrawFuncs and g_modelDrawAtFuncs
enum eMODELDRAW {
	eMODELDRAW_PLAIN,
	eMODELDRAW_TOON,            // the second texture by the light
	eMODELDRAW_BYMATERIAL,
	eMODELDRAW_WHOLE,           // the mesh of the whole model, by a vertex shader
	eMODELDRAW_WHOLETOON,
	eMODELDRAW_WHOLEBYMATERIAL,
	eMODELDRAW_VISIBLEPARTS
};

// CModel::flags
enum eMODELFLAG {
	eMODELFLAG_LIT          = 1 <<  0,
	eMODELFLAG_SKINNED      = 1 <<  1, // the vertices hold the indices of the matrices that move them
	eMODELFLAG_WHOLEONLY    = 1 <<  2, // no meshes of its nodes and no matrices
	eMODELFLAG_CULLED       = 1 <<  3, // out of view it is not drawn
	eMODELFLAG_OUTLINED     = 1 <<  4,
	eMODELFLAG_QUADS        = 1 <<  5,
	eMODELFLAG_PLAINSHADERS = 1 <<  6, // draw it, not the device alone
	eMODELFLAG_SCALED       = 1 <<  7, // by the matrix: so is the sphere of the test
	eMODELFLAG_SHARED       = 1 <<  8, // the entries belong to somebody else
	eMODELFLAG_GIZA         = 1 <<  9, // CGizaModel
	eMODELFLAG_LAYERED      = 1 << 10, // CLayeredModel
	eMODELFLAG_PAINT        = 1 << 11, // CPaintModel
	eMODELFLAG_SHADOW       = 1 << 12  // CShadowModel
};

// Sets a flag of a model, or takes it away
#define SET_MODEL_FLAG(model, flag, on) \
	{ \
		(model)->flags &= ~(flag); \
		(model)->flags |= (on) ? (flag) : 0; \
	}

// The bones of a person, the same for the players and all enemies with arms and legs (LoadMeshMatrix)
enum eBONE {
	eBONE_ROOT,
	eBONE_HIPS,
	eBONE_RIGHTTHIGH,
	eBONE_RIGHTSHIN,
	eBONE_RIGHTFOOT,
	eBONE_LEFTTHIGH,
	eBONE_LEFTSHIN,
	eBONE_LEFTFOOT,
	eBONE_WAIST,
	eBONE_CHEST,
	eBONE_NECK,
	eBONE_HEAD,
	eBONE_RIGHTSHOULDER,
	eBONE_RIGHTUPPERARM,
	eBONE_RIGHTFOREARM,
	eBONE_RIGHTHAND,
	eBONE_LEFTSHOULDER,
	eBONE_LEFTUPPERARM,
	eBONE_LEFTFOREARM,
	eBONE_LEFTHAND
};

struct CModel {
	union {
		CBufferEntryList * entryList;      // 0x04, the device's entries of the meshes
		CShadowVolumeList *        meshList; // the same for a model that casts shadow volumes
	};
	ModelMesh *   meshes;              // 0x08, by node
	ModelMesh *   wholeMesh;           // 0x0C, for the drawing kinds 1 and 2
	int                  drawMode;         // 0x10, eMODELDRAW
	DWORD                drawKind;         // 0x14, 0 to 3, from the last node
	DWORD                shaderIndex;      // 0x18, the row in the tables of the shaders and vertex formats
	UINT                 matrixCount;      // 0x1C, of the meshes too
	ModelMatrix * matrices;            // 0x20, by mesh
	DWORD                flags;            // 0x24, eMODELFLAG
	float                outlineRed;       // 0x28
	float                outlineGreen;     // 0x2C
	float                outlineBlue;      // 0x30
	float                outlineAlpha;     // 0x34
	float                outlineWidth;     // 0x38
	float                outlineDepth;     // 0x3C, is added to the depth of the outline
	DWORD                stage1Operation;  // 0x40, D3DTOP_*
	DWORD                stage1Key;        // 0x44, of the texture
	D3DVECTOR4           stage1Transform;  // 0x48, u scale, u offset, v scale, v offset
	float                alphaOverride;    // 0x58, is used from 0 up
	float                stage1VOffset;     // 0x5C, added to the v offset of stage1Transform
	UINT *               partTextures;     // 0x60, their number, then their keys
	void (CModel::*    drawEntry)(BufferEntry * entry);                           // 0x64
	void (CModel::*    drawEntryRange)(BufferEntry * entry, DWORD count, DWORD firstIndex);   // 0x68
	DWORD *              textureKeys;      // 0x6C
	UINT                 textureKeyCount;  // 0x70

	CModel();
	virtual ~CModel();

	virtual void Create(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes);
	virtual void CreateWithOutline(CMGameGL * gl, CDrawFactory * source, ModelNode * nodes);
	virtual void CreateShared(CMGameGL * gl, CBufferEntryList * device, ModelNode * nodes);
	virtual void CreateSharedWithOutline(CMGameGL * gl, CBufferEntryList * device, ModelNode * nodes);
	virtual void Draw(Motion * anim, float frame);
	virtual void DrawAt(CModel * other);
	virtual int  Free();
	virtual void FreeMesh(ModelMesh * mesh);

	void CollectTextures(ModelNode * nodes, UINT count);
	void CopyParts(ModelNode * node, ModelMesh * mesh);
	void CreateMeshBuffer(CMGameGL * gl, ModelNode * node, ModelMesh * mesh, DWORD flags);
	void CreateMeshAndOutline(CMGameGL * gl, ModelNode * node, ModelMesh * mesh, DWORD flags);
	int  GetPartTexture(UINT index);
	void DrawEntry(BufferEntry * entry);
	void DrawEntryPrimitives(BufferEntry * entry, DWORD triangles, DWORD firstIndex);
	void DrawEntryQuads(BufferEntry * entry);
	void DrawEntryQuadList(BufferEntry * entry, DWORD count, DWORD firstIndex);
	void SetOutlineWidth(CModel * other);
	void Animate(Motion * anim, float frame);
	void DrawOutlines(ModelMesh * meshes, ModelMesh * wholeMesh);
	void DrawOutlineScaled(CModel * other, CVertexShader * context);
	void DrawOutline();
	void DrawMeshes(ModelMesh * mesh, int function);
	void DrawMeshesAt(ModelMatrix * matrices, int function);
	void DrawOutlinesAt(ModelMatrix * matrices);
	void BuildTree(ModelNode * node, ModelMesh * * cursor, int * index);
	void ReadDrawKind(ModelNode * nodes, UINT count);
	void UnlinkLastSibling(ModelNode * node);
	void CountNodes(ModelNode * node, UINT * nodeCount, UINT * modelCount);
	BOOL IsVisible();
	void SetPartColour(D3DCOLOR colour);
	void SetShaderConstants();
	void LoadMeshMatrix(UINT index);
	void DrawPlain(Motion * anim, float frame);
	void DrawToon(Motion * anim, float frame);
	void DrawByMaterial(Motion * anim, float frame);
	void DrawWholeMesh(Motion * anim, float frame);
	void DrawWholeMeshByMaterial(Motion * anim, float frame);
	void DrawVisibleParts(Motion * anim, float frame);
	void DrawPlainAt(CModel * other);
	void DrawToonAt(CModel * other);
	void DrawByMaterialAt(CModel * other);
	void DrawWholeMeshAt(CModel * other);
	void DrawWholeMeshByMaterialAt(CModel * other);
};

#endif
