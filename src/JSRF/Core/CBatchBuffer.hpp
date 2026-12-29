/* JSRF Decompilation: JSRF/Core/CBatchBuffer.hpp
The buffers of all the meshes that draw tags (the files mssnNNNN.dat), and the record of one mesh's part in
them.
*/

#ifndef CBATCHBUFFER_HPP
#define CBATCHBUFFER_HPP

#include "../Event/Action.hpp"
#include <xtl.h>
#include "../../MUSASHI/CDrawFactory.hpp"
#include "../../MUSASHI/CMGameGL.hpp"

#include "../../MUSASHI/CBufferEntryList.hpp"

#include "../../MUSASHI/CVertexShader.hpp"
#include "../../MUSASHI/CPixelShader.hpp"

// What the device is set to; a call that would change nothing is left out
extern BOOL g_alphaBlendEnabled;
extern BOOL g_lighting;
extern BOOL g_fogEnable;
extern DWORD g_specularEnable;
extern DWORD g_textureOps[4];       // by texture stage
extern int g_texIndexPerStage[4];   // by texture stage
extern int g_texIndex;              // the render target, -1 for the default one

// Each sets one of them if it differs. The value stands there three times: a call given for it is made up to three times.
#define SET_TEXTURE(stage, index) \
	if (g_texIndexPerStage[stage] != (index)) { \
		g_texIndexPerStage[stage] = (index); \
		g_pMGameGLInterface->setTextureByIndex(stage, index); \
	}
#define SET_TEXTURE_OP(stage, op) \
	if (g_textureOps[stage] != (op)) { \
		g_textureOps[stage] = (op); \
		g_pMGameGLInterface->setTextureOps(stage, op); \
	}
#define SET_ALPHA_BLEND(enable) \
	if (g_alphaBlendEnabled != (enable)) { \
		g_alphaBlendEnabled = (enable); \
		g_pMGameGLInterface->setAlphaBlendEnabled(enable); \
	}
#define SET_LIGHTING(enable) \
	if (g_lighting != (enable)) { \
		g_lighting = (enable); \
		g_pMGameGLInterface->setLighting(enable); \
	}
#define SET_SPECULAR(enable) \
	if (g_specularEnable != (enable)) { \
		g_specularEnable = (enable); \
		g_pMGameGLInterface->setSpecularEnable(enable); \
	}
#define SET_FOG(enable) \
	if (g_fogEnable != (enable)) { \
		g_fogEnable = (enable); \
		g_pMGameGLInterface->setFogEnable(enable); \
	}
#define SET_RENDER_TARGET(index) \
	if (g_texIndex != (index)) { \
		g_texIndex = (index); \
		g_pMGameGLInterface->setRenderTargetFromArray(index); \
	}

extern UINT g_objectCount;          // meshes drawn in this frame, for the debug display



// A texture by its key; none if count is 0
struct BatchTexture {
	UINT count;
	UINT key;
};

// The part of the buffers that draws a tag of the mission data, and what the shader needs of each mark
struct BatchDrawRecord {
	UINT               primCount;
	UINT               startIndex;
	BatchTexture * texture;
	float              paintFades[11][2]; // 0x0C, how far the paint has faded in: [0] back tag, [1] front tag
	float              paintStates[11][2]; // 0x64, the state of the paint, 0.25 each, 1.75 for none

	BatchDrawRecord();
	~BatchDrawRecord();  // empty
	void DrawBatch();
};

// The buffers (vtable 0x001CA670)
struct CBatchBuffer {
	CBufferEntryList *    com;      // 0x04, the list that draws the finished buffers
	BufferEntry * handle;   // 0x08, their entry in it
	MeshDescription          mesh;     // 0x0C, while they are filled: up to 0x10000 vertices and 0x40000 indices

	virtual ~CBatchBuffer();

	HRESULT AllocBuffers();
	void CreateMeshHandle();
	HRESULT AppendMesh(BatchDrawRecord * out, MeshDescription * in);
	void ReleaseMesh();
};
extern CBatchBuffer g_batchBuffer;

// Appends the mesh and notes its part in out; gl and source are not used
void __fastcall AppendBatchMesh(BatchDrawRecord * out, int unused, CMGameGL * gl, CDrawFactory * source, MeshDescription ** meshSlot);

#endif
