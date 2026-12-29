/* JSRF Decompilation: JSRF/Mission/CMissionWindow.hpp
CMissionWindow (vtable 0x001D2020), the window of one player or of all of them. It makes and deletes the parts
of the HUD, keeps a list of markers that follow points and a list of models to draw, and answers its parts'
questions about the camera and the player.
*/

#ifndef CMISSIONWINDOW_HPP
#define CMISSIONWINDOW_HPP

#include "../Hud/CCaption.hpp"   // CModel

// A CTargetMarker for a point
struct SpriteSlot {
	int    kind;       // 0x00, -1 when free
	eACTID id;         // 0x04, the action of the sprite, -1 when none
	int    key;        // 0x08, the key that AddSprite looked it up by
	DWORD  unused_0x0C;
};

struct Matrix4 {
	float m[16];
};

// A model that AddModel has listed for the next draw
struct QueuedModel {
	int      layer;       // 0x00, 0 is drawn
	CModel * model;       // 0x04
	Matrix4 matrix;  // 0x08
	float    depthBias;   // 0x48
	DWORD    colour;      // 0x4C
	DWORD    unused_0x50;
};

// The parts of a mission window (CMissionWindow::SetParts, partFlags and MissionBin::missionFlags[0])
enum eWINDOWPART {
	eWINDOWPART_EXITMARKER    = 1 <<  7,
	eWINDOWPART_COMBOSCORE    = 1 <<  8,
	eWINDOWPART_TAGSTAMINA    = 1 <<  9,
	eWINDOWPART_FLAGMARKER    = 1 << 11,
	eWINDOWPART_STARTBUTTON   = 1 << 12,
	eWINDOWPART_TALK          = 1 << 13, // the talking face over the player
	eWINDOWPART_OBJECTSBEATEN = 1 << 14, // the numbers of what is beaten and of all
	eWINDOWPART_TAGSDONE      = 1 << 15,
	eWINDOWPART_LAPS          = 1 << 16,
	eWINDOWPART_WRONGWAY      = 1 << 17,
	eWINDOWPART_TARGETMARKERS = 1 << 18,
	eWINDOWPART_DISC          = 1 << 19, // the sign of an exit that has no name
	eWINDOWPART_SOULNUMBER    = 1 << 20,
	eWINDOWPART_THROWNMODEL   = 1 << 21, // CFlyingModel, away from the player
	eWINDOWPART_ITEMFLIGHT    = 1 << 22, // CFlyingModel, from the player to its place on the screen
	eWINDOWPART_RACEPLACE     = 1 << 23,
	eWINDOWPART_TAGSIZE       = 1 << 24, // of the graffiti ahead
	eWINDOWPART_SPEED         = 1 << 25,
	eWINDOWPART_CANS          = 1 << 26,
	eWINDOWPART_ITEM          = 1 << 27,
	eWINDOWPART_TRICKNAME     = 1 << 28,
	eWINDOWPART_TRICKCOUNTER  = 1 << 29,
	eWINDOWPART_SCORE         = 1 << 30,
	eWINDOWPART_STAMINA       = 1 << 31
};

// The words of the player that the parts of the window show (CMissionWindow::GetPlayerWord)
enum ePLAYERWORD {
	ePLAYERWORD_STAMINAMAX,
	ePLAYERWORD_STAMINA,
	ePLAYERWORD_SPEEDMAX,
	ePLAYERWORD_SPEED,
	ePLAYERWORD_CANSMAX,
	ePLAYERWORD_CANS,
	ePLAYERWORD_SCORE,
	ePLAYERWORD_FINISHTIME,
	ePLAYERWORD_RANK,
	ePLAYERWORD_LAP,        // from 1
	ePLAYERWORD_TRICKCOUNT,
	ePLAYERWORD_SOULNUMBER,
	ePLAYERWORD_ITEM,
	ePLAYERWORD_TRICKSCORE,
	ePLAYERWORD_MULTIPLIER,
	ePLAYERWORD_COMBOSCORE,
	ePLAYERWORD_PORTRAIT
};

struct CMissionWindow : CActBase {
	// windowFlags
	enum {
		WINDOW_MENU_CLOSED       = 1 << 28, // by the window
		WINDOW_EXIT_SHOWN        = 1 << 29, // the sign of an exit
		WINDOW_MENU_GONE         = 1 << 30,
		WINDOW_CLEAR_SCREEN_GONE = 1 << 31
	};

	// The parts, and the class of each
	enum {
		PART_SPEED,        // CSpeedGauge
		PART_STAMINA,      // CStaminaGauge
		PART_TAGSTAMINA,   // CTagStaminaGauge
		PART_ITEM,         // CItemPicture
		PART_CANS,         // CCanCounter
		PART_TAGSIZE,      // CPlayerBubble
		PART_SCORE,        // CScoreCounter
		PART_DISC,         // CCaption
		PART_WRONGWAY,     // CCaption
		PART_EXITMARKER,   // CDirectionArrow
		PART_RACEPLACE,    // CRacePlace
		PART_LAPS,         // CLapCounter
		PART_NUMBERPAIR,   // CNumberPair
		PART_TALK,         // CPlayerBubble
		PART_STARTBUTTON,  // CPlayerBubble
		PART_FLAGMARKER,   // CDirectionArrow
		PART_FINALLAP,     // CCaption
		PART_COUNTDOWN,    // CCountdown
		PART_CLEARSCREEN,  // CClearScreen
		PART_ENDMENU,      // CMissionEndMenu
		PART_TRICKNAME,    // CTrickName
		PART_TRICKCOUNTER, // CTrickCounter
		PART_COMBOSCORE,   // CComboScore
		PART_SOULNUMBER    // CSoulNumber
	};

	// The markers of SetMarkerPart
	enum {
		MARKER_EXIT,
		MARKER_FLAG
	};

	// The kinds of its sprites (CTargetMarker)
	enum {
		SPRITE_POINT, // of g_pointRegistry
		SPRITE_MARK   // a place to spray, stays there
	};

	// playerBubbleFlags: which CPlayerBubble is on
	enum {
		BUBBLE_START   = 1 << 29,
		BUBBLE_TALK    = 1 << 30,
		BUBBLE_TAGSIZE = 1 << 31
	};

	eACTID           parts[24];     // 0x44, by PART_: the actions that it has made, eACTID_NOTINDEXED when absent
	SpriteSlot sprites[16];   // 0xA4
	QueuedModel  models[0x40];  // 0x1A4
	UINT   modelCount;      // 0x16A4
	int    exitName;         // the exit whose name is shown, -1 for none
	DWORD  partFlags;      // eWINDOWPART, the parts that are on
	DWORD  playerBubbleFlags;      // BUBBLE_*
	DWORD  unused_0x16B4;
	eACTID cameraId;      // the player's PlayerCamera
	DWORD  controller;      // PlayerSetup::controller
	int    pad;      // CPlayer::controllerIndex
	int    comboCount;
	int    numberValue;
	int    trickScore;
	int    multiplier;
	int    comboScore;
	BYTE   pad_0x16D8[4];
	int    trick;
	int    trickKind;
	BYTE   pad_0x16E4[0x16F0 - 0x16E4];
	int    shownKind;      // of the clear screen or the menu that is shown
	int    lastClearType;
	DWORD  unused_0x16F8;
	DWORD  unused_0x16FC;
	DWORD  windowFlags;
	DWORD  menuEntry;      // the entry that was chosen in CMissionEndMenu

	CMissionWindow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID cameraId);
	virtual ~CMissionWindow();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	void Exec0Event()          { Exec0Default(); }
	void Exec0CoveredPause()   { Exec0Default(); }
	void Exec0FreezeCam()      { Exec0Default(); }
	void Exec0UncoveredPause();

	void ForgetPart(int index);
	void MakePopupPart(UINT kind);
	int  GetViewportIndex();
	void SetCameraScreenViewport();
	void SetCameraViewport(D3DRECT * viewport);
	int  IsClearScreenGone();
	int  MenuClosedEntry();
	void CloseClearAndMenu();
	void AddSprite(UINT key, D3DVECTOR * point, int kind);
	void RemoveSprites(UINT key, int kind);
	void SetSpriteSpeed(UINT key, BOOL fast, int kind);
	int  IsSpriteOn(UINT id);
	void StartCanAnimation();
	void StartCanPowerUp(int count);
	void MakeThrowOrFall(int kind, int modelKind, float throwAngle);
	void AddModel(CModel * model, float * matrix, int layer, float depthBias, DWORD colour);
	void SetItemRoulette(int stop);
	BOOL IsItemRouletteDone();
	void CloseHudPart(int index, int state);
	void SetHudPartMask(UINT partIndex, UINT maskBits, BOOL enabled);
	void SetMarkerPart(int kind, UINT entry, D3DVECTOR * point, int enabled);
	void MakeCounter(int kind, int count, int total, int unused);
	int  GetPlayerWord(int selector);
	void SetPlayerWord(UINT field, int val);
	void SetParts(UINT mask, int enabled);
	void CloseWindow();
	void ShowClearScreen(UINT clearType);
	void ShowMenu(int kind);
	void SetSprayCans(UINT cans);
	void SetPartFlags(UINT mask, int enabled);
};

eACTID MakeWindow(CActBase * parent);
void WriteDigits(UINT value, UINT digits, int * out, int fill);

#endif
