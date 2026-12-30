/* JSRF Decompilation: JSRF/Graffiti/GraffitiTagEdit.hpp
What GraffitiTagEdit.cpp and the page that picks tags need.
*/

#ifndef GRAFFITITAGEDIT_HPP
#define GRAFFITITAGEDIT_HPP

#include "GraffitiMenu.hpp"   // CGraffitiMenu, CGraffitiPicker, GraffitiPart, CModel, drawTextNow
#include "GraffitiMenuPictures.hpp"
#include "../Mission/CProgressObject.hpp"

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

// What a key writes (g_keyCodes): a glyph, or one of these
enum eKEYCODE {
	eKEYCODE_NONE          = 800,   // the codes below are glyphs
	eKEYCODE_LETTERS,               // the three pages
	eKEYCODE_KANA,
	eKEYCODE_PICTURES,
	eKEYCODE_END,
	eKEYCODE_DELETE,
	eKEYCODE_NEXT          = 0x328, // the letter to write
	eKEYCODE_PREVIOUS,
	eKEYCODE_SPACE,
	eKEYCODE_VOICED        = 0x334, // the voicing marks
	eKEYCODE_HALFVOICED,
	eKEYCODE_GAPLEFTOFKEY  = 0x384, // the cursor goes on to the key
	eKEYCODE_GAPRIGHTOFKEY,         // and back to it
	eKEYCODE_GAP
};

// The key under the cursor by keyboardPage, keyboardRow and keyboardColumn, and for each key its model and
// what it writes on each of the three pages
extern int g_keyboardLayout[][4][18];
extern int g_keyCodes[][4];

// Whether a kana takes the voicing mark
inline BOOL GraffitiPartTakesVoicingMark(int id, int voicingMark) {
	return (voicingMark == eVOICINGMARK_VOICED &&
		((id >= eGLYPH_KA && id <= eGLYPH_KO) || (id >= eGLYPH_SA && id <= eGLYPH_SO) || (id >= eGLYPH_TA && id <= eGLYPH_TO))) ||
		(id >= eGLYPH_HA && id <= eGLYPH_HO);
}

// The blink of the cursor: the level goes from 0x60 to 0xFF and back, the frame from 0 to 0x3F
extern UINT g_cursorBlinkLevel;
extern int  g_cursorBlinkRising;
extern BYTE g_cursorBlinkFrame;
// By tag size: the model shown when all the kana are selected
extern int  g_allPartsModels[];

// The buffers of the page that picks a graffiti
extern WORD * g_tagBufferSS;
extern WORD * g_tagBufferS;
extern WORD * g_tagBufferM;
extern WORD * g_tagBufferL;
extern WORD * g_tagBufferXL;

// The kind of a glyph, an eKEYBOARDPAGE, or -1 for none. The pictures have no fonts.
inline int GraffitiPartKind(int id) {
	if (id < eGLYPH_COUNT && id >= 0) {
		if (id >= eGLYPH_PICTURES) {
			return eKEYBOARDPAGE_PICTURES;
		}
		return id >= eGLYPH_KANA;
	}
	return -1;
}

#include "../Mission/CProgress.hpp"

extern char * g_tagNamesJapanese[140];
extern char * g_tagNamesEnglish[140];
// By language, then by kind of tag; [7] and [8] are shown while it saves
extern char ** g_pageCaptionRows[6];
// By player and size
extern int g_defaultTags[4][5];
// Of the five tag files and their buffers, g_tagBufferSS to g_tagBufferXL
extern DWORD g_tagBufferSizes[5];
// A tag file
struct GraffitiTagFile {
	char * path;
	DWORD  unused_0x04[11];
};
extern GraffitiTagFile g_tagFiles[5];

// The texture matrix of the tag pages, and by tag size the offsets that go to [2] and [5]
extern float g_tagTextureMatrix[6];
extern float g_tagTextureOffsets[5][2];
// The positions of the cursor on the cells of a custom tag page and of a tag size page
extern float g_cursorCellOffsets[28][2];
extern float g_gridCellOffsets[28][2];

#endif
