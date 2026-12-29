/* JSRF Decompilation: JSRF/Hud/HudLayout.hpp
The tables that the parts of a mission window share (see HudLayout.cpp).
*/

#ifndef HUDLAYOUT_HPP
#define HUDLAYOUT_HPP

#include <xtl.h>

// Texture coordinates of a picture of the sprite sheet
struct HudGlyph {
	float u0;
	float v0;
	float u1;
	float v1;
};

// The pictures of the sprite sheet that have a glyph, a place and a size
enum eHUDGLYPH {
	eHUDGLYPH_SCORE        = 0,
	eHUDGLYPH_TRICKS       = 1,
	eHUDGLYPH_SOULS        = 2,
	eHUDGLYPH_GAUGE        = 4,    // the stamina gauge, 12 further on for more than one camera
	eHUDGLYPH_GAUGEEND     = 5,
	eHUDGLYPH_COLON        = 6,
	eHUDGLYPH_SPEEDFILL    = 7,
	eHUDGLYPH_SPEEDFRAME   = 8,
	eHUDGLYPH_SPEEDOUTLINE = 9,
	eHUDGLYPH_SLASH        = 10,
	eHUDGLYPH_LAP          = 11    // 1st to 4th behind it
};
extern HudGlyph g_hudGlyphs[18];
extern float g_hudGlyphPositions[18][2];
extern float g_hudGlyphSizes[18][2];

// The digits, small and large
extern HudGlyph g_hudDigitGlyphs[10];
extern HudGlyph g_hudLargeDigitGlyphs[10];

// Where a sprite sits, by the number of cameras and the player
extern D3DVECTOR g_spriteOrigins[5][4];
// Where the rows of text sit
extern float g_textRowPositions[5][2];

#endif
