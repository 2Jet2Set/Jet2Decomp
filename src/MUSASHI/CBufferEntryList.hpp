/* JSRF Decompilation: MUSASHI/CBufferEntryList.hpp
A list of meshes in vertex buffers, which CDrawFactory makes; the game's models draw their meshes from one. */

#ifndef CBUFFERENTRYLIST_HPP
#define CBUFFERENTRYLIST_HPP

#include <xtl.h>
#include <stddef.h>
#include "CVertexBuffer.hpp"
#include "MeshDescription.hpp"

// How MakeEntryFromMesh and MakeOutlineEntry make an entry
enum eMESHENTRY {
	eMESHENTRY_LIGHT      = 0x1,        // the colours of the vertices are lit
	eMESHENTRY_COPY       = 0x2,        // the entry has a copy of the vertices in memory
	eMESHENTRY_SKIN       = 0x4,        // the copy has two bones and a weight for each vertex, for SkinEntry
	eMESHENTRY_SKINBYBONE = 0x8,        // the copy has a bone for each vertex, for SkinEntryByBone
	eMESHENTRY_TANGENTS   = 0x200,      // the colours are the tangents
	eMESHENTRY_WRAPMEMORY = 0x80000000  // the buffer is in the memory that SetMemory was given
};

// What SetTextureTransformKind takes the texture coordinates of a stage from
enum eTEXTURETRANSFORM {
	eTEXTURETRANSFORM_NONE         = 0,  // the vertex's own, as they are
	eTEXTURETRANSFORM_NORMAL       = 1,
	eTEXTURETRANSFORM_POSITIONXY   = 2,
	eTEXTURETRANSFORM_POSITIONXZ   = 3,
	eTEXTURETRANSFORM_LIGHT        = 4,  // the light on the normal
	eTEXTURETRANSFORM_HIGHLIGHT    = 5,  // its highlight
	eTEXTURETRANSFORM_NORMALMATRIX = 6,  // the normal by a matrix
	eTEXTURETRANSFORM_TEXCOORDS    = 7,  // the vertex's own by a matrix
	eTEXTURETRANSFORM_PROJECTION   = 8   // the position by a projection
};

// A mesh of the list; free when it has no buffer
struct BufferEntry {
	CVertexBuffer * buffer;                 // 0x00
	BYTE * data;                                     // 0x04 the vertices in memory, write-protected
	UINT format;                                     // 0x08 of the copy, D3DFVF_*
	UINT vertexSize;                                 // 0x0C of the copy
	DWORD flags;                                     // 0x10 eMESHKIND_*
	DWORD bufferFlags;                               // 0x14 with which the buffer was made
	DWORD unused_0x18[2];
};

struct CBufferEntryList {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual BufferEntry * __stdcall MakeEntryFromMesh(DWORD layout, const MeshDescription * mesh, DWORD flags);
	virtual BufferEntry * __stdcall MakeOutlineEntry(DWORD color, float width, const MeshDescription * mesh, DWORD flags);
	virtual void __stdcall FreeEntry(BufferEntry * entry);
	virtual HRESULT __stdcall LockVertices(BufferEntry * entry, BYTE * * outData, UINT * outVertexCount, UINT * outFormat);
	virtual void __stdcall UnlockVertices(BufferEntry * entry);
	virtual HRESULT __stdcall LockIndices(BufferEntry * entry, WORD * * outIndices, UINT * outIndexCount);
	virtual void __stdcall UnlockIndices(BufferEntry * entry);
	virtual HRESULT __stdcall MakeEntryWritable(BufferEntry * entry, BYTE * * outData, UINT * outVertexCount,
			UINT * outFormat);
	virtual void __stdcall MakeEntryReadOnly(BufferEntry * entry);
	virtual HRESULT __stdcall SetTextureTransformKind(UINT stage, UINT kind);
	virtual HRESULT __stdcall ResetTextureTransform(UINT stage);
	virtual void __stdcall SetTextureTransform(UINT stage, const float * matrix);
	virtual CVertexBuffer * __stdcall GetEntryBuffer(BufferEntry * entry, DWORD * out);
	virtual void __stdcall DrawBufferEntry(BufferEntry * entry);
	virtual void __stdcall InterpolateEntries(BufferEntry * from, BufferEntry * to, float t);
	virtual void __stdcall CopyEntryToBuffer(BufferEntry * entry);
	virtual void __stdcall SetWorld1Matrix(DWORD matrix);
	virtual void __stdcall SkinEntry(BufferEntry * entry, const float * matrices, DWORD unused);
	virtual void __stdcall SkinEntryByBone(BufferEntry * entry, const float * matrices, DWORD unused);
	virtual void __stdcall DrawEntryRange(BufferEntry * entry, DWORD triangles, DWORD firstIndex);
	virtual void __stdcall DrawEntryStrip(BufferEntry * entry);
	virtual BufferEntry * __stdcall JoinEntries(BufferEntry * * parts, UINT partCount, DWORD unused);
	virtual HRESULT __stdcall SetMemory(DWORD vertexData, DWORD indexData);

	HRESULT MakeMeshBuffer(const MeshDescription * mesh, DWORD format, DWORD bufferFlags, int flags, CVertexBuffer * * out);

	inline CBufferEntryList();
	inline ~CBufferEntryList();

	BufferEntry * entries;                       // 0x04
	UINT count;                                      // 0x08
	DWORD vertexMemory;                              // 0x0C of the caller, for the entries with eMESHENTRY_WRAPMEMORY
	DWORD indexMemory;                               // 0x10 the same for the indices
	ULONG refCnt;                                    // 0x14
};

#endif
