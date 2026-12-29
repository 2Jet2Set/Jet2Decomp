/* JSRF Decompilation: JSRF/Hud/CTextRenderer.hpp
CTextRenderer, which draws the text of the game with a Japanese and a Latin sheet of glyphs,
and the functions that hand it a string.
*/

#ifndef CTEXTRENDERER_HPP
#define CTEXTRENDERER_HPP

#include "../Event/Action.hpp"
#include <xtl.h>

// The two sheets of glyphs. Glyph n of the sheet is split into the page n / perPage, the row (n % perPage) /
// cols and the column (n % perPage) % cols.
struct FontSheet {
	int   pages;        // 0x00, files of eFILETYPE_FONT, one per page
	int   firstFile;    // 0x04
	float textureWidth; // 0x08, in pixels
	int   perPage;      // 0x0C
	float cellWidth;    // 0x10
	float cellHeight;   // 0x14
	int   cols;         // 0x18
	int   rows;         // 0x1C
	float du;           // 0x20, width of a cell in the texture
	float dv;           // 0x24
};
extern FontSheet g_fontSheets[2];

// The ranges of the Shift-JIS codes: five lower bounds, then where the ASCII and the half-width codes start;
// and the first glyph of each range
extern WORD g_codeRangeBounds[8];
extern int  g_glyphRangeStart[7];

// The glyphs of the Shift-JIS codes, and the Latin ones with their widths
struct FontCode {
	WORD code;
	WORD glyph;
};
extern FontCode g_fontCodes[1390];
struct FontWidth {
	WORD  code;
	WORD  glyph;     // the cell in the sheet, from 1
	short offset;    // -1 when the glyph has the whole cell
	short width;
};
extern FontWidth g_latinWidths[0x9C];

// A glyph waiting to be drawn
struct TextGlyph {
	int      sheet;        // 0 Japanese, 1 Latin
	int      page;
	float    x;
	float    y;
	float    width;
	float    height;
	float    u0;
	float    v0;
	float    u1;
	float    v1;
	float    z;
	D3DCOLOR colour;
};

// The glyphs of one string index and sheet: 320 a page, up to five pages
struct TextBuffer {
	int           count[5];
	int           texture[5];     // by page
	TextGlyph glyphs[5][320];
};

// The same as MenuVertex
struct TextVertex {
	float    x;
	float    y;
	D3DCOLOR colour;
	DWORD    specular;
	float    u;
	float    v;
};

#include "../../MUSASHI/CQuadBatch.hpp"

struct CTextRenderer : CActBase {
	// The colours that a code in a text sets (SetTextColour)
	enum {
		COLOUR_BLACK,
		COLOUR_WHITE,
		COLOUR_RED,
		COLOUR_GREEN,
		COLOUR_BLUE,
		COLOUR_YELLOW,
		COLOUR_MAGENTA,
		COLOUR_CYAN
	};

	CQuadBatch *  quad;           // 0x44
	TextBuffer  buffers[2][2];  // 0x48, by strIndex and sheet
	int             unused_0x4B0E8[2];
	float           z[2];           // 0x4B0F0
	D3DCOLOR        colours[2];     // 0x4B0F8
	float           scales[2][2];   // 0x4B100
	float           positions[2][2];// 0x4B110
	float           xStart[2];      // 0x4B120, where '$n' goes back to
	int             alphas[2];      // 0x4B128
	int             strIndex;       // 0x4B130, 0 for the text, 1 for the text drawn at once

	CTextRenderer(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CTextRenderer();
	virtual void DrawListDefault(unsigned drawPass);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent          (unsigned drawPass) { DrawListDefault(drawPass); }
	void DrawListCoveredPause   (unsigned drawPass) { DrawListDefault(drawPass); }
	void DrawListFreezeCam      (unsigned drawPass) { DrawListDefault(drawPass); }
	void DrawListUncoveredPause (unsigned drawPass) { DrawListDefault(drawPass); }

	int   CodeRange(WORD code);
	int   FindGlyphInRange(int kind, WORD code);
	int   FindKanjiGlyph(WORD code);
	int   FindLatinGlyph(int hint, WORD code);
	void  SetTextColour(int colour);
	void  AddJapaneseGlyph(WORD code);
	float AddLatinGlyph(WORD c);
	int   DrawMissingSouls(char * str);
	void  LayOut(char * str);
	void  DrawText(float x, float y, float depth, D3DCOLOR colour, float scaleX, float scaleY, char * str);
	void  DrawTextNow(float x, float y, float depth, D3DCOLOR colour, float scaleX, float scaleY, char * str);
	float LatinWidth(WORD c);
	void  FillGlyph(char * str, TextGlyph * out);
	float StringWidth(float scaleFactor, char * text);
};

// The positions are in a screen of 640 by 480
void drawText(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);
void drawTextNow(float x, float y, float z, D3DCOLOR colour, float scaleX, float scaleY, char * str);
void FillTextGlyph(char * str, struct TextGlyph * out);
float TextStringWidth(float scaleFactor, char * text);

#endif
