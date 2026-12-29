/* JSRF Decompilation: JSRF/Mission/CMissionWindow.hpp
CMissionWindow (vtable 0x001D2020), the window of one player or of all of them. It makes and deletes the parts
of the HUD, keeps a list of markers that follow points and a list of models to draw, and answers its parts'
questions about the camera and the player.
*/

#ifndef CMISSIONWINDOW_HPP
#define CMISSIONWINDOW_HPP

#include "../Hud/CCaption.hpp"   // CModel, FileGet

// A CTargetMarker that follows a point
struct SpriteSlot {
	int    kind;       // 0x00, -1 when free
	eACTID id;         // 0x04, the action of the sprite, -1 when none
	int    key;        // 0x08, the key that AddSprite looked it up by
	DWORD  unused_0x0C;
};

// A 4x4 matrix of floats, copied as a block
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

struct CMissionWindow : CActBase {
	// windowFlags
	enum {
		WINDOW_MENU_CLOSED       = 1 << 28, // by the window
		WINDOW_EXIT_SHOWN        = 1 << 29, // the sign of an exit
		WINDOW_MENU_GONE         = 1 << 30,
		WINDOW_CLEAR_SCREEN_GONE = 1 << 31
	};

	// playerBubbleFlags: which CPlayerBubble is on
	enum {
		BUBBLE_START   = 1 << 29,
		BUBBLE_TALK    = 1 << 30,
		BUBBLE_TAGSIZE = 1 << 31
	};

	// The actions of the parts it has made, eACTID_NOTINDEXED when absent:
	//  0 CSpeedGauge    1 CStaminaGauge   2 CTagStaminaGauge  3 CItemPicture     4 CCanCounter     5 CPlayerBubble 0
	//  6 CScoreCounter  7 CCaption 8      8 CCaption 9        9 CDirectionArrow  10 CRacePlace     11 CLapCounter
	// 12 CNumberPair   13 CPlayerBubble 1 14 CPlayerBubble 2  15 CDirectionArrow 16 CCaption       17 CCountdown
	// 18 CClearScreen  19 CMissionEndMenu 20 CTrickName       21 CTrickCounter   22 CComboScore    23 CSoulNumber
	eACTID           parts[24];     // 0x44
	SpriteSlot sprites[16];   // 0xA4
	QueuedModel  models[0x40];  // 0x1A4
	UINT   modelCount;      // 0x16A4
	int    exitName;         // the exit name whose marker is shown, -1 none
	DWORD  partFlags;      // eWINDOWPART, the parts that are on
	DWORD  playerBubbleFlags;      // BUBBLE_...
	DWORD  unused_0x16B4;
	eACTID cameraId;      // id of the camera object (PlayerCamera) of the player
	DWORD  controller;      // the controller of the player
	int    pad;      // CPlayer::controllerIndex of the player
	int    comboCount;
	int    numberValue;
	int    trickScore;
	int    multiplier;
	int    comboScore;
	BYTE   pad_0x16D8[4];
	int    trick;
	int    trickKind;
	BYTE   pad_0x16E4[0x16F0 - 0x16E4];
	int    shownKind;      // the kind of the clear screen or the menu shown
	int    lastClearType;
	DWORD  unused_0x16F8;
	DWORD  unused_0x16FC;
	// 0x80000000: the clear screen is gone, 0x50000000: the menu is gone, 0x20000000: an exit's sign is shown
	DWORD  windowFlags;
	DWORD  menuEntry;      // set by CMissionEndMenu::CloseMenu

	CMissionWindow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID cameraId);
	virtual ~CMissionWindow();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	// Inline slots (the Exec0 passes of the other states call Exec0Default)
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

#endif
