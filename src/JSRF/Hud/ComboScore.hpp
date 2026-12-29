/* JSRF Decompilation: JSRF/Hud/ComboScore.hpp
Declarations for the object at 0x000FFB90 (see ComboScore.cpp): the action
CComboScore (vtable 0x001D1CB0), the trick score, the multiplier and the combo score shown in a player's window, three groups of digit sprites and a
label.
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
