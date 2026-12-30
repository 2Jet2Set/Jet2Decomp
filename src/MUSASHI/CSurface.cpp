/* JSRF Decompilation: MUSASHI/CSurface.cpp
The surfaces (CSurface.hpp).
*/

#include "MGameGL.hpp"
#include "CSurface.hpp"

struct CImageSurface : CSurfaceBase {
	CImageSurface();
	~CImageSurface();

	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Lock(void * * bits, int * pitch, DWORD flags);
	virtual void    __stdcall Unlock();
	virtual HRESULT __stdcall CopyTo(CSurface * dest, POINT * destPoint, RECT * srcRect);
	virtual HRESULT __stdcall Fill(DWORD value);
};

// A texture is locked through a linear copy when its format is swizzled.
struct CTextureSurface : CSurfaceBase {
	D3DTexture * texture;       // 0x18
	int          textureIndex;  // 0x1C
	UINT         bpp;           // 0x20 in bytes
	void *       lockedBits;      // 0x24 of the texture, while the caller has the linear copy

	CTextureSurface();
	~CTextureSurface();

	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Lock(void * * bits, int * pitch, DWORD flags);
	virtual void    __stdcall Unlock();
	virtual HRESULT __stdcall Fill(DWORD value);
	HRESULT ViewTexture(UINT index);
};

struct CBackBuffer : CSurfaceBase {
	CBackBuffer();
	~CBackBuffer();

	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Lock(void * * bits, int * pitch, DWORD flags);
	virtual void    __stdcall Unlock();
	virtual HRESULT __stdcall Fill(DWORD value);
	HRESULT ViewBackBuffer();
};

inline CSurface::CSurface() : surface(NULL), width(0), height(0), format((DWORD)D3DFMT_UNKNOWN), refCount(0) {}

inline CSurfaceBase::CSurfaceBase() {}

inline CImageSurface::CImageSurface() {}

inline CTextureSurface::CTextureSurface() {
	this->texture = NULL;
	this->textureIndex = -1;
	this->bpp = 0;
	this->lockedBits = NULL;
}

inline CBackBuffer::CBackBuffer() {}

// Address: 0x00152360
// Status: matching
// Every surface answers to all three interfaces. The other two are tested apart from the first, through a BOOL, which puts
// the code for success behind the first test.
HRESULT __stdcall CSurface::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CImageSurface)) {
		*ppvObject = this;
		this->AddRef();
		return 0;
	} else {
		BOOL other = IsEqualIID(riid, IID_CTextureSurface) || IsEqualIID(riid, IID_CBackBuffer);
		if (other) {
			*ppvObject = this;
			this->AddRef();
			return 0;
		}
		*ppvObject = 0;
		return E_NOINTERFACE;
	}
}

ULONG __stdcall CSurface::AddRef() {
	return ++this->refCount;
}

void __stdcall CBackBuffer::Unlock() {
}

void __stdcall CImageSurface::Unlock() {
}

// Address: 0x001523D0
// Status: matching
// The pixels have 32 bits when the pitch has room for them, otherwise 16.
void CSurface::FillBits(void * dest, int pitch, DWORD value) {
	UINT row = 0;
	if ((UINT)abs(pitch) >= this->width * 4) {
		if (this->height > 0) {
			do {
				UINT x = 0;
				if (this->width > 0) {
					do {
						((UINT *)dest)[x] = value;
						x++;
					} while (x < this->width);
				}
				dest = (BYTE *)dest + pitch;
				row++;
			} while (row < this->height);
		}
	} else {
		value &= 0xFFFF;
		value |= value << 16;
		if (this->height > 0) {
			do {
				UINT x = 0;
				if ((this->width >> 1) > 0) {
					do {
						((UINT *)dest)[x] = value;
						x++;
					} while (x < (this->width >> 1));
				}
				dest = (BYTE *)dest + pitch;
				row++;
			} while (row < this->height);
		}
	}
}

// Address: 0x00152470
// Status: matching
// Copies a texture out of the swizzled layout; bpp is in bits. The row is a copy of dest, as in SwizzleTexels2D.
HRESULT __stdcall UnswizzleTexels(SwizzleCursor * swizzler, BYTE * dest, BYTE * src, int bpp) {
	if (bpp == 8) {
		UINT y;
		BYTE * line = dest;
		swizzler->curY = 0;
		for (y = 0; y < swizzler->height; y++) {
			UINT x;
			swizzler->curX = 0;
			for (x = 0; x < swizzler->width; x++) {
				line[x] = src[swizzler->curX | swizzler->curY];
				swizzler->curX = (swizzler->curX - swizzler->maskX) & swizzler->maskX;
			}
			line += swizzler->width;
			swizzler->curY = (swizzler->curY - swizzler->maskY) & swizzler->maskY;
		}
		return 0;
	}
	if (bpp == 16) {
		UINT y;
		BYTE * line = dest;
		swizzler->curY = 0;
		for (y = 0; y < swizzler->height; y++) {
			UINT x;
			swizzler->curX = 0;
			for (x = 0; x < swizzler->width; x++) {
				((WORD *)line)[x] = ((WORD *)src)[swizzler->curX | swizzler->curY];
				swizzler->curX = (swizzler->curX - swizzler->maskX) & swizzler->maskX;
			}
			line += swizzler->width * 2;
			swizzler->curY = (swizzler->curY - swizzler->maskY) & swizzler->maskY;
		}
		return 0;
	}
	if (bpp == 32) {
		UINT y;
		BYTE * line = dest;
		swizzler->curY = 0;
		for (y = 0; y < swizzler->height; y++) {
			UINT x;
			swizzler->curX = 0;
			for (x = 0; x < swizzler->width; x++) {
				((DWORD *)line)[x] = ((DWORD *)src)[swizzler->curX | swizzler->curY];
				swizzler->curX = (swizzler->curX - swizzler->maskX) & swizzler->maskX;
			}
			line += swizzler->width * 4;
			swizzler->curY = (swizzler->curY - swizzler->maskY) & swizzler->maskY;
		}
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x001525D0
// Status: matching
HRESULT __stdcall CImageSurface::Fill(DWORD value) {
	void * bits = 0;
	int pitch = 0;
	HRESULT hr = this->Lock(&bits, &pitch, 0);
	if (hr >= 0) {
		this->FillBits(bits, pitch, value);
		this->Unlock();
	}
	return hr;
}

// Address: 0x00152630
// Status: matching
HRESULT __stdcall CTextureSurface::Fill(DWORD value) {
	void * bits = 0;
	int pitch = 0;
	HRESULT hr = this->Lock(&bits, &pitch, eSURFACELOCK_WRITEONLY);
	if (hr >= 0) {
		this->FillBits(bits, pitch, value);
		this->Unlock();
	}
	return hr;
}

inline CSurface::~CSurface() {}
inline CSurfaceBase::~CSurfaceBase() {}

// Address: 0x00152690
// Status: matching
inline CImageSurface::~CImageSurface() {
}

inline CTextureSurface::~CTextureSurface() {}
inline CBackBuffer::~CBackBuffer() {}

// Address: 0x001526A0
// Status: matching
HRESULT __stdcall CSurfaceBase::GetDesc(DWORD * out) {
	if (out != 0) {
		out[0] = this->width;
		out[1] = this->height;
		out[2] = this->format;
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x001526D0
// Status: matching
HRESULT __stdcall CSurfaceBase::CopyTo(CSurface * dest, POINT * destPoint, RECT * srcRect) {
	return E_NOTIMPL;
}

HRESULT __stdcall CBackBuffer::Fill(DWORD value) {
	return E_NOTIMPL;
}

HRESULT __stdcall CBackBuffer::Lock(void * * bits, int * pitch, DWORD flags) {
	return E_NOTIMPL;
}

// Address: 0x001526E0
// Status: matching
HRESULT CSurface::CreateImageSurface(UINT width, UINT height, DWORD format) {
	this->width = width;
	this->height = height;
	this->format = format;
	DWORD d3dFormat = g_gameGL->FormatFromIndex(format, 0);
	D3DSurface * surf = 0;
	HRESULT hr = D3DDevice_CreateImageSurface(width, height, (D3DFORMAT)d3dFormat, &surf);
	if (hr >= 0) {
		this->surface = surf;
		g_gameGL->AddResource(this);
	}
	return hr;
}

// Address: 0x00152740
// Status: matching
HRESULT __stdcall CImageSurface::Lock(void * * bits, int * pitch, DWORD flags) {
	D3DLOCKED_RECT locked;
	this->surface->LockRect(&locked, 0, 0);
	if (bits != 0) {
		*bits = locked.pBits;
	}
	if (pitch != 0) {
		*pitch = locked.Pitch;
	}
	return 0;
}

// Address: 0x00152780
// Status: matching
// srcRect NULL is all of it.
HRESULT __stdcall CImageSurface::CopyTo(CSurface * dest, POINT * destPoint, RECT * srcRect) {
	RECT rc;
	D3DSURFACE_DESC desc;
	memset(&desc, 0, sizeof desc);
	this->surface->GetDesc(&desc);
	if (srcRect == 0) {
		SetRect(&rc, 0, 0, desc.Width, desc.Height);
	} else {
		CopyRect(&rc, srcRect);
	}
	if (dest == 0) {
		return E_NOTIMPL;
	}
	D3DDevice_CopyRects(this->surface, &rc, 1, dest->surface, destPoint);
	return 0;
}

// Address: 0x00152810
// Status: matching
// A compressed texture has no surface. A swizzled one gets a linear copy.
HRESULT CTextureSurface::ViewTexture(UINT index) {
	this->textureIndex = index;
	int inRange = index < g_textureCount && g_textures[index] != NULL;
	if (inRange) {
		D3DSURFACE_DESC desc;
		memset(&desc, 0, sizeof desc);
		HRESULT hr = g_textures[index]->GetLevelDesc(0, &desc);
		if (hr >= 0) {
			switch (desc.Format) {
			case D3DFMT_DXT1:
			case D3DFMT_DXT3:
			case D3DFMT_DXT5:
				return E_NOINTERFACE;
			case D3DFMT_A8R8G8B8:
			case D3DFMT_X8R8G8B8:
			case D3DFMT_LIN_A8R8G8B8:
			case D3DFMT_LIN_X8R8G8B8:
				this->bpp = 4;
				break;
			default:
				this->bpp = 2;
				break;
			}
			D3DTexture * texture = g_textures[this->textureIndex];
			void * copy = NULL;
			if (g_gameGL->IsLinearFormat(desc.Format) || (copy = AllocZeroedMemory(desc.Width * desc.Height * this->bpp))) {
				this->surface = (D3DSurface *)copy;
				this->texture = texture;
				this->width = desc.Width;
				this->height = desc.Height;
				this->format = g_gameGL->IndexFromFormat(desc.Format);
				g_gameGL->AddResource(this);
			} else {
				hr = E_OUTOFMEMORY;
			}
		}
		return hr;
	}
	return E_INVALIDARG;
}

// Address: 0x00152960
// Status: matching
// An original defect, here and in Unlock: a swizzled texture is
// taken for a square one.
HRESULT __stdcall CTextureSurface::Lock(void * * bits, int * pitch, DWORD flags) {
	D3DLOCKED_RECT locked;
	this->texture->LockRect(0, &locked, NULL, flags & ~eSURFACELOCK_WRITEONLY);
	BYTE * copy = (BYTE *)this->surface;
	if (copy != NULL) {
		SwizzleCursor state(this->width, this->width, 1);
		if (this->bpp == 4) {
			UnswizzleTexels(&state, copy, (BYTE *)locked.pBits, 32);
		} else {
			UnswizzleTexels(&state, copy, (BYTE *)locked.pBits, 16);
		}
		if (bits != NULL) {
			*bits = this->surface;
		}
		this->lockedBits = locked.pBits;
	} else if (bits != NULL) {
		*bits = locked.pBits;
	}
	if (pitch != NULL) {
		*pitch = locked.Pitch;
	}
	return 0;
}

// Address: 0x00152A00
// Status: matching
void __stdcall CTextureSurface::Unlock() {
	BYTE * copy = (BYTE *)this->surface;
	if (copy != NULL) {
		SwizzleCursor state(this->width, this->width, 1);
		if (this->bpp == 4) {
			SwizzleTexels2D(&state, (BYTE *)this->lockedBits, copy, 32);
		} else {
			SwizzleTexels2D(&state, (BYTE *)this->lockedBits, copy, 16);
		}
	}
}

// Address: 0x00152A60
// Status: matching
// The surface holds one reference of the back buffer at most.
HRESULT CBackBuffer::ViewBackBuffer() {
	this->width = g_gameGL->viewportWidth;
	this->height = g_gameGL->viewportHeight;
	this->format = g_gameGL->IndexFromFormat(g_gameGL->backBufferFormat);
	D3DSurface * back = NULL;
	D3DDevice_GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &back);
	if (back->AddRef() >= 2) {
		back->Release();
	}
	this->surface = back;
	g_gameGL->AddResource(this);
	return 0;
}

// Address: 0x00152BC0
// Status: matching
// type is an eSURFACETYPE. The failures go on to the one end of the function: with their own ends the compiler joins them.
HRESULT __stdcall CMGameGL::CreateSurface(UINT width, UINT height, DWORD format, int type, CSurface * * out) {
	HRESULT hr = E_NOINTERFACE;
	if (type == eSURFACETYPE_IMAGE) {
		CSurfaceBase * surface = new CImageSurface;
		if (surface != NULL) {
			hr = surface->QueryInterface(IID_CImageSurface, (void * *)&surface);
			if (hr >= 0) {
				hr = ((CImageSurface *)surface)->CreateImageSurface(width, height, format);
				if (hr >= 0) {
					*out = surface;
					return 0;
				}
			}
			if (surface != NULL) {
				delete (CImageSurface *)surface;
			}
		} else {
			hr = E_OUTOFMEMORY;
		}
	} else if (type == eSURFACETYPE_TEXTURE) {
		CSurfaceBase * surface = new CTextureSurface;
		if (surface != NULL) {
			hr = surface->QueryInterface(IID_CTextureSurface, (void * *)&surface);
			if (hr >= 0) {
				hr = ((CTextureSurface *)surface)->ViewTexture(format);
				if (hr >= 0) {
					*out = surface;
					return 0;
				}
			}
			if (surface != NULL) {
				delete (CTextureSurface *)surface;
			}
		} else {
			hr = E_OUTOFMEMORY;
		}
	} else if (type == eSURFACETYPE_BACKBUFFER) {
		CBackBuffer * back = new CBackBuffer;
		if (back != NULL) {
			hr = back->QueryInterface(IID_CBackBuffer, (void * *)&back);
			if (hr >= 0) {
				hr = back->ViewBackBuffer();
				if (hr >= 0) {
					*out = back;
					return 0;
				}
			}
			if (back != NULL) {
				delete back;
			}
		} else {
			hr = E_OUTOFMEMORY;
		}
	}
	*out = NULL;
	return hr;
}

// Address: 0x00152AE0
// Status: matching
ULONG __stdcall CImageSurface::Release() {
	if (--this->refCount == 0) {
		if (this->surface != NULL) {
			while (this->surface->Release() != 0) {
			}
			this->surface = NULL;
		}
		g_gameGL->RemoveResource(this);
		delete this;
		return 0;
	}
	return this->refCount;
}

// Address: 0x00152B30
// Status: matching
// An original defect: the linear copy is never freed.
ULONG __stdcall CTextureSurface::Release() {
	if (--this->refCount == 0) {
		g_gameGL->RemoveResource(this);
		delete this;
		return 0;
	}
	return this->refCount;
}

// Address: 0x00152B60
// Status: matching
ULONG __stdcall CBackBuffer::Release() {
	if (--this->refCount == 0) {
		if (this->surface != NULL) {
			if (this->surface->AddRef() >= 2) {
				this->surface->Release();
			}
			this->surface->Release();
		}
		g_gameGL->RemoveResource(this);
		delete this;
		return 0;
	}
	return this->refCount;
}
