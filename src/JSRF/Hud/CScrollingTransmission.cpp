/* JSRF Decompilation: JSRF/Hud/CScrollingTransmission.cpp
CScrollingTransmission, the transmission window with a scrolling line.
*/

#include <string.h>
#include "CScrollingTransmission.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x00258898
static DJKTransmissionInfo * g_transmissionTable;

// Address: 0x000FAB60
// Status: matching
CScrollingTransmission::CScrollingTransmission(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int kind, int row, int characterIndex, UINT flagsLeft)
	: CMessageWindow(lpParent, ActID, ActFlag, kind, characterIndex, 0, "test$r", NULL, NULL) {
	StopVoiceLine();
	this->row = row;
	DJKTransmissionInfo * rows = g_djkTransmissionInfo[g_Language.Get()];
	this->state = STATE_NEW;
	this->portrait = g_charPortraitIds[characterIndex];
	this->flagsLeft = flagsLeft;
	this->sprite = NULL;
	g_transmissionTable = rows;
	this->priority = rows[this->row].priority;
	this->count = 0;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->text = NULL;
	float w = 0.0f;
	if (rows[this->row].text != NULL) {
		w = this->CopyRowText(this->portrait);
	}
	this->width = w + 475.0f;
	this->rate = 1.0f / FSat(w, 130.0f, 260.0f);
	this->t = 0.0f;
	this->namePosition = this->NamePosition(this->row);
	g_lpActMan->GetGlobal(eGLOBAL_VERSUSPLAYERS);
	int cameras = g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED);
	this->view.x2 = 0x246;
	this->view.x1 = 0x6B;
	this->x = 582.0f;
	if (cameras > 2) {
		this->y = 225.0f;
		this->offsetY = -24.0f;
		this->view.y1 = 0xE1;
		this->view.y2 = 0x100;
	} else {
		this->y = 408.0f;
		this->offsetY = -42.1f;
		this->view.y1 = 0x198;
		this->view.y2 = 0x1B7;
	}
	this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xEE);
	if (this->sprite != NULL) {
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_CULLED, FALSE);
	}
}

// Address: 0x000FA500
// Status: matching
CScrollingTransmission::~CScrollingTransmission() {
	StopVoiceLine();
	PauseVoiceLine(0);
	if (this->text != NULL) {
		delete[] this->text;
		this->text = NULL;
	}
}

// Address: 0x000FA580
// Status: matching
// Draws the text, scrolled to the left and clipped by the viewport, under the sprite of the window.
void CScrollingTransmission::DrawListDefault(unsigned phase) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		if (this->sprite != NULL && this->text != NULL) {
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
			TranslateY(this->offsetY);
			this->sprite->Draw(NULL, 0.0f);
			g_pMGameGLInterface->setViewport(&this->view);
			D3DVECTOR at;
			at.x = this->x - this->t * this->width;
			at.y = this->y;
			drawTextNow(at.x, at.y, 1.1f, 0xFFFFFFFF, 1.0f, 1.0f, this->text);
			D3DRECT screen;
			screen.x1 = 0;
			screen.y1 = 0;
			screen.x2 = 640;
			screen.y2 = 480;
			g_pMGameGLInterface->setViewport(&screen);
			g_lightStack.PopPart();
			PopMatrix();
			if (g_alphaBlendEnabled != blend) {
				g_alphaBlendEnabled = blend;
				g_pMGameGLInterface->setAlphaBlendEnabled(blend);
			}
		}
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.5f;
		break;
	}
}

// Address: 0x000FA780
// Status: matching
// Asks for another row: the window fades out and then shows it.
void CScrollingTransmission::RequestRow(int index, int character, UINT flagsLeft) {
	this->nextIndex = index;
	this->nextCharacter = character;
	this->nextFlagsLeft = flagsLeft;
	this->nextPriority = g_transmissionTable[index].priority;
	this->state = STATE_LEAVES;
	playVoiceLine(0x39);
	PauseVoiceLine(0);
}

// Address: 0x000FA7D0
// Status: matching
UINT CScrollingTransmission::GetPriority() {
	return this->priority;
}

// Address: 0x000FA7E0
// Status: matching
// Where the player's name ("$p") stands in the text of a row that has one.
int CScrollingTransmission::NamePosition(int index) {
	char buffer[0x100];
	int result = NAME_NONE;
	int name = -1;
	DJKTransmissionInfo * row = &g_transmissionTable[index];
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

// Address: 0x000FADA0
// Status: matching
void CScrollingTransmission::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		this->count = 0;
		if (g_transmissionTable[this->row].type != eTRANSMISSION_SOUND) {
			PauseVoiceLine(1);
			playVoiceLine(g_transmissionTable[this->row].index);
			this->state = STATE_LOADS;
			return;
		}
		this->state = STATE_STARTS;
		return;
	case STATE_LOADS:
		if (GetVoiceLine1State() != eSTREAMSTATE_PLAYS) {
			return;
		}
		this->state = STATE_STARTS;
		return;
	case STATE_STARTS: {
		DJKTransmissionInfo * row = &g_transmissionTable[this->row];
		this->state = STATE_FIRST_SOUND;
		switch (row->type) {
		case eTRANSMISSION_VOICE:
			PauseVoiceLine(0);
			return;
		case eTRANSMISSION_SOUND:
			playSound(row->soundBank, row->index, NULL);
			return;
		case eTRANSMISSION_NAME:
			if (this->namePosition == NAME_FIRST_HALF) {
				playSound(CharacterSoundFile(this->portrait), CharacterNameSoundIndex(this->portrait), NULL);
				return;
			}
			if (this->namePosition == NAME_SECOND_HALF) {
				PauseVoiceLine(0);
				return;
			}
			return;
		case eTRANSMISSION_FLAGSLEFT:
			playSound(CharacterSoundFile(this->portrait), CharacterNameSoundIndex(this->portrait), NULL);
			return;
		}
		return;
	}
	case STATE_FIRST_SOUND: {
		DJKTransmissionInfo * row = &g_transmissionTable[this->row];
		switch (row->type) {
		case eTRANSMISSION_VOICE:
			if (GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
				this->state = STATE_WAITS;
			}
			break;
		case eTRANSMISSION_SOUND:
			if (IsSoundOfBankPlaying(row->soundBank, row->index) == 0) {
				this->state = STATE_WAITS;
			}
			break;
		case eTRANSMISSION_NAME:
			if (this->namePosition == NAME_FIRST_HALF) {
				if (IsSoundOfBankPlaying(CharacterSoundFile(this->portrait), CharacterNameSoundIndex(this->portrait)) == 0) {
					PauseVoiceLine(0);
					this->state = STATE_SECOND_SOUND;
				}
			} else if (this->namePosition == NAME_SECOND_HALF) {
				if (GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
					playSound(CharacterSoundFile(this->portrait), CharacterEndNameSoundIndex(this->portrait), NULL);
					this->state = STATE_SECOND_SOUND;
				}
			}
			break;
		case eTRANSMISSION_FLAGSLEFT:
			if (IsSoundOfBankPlaying(CharacterSoundFile(this->portrait), CharacterNameSoundIndex(this->portrait)) == 0) {
				PauseVoiceLine(0);
				this->state = STATE_SECOND_SOUND;
			}
			break;
		}
		this->t = this->rate + this->t;
		if (this->t > 1.0f) {
			this->t = 0.0f;
			this->count++;
		}
		if ((GetVoiceLine1State() == eSTREAMSTATE_STOPPED && this->count >= 1) || this->count > 2) {
			this->state = STATE_ENDS;
		}
		return;
	}
	case STATE_SECOND_SOUND: {
		UINT type = g_transmissionTable[this->row].type;
		if (type == eTRANSMISSION_NAME) {
			if (this->namePosition == NAME_FIRST_HALF) {
				if (GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
					this->state = STATE_WAITS;
				}
			} else if (this->namePosition == NAME_SECOND_HALF) {
				if (IsSoundOfBankPlaying(CharacterSoundFile(this->portrait), CharacterEndNameSoundIndex(this->portrait)) == 0) {
					this->state = STATE_WAITS;
				}
			}
		} else if (type == eTRANSMISSION_FLAGSLEFT) {
			if (GetVoiceLine1State() == eSTREAMSTATE_STOPPED) {
				playVoiceLine(FlagsLeftLine(this->flagsLeft));
				this->state = STATE_WAITS;
			}
		}
	}
	// fall through
	case STATE_WAITS:
		this->t = this->rate + this->t;
		if (this->t > 1.0f) {
			this->t = 0.0f;
			this->count++;
		}
		if ((GetVoiceLine1State() == eSTREAMSTATE_STOPPED && this->count >= 1) || this->count > 2) {
			this->state = STATE_ENDS;
		}
		return;
	case STATE_ENDS: {
		CMessageWindowManager * owner = (CMessageWindowManager *)this->getParentAction();
		owner->WindowEnded(eMESSAGEWINDOW_TRANSMISSION);
		SetDelete(this);
		SetDeleteChild(this->m_lpChild);
		return;
	}
	case STATE_LEAVES:
		this->t = (1.0f - this->t) * 0.5f + this->t;
		if (GetVoiceLine1State() == eSTREAMSTATE_STOPPED && this->t > 0.98f) {
			this->state = STATE_NEXT_ROW;
		}
		return;
	case STATE_NEXT_ROW: {
		if (this->text != NULL) {
			delete[] this->text;
			this->text = NULL;
		}
		int index = this->nextIndex;
		this->row = index;
		this->priority = this->nextPriority;
		this->portrait = g_charPortraitIds[this->nextCharacter];
		this->flagsLeft = this->nextFlagsLeft;
		this->text = NULL;
		float w = 0.0f;
		if (g_transmissionTable[index].text != NULL) {
			w = this->CopyRowText(this->portrait);
		}
		this->width = w + 475.0f;
		this->rate = 1.0f / FSat(w, 130.0f, 260.0f);
		this->t = 0.0f;
		this->nextCharacter = 0;
		this->nextPriority = 0;
		this->nextIndex = 0;
		this->namePosition = this->NamePosition(this->row);
		this->state = STATE_NEW;
		return;
	}
	}
}

// Address: 0x000FA8A0
// Status: matching
// Makes the text to show: the codes dropped, "$p" replaced by the character's name, the flags left added for
// type 3. Returns its width (21 for a letter, 26 for a double byte one).
float CScrollingTransmission::CopyRowText(int characterIndex) {
	if (g_transmissionTable[this->row].text == NULL) {
		return 0.0f;
	}
	char buffer[0x100];
	memset(buffer, 0, sizeof(buffer));
	char * src = g_transmissionTable[this->row].text;
	char c = *src;
	float width = 0.0f;
	char * dst = buffer;
	while (c != 0) {
		WORD ch = c & 0xFF;
		if (ch >= 0x80 && ch < 0xA0) {
			width += 26.0f;
			*(short *)dst = *(short *)src;
			dst += 2;
			src += 2;
		} else if (ch == '$') {
			switch (src[1]) {
			case 'P':
			case 'p': {
				int length = strlen(charNames[g_Language.Get()][g_portraitCharIds[characterIndex]]);
				char * p = charNames[g_Language.Get()][g_portraitCharIds[characterIndex]];
				float nameWidth = 0.0f;
				while (*p != 0) {
					UINT u = *p & 0xFF;
					if (u < 0x80) {
						nameWidth += 21.0f;
						p++;
					} else {
						nameWidth += 26.0f;
						p += 2;
					}
				}
				memcpy(dst, charNames[g_Language.Get()][g_portraitCharIds[characterIndex]], length);
				width = nameWidth + width;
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
				src += 2;
				break;
			}
		} else {
			*dst = c;
			width += 21.0f;
			dst++;
			src++;
		}
		c = *src;
	}
	if (g_transmissionTable[this->row].type == eTRANSMISSION_FLAGSLEFT) {
		strcpy(dst, g_transmissionTable[FlagsLeftLine(this->flagsLeft)].text);
		dst[strlen(g_transmissionTable[FlagsLeftLine(this->flagsLeft)].text) - 6] = 0;
	}
	int length = strlen(buffer);
	if ((UINT)length < 0x100 && this->text == NULL) {
		this->text = new char[length + 1];
		strcpy(this->text, buffer);
	}
	return width;
}

// Address: 0x000FAD80
// Status: matching
// CScrollingTransmission::`scalar_deleting_destructor', generated with the vtable.
