/* JSRF Decompilation: JSRF/Hud/HudLayout.hpp
The tables that the parts of a mission window share (HudLayout.cpp).
*/

#ifndef HUDLAYOUT_HPP
#define HUDLAYOUT_HPP

#include <xtl.h>

// A picture of the sprite sheet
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

// The index of a player's view in a layout table: four views for each number of cameras
#define VIEW_INDEX(player) ((player) + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4)

// The other three corners of a quad from its first. A product given as a size shows that they have no brackets
// (CStaminaGauge).
#define SET_QUAD_SIZE(quad, width, height) \
	(quad)[1].x = width + (quad)[0].x; \
	(quad)[1].y = (quad)[0].y; \
	(quad)[2].x = (quad)[0].x; \
	(quad)[2].y = height + (quad)[0].y; \
	(quad)[3].x = (quad)[1].x; \
	(quad)[3].y = (quad)[2].y

// The part of the texture that a quad shows
#define SET_QUAD_GLYPH(quad, glyph) \
	(quad)[0].u = (glyph).u0; \
	(quad)[0].v = (glyph).v0; \
	(quad)[1].u = (glyph).u1; \
	(quad)[1].v = (glyph).v0; \
	(quad)[2].u = (glyph).u0; \
	(quad)[2].v = (glyph).v1; \
	(quad)[3].u = (glyph).u1; \
	(quad)[3].v = (glyph).v1

#endif
