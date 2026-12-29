/* JSRF Decompilation: JSRF/Menu/VersusTagSelectStart.hpp
CVersusTagCamera, the camera of the versus menu's tags, and the tables of CVersusTagSelect
(CVersusTagSelect.hpp).
*/

#ifndef VERSUSTAGSELECTSTART_HPP
#define VERSUSTAGSELECTSTART_HPP

#include <string.h>
#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Core/CBatchBuffer.hpp"   // SET_TEXTURE_OP
#include "CharacterGridMenu.hpp"   // CCharacterGrid::PlayMenuSound, CTrtSoundXbox::PlaySound, drawTextNow
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>

#include "../Mission/CProgress.hpp"

#include "CVersusMenu.hpp"
#include "../Mission/CProgressObject.hpp"

// The controller of each player (four ints) and the viewport (a D3DRECT)
extern int g_playerControllers[4];
extern D3DRECT g_versusViewport;
// The digits (ten strings)
extern char * g_fullWidthDigits[10];
// The kind of tag of each entry of the kind row (ten per set)
extern UINT g_kindRowTypes[];
// The names of the kinds of tag drawn on the rows
extern char * g_tagTypeNames[];
// The first pick of each player for each kind (five per player)
extern int g_defaultSelected[];
// The name of the save game of the tag in a slot: "GRAFFITI" and three digits
extern WCHAR g_vsSaveGameName[16];

// The camera of CVersusTagSelect: a fixed view of the tags
struct CVersusTagCamera : CDrawBase {
	D3DVECTOR eye;     // 0x98, 0, 0, 0
	D3DVECTOR target;  // 0xA4, 0, 0, 3000.0

	CVersusTagCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CVersusTagCamera();
	virtual void DrawListDefault(unsigned phase);

	void InitView();
};

#include "CVersusTagSelect.hpp"

#endif
