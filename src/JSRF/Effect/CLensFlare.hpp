/* JSRF Decompilation: JSRF/Effect/CLensFlare.hpp
CLensFlare, the sun and its lens flare.
*/

#ifndef CLENSFLARE_HPP
#define CLENSFLARE_HPP

#include "../Event/Action.hpp"
#include <xtl.h>
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CSysColiManager.hpp"

#include "../../MUSASHI/CQuadBuffer.hpp"

// One of the spots of a lens flare, on the line from the sun through the middle of the screen
struct FlareElement {
	BOOL     unused_0x00;
	float    scale;        // 0x04, place on that line: 1 at the sun, 0 in the middle, below 0 beyond it
	D3DCOLOR colourCentre; // 0x08, with the sun in the middle of the view
	D3DCOLOR colourEdge;   // 0x0C, with the sun at the edge of the visible cone
	float    sizeCentre;   // 0x10, the same for the size
	float    sizeEdge;
	int      fadeStep;     // 0x18, 0 to 6 while it fades in; nothing draws by it
};

// The settings of a flare, one of g_flareSettings
struct FlareSettings {
	DWORD    unused_0x00;
	DWORD    unused_0x04;
	DWORD    unused_0x08;
	DWORD    unused_0x0C;
	float    size;     // 0x10
	D3DCOLOR colour;   // 0x14
	BOOL     drawElements; // 0x18
};

// Point vertex written by DrawPoint
struct FlareVertex {
	D3DVECTOR position;
	DWORD     angle;    // 0x0C, zero: no rotation (QuadDesc::angle)
	D3DCOLOR  colour;
	DWORD     block;    // 0x14
	float     scaleX;   // 0x18
	float     scaleY;   // 0x1C
};

// Vertex of the quads written by WriteQuad
struct FlareQuadVertex {
	D3DVECTOR position;
	D3DCOLOR  colour;
	float     u;
	float     v;
};

// One quad as two triangles
struct FlareQuad {
	FlareQuadVertex vertices[6];
};

#include "../../MUSASHI/CVertexBuffer.hpp"

// The sun and its lens flare (vtable 0x001CA788). Each frame the line from the camera to the sun is tested
// against the stage, and the flare fades in or out.
struct CModel;
struct CLensFlare : CActBase {
	enum {
		LAYER_SUN    = 1 <<  0, // while the sun is seen
		LAYER_BEHIND = 1 <<  1  // while something hides it
	};

	enum {
		STATE_OFF,      // the sun is not in the picture
		STATE_VISIBLE,
		STATE_HIDDEN,
		STATE_FADES_IN,
		STATE_FADES_OUT
	};

	// drawStyle
	enum {
		DRAW_POINTS,
		DRAW_QUADS,
		DRAW_MODEL
	};

	DWORD              unused_0x44;
	int                state;        // 0x48
	BOOL               fixedView;     // the sun stays at sunPosition from the camera and is always drawn
	D3DVECTOR          cameraPosition;
	FlareSettings  settings;     // 0x5C
	DWORD              stageId;      // 0x78, also the effect file id
	CQuadBuffer *     quadBuffer;
	BOOL               sunGiven;     // sunPosition was given to the constructor
	D3DVECTOR          sunPosition;  // 0x84
	D3DVECTOR          modelPosition;
	D3DVECTOR          sunViewPosition; // in view space
	float              projected[2];  // on the screen
	float              screenOffsetX;     // from the middle of the screen
	float              screenOffsetY;
	DWORD              unused_0xB8[3];
	float              viewCos;     // cosine of the angle between the view and the sun
	float              cosFadeStart;     // at 55 degrees the flare begins to fade
	float              cosFadeEnd;     // at 80 degrees it is gone
	char               drawStyle;     // always DRAW_POINTS
	DWORD              layers;
	DWORD              unused_0xD8;
	FlareElement * elements;     // 0xDC, three
	int                timer;        // 0xE0
	void *             layer1Texture;
	void *             layer2Texture;
	DWORD              unused_0xEC[3];
	D3DMATRIX          viewMatrix;
	FlareVertex *  vertices;     // 0x138, three
	CollisionQuery     queries[30];  // 0x13C
	int                queryCount;   // 0x934
	CVertexBuffer * billboardVertices; // NULL, like the next: nothing makes them
	struct FlareQuadVertex * billboardQuads;
	BOOL               filesPending; // 0x940
	CModel *   sunModel;      // NULL: nothing makes it

	CLensFlare(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD stageId,
	             int settingsIndex, D3DVECTOR * sunPosition, DWORD layers, BOOL fixedView);
	virtual ~CLensFlare();

	void UpdateFade();
	void Normalize(D3DVECTOR * v);
	void QueueSunQueries();
	BOOL IsOccluded();
	void ComputeFlareColours(D3DCOLOR * out1, D3DCOLOR * out2);
	void DrawPoint(int index, D3DVECTOR * position, D3DCOLOR colour, float size, DWORD angle);
	void WriteQuad(int index, D3DVECTOR * position, D3DCOLOR colour, float size, D3DVECTOR * axes);
	void DrawPointSprites();
	void DrawBillboardQuads();
	void DrawSunModel();
	void DrawElements();
	void UpdateSunPosition();
	int  UpdateVisibility();

	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned);
	virtual void Exec0Event();
	virtual void Exec1Event();
	virtual void DrawListEvent(unsigned);
	virtual void Exec1FreezeCam();
	virtual void DrawListFreezeCam(unsigned);
	virtual void Exec1UncoveredPause();
	virtual void DrawListUncoveredPause(unsigned);
};

#include "../Event/CSunFlareSpawner.hpp"


#include "../../MUSASHI/CBufferEntryList.hpp"

// A part of a mesh of a CModel
struct ModelMeshPart {
	DWORD  triangles;   // 0x00, primitives drawn from the part
	DWORD  firstIndex;   // 0x04, first index of the part
	DWORD  unused_0x08;
	DWORD  partTextureIndex;   // 0x0C, entry of the partTextures list (GetPartTexture)
	int    texture;  // 0x10, -1 for none
	DWORD  unused_0x14;
	DWORD  unused_0x18;
	Sphere * partSphere;   // 0x1C, or NULL
};

// Where a node of a model stands: only the position is read
struct NodePlacement {
	D3DVECTOR position;
	DWORD     unused_0x0C[13];
};

// A mesh of a CModel, built from a ModelNode
struct ModelMesh {
	BufferEntry *      entry; // NULL: the mesh is not drawn; in the list of a skin a MeshEntry
	BufferEntry *      outlineEntry;  // the outline (MakeOutlineEntry)
	DWORD                  matrix;   // 0x08, index in CModel::matrices
	ModelMeshPart * parts;       // 0x0C
	UINT                   partCount; // 0x10
	NodePlacement   placement;     // the node's
	Sphere                 sphere; // the node's bounding sphere
	ModelMesh *     child;       // 0x64, the first child
	ModelMesh *     sibling;     // 0x68, the next one beside it
};

#include "../../MUSASHI/MeshDescription.hpp"

// A node of the model file that a CModel is made from; the nodes are an array and form a tree
struct ModelNode {
	MeshDescription *    model;        // 0x00
	PackedMaterial *       textures;     // 0x04
	DWORD                  unused_0x08;
	DWORD                  partTextureIndex;
	Sphere                 sphere;
	NodePlacement   placement;
	ModelNode *     child;        // the first child
	ModelNode *     sibling;        // the next one beside it
	DWORD                  unused_0x68;
	UINT                   textureCount; // 0x6C
	ModelMeshPart * parts;           // 0x70
	UINT                   partCount;    // 0x74
	DWORD                  unused_0x78[2];
};

// While a CModel is made: a texture of the model and the key that CreateMaterial gave it, in g_scratchPad
struct ModelTextureKey {
	PackedMaterial * texture;
	DWORD  key;
};


#include "../../MUSASHI/CVertexShader.hpp"
#include "../../MUSASHI/CPixelShader.hpp"
#include "../Mission/CModel.hpp"

// The tables of the flare, which LightStack holds
extern FlareElement g_flareElements[10];
extern FlareSettings g_flareSettings[2];
extern D3DVECTOR g_sunPositions[5];
extern float g_lensFlareQuad[4][5];
extern D3DVECTOR g_squareCorners[4];

#endif
