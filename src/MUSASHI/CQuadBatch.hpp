/* JSRF Decompilation: MUSASHI/CQuadBatch.hpp
A batch of quads with a texture, on the screen, which CDrawFactory makes; the game has one in g_quadBatch. */

#ifndef CQUADBATCH_HPP
#define CQUADBATCH_HPP

#include <xtl.h>
#include <stddef.h>

struct CVertexBuffer;

extern const IID IID_CQuadBatch;

// What WriteQuad, AppendQuads and DrawQuad make a quad from
enum eQUADSOURCE {
	eQUADSOURCE_FOURCORNERS  = 0,
	eQUADSOURCE_TWOCORNERS   = 1,
	eQUADSOURCE_THREECORNERS = 2
};

struct CQuadBatch {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall BeginBatch();
	virtual UINT __stdcall EndBatch();
	virtual HRESULT __stdcall WriteQuad(const void * source, UINT mode);
	virtual HRESULT __stdcall AppendQuads(const void * source, UINT count, UINT mode);
	virtual void __stdcall ClearVertices();
	virtual void __stdcall SetDepth(float depth, float depthStep);
	virtual void __stdcall DrawQuad(const void * source, UINT mode);
	virtual void __stdcall DrawQuads(int quads);

	CQuadBatch() : buffer(NULL), quads(0), depth(0), rhw(0), depthStep(0), firstDepth(0), cursor(NULL), written(0),
			refCnt(0) {}
	~CQuadBatch() {}
	HRESULT __stdcall Init(UINT quads, DWORD unused);

	CVertexBuffer * buffer;                 // 0x04 four vertices and six indices for each quad
	UINT quads;                                      // 0x08
	float depth;                                     // 0x0C of the next quad
	float rhw;                                       // 0x10 of the next quad
	float depthStep;                                 // 0x14 from one quad to the next, up in depth and down in rhw
	float firstDepth;                                // 0x18 of a batch
	BYTE * cursor;                                   // 0x1C where the next quad goes, while the batch is written
	DWORD written;                                   // 0x20 the quads of the batch
	ULONG refCnt;                                    // 0x24
};

#endif
