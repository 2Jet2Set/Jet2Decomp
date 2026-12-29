/* JSRF Decompilation: JSRF/Menu/VersusTagSaves.cpp
CVersusTagSelect: the input of the players and the reading of the tags from the saves.
*/

#include <string.h>
#include "CVersusTagCamera.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x0022C718
int g_defaultSelected[20] = { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3 };

// Address: 0x0022C768
char * g_tagTypeNames[10] = {
	"\201@\202r\202r",
	" \201@\202r",
	" \201@\202l",
	" \201@\202k",
	"\201@\202w\202k",
	"EDIT-SS",
	"EDIT-\202r",
	"EDIT-\202l",
	"EDIT-\202k",
	"EDIT-XL"
};

// Address: 0x0022C790
char * g_fullWidthDigits[10] = {
	"\202O",
	"\202P",
	"\202Q",
	"\202R",
	"\202S",
	"\202T",
	"\202U",
	"\202V",
	"\202W",
	"\202X"
};

// Address: 0x0022C7B8
UINT g_kindRowTypes[20] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 5, 0, 5, 0, 5, 0, 5, 0, 5 };

// Address: 0x0022C808
MemoryUnitPort g_memoryUnitPorts[8] = {
	{ 0, 0 },
	{ 0, 1 },
	{ 1, 0 },
	{ 1, 1 },
	{ 2, 0 },
	{ 2, 1 },
	{ 3, 0 },
	{ 3, 1 }
};

// Address: 0x0022C848
DWORD g_tagLevelBytesCopy[20] = {
	0x800, 0x10000, 0x8000, 0x4000, 0x800, 0x10000, 0x8000, 0x4000,
	0xc00, 0x80000, 0x40000, 0x20000, 0x1000, 0x80000, 0x40000, 0x20000,
	0x2000, 0x100000, 0x80000, 0x40000
};

// Address: 0x0022C898
UINT g_tagSurfaceWidths[5] = { 0x20, 0x20, 0x40, 0x40, 0x80 };

// Address: 0x0022C8AC
TagDimensions g_tagDimensions[5] = {
	{ 0x20, 0x20 },
	{ 0x20, 0x20 },
	{ 0x30, 0x20 },
	{ 0x40, 0x20 },
	{ 0x80, 0x20 }
};

// Address: 0x0022C8D4
static char * g_versusSaveFileName[1] = { "\\save.dat" };

// Address: 0x0022C8D8
UINT g_tagPixelBytes[6] = { 0x800, 0x800, 0xc00, 0x1000, 0x2000, 0 };

// Address: 0x0022C8F0
UINT g_tagLevelBytes[5][4] = {
	{ 0x800, 0x10000, 0x8000, 0x4000 },
	{ 0x800, 0x10000, 0x8000, 0x4000 },
	{ 0xc00, 0x80000, 0x40000, 0x20000 },
	{ 0x1000, 0x80000, 0x40000, 0x20000 },
	{ 0x2000, 0x100000, 0x80000, 0x40000 }
};

// Address: 0x0022C940
TagSaveFile g_tagSaveFile = { "\\save.dat", 0, INVALID_HANDLE_VALUE };

// Address: 0x0022C94C
UINT g_tagTextureSizes[5] = { 0x20, 0x20, 0x40, 0x40, 0x80 };

extern VsRect g_sizeMarkRects[5];
// Address: 0x0022C960
VsRect g_sizeMarkRects[5] = {
	{ 55.0f, 42.0f, 64.0f, 51.0f },
	{ 135.0f, 42.0f, 144.0f, 51.0f },
	{ 216.0f, 42.0f, 224.0f, 51.0f },
	{ 310.0f, 42.0f, 319.0f, 51.0f },
	{ 421.0f, 42.0f, 430.0f, 51.0f }
};

// Address: 0x0022C9B0
VsRect g_sizeMarkRectsCopy[5] = {
	{ 55.0f, 42.0f, 64.0f, 51.0f },
	{ 135.0f, 42.0f, 144.0f, 51.0f },
	{ 216.0f, 42.0f, 224.0f, 51.0f },
	{ 310.0f, 42.0f, 319.0f, 51.0f },
	{ 421.0f, 42.0f, 430.0f, 51.0f }
};

// Address: 0x0025C328
BYTE g_tagPixels[8192] = { 0 };

// Address: 0x0025E328
BYTE g_vsTagHeader[16] = { 0 };

// Address: 0x0025E338
WCHAR g_vsSaveGameName[16] = { 0 };

// Address: 0x00135310
// Status: matching
// Draws the number of the picked tag, three digits without leading zeros, or dashes when there is none.
void CVersusTagSelect::DrawTagNumber(int player) {
	float y = (float)player * 102.0f;
	y += 100.0f;   // apart: added above, it would come before the test
	if (this->players[player].tag < 0) {
		drawTextNow(360.0f, y, 5.0f, 0xFFB40000, 0.8f, 0.8f, "-----------");
		return;
	}
	int number = this->players[player].tag + 1;
	int hundreds;
	int tens;
	int ones;
	if (number >= 100) {
		hundreds = number / 100;
		tens = (number - hundreds * 100) / 10;
		ones = number - hundreds * 100 - tens * 10;
	} else {
		hundreds = 0;
		if (number >= 10) {
			tens = number / 10;
			ones = number - tens * 10;
		} else {
			tens = 0;
			ones = number & 0xF;
		}
	}
	drawTextNow(360.0f, y, 5.0f, 0xFFB40000, 0.8f, 0.8f, "\202m\202n.");
	BOOL leading = FALSE;
	if (hundreds > 0) {
		drawTextNow(426.0f, y, 5.0f, 0xFFB40000, 0.8f, 0.8f, g_fullWidthDigits[hundreds]);
		leading = TRUE;
	}
	if (tens > 0 || leading) {

		drawTextNow(446.0f, y, 5.0f, 0xFFB40000, 0.8f, 0.8f, g_fullWidthDigits[tens]);
	}
	drawTextNow(466.0f, y, 5.0f, 0xFFB40000, 0.8f, 0.8f, g_fullWidthDigits[ones]);
}

// Address: 0x001354A0
// Status: matching
// The set of tag kinds: -1 in Graffiti Wars, else 0
inline int CVersusTagSelect::GetKindSet() {
	return (g_lpActMan->GetGlobal(eGLOBAL_VERSUSGAME) != eVERSUSGAME_GRAFFITIWARS) - 1;
}

// Address: 0x001354C0
// Status: matching
// The input of a player in state 2, on the kind of tag: up and down step through its ten entries, right goes
// to the tag (state 4), left to the confirm field (state 1). A direction repeats after 26 frames.
void CVersusTagSelect::ReadKindRowInput(int player) {
	int set = this->GetKindSet();
	int entry = this->players[player].kindEntry;
	VsPlayer * p = &this->players[player];
	int row;
	UINT mask = g_inputs[g_playerControllers[player]].pressedButtonMask;
	if ((mask & ePAD_DOWN) == 0 && this->repeat[player].down <= 0x19) {
		if ((mask & ePAD_UP) == 0 && this->repeat[player].up <= 0x19) {
			if (!(mask & ePAD_RIGHT) && this->repeat[player].right <= 0x19) {
				if ((mask & ePAD_LEFT) == 0 && this->repeat[player].left <= 0x19) {
					return;
				}
				if (this->repeat[player].left > 0x19) {
					this->repeat[player].left = 0x14;
				}
				p->state = PLAYER_CONFIRM;
				this->PlayMenuSound(eSYSSOUND_CURSOR);
				return;
			}
			if (this->repeat[player].right > 0x19) {
				this->repeat[player].right = 0x14;
			}
			this->PlayMenuSound(eSYSSOUND_CURSOR);
			p->state = PLAYER_TAG;
			return;
		}
		if (this->repeat[player].up > 0x19) {
			this->repeat[player].up = 0x14;
		}
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		row = set + 1;
		entry++;
		if (entry > 9) {
			entry = 0;
		}
		p->kindEntry = entry;
		p->type = g_kindRowTypes[entry + row * 10];
		p->tag = -1;
	} else {
		if (this->repeat[player].down > 0x19) {
			this->repeat[player].down = 0x14;
		}
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		row = set + 1;
		entry--;
		if (entry < 0) {
			entry = 9;
		}
		p->kindEntry = entry;
		p->type = g_kindRowTypes[entry + row * 10];
		p->tag = -1;
	}
}

// Address: 0x00135640
// Status: matching
// The input of a player in state 1 (the confirm field): A or start moves on (state 6, sound 0);
// left goes to state 4 and right to state 2, each with the sound 3.
void CVersusTagSelect::ReadConfirmInput(int player) {
	UINT mask = g_inputs[g_playerControllers[player]].pressedButtonMask;
	if ((mask & (ePAD_A | ePAD_START)) == 0) {
		if (!(mask & ePAD_RIGHT) && this->repeat[player].right <= 0x19) {
			if ((mask & ePAD_LEFT) == 0 && this->repeat[player].left <= 0x19) {
				return;
			}
			if (this->repeat[player].left > 0x19) {
				this->repeat[player].left = 0x14;
			}
			this->players[player].state = PLAYER_TAG;
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		} else {
			if (this->repeat[player].right > 0x19) {
				this->repeat[player].right = 0x14;
			}
			this->players[player].state = PLAYER_KIND;
			this->PlayMenuSound(eSYSSOUND_CURSOR);
		}
	} else {
		this->players[player].state = PLAYER_DONE;
		this->PlayMenuSound(eSYSSOUND_OK);
	}
}

// Address: 0x00135710
// Status: matching
// Whether the tag (`driveSlot` is -1 for a tag of the game of the player's kind, else the drive of a custom tag) with
// this number is free: 0 when another player has taken it, else 1.
int CVersusTagSelect::IsTagFree(int driveSlot, int number, int player) {
	for (int other = 0; other < 4; other++) {
		for (int j = 0; j < 5; j++) {
			if (this->tags[other].driveSlot[j] == driveSlot &&
				(driveSlot >= 0 || j == this->players[player].type) &&
				this->tags[other].selected[j] == number &&
				other != player) {
				return 0;
			}
		}
	}
	return 1;
}

// Address: 0x001357A0
// Status: matching
// Draws the name of the kind of tag a player is on, and its number, on the player's row.
void CVersusTagSelect::DrawPlayerRow(int player) {
	// in a local: as an argument it compiles differently
	float y = 100.0f + ((float)player * 102.0f);
	drawTextNow(230.0f, y, 5.0f, 0xFFB40000, 0.8f, 0.8f, g_tagTypeNames[this->players[player].type]);
	this->DrawTagNumber(player);
}

// Address: 0x00135800
// Status: matching
// Searches the table of the tags that were read, from the entry after `from` (before it, if `backwards`),
// round the 0x118 entries, for one that is free (IsTagFree) and has the size `kind` (-1: any);
// returns its number, or -1.
int CVersusTagSelect::FindFreeTag(int driveSlot, UINT kind, int from, int backwards, int player) {
	int position = from;
	if (backwards == 0) {
		position++;
		if (position >= 0x118) {
			position = 0;
		}
	} else {
		position--;
		if (position < 0) {
			position = 0x117;
		}
	}
	for (int n = 0; n < 0x118; n++) {
		if (this->loaded[position]) {
			if (this->IsTagFree(driveSlot, position, player) == 1 && (kind == 0xFFFFFFFF || this->kind[position] == kind)) {
				return position;
			}
		}
		if (backwards == 0) {
			position++;
			if (position >= 0x118) {
				position = 0;
			}
		} else {
			position--;
			if (position < 0) {
				position = 0x117;
			}
		}
	}
	return -1;
}

// Address: 0x001358B0
// Status: matching
// The input of a player in state 4, on the tag: up and down step through the tags of the kind and the custom
// tags of the hard disk, right goes to the confirm field (state 1), left to the kind (state 2).
void CVersusTagSelect::ReadTagListInput(int player) {
	int driveSlot = this->players[player].driveSlot;
	int tag = this->players[player].tag;
	VsPlayer * p = &this->players[player];
	UINT mask = g_inputs[g_playerControllers[player]].pressedButtonMask;
	int direction = 0;
	if ((mask & ePAD_DOWN) || this->repeat[player].down > 0x19) {
		if (this->repeat[player].down > 0x19) {
			this->repeat[player].down = 0x14;
		}
		direction = 1;
		this->PlayMenuSound(eSYSSOUND_CURSOR);
	} else if ((mask & ePAD_UP) || this->repeat[player].up > 0x19) {
		if (this->repeat[player].up > 0x19) {
			this->repeat[player].up = 0x14;
		}
		direction = 2;
		this->PlayMenuSound(eSYSSOUND_CURSOR);
	}
	if (direction != 0) {
		UINT type = p->type;
		if (type >= 5) {
			int kind;
			if (g_lpActMan->GetGlobal(eGLOBAL_VERSUSGAME) != eVERSUSGAME_GRAFFITIWARS) {
				kind = 0;
			} else {
				kind = p->type - 5;
			}
			int position;
			if (direction == 1) {
				position = this->FindFreeTag(driveSlot, kind, tag, 1, player);
			} else {
				position = this->FindFreeTag(driveSlot, kind, tag, 0, player);
			}
			if (position < 0) {
				return;
			}
			UINT positionKind = this->kind[position];
			p->pickedSize = positionKind;
			this->players[player].picked[positionKind] = position;
			p->tag = position;
			this->CopyTagToSurface(player, driveSlot, position);
			this->tags[player].selected[positionKind] = position;
			this->tags[player].driveSlot[positionKind] = driveSlot;
		} else {
			DWORD number = this->tags[player].selected[type];
			for (int tries = 0; tries < 0x1C; tries++) {
				if (direction == 1) {
					number--;
					if ((int)number < 0) {
						number = 0x1B;
					}
				} else {
					number++;
					if ((int)number > 0x1B) {
						number = 0;
					}
				}
				if (g_SaveData.GetSoulCollectedByType((eTAGTYPE)type, number) == 1 && this->IsTagFree(-1, number, player) == 1) {
					this->players[player].picked[type] = number;
					p->tag = number;
					this->tags[player].selected[type] = number;
					this->tags[player].driveSlot[type] = -1;
					return;
				}
			}
		}
	} else {
		if (!(mask & ePAD_RIGHT) && this->repeat[player].right <= 0x19) {
			if ((mask & ePAD_LEFT) == 0 && this->repeat[player].left <= 0x19) {
				return;
			}
			if (this->repeat[player].left > 0x19) {
				this->repeat[player].left = 0x14;
			}
			this->PlayMenuSound(eSYSSOUND_CURSOR);
			p->state = PLAYER_KIND;
			return;
		}
		if (this->repeat[player].right > 0x19) {
			this->repeat[player].right = 0x14;
		}
		p->state = PLAYER_CONFIRM;
		this->PlayMenuSound(eSYSSOUND_CURSOR);
	}
}

// Address: 0x00135B40
// Status: matching
// One step of a player: counts how long each direction is held, then runs the state: 0 start, 1 the confirm
// field, 2 the kind, 4 the tag. A player who is not in the game goes from 0 to 5.
void CVersusTagSelect::StepPlayer(int player) {
	int number = this->players[player].number;
	if (number >= 0) {
		if (g_inputs[g_playerControllers[player]].heldButtonMask & ePAD_UP) {
			this->repeat[player].up++;
		} else {
			this->repeat[player].up = 0;
		}
		if (g_inputs[g_playerControllers[player]].heldButtonMask & ePAD_DOWN) {
			this->repeat[player].down++;
		} else {
			this->repeat[player].down = 0;
		}
		if (g_inputs[g_playerControllers[player]].heldButtonMask & ePAD_LEFT) {
			this->repeat[player].left++;
		} else {
			this->repeat[player].left = 0;
		}
		if (g_inputs[g_playerControllers[player]].heldButtonMask & ePAD_RIGHT) {
			this->repeat[player].right++;
		} else {
			this->repeat[player].right = 0;
		}
	}
	switch (this->players[player].state) {
	case PLAYER_START:
		this->players[player].state = number < 0 ? PLAYER_ABSENT : PLAYER_KIND;
		this->players[player].unused_0x08 = 8;
		this->players[player].picked[4] = -1;
		this->players[player].driveSlot = 8;
		this->players[player].type = 0;
		this->players[player].pickedSize = 0;
		this->players[player].kindEntry = 0;
		this->players[player].tag = -1;
		this->players[player].picked[0] = -1;
		this->players[player].picked[1] = -1;
		this->players[player].picked[2] = -1;
		this->players[player].picked[3] = -1;
		for (int j = 0; j < 5; j++) {
			this->tags[player].driveSlot[j] = -1;
			this->tags[player].selected[j] = g_defaultSelected[player * 5 + j];
			if (this->players[player].number <= 0) {
				this->tags[player].selected[j] = -1;
			}
		}
		return;
	case PLAYER_CONFIRM:
		this->ReadConfirmInput(player);
		return;
	case PLAYER_KIND:
		this->ReadKindRowInput(player);
		return;
	case PLAYER_TAG:
		this->ReadTagListInput(player);
	}
}

// Address: 0x00135D00
// Status: matching
// Names the save game of the tag in `slot`: GRAFFITI and the number slot + 1 in three digits (the WCHAR name
// g_vsSaveGameName that XCreateSaveGame takes). The same text as FormatGraffitiName (FileManager) and
// CGraffitiMenu::MakeSaveName (GraffitiTagSave). The first argument is not used.
void CVersusTagSelect::WriteSaveName(BOOL fromHardDisk, int slot) {
	int number = slot + 1;
	unsigned short hundreds;
	unsigned short tens;
	unsigned short ones;
	if (number >= 100) {
		hundreds = number / 100;
		tens = (number - number / 100 * 100) / 10;
		ones = number - number / 100 * 100 - tens * 10;
	} else {
		hundreds = 0;
		if (number >= 10) {
			tens = number / 10;
			ones = number - tens * 10;
		} else {
			tens = 0;
			ones = number & 0xF;
		}
	}
	g_vsSaveGameName[0] = 'G';
	g_vsSaveGameName[1] = 'R';
	g_vsSaveGameName[2] = 'A';
	g_vsSaveGameName[3] = 'F';
	g_vsSaveGameName[4] = 'F';
	g_vsSaveGameName[5] = 'I';
	g_vsSaveGameName[6] = 'T';
	g_vsSaveGameName[7] = 'I';
	g_vsSaveGameName[8] = hundreds + '0';
	g_vsSaveGameName[9] = tens + '0';
	g_vsSaveGameName[10] = ones + '0';
	g_vsSaveGameName[11] = 0;
}

// Address: 0x00135DF0
// Status: matching
// Reads the tag in slot from the save game on the drive and checks the signatures of its header and pixels
// and the magic 'JSRF'. The signatures 2 to 6 are not checked.
int CVersusTagSelect::ReadTagFile(char drive, int driveSlot, int slot) {
	this->loaded[slot] = 0;
	char root[] = "X:\\";
	root[0] = drive;
	if (driveSlot < 8) {
		this->WriteSaveName(0, slot);
	} else {
		this->WriteSaveName(1, slot);
	}
	char path[304];
	if (XCreateSaveGame(root, g_vsSaveGameName, OPEN_EXISTING, 0, path, 0x104) != ERROR_SUCCESS) {
		return 0;
	}
	for (int i = 0; i < 1; i++) {
		strcpy(path + strlen(path), g_versusSaveFileName[i]);
	}
	HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return 0;
	}
	DWORD sizeHigh;
	DWORD size = GetFileSize(hFile, &sizeHigh);
	if (sizeHigh > 0) {
		CloseHandle(hFile);
		return 0;
	}
	if (size < 0x10) {
		CloseHandle(hFile);
		return 0;
	}
	DWORD read;
	memset(g_vsTagHeader, 0x20, 0x10);
	if (!ReadFile(hFile, g_vsTagHeader, 0x10, &read, NULL)) {
		return 0;
	}
	DWORD signatures[7][5];
	memset(signatures, 0, sizeof signatures);
	for (UINT i = 0; i < 7; i++) {
		if (!ReadFile(hFile, signatures[i], 0x14, &read, NULL)) {
			CloseHandle(hFile);
			return 0;
		}
	}
	if (!ReadFile(hFile, g_tagPixels, g_tagPixelBytes[g_vsTagHeader[0]], &read, NULL)) {
		return 0;
	}
	HANDLE hCalcSig = XCalculateSignatureBegin(0);
	if (hCalcSig == INVALID_HANDLE_VALUE) {
		return 0;
	}
	DWORD computed[5];
	if (XCalculateSignatureUpdate(hCalcSig, g_vsTagHeader, 0x10) != ERROR_SUCCESS) {
		XCalculateSignatureEnd(hCalcSig, NULL);
		CloseHandle(hFile);
		return 0;
	}
	XCalculateSignatureEnd(hCalcSig, (XCALCSIG_SIGNATURE *)computed);
	if (memcmp(signatures[0], computed, sizeof computed) != 0) {
		CloseHandle(hFile);
		return 0;
	}
	hCalcSig = XCalculateSignatureBegin(0);
	if (hCalcSig == INVALID_HANDLE_VALUE) {
		return 0;
	}
	if (XCalculateSignatureUpdate(hCalcSig, g_tagPixels, g_tagPixelBytes[g_vsTagHeader[0]]) != ERROR_SUCCESS) {
		XCalculateSignatureEnd(hCalcSig, NULL);
		CloseHandle(hFile);
		return 0;
	}
	XCalculateSignatureEnd(hCalcSig, (XCALCSIG_SIGNATURE *)computed);
	if (memcmp(signatures[1], computed, sizeof computed) != 0) {
		CloseHandle(hFile);
		return 0;
	}
	CloseHandle(hFile);
	if (g_vsTagHeader[4] != 'J' || g_vsTagHeader[5] != 'S' || g_vsTagHeader[6] != 'R' || g_vsTagHeader[7] != 'F') {
		return 0;
	}
	this->loaded[slot] = 1;
	this->kind[slot] = g_vsTagHeader[0];
	return 1;
}

// Address: 0x00136070
// Status: matching
// Reads only the header and the first signature of the tag in `slot` (no pixels), as ReadTagFile does
// for the hard disk. On success the slot is marked loaded and takes the size of the tag.
int CVersusTagSelect::ReadTagHeader(char drive, int driveSlot, int slot) {
	this->loaded[slot] = 0;
	char root[] = "X:\\";
	root[0] = drive;
	if (driveSlot < 8) {
		this->WriteSaveName(0, slot);
	} else {
		this->WriteSaveName(1, slot);
	}
	char path[304];
	if (XCreateSaveGame(root, g_vsSaveGameName, OPEN_EXISTING, 0, path, 0x104) != ERROR_SUCCESS) {
		return 0;
	}
	for (int i = 0; i < 1; i++) {
		strcpy(path + strlen(path), g_versusSaveFileName[i]);
	}
	HANDLE hFile = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return 0;
	}
	DWORD sizeHigh;
	DWORD size = GetFileSize(hFile, &sizeHigh);
	if (sizeHigh > 0) {
		CloseHandle(hFile);
		return 0;
	}
	if (size < 0x10) {
		CloseHandle(hFile);
		return 0;
	}
	DWORD read;
	memset(g_vsTagHeader, 0x20, 0x10);
	if (!ReadFile(hFile, g_vsTagHeader, 0x10, &read, NULL)) {
		return 0;
	}
	DWORD signatures[7][5];
	memset(signatures, 0, sizeof signatures);
	for (UINT i = 0; i < 1; i++) {
		if (!ReadFile(hFile, signatures[i], 0x14, &read, NULL)) {
			CloseHandle(hFile);
			return 0;
		}
	}
	HANDLE hCalcSig = XCalculateSignatureBegin(0);
	if (hCalcSig == INVALID_HANDLE_VALUE) {
		return 0;
	}
	DWORD computed[5];
	if (XCalculateSignatureUpdate(hCalcSig, g_vsTagHeader, 0x10) != ERROR_SUCCESS) {
		XCalculateSignatureEnd(hCalcSig, NULL);
		CloseHandle(hFile);
		return 0;
	}
	XCalculateSignatureEnd(hCalcSig, (XCALCSIG_SIGNATURE *)computed);
	if (memcmp(signatures[0], computed, sizeof computed) != 0) {
		CloseHandle(hFile);
		return 0;
	}
	CloseHandle(hFile);
	if (g_vsTagHeader[4] != 'J' || g_vsTagHeader[5] != 'S' || g_vsTagHeader[6] != 'R' || g_vsTagHeader[7] != 'F') {
		return 0;
	}
	this->loaded[slot] = 1;
	this->kind[slot] = g_vsTagHeader[0];
	return 1;
}

// Address: 0x00136270
// Status: matching
// Reads the tag in slot from a memory unit (driveSlot 0 to 7, mounted for the call) or the hard disk (8 and
// above). Returns whether it was read.
BOOL CVersusTagSelect::ReadTag(int driveSlot, int slot) {
	int read;
	if (driveSlot < 8) {
		this->WriteSaveName(0, slot);
		DWORD result;
		int port = g_memoryUnitPorts[driveSlot].port;
		int unitSlot = g_memoryUnitPorts[driveSlot].slot;
		if (this->MountMemoryUnit(port, unitSlot, &result) != 1) {
			return FALSE;
		}
		read = this->ReadTagFile(this->mountedDrive, driveSlot, slot);
		this->UnmountMemoryUnit();
	} else {
		this->WriteSaveName(1, slot);
		read = this->ReadTagFile('U', driveSlot, slot);
	}
	return read != 0;
}
