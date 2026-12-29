/* JSRF Decompilation: JSRF/Graffiti/GraffitiMenu.hpp
What GraffitiMenu.cpp and the pages need; the classes are in their own headers.
*/

#ifndef GRAFFITIMENU_HPP
#define GRAFFITIMENU_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Event/ActSequence.hpp"
#include "../Mission/RacePathManager.hpp"   // CModel (CLensFlare.hpp), g_texIndexPerStage, rint, IsFadeOver
#include "../Core/CBatchBuffer.hpp"   // g_textureOps
#include "../Menu/CharacterGridMenu.hpp"   // CTrtSoundXbox::PlaySound, drawTextNow
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>
#include "Graffiti.hpp"   // the surfaces, quads and tags of the graffiti code


// Names of the pages by language (char **[6]; 0x00227B18)
extern char ** graffitiMenuStrings[6];

// The other pages of the menu, made by Exec0Default (constructors only)
#include "CGraffitiTagBoard.hpp"
#include "CGraffitiCreator.hpp"
#include "CGraffitiCamera.hpp"

#include "CGraffitiMenu.hpp"

#include "CGraffitiPicker.hpp"

#endif
