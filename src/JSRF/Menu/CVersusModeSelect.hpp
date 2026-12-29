/* JSRF Decompilation: JSRF/Menu/CVersusModeSelect.hpp
CVersusModeSelect, the page of the versus menu (action 0x1DE9) on which the players pick the kind of game, the
game, the stage, who plays and the teams.
*/
#ifndef CVERSUSMODESELECT_HPP
#define CVERSUSMODESELECT_HPP

#include "../Event/Action.hpp"


// A button of the page (0x14 bytes, 28 of them at 0x68): the rectangle it is drawn in and how it looks
struct VsModeButton {
	int x0;        // 0x00
	int y0;        // 0x04
	int x1;        // 0x08
	int y1;        // 0x0C
	int look;      // 0 plain, 1 pulsing (under the cursor), 2 red (chosen), 3 covered in teal,
	               // 4 shaded in black, 5 shaded in teal, 6 teal
};

// What the quads (the COM objects of the device) are made from: 0x3A of them at 0x2CC
struct CVersusModeSelect : CActBase {
	enum {
		STATE_START,
		STATE_OTHER_PAGE,
		STATE_PICKED,
		STATE_CANCELLED,
		STATE_BACK,       // from the next page
		STATE_FADE_IN,
		STATE_FADE_OUT,
		STATE_PICK,
		STATE_NO_PAD = 10
	};

	// What is picked, the values of step
	enum {
		STEP_KIND,
		STEP_GAME,
		STEP_STAGE,
		STEP_PLAYERS,
		STEP_TEAMS
	};

	// VsModeButton::look
	enum {
		LOOK_PLAIN,
		LOOK_PULSING,    // under the cursor
		LOOK_RED,        // chosen
		LOOK_COVERED,    // in teal
		LOOK_BLACK,      // shaded
		LOOK_TEAL_SHADE,
		LOOK_TEAL
	};

	UINT             step;                 // 0x44, 0-4: what is picked now
	UINT             buttons;              // 0x48, the pad buttons (all four pads merged by MergePadButtons)
	union {                                // the picks of steps 0 to 4, cleared together
		struct {
			UINT kind;                     // 0x4C
			UINT game;                     // 0x50
			UINT stage;                    // 0x54
			UINT playerCount;              // 0x58
			UINT teams;                    // 0x5C
		};
		UINT picks[5];
	};
	UINT             stageMask;             // 0x60, the bits of the entries that can be picked
	int              padWaitKind;                   // 0x64
	VsModeButton rects[28];            // 0x68
	DWORD            pads[4];              // 0x298, the pads that are connected (XGetDevices bits 1, 2, 4, 8)
	UINT             padCount;             // 0x2A8
	DWORD            repeatDelay;            // 0x2AC
	int              state;                // 0x2B0, 0-10, Exec0Default
	float            pulseRate;            // 0x2B4
	float            pulse;                // 0x2B8, 0 to 1
	BYTE             colour[4];            // 0x2BC
	Motion * motion;               // 0x2C0, FileGet(eFILETYPE_GARAGE, 1, 3, 0)
	CModel * model;                  // 0x2C4, FileGet(eFILETYPE_GARAGE, 1, 2, 0xD), drawn with the motion
	float            frame;                // 0x2C8
	CQuadBatch *   quads[0x3A];          // 0x2CC
	DWORD            created;              // 0x3B4, set while the quads exist
	DWORD            players[4];           // 0x3B8
	int              firstPlayer;            // 0x3C8
	int              secondPlayer;            // 0x3CC
	int              lastStage;            // 0x3D0
	int              drawnStage;               // 0x3D4
	UINT             fadeAlpha;            // 0x3D8
	int              fadingOut;            // 0x3DC

	CVersusModeSelect(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);   // size 0x3E0
	virtual ~CVersusModeSelect();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned drawPass);

	void MergePadButtons();
	void MakeQuads();
	void ReleaseQuads();
	void LayoutButtons();
	void SetButtonLooks();
	void DrawMotionSprite(float z);
	void DrawLabels(float z);
	void DrawTeamSlots(float z);
	void DrawPlayerNumbers(float z);
	void DrawBackdrop(float z);
	void DrawButtonHighlights(float z);
	void DrawButtonShades(float z);
	void DrawStagePicture(float z);
	void DrawPanelShades(float z);
	void DrawPadNotice(float z);
	int  ReadPads();
	void StepPulse();
	void SetGameGlobals();
	void ReadKindInput();
	void ReadGameInput();
	void ReadStageInput();
	void ReadJoinInput();
	int  ReadTeamsInput();
	void PlayMenuSound(UINT soundId);   // plays sound soundId (kind 8)
};

#endif
