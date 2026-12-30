/* JSRF Decompilation: MUSASHI/CShadowVolumeList.hpp
The shadow volumes that the skinned models of the game are drawn with: the base of the lists in DrawObjects.hpp, which
includes this where it defines them.*/

#ifndef CSHADOWVOLUMELIST_HPP
#define CSHADOWVOLUMELIST_HPP

#include <xtl.h>
#include "MeshDescription.hpp"

struct CVertexBuffer;

// A triangle of a shadow volume's mesh, whose indices are doubled, with its neighbour across each edge
struct ShadowTriangle {
	WORD index[4];                                   // 0x00
	WORD neighbour[3];                               // 0x08
	WORD padding;                                    // 0x0E, written 0
	D3DVECTOR normal;                                // 0x10
	DWORD facing;                                    // 0x1C -1 when it faces the light, otherwise 0 (MarkFacingTriangles)
};
// A mesh with its shadow volume; free while the vertex buffer is NULL
struct MeshEntry {
	CVertexBuffer * buffer;                 // 0x00
	ShadowTriangle * block;                      // 0x04 the triangles, then the vertices
	UINT triangleCount;                              // 0x08
	DWORD * vertices;                                // 0x0C in the block
	DWORD drawnTriangleCount;                         // 0x10 of the shadow volume drawn last (CShadowList)
};

// SetCaps: which ends of the volume are closed
enum eSHADOWCAP {
	eSHADOWCAP_MESH = 0x1,
	eSHADOWCAP_END  = 0x4
};

struct CShadowVolumeList {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual MeshEntry * __stdcall MakeEntry(const MeshDescription * mesh);
	virtual void __stdcall FreeEntry(MeshEntry * entry);
	virtual void __stdcall DrawShadowVolume(MeshEntry * entry, float length);
	virtual void __stdcall SetCaps(DWORD caps);
	virtual void __stdcall RedrawShadowVolume(MeshEntry * entry);

	CShadowVolumeList() : refCnt(0) {}
	inline ~CShadowVolumeList();
	HRESULT __stdcall AllocEntries(UINT count, DWORD unused);
	void __stdcall FreeEntries();

	ULONG refCnt;                                    // 0x04
	MeshEntry * entries;                             // 0x08; a CShaderShadowList keeps its ShaderShadowEntry here
	UINT count;                                      // 0x0C
};

#endif
