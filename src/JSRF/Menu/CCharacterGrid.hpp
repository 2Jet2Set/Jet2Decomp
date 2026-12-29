/* JSRF Decompilation: JSRF/Menu/CCharacterGrid.hpp
CCharacterGrid, the character grid of the versus menu: 24 cells, up to four players who move a cursor over
them, and the quads that draw the frame, the cursor lines and the labels.
*/
#ifndef CCHARACTERGRID_HPP
#define CCHARACTERGRID_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/CQuadBatch.hpp"


// One of the 24 cells
struct MenuCell {
	UINT id;               // 0x00, also the place in the sheet of character pictures (11 per row)
	int  charId;           // 0x04, ePLAYERCHARID
	BOOL unlocked;         // 0x08
	int  selectedBy;       // 0x0C, the player whose cursor is here, or -1
	int  neighbour[4];     // 0x10, to the right, to the left, above and below
	DWORD picked;          // 0x20, a player has picked this cell
	DWORD sound;           // 0x24, of eSFXFILE_SE_GRG, when it is picked
};

struct CCharacterGrid : CDrawBase {
	// The entries of the confirm menu
	enum {
		CHOICE_YES,
		CHOICE_NO,
		CHOICE_GRAFFITI // changes the graffiti to use
	};

	// How the next cell is looked for
	enum {
		SEARCH_LOOK    = 1 << 30, // moves nothing
		SEARCH_IN_LINE = 1 << 31  // of the row or the column only
	};

	enum {
		STATE_START = 0,      // goes to STATE_WAIT_MENU
		STATE_PICK = 2,       // the players move their cursors and pick cells
		STATE_CONFIRM = 3,    // everyone picked: the confirm menu (choice)
		STATE_FINISH = 4,     // leaves for the next menu
		STATE_WAIT_MENU = 6,  // until the versus menu shows this page
		STATE_INIT = 7,       // InitMenu, then STATE_PICK
		STATE_BACK = 9,       // leaves for the previous menu
		STATE_PAD_WAIT = 10   // a pad is missing (EnterPadWait)
	};

	DWORD          state;         // 0x98, STATE_*
	DWORD          versusPlayerCount;
	DWORD          ready[4];      // 0xA0, by player: has picked a cell
	DWORD          cursorCellId[4];   // 0xB0, MenuCell::id, by player
	DWORD          cursorCharId[4];   // 0xC0, MenuCell::charId, by player
	DWORD          cursorCell[4]; // 0xD0, by player, -1 for none yet
	DWORD          unused_0xE0;
	int            sharedPadOwner; // 0xE4, the first player with a pad while another waits for it, or -1
	MenuCell   cells[24];     // 0xE8
	void *         positionFiles[3]; // 0x4A8, tables of the garage's file
	CQuadBatch * quads[5];      // 0x4B4
	DWORD          quadsCreated;  // 0x4C8, the quads are made
	int            padWaitPlayer; // 0x4CC, the player whose pad was removed
	DWORD          stateBeforePadWait; // 0x4D0
	float          pulseSpeed;    // 0x4D4
	float          pulse;         // 0x4D8, 0 to 1
	BYTE           colourA;
	BYTE           colourR;       // 0x4DD
	BYTE           colourG;       // 0x4DE
	BYTE           colourB;       // 0x4DF
	UINT           choice;        // 0x4E0, CHOICE_, the entry of the confirm menu
	eACTID         cursorIds[4];  // 0x4E4, CGridCursor, by player
	DWORD          unlockedCount; // 0x4F4
	DWORD          unused_0x4F8[2];
	DWORD          hasPad[4];     // 0x500, by player: the pad is connected
	DWORD          sharesPad[4];  // 0x510, by player: plays on the pad of sharedPadOwner

	void ReleaseQuads();
	UINT ReadMenuButtons();
	void EnterPadWait(int player);
	void SetCharIdGlobals();
	BOOL FindUnreadyPlayer(UINT * out);
	void DrawPadPrompt(float depth);
	void DrawChoiceMenu(float depth);
	void AdvancePulse();
	void UpdateCellUnlocks();
	void GetCellTexMatrix(int cell, float * out);
	void GetCellVTexMatrix(int cell, float * out);
	void SetPlayerPick(int player, int cell, DWORD picked);
	void SetState(DWORD state);
	int MoveCursor(int player, int cell, int direction);
	int MoveCursorRight(int player, int cell, UINT flags);
	int MoveCursorLeft(int player, int cell, UINT flags);
	int MoveCursorUp(int player, int cell, UINT flags);
	int MoveCursorDown(int player, int cell, UINT flags);
	DWORD GetCellId(int cell);
	DWORD GetCellSound(int cell);
	BOOL IsCellUnavailable(int cell);
	BOOL IsEveryPlayerReady();
	DWORD IsSharingPad(int index);
	// The row and the column of a cell in the hexagon of cells: 0 to 6, -1 outside it (rows and columns of 1,
	// 3, 5, 6, 5, 3 and 1 cells)
	int GetCellRow(UINT cell);
	int GetCellColumn(UINT cell);
	// eSYSSOUND
	void PlayMenuSound(UINT soundId);

	CCharacterGrid(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, UINT unused);
	virtual ~CCharacterGrid();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned);
	BOOL ArePadsConnected();
	int SearchCellDown(int player, int cell, UINT flags);
	int SearchNextColumn(int player, int group, BOOL forward);
	int SearchCellRight(int player, int cell, UINT flags);
	int SearchCellLeft(int player, int cell, UINT flags);
	int SearchNextRow(int player, int group, BOOL forward);
	int ClaimStartCell(int player, int index);
	int SearchCellUp(int player, int cell, UINT flags);
	void InitMenu();
};

#endif
