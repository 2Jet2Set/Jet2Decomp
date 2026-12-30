/* JSRF Decompilation: MUSASHI/CSurface.hpp
The surfaces that CMGameGL::CreateSurface makes: an image, a texture of the graphics object or the back buffer. The game
draws its graffiti into them. */

#ifndef CSURFACE_HPP
#define CSURFACE_HPP

#include <xtl.h>

// CreateSurface
enum eSURFACETYPE {
	eSURFACETYPE_IMAGE      = 1,  // of the given size and format
	eSURFACETYPE_TEXTURE    = 2,  // of the texture whose index is given as the format
	eSURFACETYPE_BACKBUFFER = 3
};

// CSurfaceBase::Lock takes it beside D3DLOCK_*
enum eSURFACELOCK { eSURFACELOCK_WRITEONLY = 0x20 };

struct CSurface {
	D3DSurface *       surface;     // 0x04 of a texture: its linear copy, NULL when the texture is linear itself
	UINT               width;       // 0x08
	UINT               height;      // 0x0C
	DWORD              format;      // 0x10
	ULONG              refCount;    // 0x14

	CSurface();
	~CSurface();

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	void    FillBits(void * dest, int pitch, DWORD value);
	HRESULT CreateImageSurface(UINT width, UINT height, DWORD format);
};

struct __declspec(novtable) CSurfaceBase : CSurface {
	CSurfaceBase();
	~CSurfaceBase();

	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall GetDesc(DWORD * out);
	virtual HRESULT __stdcall Lock(void * * bits, int * pitch, DWORD flags) = 0;
	virtual void    __stdcall Unlock() = 0;
	virtual HRESULT __stdcall CopyTo(CSurface * dest, POINT * destPoint, RECT * srcRect);
	virtual HRESULT __stdcall Fill(DWORD value) = 0;
};

#endif
