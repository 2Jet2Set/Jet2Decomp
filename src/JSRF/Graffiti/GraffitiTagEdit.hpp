/* JSRF Decompilation: JSRF/Graffiti/GraffitiTagEdit.hpp
What GraffitiTagEdit.cpp and the page that picks tags need.
*/

#ifndef GRAFFITITAGEDIT_HPP
#define GRAFFITITAGEDIT_HPP

#include "GraffitiMenu.hpp"   // CGraffitiMenu, CGraffitiPicker, GraffitiPart, CModel, drawTextNow

// By tag size and part: where a new part stands
extern float g_partPositions[][15][2];
// By tag size: the scale of a new part
extern float g_partScales[];

// A saved layer (SaveLayer, RestoreLayer): its 15 parts and its view
extern GraffitiPart g_savedParts[15];
extern GraffitiView  g_savedView;
// By glyph: where its cell is in the texture
extern float g_glyphCells[][2];
// The texture matrix of the glyph; [2] and [5] take the offsets
extern float g_glyphTextureMatrix[];

// By GraffitiView::perspective: the projection angle and the depth of the parts
extern DWORD g_perspectiveAngles[];
extern float g_perspectiveDepths[];

float Hypot(float a, float b);
float __fastcall Sin(int x);
float __fastcall Cos(int x);

// The key under the cursor by keyboardPage, keyboardRow and keyboardColumn, and for each key its model and
// what it writes on each of the three pages
extern int g_keyboardLayout[][4][18];
extern int g_keyCodes[][4];

// Whether a kana takes the voicing mark: the glyphs 0x29 to 0x37 take 1, 0x3D to 0x41 both
inline BOOL GraffitiPartTakesVoicingMark(int id, int voicingMark) {
	return (voicingMark == 1 && ((id >= 0x29 && id <= 0x2D) || (id >= 0x2E && id <= 0x32) || (id >= 0x33 && id <= 0x37))) ||
		(id >= 0x3D && id <= 0x41);
}

// The blink of the cursor: the level goes from 0x60 to 0xFF and back, the frame from 0 to 0x3F
extern UINT g_cursorBlinkLevel;
extern int  g_cursorBlinkRising;
extern BYTE g_cursorBlinkFrame;
// By tag size: the model shown when all the parts of the second kind are selected
extern int  g_allPartsModels[];

// The buffers of the page that picks a graffiti
extern WORD * g_tagBufferSS;
extern WORD * g_tagBufferS;
extern WORD * g_tagBufferM;
extern WORD * g_tagBufferL;
extern WORD * g_tagBufferXL;

// The kind of a glyph, -1 for none. The first two kinds take a font.
inline int GraffitiPartKind(int id) {
	if (id < 0x84 && id >= 0) {
		if (id >= 0x5E) {
			return 2;
		}
		return id >= 0x24;
	}
	return -1;
}

#include "../Mission/CProgress.hpp"
extern CProgress * g_lpProgress;

extern char * tagNames_ja[140];
extern char * tagNames_en[140];
// By language, then by kind of tag; [7] and [8] are shown while it saves
extern char ** g_pageCaptionRows[6];
// By player and size
extern int g_defaultTags[4][5];
// Of the five tag files and their buffers, g_tagBufferSS to g_tagBufferXL
extern DWORD g_tagBufferSizes[5];
// A tag file
struct GraffitiTagFile {
	char * path;
	DWORD  pad_0x04[11];
};
extern GraffitiTagFile g_tagFiles[5];
// By language
extern char ** g_backHintTexts[];

// The texture matrix of the tag pages, and by tag size the offsets that go to [2] and [5]
extern float g_tagTextureMatrix[6];
extern float g_tagTextureOffsets[5][2];
// The positions of the cursor on the cells of a custom tag page and of a tag size page
extern float g_cursorCellOffsets[28][2];
extern float g_gridCellOffsets[28][2];

#endif
