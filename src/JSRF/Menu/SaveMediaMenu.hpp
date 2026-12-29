/* JSRF Decompilation: JSRF/Menu/SaveMediaMenu.hpp
The titles of the save screens and the places of the items; the class is in CSaveMediaMenu.hpp.
*/

#ifndef SAVEMEDIAMENU_HPP
#define SAVEMEDIAMENU_HPP

#include "CCharacterGridTypes.hpp"   // CharacterGridMenu.hpp (CModel, Motion, Language)
#include "../Effect/CLensFlare.hpp"   // CModel, LightStack
#include "../Hud/CTextBox.hpp"   // drawText
#include "../../MUSASHI/MMatrix.hpp"

#include "CSaveMenu.hpp"

// Title of each save screen by language, indexed by the mode (0x002259D8), the text of the screen
// by language (0x001F9754), and the 13 places of the items and decorations (0x002259F0)
extern char ** g_saveScreenTitles[5];
extern char ** g_saveMediaNames[5];
extern D3DVECTOR g_saveMediaMenuPlaces[13];

#include "CSaveMediaMenu.hpp"

#endif
