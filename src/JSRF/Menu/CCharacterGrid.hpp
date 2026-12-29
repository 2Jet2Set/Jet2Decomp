/* JSRF Decompilation: JSRF/Menu/CCharacterGrid.hpp
CCharacterGrid, the character grid of the versus menu: 24 cells, up to four players who move a cursor over
them, and the quads that draw the frame, the cursor lines and the labels.
*/
#ifndef CCHARACTERGRID_HPP
#define CCHARACTERGRID_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/CQuadBatch.hpp"


// One of the 24 cells of the menu, 0x28 bytes at menu + 0xE8
struct MenuCell {
	UINT id;               // 0x00, also the place in the sheet of character pictures (11 per row)
	int  charId;           // 0x04, ePLAYERCHARID handed to IsCharacterUnlocked
	BOOL unlocked;         // 0x08
	int  selectedBy;       // 0x0C, player holding the cursor here, or -1
	int  neighbour[4];     // 0x10, cell to the right, to the left, above and below
	DWORD picked;          // 0x20, a player has picked this cell
	DWORD sound;           // 0x24, sound index played in SE_GRG when it is picked
};

struct CCharacterGrid : CDrawBase {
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
		STATE_WAIT_MENU = 6,  // until the versus menu is in its state 2
		STATE_INIT = 7,       // InitMenu, then STATE_PICK
		STATE_BACK = 9,       // leaves for the previous menu
		STATE_PAD_WAIT = 10   // a pad is missing (EnterPadWait)
	};

	DWORD          state;         // 0x98, one of the STATE_ values
	DWORD          versusPlayerCount;
	DWORD          ready[4];      // 0xA0, per player: has picked a cell (SetCellPicked, IsEveryPlayerReady)
	DWORD          cursorCellId[4];   // 0xB0, cell id under each player's cursor
	DWORD          cursorCharId[4];   // 0xC0, character id under each player's cursor
	DWORD          cursorCell[4]; // 0xD0, cell of each player's cursor (-1: none yet)
	DWORD          unused_0xE0;
	int            sharedPadOwner; // 0xE4, first player with a pad when a player waits for one to be handed over, or -1
	MenuCell   cells[24];     // 0xE8
	void *         positionFiles[3]; // 0x4A8, files from FileGet(eFILETYPE_GARAGE, 1, 4, 1..3)
	CQuadBatch * quads[5];      // 0x4B4
	DWORD          quadsCreated;  // 0x4C8, quads[] holds objects
	int            padWaitPlayer; // 0x4CC, player whose pad was removed
	DWORD          stateBeforePadWait; // 0x4D0
	float          pulseSpeed;    // 0x4D4, speed of the highlight pulse
	float          pulse;         // 0x4D8, pulse position, 0..1
	BYTE           colourA;
	BYTE           colourR;       // 0x4DD
	BYTE           colourG;       // 0x4DE
	BYTE           colourB;       // 0x4DF
	UINT           choice;        // 0x4E0, selected entry of the confirm menu (0-2)
	eACTID         cursorIds[4];  // 0x4E4, action ids of the CGridCursor of each player
	DWORD          unlockedCount; // 0x4F4, cells with a character unlocked
	DWORD          pad_0x4F8[2];
	DWORD          hasPad[4];     // 0x500, per player: the player's pad is connected
	DWORD          sharesPad[4];  // 0x510, per player: plays on a pad handed over by sharedPadOwner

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
	// Plays the sound of the system file eSFXFILE_SYS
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
