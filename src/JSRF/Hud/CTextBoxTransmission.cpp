/* JSRF Decompilation: JSRF/Hud/CTextBoxTransmission.cpp
CTextBoxTransmission, the transmission window with a text box.
*/

#include <string.h>
#include "CTextBoxTransmission.hpp"
#include "../Effect/CLensFlare.hpp" // LightStack
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// The place of the message box
// Address: 0x0021FD78
static float g_transmissionBoxPosition[2] = { 150.0f, 346.0f };

// Address: 0x0021FD80
float g_unusedBoxPlaces[10] = {
	110.0f, 60.0f, 190.0f, 170.0f, 110.0f, 45.0f,
	110.0f, 386.0f, 110.0f, 386.0f
};

// Address: 0x0025889C
static DJKTransmissionInfo * g_transmissionRows = 0;

// Address: 0x000FB870
// Status: matching
// flagsLeft is the number of flags that a row of type 3 tells.
CTextBoxTransmission::CTextBoxTransmission(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int row, int characterIndex, UINT flagsLeft)
	: CMessageWindow(lpParent, ActID, ActFlag, kind, characterIndex, 0, "test$r", NULL, NULL) {
	StopVoiceLine();
	this->row = row;
	DJKTransmissionInfo * rows = g_djkTransmissionInfo[g_Language.Get()];
	this->state = STATE_NEW;
	this->portrait = g_charPortraitIds[characterIndex];
	this->flagsLeft = flagsLeft;
	this->sprite = NULL;
	g_transmissionRows = rows;
	this->priority = rows[this->row].priority;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->text = NULL;
	if (rows[this->row].text != NULL) {
		this->CopyRowText(this->portrait);
	}
	this->namePosition = this->NamePosition(this->row);
	this->counter = 0;
	this->sound = -1;
	this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0);
	if (this->sprite != NULL) {
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_CULLED, FALSE);
	}
	this->messageBox = eACTID_NOTINDEXED;
}

// Address: 0x000FB300
// Status: matching
CTextBoxTransmission::~CTextBoxTransmission() {
	StopVoiceLine();
	PauseVoiceLine(0);
	if (this->text != NULL) {
		delete[] this->text;
		this->text = NULL;
	}
}

// Address: 0x000FB380
// Status: matching
// Draws the sprite once the message box is there.
void CTextBoxTransmission::DrawListDefault(unsigned phase) {
	if (this->state == STATE_NEW || this->state == STATE_LOADS) {
		return;
	}
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (this->sprite != NULL && this->text != NULL && g_lpActMan->GetAction(this->messageBox) != NULL) {
			g_pMGameGLInterface->SetDepthBias(-25.0f);
			BOOL blend = g_alphaBlendEnabled;
			if (g_alphaBlendEnabled != TRUE) {
				g_alphaBlendEnabled = TRUE;
				g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
			}
			PushMatrix();
			IdentityMatrix();
			TranslateCoord(&this->position.x);
			LightSettings light = *g_lightStack.currentPart;
			light.lightDirection1.x = 0.0f;
			light.lightDirection1.y = 0.0f;
			light.lightDirection1.z = 1.0f;
			light.fogEnable = FALSE;
			light.lightColour = 0xFFFFFF;
			light.ambient = 0;
			g_lightStack.PushPart();
			g_lightStack.SetPart(&light);
			g_lightStack.ApplyPartLights(FALSE);
			TranslateY(1.0f);
			this->sprite->Draw(NULL, 0.0f);
			g_lightStack.PopPart();
			PopMatrix();
			if (g_alphaBlendEnabled != blend) {
				g_alphaBlendEnabled = blend;
				g_pMGameGLInterface->setAlphaBlendEnabled(blend);
			}
			g_pMGameGLInterface->SetDepthBias(0.0f);
		}
		break;
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.5f;
		break;
	}
}

// Address: 0x000FB530
// Status: matching
// Asks the window to end (unless it already ends).
void CTextBoxTransmission::RequestEnd() {
	if (this->state != STATE_ENDS) {
		this->flags |= FLAG_END;
	}
}

// Address: 0x000FB550
// Status: matching
// Asks for another row: the window fades out and then shows it.
void CTextBoxTransmission::RequestRow(int index, int character, UINT flagsLeft) {
	this->nextIndex = index;
	this->nextCharacter = character;
	this->nextFlagsLeft = flagsLeft;
	this->nextPriority = g_transmissionRows[index].priority;
	this->state = STATE_LEAVES;
	StopSoundOfBank(eSFXFILE_PV_BEAT, 1);
	playVoiceLine(0x39);
	PauseVoiceLine(0);
}

// Address: 0x000FB5B0
// Status: matching
UINT CTextBoxTransmission::GetPriority() {
	return this->priority;
}

// Address: 0x000FB5C0
// Status: matching
// Where the player's name ("$p") stands in the text of a row that has one. The same as
// CScrollingTransmission::NamePosition.
int CTextBoxTransmission::NamePosition(int index) {
	char buffer[0x100];
	int result = NAME_NONE;
	int name = -1;
	DJKTransmissionInfo * row = &g_transmissionRows[index];
	if (row->text != NULL && (row->type == eTRANSMISSION_NAME || row->type == eTRANSMISSION_FLAGSLEFT)) {
		char * src = row->text;
		char * dst = buffer;
		char c = *src;
		if (c != 0) {
			int n = 0;
			do {
				if (c == '$') {
					c = src[1];
					if (c == 'p' || c == 'P') {
						*(short *)dst = *(short *)src;
						name = n;
						dst += 2;
						n += 2;
						src += 2;
					} else {
						src += 2;
					}
				} else {
					*dst = c;
					dst++;
					n++;
					src++;
				}
				c = *src;
			} while (c != 0);
		}
		*dst = 0;
		int length = strlen(buffer);
		if (name >= 0) {
			result = name >= length / 2 ? NAME_SECOND_HALF : NAME_FIRST_HALF;
		} else {
			result = NAME_NONE;
		}
	}
	return result;
}

// Address: 0x000FB9F0
// Status: matching
// Starts the voice line, plays the sound and makes the message box, then waits for the voice and the text. When
// another row is asked for, the window is closed first. At the end it tells the manager and deletes the action.
void CTextBoxTransmission::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		if (g_transmissionRows[this->row].type != eTRANSMISSION_SOUND) {
			PauseVoiceLine(1);
			playVoiceLine(g_transmissionRows[this->row].index);
			this->state = STATE_LOADS;
			return;
		}
		this->state = STATE_STARTS;
		break;
	case STATE_LOADS:
		if (GetVoiceLine1State() == eSTREAMSTATE_PLAYS) {
			this->state = STATE_STARTS;
		}
		break;
	case STATE_STARTS: {
		DJKTransmissionInfo * row = &g_transmissionRows[this->row];
		this->counter = 0;
		this->state = STATE_FIRST_SOUND;
		switch (row->type) {
		case eTRANSMISSION_VOICE:
			PauseVoiceLine(0);
			break;
		case eTRANSMISSION_SOUND:
			this->sound = playSound(row->soundBank, row->index, NULL);
			break;
		case eTRANSMISSION_NAME:
			if (this->namePosition == NAME_FIRST_HALF) {
				this->sound = playSound(CharacterSoundFile(this->portrait), CharacterNameSoundIndex(this->portrait), NULL);
			} else if (this->namePosition == NAME_SECOND_HALF) {
				PauseVoiceLine(0);
			}
			break;
		case eTRANSMISSION_FLAGSLEFT:
			this->sound = playSound(CharacterSoundFile(this->portrait), CharacterNameSoundIndex(this->portrait), NULL);
			break;
		}
		if (this->text != NULL) {
			this->flags |= FLAG_WRITE;
			this->messageBox = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CTextBox(this, this->messageBox, eACTFLAG_OPAQUE1, g_transmissionBoxPosition[0], g_transmissionBoxPosition[1], 0xFFFFFF, this->text, 2, 0, 0, 0x20000000);
			new CCharacterIcon(this, eACTID_NOTINDEXED, eACTFLAG_SORTED2, eSPEAKER_DJK);
		}
		break;
	}
	case STATE_FIRST_SOUND: {
		this->counter++;
		int done;
		switch (g_transmissionRows[this->row].type) {
		case eTRANSMISSION_VOICE:
			done = GetVoiceLine1State();
			if (done == eSTREAMSTATE_STOPPED) {
				this->state = STATE_WAITS;
			}
			break;
		case eTRANSMISSION_SOUND:
			done = IsSoundPlaying(this->sound);
			if (done == eSTREAMSTATE_STOPPED) {
				this->state = STATE_WAITS;
			}
			break;
		case eTRANSMISSION_NAME:
			if (this->namePosition == NAME_FIRST_HALF) {
				if (IsSoundPlaying(this->sound) == 0) {
					PauseVoiceLine(0);
					this->state = STATE_SECOND_SOUND;
				}
			} else if (this->namePosition == NAME_SECOND_HALF && GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
				this->sound = playSound(CharacterSoundFile(this->portrait), CharacterEndNameSoundIndex(this->portrait), NULL);
				this->state = STATE_SECOND_SOUND;
			}
			break;
		case eTRANSMISSION_FLAGSLEFT:
			if (IsSoundPlaying(this->sound) == 0) {
				PauseVoiceLine(0);
				this->state = STATE_SECOND_SOUND;
			}
			break;
		}
		if (this->flags & FLAG_NEW_LINE) {
			this->flags |= FLAG_WRITE;
		}
		break;
	}
	case STATE_SECOND_SOUND: {
		this->counter++;
		UINT type = g_transmissionRows[this->row].type;
		if (type == eTRANSMISSION_NAME) {
			if (this->namePosition == NAME_FIRST_HALF) {
				if (GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
					this->state = STATE_WAITS;
				}
			} else if (this->namePosition == NAME_SECOND_HALF) {
				if (IsSoundPlaying(this->sound) == 0) {
					this->state = STATE_WAITS;
				}
			}
		} else if (type == eTRANSMISSION_FLAGSLEFT) {
			if (GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
				playVoiceLine(FlagsLeftLine(this->flagsLeft));
				this->counter = 0x48;
				this->state = STATE_WAITS;
			}
		}
		if (this->flags & FLAG_NEW_LINE) {
			this->flags |= FLAG_WRITE;
		}
		break;
	}
	case STATE_WAITS: {
		CActBase * box = g_lpActMan->GetAction(this->messageBox);
		CActBase * parent = this->getParentAction();
		this->counter++;
		if (box == NULL || parent == NULL) {
			this->state = STATE_ENDS;
			return;
		}
		UINT r = ((CMessageWindowManager *)parent)->WindowState(eMESSAGEWINDOW_TRANSMISSION);
		if (r == eWINDOWSTATE_WAITSLAST) {
			if (this->counter > 0x78 && GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
				this->counter = 0;
				this->state = STATE_ENDS;
			}
		} else if (r == eWINDOWSTATE_WAITS) {
			this->counter = 0;
			this->flags |= FLAG_WRITE;
		} else if (this->counter > 0xB4) {
			if (this->flags & FLAG_NEW_LINE) {
				this->flags |= FLAG_WRITE;   // the flag first: the other way round, the end of state 3 is shared
				this->counter = 0;
			}
		}
		break;
	}
	case STATE_LEAVES: {
		CActBase * parent = this->getParentAction();
		if (parent != NULL) {
			((CMessageWindowManager *)parent)->EndWindowOfKind(eMESSAGEWINDOW_TRANSMISSION);
			this->state = STATE_NEXT_ROW;
		}
		break;
	}
	case STATE_NEXT_ROW:
		if (g_lpActMan->GetAction(this->messageBox) == NULL && GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
			this->row = this->nextIndex;
			this->portrait = g_charPortraitIds[this->nextCharacter];
			this->flagsLeft = this->nextFlagsLeft;
			this->priority = this->nextPriority;
			this->text = NULL;
			if (g_transmissionRows[this->row].text != NULL) {
				this->CopyRowText(this->portrait);
			}
			this->namePosition = this->NamePosition(this->row);
			this->state = STATE_NEW;
			this->flags &= ~(FLAG_DONE | FLAG_END);
		}
		break;
	case STATE_ENDS: {
		CMessageWindowManager * parent = (CMessageWindowManager *)this->getParentAction();
		parent->WindowEnded(eMESSAGEWINDOW_TRANSMISSION);
		SetDelete(this);
		SetDeleteChild(this->m_lpChild);
		break;
	}
	}
}

// Address: 0x000FB680
// Status: matching
// Makes the text to show: "$p" replaced by the character's name, the flags left added for type 3.
void CTextBoxTransmission::CopyRowText(int characterIndex) {
	char buffer[0x100];
	if (g_transmissionRows[this->row].text != NULL) {
		memset(buffer, 0, sizeof(buffer));
		char * dst = buffer;
		char * src = g_transmissionRows[this->row].text;
		char c = *src;
		while (c != 0) {
			WORD ch = c & 0xFF;
			if (ch >= 0x80 && ch < 0xA0) {
				*(short *)dst = *(short *)src;
				dst += 2;
				src += 2;
			} else if (ch == '$') {
				switch (src[1]) {
				case 'P':
				case 'p': {
					int length = strlen(charNames[g_Language.Get()][g_portraitCharIds[characterIndex]]);
					memcpy(dst, charNames[g_Language.Get()][g_portraitCharIds[characterIndex]], length);
					dst += length;
					src += 2;
					break;
				}
				case 'E':
				case 'N':
				case 'R':
				case 'a':
				case 'e':
				case 'n':
				case 'r':
					*(short *)dst = *(short *)src;
					dst += 2;
					src += 2;
					break;
				// another code would not be skipped, and the loop never end; the texts have none
				}
			} else {
				*dst = c;
				dst++;
				src++;
			}
			c = *src;
		}
		if (g_transmissionRows[this->row].type == eTRANSMISSION_FLAGSLEFT) {
			strcpy(dst, g_transmissionRows[FlagsLeftLine(this->flagsLeft)].text);
		}
		int length = strlen(buffer);
		if ((UINT)length < 0x100 && this->text == NULL) {
			this->text = new char[length + 1];
			strcpy(this->text, buffer);
		}
	}
}

// Address: 0x000FB9D0
// Status: matching
// CTextBoxTransmission::`scalar_deleting_destructor', generated with the vtable.
