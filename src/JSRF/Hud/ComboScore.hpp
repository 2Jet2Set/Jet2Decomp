/* JSRF Decompilation: JSRF/Hud/ComboScore.hpp
What ComboScore.cpp needs; the class is in CComboScore.hpp.
*/

#ifndef COMBOSCORE_HPP
#define COMBOSCORE_HPP

#include "../Menu/CClearScreen.hpp"   // CMissionWindow, MenuVertex, and CCaption.hpp
#include "CTextBox.hpp"   // drawText, WriteDigits, rint

extern BOOL g_alphaBlendEnabled;

#include "HudQuad.hpp"

// A position in the tables of the glyphs: x, and a y that nothing reads
struct GlyphPosition {
	float x;
	float y;
};

#include "HudLayout.hpp"

#include "CComboScore.hpp"

#endif
