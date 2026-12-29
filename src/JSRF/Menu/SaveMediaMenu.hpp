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

// The title of each save screen by mode and language, the text of the screen by language, and the 13 places of the
// items and decorations
extern char ** g_saveScreenTitles[5];
extern char ** g_saveMediaNames[5];
extern D3DVECTOR g_saveMediaMenuPlaces[13];

#include "CSaveMediaMenu.hpp"

#endif
