/* JSRF Decompilation: JSRF/Menu/CVersusTagSelect.hpp
CVersusTagSelect, the page of the versus menu on which the four players pick the tags they
spray.
*/
#ifndef CVERSUSTAGSELECT_HPP
#define CVERSUSTAGSELECT_HPP

#include "../Event/Action.hpp"

// The tags of a player, by size: where the tag is kept (-1 for a tag of the game, 8, the hard disk, for one
// the player drew) and which one is selected
struct PlayerTags {
	int driveSlot[6];  // 0x00
	int selected[6];   // 0x18
};
// The frames a player has held each direction
struct VsRepeat {
	UINT up;
	UINT down;
	UINT left;
	UINT right;
};

// What a player has picked
struct VsPlayer {
	int   state;       // 0x00, CVersusTagSelect::PLAYER_*
	int   kindEntry;     // 0x04, the entry of the kind row, 0 to 9
	DWORD unused_0x08;        // 0x08, 8 at first
	int   tag;        // 0x0C, the tag picked, -1 none
	int   number;      // 0x10, the number of the player (eGLOBAL_VERSUSNUMBER_PAD1 on), -1 when not in the game
	UINT  type;        // 0x14, eTAGTYPE: 0 to 4 the sizes of the game's tags, from 5 on those the players drew
	UINT  pickedSize;    // 0x18
	int   picked[5];   // 0x1C, by size, -1 none
	DWORD unused_0x30;    // 0x30
	int   driveSlot;   // 0x34, the drive that the custom tags are read from: 8, the hard disk
};

struct CVersusTagSelect : CActBase {
	enum {
		STATE_START,
		STATE_OTHER_PAGE,
		STATE_BEGIN,
		STATE_PICK = 5,
		STATE_BACK,
		STATE_PICKED,
		STATE_SAVE,
		STATE_NO_PAD,
		STATE_QUEUE_TAGS,
		STATE_LOAD_TAGS
	};

	// VsPlayer::state, the field that the player is on
	enum {
		PLAYER_START,
		PLAYER_CONFIRM,
		PLAYER_KIND,
		PLAYER_TAG = 4,
		PLAYER_ABSENT,
		PLAYER_DONE
	};

	DWORD        mountedPort;                // 0x44, of the memory unit that is mounted
	DWORD        mountedSlot;                // 0x48, its slot
	char         mountedDrive;                // 0x4C, its drive letter, 0 for none
	BYTE         pad_0x4D[0x58 - 0x4D];
	DWORD        devices;                 // 0x58, the pads connected (XGetDevices)
	int          missingPad;              // 0x5C, the first player whose pad is missing
	BYTE         pad_0x60[0x64 - 0x60];
	UINT         state;                   // 0x64, STATE_*
	BYTE         pad_0x68[0x6C - 0x68];
	DWORD        unused_0x6C[8];                // 0x6C
	int          hasLoadedTags;                      // 0x8C, the result of reading the hard disk tags, 0 when none is loaded
	BYTE         pad_0x90[0x11C - 0x90];
	BYTE         loaded[0x118];           // 0x11C, set when the tag in the slot was read
	BYTE         kind[0x118];             // 0x234, the size of the tag in the slot
	BYTE         pad_0x34C[0x54C - 0x34C];
	VsPlayer players[4];              // 0x54C
	PlayerTags tags[4];               // 0x62C
	VsRepeat repeat[4];               // 0x6EC
	float        pulseRate;               // 0x72C
	float        pulse;               // 0x730, of the highlight, 0 to 1
	BYTE         pulseAlpha;                     // 0x734
	BYTE         pulseRed;               // 0x735
	BYTE         pulseGreen;
	BYTE         pulseBlue;
	BYTE         highlightAlpha;               // 0x738, of the other highlight, 100 to 255 and back
	BYTE         highlightFading;               // 0x739, set while it goes down
	BYTE         pad_0x73A[0x73C - 0x73A];

	CVersusTagSelect(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CVersusTagSelect();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);

	int  HasAllPads();
	void ResetPicks();
	void StartSelection();
	void AssignFreeTags();
	int  ReadBackInput();
	void DrawTagNumber(int player);
	int  GetKindSet();
	void ReadKindRowInput(int player);
	void ReadConfirmInput(int player);
	int  IsTagFree(int driveSlot, int number, int player);
	void DrawPlayerRow(int player);
	int  FindFreeTag(int driveSlot, UINT kind, int from, int backwards, int player);
	void ReadTagListInput(int player);
	void StepPlayer(int player);
	void WriteSaveName(BOOL fromHardDisk, int slot);

	int  ReadTagFile(char drive, int driveSlot, int slot);
	int  ReadTagHeader(char drive, int driveSlot, int slot);
	BOOL ReadTag(int driveSlot, int slot);
	int  ReadHardDiskTags(int unit);
	int  CopyTagToSurface(int surface, int driveSlot, int slot);
	int  SavePicks();
	void UnmountMemoryUnit();
	int  MountMemoryUnit(DWORD port, DWORD slot, DWORD * result);
	void MakeQuads();
	void ReleaseQuads();
	void MakeTagSurfaces();
	void ReleaseTagSurfaces();
	void DrawSizeMarks(int player);
	void PlayMenuSound(UINT soundId);
	void DrawPlayerBar(int player);
	void DrawBackground();
	void DrawMessageBox();
	void DrawTags(int player);
	void StepPulse();
};

#endif
