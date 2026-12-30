/* JSRF Decompilation: MUSASHI/CMGameGLFont.cpp
The font, and the function of CMGameGL that makes it.
*/

#include "MGameGL.hpp"

// Address: 0x00264D68
char g_buf[256] = { 0 };

// Address: 0x001516D0
// Status: matching
// data is the glyphs, then a picture of 128 times 128 texels with two bits each, which become the alpha of the texture.
HRESULT CMGameGLFont::BuildFont(FontGlyph * dest, int index, BYTE * data) {
	memcpy(dest, data, 96 * sizeof(FontGlyph));
	BYTE * mem = (BYTE *)GlobalAlloc(GPTR, 128 * 128 + 32);
	if (mem != 0) {
		BYTE * pix = (BYTE *)(((UINT)mem + 31) & ~31);
		BYTE * src = data + 96 * sizeof(FontGlyph);
		BYTE * p = pix;
		for (int row = 0; row < 128; row++) {
			for (int col = 0; col < 32; col++) {
				BYTE b = *src++;
				BYTE v;
				switch (b >> 6) {
				case 0: v = 0; break;
				case 1: v = 0x44; break;
				case 2: v = 0x88; break;
				default: v = 0xFF; break;
				}
				p[0] = v;
				switch ((b >> 4) & 3) {
				case 0: v = 0; break;
				case 1: v = 0x44; break;
				case 2: v = 0x88; break;
				default: v = 0xFF; break;
				}
				p[1] = v;
				switch ((b >> 2) & 3) {
				case 0: v = 0; break;
				case 1: v = 0x44; break;
				case 2: v = 0x88; break;
				default: v = 0xFF; break;
				}
				p[2] = v;
				switch (b & 3) {
				case 0: v = 0; break;
				case 1: v = 0x44; break;
				case 2: v = 0x88; break;
				default: v = 0xFF; break;
				}
				p[3] = v;
				p += 4;
			}
		}
		TextureDesc desc;
		desc.data = pix;
		desc.dimensions = 128;   // a square one
		desc.flags = eTEXTUREFORMAT_L8;
		desc.levels = 0;
		HRESULT hr = g_gameGL->LoadTexture(index, &desc);
		GlobalFree(mem);
		return hr;
	}
	return E_OUTOFMEMORY;
}

ULONG __stdcall CMGameGLFont::AddRef() {
	return ++this->refCnt;
}

// Address: 0x00151820
// Status: matching
void __stdcall CMGameGLFont::SetScaleAndColour(int fixedScale, DWORD colour) {
	this->scale = (float)fixedScale * 0.0625f;
	UnpackColour(&this->rgba, colour);
}

// Address: 0x00151840
// Status: matching
void __stdcall CMGameGLFont::draw(int x, int y, char * str) {
	g_gameGL->setTextureByIndex(0, this->textureIndex);
	D3DDevice_SetVertexShader(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1);
	D3DDevice_Begin(D3DPT_QUADLIST);
	D3DDevice_SetVertexData4f(D3DVSDE_DIFFUSE, this->rgba.x, this->rgba.y, this->rgba.z, this->rgba.w);
	D3DDevice_SetVertexData4f(D3DVSDE_SPECULAR, 0.0f, 0.0f, 0.0f, 0.0f);
	float x0 = (float)x;
	float y0 = (float)y;
	float y1 = this->scale * 16.0f + y0;
	while (*str != 0) {
		FontGlyph * g = &this->glyphs[*str - ' '];
		float u = g->u;
		float v = g->v;
		float x1 = g->width * this->scale + x0;
		str++;
		float u1 = g->width * 0.007874016f + u;
		float v1 = v + 0.12598425f;
		D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, u, v);
		D3DDevice_SetVertexData4f(-1, x0, y0, 0.01f, 100.0f);
		D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, u1, v);
		D3DDevice_SetVertexData4f(-1, x1, y0, 0.01f, 100.0f);
		D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, u1, v1);
		D3DDevice_SetVertexData4f(-1, x1, y1, 0.01f, 100.0f);
		D3DDevice_SetVertexData2f(D3DVSDE_TEXCOORD0, u, v1);
		D3DDevice_SetVertexData4f(-1, x0, y1, 0.01f, 100.0f);
		x0 = x1;
	}
	D3DDevice_End();
}

// Address: 0x001519D0
// Status: matching
void __stdcall CMGameGLFont::drawDecimal(int x, int y, int val) {
	wsprintf(g_buf, "%d", val);
	this->draw(x, y, g_buf);
}

// Address: 0x00151A00
// Status: matching
void __stdcall CMGameGLFont::drawPaddedHex(int x, int y, UINT val) {
	wsprintf(g_buf, "%08x", val);
	this->draw(x, y, g_buf);
}

// Address: 0x00151A30
// Status: matching
void __stdcall CMGameGLFont::drawFloat(int x, int y, float val) {
	char text[32];
	_gcvt(val, 6, text);
	char * d = g_buf;
	char * s = text;
	while (*s != 0) {
		*d++ = *s++;
	}
	*d = 0;
	this->draw(x, y, g_buf);
}

// Address: 0x00151A90
// Status: matching
void __cdecl CMGameGLFont::drawFormat(int x, int y, char * fmt, ...) {
	wvsprintfA(g_buf, fmt, (char *)((&fmt) + 1));
	this->draw(x, y, g_buf);
}

// Address: 0x00151AC0
// Status: matching
HRESULT __stdcall CMGameGLFont::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CMGameGLFont)) {
		*ppvObject = this;
		this->AddRef();
		return 0;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x00151B00
// Status: matching
// mode is eLOAD_MEMORY or eLOAD_FILE; the index -1 is the last texture.
int CMGameGLFont::Initialize(int index, char * source, int mode) {
	FontGlyph * mem = (FontGlyph *)AllocZeroedMemory(96 * sizeof(FontGlyph));
	if (mem != 0) {
		if (index == -1) {
			index = g_textureCount - 1;
		}
		this->textureIndex = index;
		HANDLE hFile;
		DWORD size;
		void * buf;
		HRESULT hr;
		if (mode == eLOAD_MEMORY) {
			hr = this->BuildFont(mem, index, (BYTE *)source);
		} else if (mode == eLOAD_FILE) {
			hFile = CreateFile(source, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
			if (hFile != INVALID_HANDLE_VALUE) {
				size = GetFileSize(hFile, 0);
				buf = GlobalAlloc(GPTR, size);
				if (buf != 0) {
					ReadFromFile(hFile, buf, size);
					hr = this->BuildFont(mem, this->textureIndex, (BYTE *)buf);
					GlobalFree(buf);
				} else {
					hr = E_OUTOFMEMORY;
				}
				FlushAndCloseFile(hFile);
			} else {
				hr = E_FAIL;
			}
		} else {
			hr = E_INVALIDARG;
		}
		if (hr >= 0) {
			this->glyphs = mem;
			g_gameGL->AddResource(this);
		} else {
			FreeMemory(mem);
		}
		return hr;
	}
	return E_OUTOFMEMORY;
}

inline CMGameGLFont::CMGameGLFont() {
	this->rgba.x = 255.0f;
	this->rgba.y = 255.0f;
	this->rgba.z = 255.0f;
	this->rgba.w = 1.0f;
	this->glyphs = 0;
	this->textureIndex = 0;
	this->scale = 1.0f;
	this->refCnt = 0;
}

inline CMGameGLFont::~CMGameGLFont() {
}

// Address: 0x00151CA0
// Status: matching
HRESULT __stdcall CMGameGL::CreateFont(int index, char * fontPath, int mode, CMGameGLFont * * out) {
	CMGameGLFont * font = new CMGameGLFont;
	HRESULT hr;
	if (font != 0) {
		hr = font->QueryInterface(IID_CMGameGLFont, (void * *)&font);
		if (hr >= 0) {
			hr = font->Initialize(index, fontPath, mode);
			if (hr >= 0) {
				*out = font;
				return 0;
			}
		}
		if (font != 0) {
			delete font;
		}
		*out = 0;
		return hr;
	}
	*out = 0;
	return E_OUTOFMEMORY;
}

// Address: 0x00151C40
// Status: matching
ULONG __stdcall CMGameGLFont::Release() {
	if (--this->refCnt == 0) {
		g_gameGL->FreeTextures(this->textureIndex);
		if (this->glyphs != 0) {
			FreeMemory(this->glyphs);
			this->glyphs = 0;
		}
		g_gameGL->RemoveResource(this);
		delete this;
		return 0;
	}
	return this->refCnt;
}
