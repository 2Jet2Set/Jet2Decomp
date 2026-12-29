/* JSRF Decompilation: JSRF/Menu/CharacterGridMenu.hpp
The vertices, boxes and labels of the character grid (CCharacterGrid) and its sprite CGridSprite. The versus
menu's pages draw with them too.
*/

#ifndef CHARACTERGRIDMENU_HPP
#define CHARACTERGRIDMENU_HPP

#include "../Event/Action.hpp"
#include "../Files/SaveData.hpp"
#include "../Core/CBatchBuffer.hpp" // g_texIndexPerStage
#include <xtl.h>
#include "../Hud/HudLayout.hpp"   // g_spriteOrigins

#include "../Effect/CLightingAction.hpp"
#include "../Hud/CTextRenderer.hpp"
#include "../../MUSASHI/MMath.hpp"

// A vertex of the quads and lines of the menus
struct MenuVertex {
	float x;
	float y;
	DWORD colour;
	DWORD specular;
	float u;
	float v;
};

#include "../../MUSASHI/CQuadBatch.hpp"

// A box of the choice menu by two corners
struct MenuBox {
	float x0;
	float y0;
	float x1;
	float y1;
};

// Of g_padPromptLabels: shown in its language and to its owner (-1: to all); a language of -1 ends the table
struct MenuLabel {
	int    language;
	int    owner;
	char * text;
};

// By direction: right, left, up, down
struct CCharacterGrid;
typedef int (CCharacterGrid::* MenuMoveFunc)(int player, int cell, UINT flags);
extern MenuMoveFunc g_gridMoveFuncs[];
// The frames to the next repeat of a direction that is held
extern UINT g_menuRepeatFrames;

#include "CCharacterGrid.hpp"

// A picture of the versus menu's page of characters (vtable 0x001CCA38). kind says which file it is from: 1
// CHARICON, 2 MAP, 3 GARAGE, any other SPRNORM
struct SpriteTexMatrix {
	float values[6];
};
#include "../Effect/CLensFlare.hpp"
#include "../Player/Motion.hpp"
// The kind of file that a sprite is taken from (CSpriteChild, CGridSprite)
enum eSPRITEFILE {
	eSPRITEFILE_SPRNORM,
	eSPRITEFILE_CHARICON,
	eSPRITEFILE_MAP,
	eSPRITEFILE_GARAGE
};

struct CGridSprite : CActBase {
	enum {
		ANIM_NEW,
		ANIM_PLAYS
	};

	enum {
		FLAG_LIT = 1 << 31 // from the front
	};

	int              flags;
	DWORD            unused_0x48;
	D3DVECTOR        basePosition;
	DWORD            pad_0x58[2];
	D3DVECTOR        offset;
	D3DVECTOR        rotation;
	D3DVECTOR        scale;
	float            depth;
	DWORD            kind;
	DWORD            group;
	DWORD            spriteId;
	DWORD            animId;
	CModel * image;
	Motion * anim;
	float            animFrame;
	DWORD            unused_0xA4;
	DWORD            animState;
	DWORD            unused_0xAC;
	SpriteTexMatrix texMatrix;
	BOOL             hasTexMatrix;

	CGridSprite(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, UINT fileGroup, UINT spriteFile,
		int animFile, D3DVECTOR * translation, D3DVECTOR * rotationIn, D3DVECTOR * scaleIn, SpriteTexMatrix * source,
		float depthBias, int flagBits);
	virtual ~CGridSprite();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause() { Exec0Default(); }
	void DrawListEvent         (unsigned phase) { DrawListDefault(phase); }
	void DrawListCoveredPause  (unsigned phase) { DrawListDefault(phase); }
	void DrawListFreezeCam     (unsigned phase) { DrawListDefault(phase); }
	void DrawListUncoveredPause(unsigned phase) { DrawListDefault(phase); }
};

#include "../Sound/CTrtSoundXbox.hpp"

#endif
