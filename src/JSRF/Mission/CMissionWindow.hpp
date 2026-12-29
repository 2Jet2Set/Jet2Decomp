/* JSRF Decompilation: JSRF/Mission/CMissionWindow.hpp
Declarations for the object at 0x001074B0-0x001098FF (see CMissionWindow.cpp): the class
CMissionWindow (vtable 0x001D2020, 0x1708 bytes), the window of the mission manager that one
player (the actions 0x115E-0x1161) or all of them (0x1162) see: it makes and deletes the
parts of the HUD (the gauges, the counters, the menus, the clear screens), keeps a list of
sprites that follow points and a list of models that its owner draws, and answers the
questions of the parts about the camera and the player. Its first method is at 0x001077C0.

The parts the window makes are declared where their constructors are (the headers
of the units at 0x000FBFD0-0x0010D820).
*/

#ifndef CMISSIONWINDOW_HPP
#define CMISSIONWINDOW_HPP

#include "../Hud/CCaption.hpp"   // CModel, FileGet

// One of the sixteen sprites that follow a point (16 bytes at 0xA4): a CTargetMarker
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

// One of the models the owner draws (0x54 bytes at 0x1A4, 0x40 of them; AddModel adds one,
// the draw slot shows them all and empties the list)
struct QueuedModel {
	int      layer;       // 0x00, 0 is drawn
	CModel * model;       // 0x04
	Matrix4 matrix;  // 0x08
	float    depthBias;   // 0x48
	DWORD    colour;      // 0x4C
	DWORD    unused_0x50;
};

struct CMissionWindow : CActBase {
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
	DWORD  partFlags;      // the parts that are on (the bits of SetParts)
	DWORD  playerBubbleFlags;      // 0x80000000, 0x40000000, 0x20000000: the three CPlayerBubble are on
	DWORD  unused_0x16B4;
	eACTID cameraId;      // id of the camera object (PlayerCamera) of the player
	DWORD  controller;      // the controller of the player
	int    pad;      // a word of the camera's parent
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
	DWORD  windowFlags;      // flag bits
	DWORD  menuEntry;      // set by CMissionEndMenu::CloseMenu

	CMissionWindow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID cameraId);   // 0x001074B0
	virtual ~CMissionWindow();                                       // 0x00107620, scalar deleting destructor 0x00108820
	virtual void Exec0Default();                                   // 0x00108840
	virtual void DrawListDefault(unsigned phase);                // 0x00107680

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
