/* JSRF Decompilation: JSRF/Menu/GarageMusicPage.hpp
The titles and the credits of the songs; the class is in CGarageMusicPage.hpp.
*/

#ifndef GARAGEMUSICPAGE_HPP
#define GARAGEMUSICPAGE_HPP

#include "CCharacterGridTypes.hpp"   // CharacterGridMenu.hpp (CModel, Motion, Language)
#include "../Effect/CLensFlare.hpp"   // LightStack
#include "../Hud/CTextBox.hpp"   // drawText, TextStringWidth
#include "../../MUSASHI/MMatrix.hpp"

#include "CRoboyMenuFull.hpp"

void setMusic(int id, UINT fadeFrames);

// The titles (0x002254B0) and the credits (0x00225528) of the songs
extern char * g_songTitles[30];
extern char * g_songCredits[30];

#include "CGarageMusicPage.hpp"

#endif
