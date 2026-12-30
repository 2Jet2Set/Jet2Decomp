/* JSRF Decompilation: MUSASHI/CQuadBuffer.hpp
A buffer of quads in the space of the world, for the flares and effects of the game; CDrawFactory makes it. A quad is one of
the blocks that RefillCopy gives it, put where a QuadDesc says. */

#ifndef CQUADBUFFER_HPP
#define CQUADBUFFER_HPP

#include <xtl.h>
#include <stddef.h>

struct QuadDesc;
struct CVertexBuffer;

struct CQuadBuffer {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual void __stdcall BeginQuads();
	virtual UINT __stdcall EndQuads();
	virtual HRESULT __stdcall AddQuad(const QuadDesc * desc);
	virtual HRESULT __stdcall FillQuads(const QuadDesc * desc, UINT count, UINT stride);
	virtual void __stdcall ClearQuads();
	virtual HRESULT __stdcall RefillCopy(const DWORD * source, UINT count);
	virtual HRESULT __stdcall DrawOneQuad(const QuadDesc * desc);
	virtual HRESULT __stdcall DrawQuads(UINT count);

	inline CQuadBuffer();
	inline ~CQuadBuffer();

	CVertexBuffer * buffer;                 // 0x04
	UINT count;                                      // 0x08 the most quads
	BYTE * mem;                                      // 0x0C the blocks, write-protected but in RefillCopy
	UINT memCount;                                   // 0x10 of the blocks
	DWORD * cursor;                                  // 0x14 where the next quad goes, while they are written
	UINT used;                                       // 0x18 the quads written last
	ULONG refCnt;                                    // 0x1C
};

#endif
