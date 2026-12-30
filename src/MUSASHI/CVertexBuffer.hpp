/* JSRF Decompilation: MUSASHI/CVertexBuffer.hpp
A vertex buffer with its index buffer, and how it is drawn. CMGameGL makes them (CreateBuffers, WrapBuffers); MUSASHI's
drawing objects and the game's models draw with them. */

#ifndef CVERTEXBUFFER_HPP
#define CVERTEXBUFFER_HPP

#include <xtl.h>
#include <stddef.h>
#include "SGraphicsPerformanceCounters.hpp"
#include "CMGameGL.hpp"
#include "VertexFormat.hpp"

extern SGraphicsPerformanceCounters * g_perfCounters;   // the graphics object's

// GetBufferProperty
enum eBUFFERPROPERTY {
	eBUFFERPROPERTY_FORMAT       = 1,
	eBUFFERPROPERTY_STRIDE       = 2,
	eBUFFERPROPERTY_VERTEXCOUNT  = 3,
	eBUFFERPROPERTY_INDEXCOUNT   = 4,
	eBUFFERPROPERTY_VERTEXBUFFER = 5,  // with a reference
	eBUFFERPROPERTY_INDEXBUFFER  = 6
};

struct CBufferBase : VertexFormat {
	D3DVertexBuffer * vertexBuffer; // 0x04
	D3DIndexBuffer * indexBuffer;   // 0x08
	DWORD        vertexFormat;      // 0x0C
	DWORD        vertexSize;        // 0x10
	UINT         vertexCount;       // 0x14
	UINT         indexCount;        // 0x18
	UINT         triangleCount;     // 0x1C
	ULONG        refCount;      // 0x20

	CBufferBase() : vertexBuffer(NULL), indexBuffer(NULL), vertexFormat(0), vertexSize(0), vertexCount(0),
		indexCount(0), triangleCount(0), refCount(0) {}
	~CBufferBase();
	void ReleaseBuffers();

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual DWORD   __stdcall GetBufferProperty(UINT query);
	virtual HRESULT __stdcall LockVertices(BYTE * * data, DWORD flags);
	virtual HRESULT __stdcall UnlockVertices();
	virtual HRESULT __stdcall GetIndexData(WORD * * data, DWORD unused);
	virtual HRESULT __stdcall UnlockIndices();
	virtual HRESULT __stdcall SetStreamSource(UINT stream);
	virtual HRESULT __stdcall SelectVertexShader();
	virtual HRESULT __stdcall DrawBufferStrip();
	virtual HRESULT __stdcall DrawBufferTriangles();
	virtual HRESULT __stdcall DrawBufferIndexedTriangles();
	virtual HRESULT __stdcall DrawTriangleStrip(UINT triangles);
	virtual HRESULT __stdcall DrawTriangleList(UINT triangles);
	virtual HRESULT __stdcall DrawIndexedTriangleList(UINT triangles, UINT firstIndex);
	virtual HRESULT __stdcall DrawBufferLineStrip();
	virtual HRESULT __stdcall DrawBufferLines();
	virtual HRESULT __stdcall DrawBufferPoints();
	virtual HRESULT __stdcall DrawLineStrip(UINT lines);
	virtual HRESULT __stdcall DrawLineList(UINT lines);
	virtual HRESULT __stdcall DrawPointList(UINT points);
	virtual HRESULT __stdcall DrawBufferIndexedStrip();
	virtual HRESULT __stdcall DrawIndexedTriangleStrip(UINT triangles, UINT firstIndex);
	virtual HRESULT __stdcall DrawBufferQuads();
	virtual HRESULT __stdcall DrawQuadList(UINT quads);
};

struct CVertexBuffer : CBufferBase {
	CVertexBuffer(CMGameGL * graphics) {
		if (graphics != NULL) {
			g_perfCounters = &graphics->perfCounters;
		}
	}
	~CVertexBuffer();

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall Release();
	HRESULT CreateBuffers(DWORD format, UINT vertexCount, UINT indexCount, DWORD flags);
};

#endif
