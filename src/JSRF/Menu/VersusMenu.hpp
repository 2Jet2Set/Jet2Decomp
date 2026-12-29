/* JSRF Decompilation: JSRF/Menu/VersusMenu.hpp
The missions and the default tags of the versus menu; the class is in CVersusMenu.hpp.
*/

#ifndef VERSUSMENU_HPP
#define VERSUSMENU_HPP

#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Core/CBatchBuffer.hpp"   // SET_TEXTURE_OP
#include "CharacterGridMenu.hpp"   // CCharacterGrid
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>
#include "CVersusCamera.hpp"

#include "CVersusModeSelect.hpp"
#include "CVersusTagSelect.hpp"

// The mission of the versus menu
struct SVsMissionId {
	DWORD m_dwChapter;
	DWORD m_dwMissionDigits34;
};
extern SVsMissionId g_VsMissionIDs[111];
extern DWORD g_dwDefaultVsTagIDs[20];

#include "CVersusMenu.hpp"

#endif
