/* JSRF Decompilation: JSRF/Graffiti/GraffitiMenu.hpp
What GraffitiMenu.cpp and the pages of the graffiti menu need.
*/

#ifndef GRAFFITIMENU_HPP
#define GRAFFITIMENU_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Event/ActSequence.hpp"
#include "../Mission/RacePathManager.hpp"   // CModel (CLensFlare.hpp), SET_TEXTURE, rint, IsFadeOver
#include "../Core/CBatchBuffer.hpp"   // SET_TEXTURE_OP
#include "../Menu/CharacterGridMenu.hpp"   // CTrtSoundXbox::PlaySound, drawTextNow
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>
#include "Graffiti.hpp"   // the surfaces, quads and tags of the graffiti code


// The texts of the menu by language
extern char ** g_graffitiMenuTexts[6];

// The other pages of the menu
#include "CGraffitiTagBoard.hpp"
#include "CGraffitiCreator.hpp"
#include "CGraffitiCamera.hpp"

#include "CGraffitiMenu.hpp"

#include "CGraffitiPicker.hpp"

#endif
