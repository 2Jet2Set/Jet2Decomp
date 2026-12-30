/* JSRF Decompilation: MUSASHI/CDrawFactory.hpp
The maker of MUSASHI's drawing objects (DrawObjects.hpp), which the game has in g_drawFactory. */

#ifndef CDRAWFACTORY_HPP
#define CDRAWFACTORY_HPP

#include <xtl.h>
#include <stddef.h>

struct CMGameGL;
struct CQuadBatch;
struct CTextQuad;
struct CShadowVolumeList;
struct CLineBuffer;
struct CPointBuffer;
struct CQuadBuffer;
struct CBufferEntryList;

extern const IID IID_CDrawFactory;

// CreateLineBuffer, in the low bits of its flags
enum eLINEKIND {
	eLINEKIND_THIN     = 0,
	eLINEKIND_WIDE     = 1,  // one row of quads through all points
	eLINEKIND_SEGMENTS = 2,  // a quad for each piece
	eLINEKIND_MASK     = 0xF
};

// CreatePointBuffer, the same
enum ePOINTKIND {
	ePOINTKIND_PLAIN   = 0,
	ePOINTKIND_SPRITES = 1,
	ePOINTKIND_MASK    = 0xF
};

// CreateShadowVolumeList
enum eSHADOWLIST {
	eSHADOWLIST_PLAIN  = 0,  // the volumes are made in memory
	eSHADOWLIST_SHADER = 1   // the vertex shader makes them
};

struct CDrawFactory {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return ++refCnt; }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall Setup(CMGameGL * graphics);
	virtual HRESULT __stdcall CreateEntryList(UINT count, DWORD unused, CBufferEntryList * * out);
	virtual HRESULT __stdcall CreateQuadBuffer(UINT count, UINT blocks, DWORD flags, CQuadBuffer * * out);
	virtual HRESULT __stdcall CreatePointBuffer(UINT count, DWORD flags, CPointBuffer * * out);
	virtual HRESULT __stdcall CreateLineBuffer(UINT count, DWORD flags, CLineBuffer * * out);
	virtual HRESULT __stdcall CreateShadowVolumeList(UINT count, UINT type, CShadowVolumeList * * out);
	virtual HRESULT __stdcall CreateQuadBatch(UINT quads, UINT unused, CQuadBatch * * out);
	virtual HRESULT __stdcall CreateTextQuad(int textureIndex, UINT size, DWORD unused, CTextQuad * * out);

	CDrawFactory() : refCnt(0) {}
	~CDrawFactory() {}
	void __stdcall Shutdown();

	ULONG refCnt;                                    // 0x04
};

extern CDrawFactory * g_drawFactory;

#endif
