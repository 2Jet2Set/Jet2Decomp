/* JSRF Decompilation: MUSASHI/CMGameGLFont.hpp
MUSASHI's font for text on the screen, as the game's debug pages use it.
*/

#ifndef CMGAMEGLFONT_HPP
#define CMGAMEGLFONT_HPP

#include <xtl.h>

// A character, from the space on: the texture coordinates of its corner and its width
struct FontGlyph {
	float u;
	float v;
	float width;
	DWORD unused_0x0C;
};

extern const IID IID_CMGameGLFont;

struct CMGameGLFont {
	D3DVECTOR4         rgba;                // 0x04
	FontGlyph *        glyphs;              // 0x14, 96 of them
	int                textureIndex;        // 0x18
	float              scale;               // 0x1C
	ULONG              refCnt;              // 0x20

	CMGameGLFont();
	~CMGameGLFont();

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual void    __stdcall SetScaleAndColour(int fixedScale, DWORD colour);
	virtual void    __stdcall draw(int x, int y, char * str);
	virtual void    __stdcall drawDecimal(int x, int y, int val);
	virtual void    __stdcall drawPaddedHex(int x, int y, UINT val);
	virtual void    __stdcall drawFloat(int x, int y, float val);
	virtual void    __cdecl   drawFormat(int x, int y, char * fmt, ...);
	HRESULT BuildFont(FontGlyph * dest, int index, BYTE * data);
	int     Initialize(int index, char * source, int mode);
};

extern CMGameGLFont * g_lpTimesNewRoman;

#endif
