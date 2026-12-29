/* JSRF Decompilation: JSRF/Hud/CMessageWindowManager.cpp
CMessageWindowManager, which keeps the windows with texts, and the functions of the missions that show them.
*/

#include "CMessageWindowManager.hpp"
#include "../Effect/CLensFlare.hpp" // LightStack
#include "../Menu/CChoiceBox.hpp" // CChoiceBox
#include "CTextBoxTransmission.hpp" // CTextBoxTransmission, CScrollingTransmission and CMessageWindow
#include "../Files/Language.hpp"

// Sets the full screen and draws the children.
// Layout: stand-in (inline on a virtual defined in the source file, where the original has a plain method)
inline void CMessageWindowManager::DrawListDefault(unsigned phase) {
	D3DRECT viewport = { 0, 0, 640, 480 };
	g_pMGameGLInterface->setViewport(&viewport);
	g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
	g_lpActMan->DrawChildren();
}

// Address: 0x000FE740
// Status: matching
CMessageWindowManager::CMessageWindowManager(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag)
	: CDrawBase(lpParent, ActID, ActFlag) {
	this->unused_0x98 = 0;
	this->unused_0x9C = 0;
	this->unused_0xA0 = 0;
	this->m_dwZSort = 0x14;
	for (int i = 0; i < 7; i++) {
		this->windows[i] = eACTID_NOTINDEXED;
		this->pending[i] = -1;
		this->entries[i].text = NULL;
	}
	for (int i = 0; i < 16; i++) {
		this->textNumbers[0][i] = 0;
		this->textNumbers[1][i] = 0;
		this->textNumbers[2][i] = 0;
		this->textNumbers[3][i] = 0;
		this->textNumbers[4][i] = 0;
	}
	LightSettings light;
	g_lightStack.CopyDefaultPart(&light);
	light.lightDirection1.x = 0.0f;
	light.lightDirection1.y = 0.0f;
	light.lightDirection1.z = 1.0f;
	light.fogEnable = FALSE;
	light.lightColour = 0xFFFFFF;
	light.ambient = 0;
	g_lightStack.SetBasePart(&light);
	g_lightStack.SetPart(&light);
	g_lightStack.ApplyPartLights(FALSE);
}

// Address: 0x000FDF30
// Status: matching
CMessageWindowManager::~CMessageWindowManager() {
	for (int i = 0; i < 7; i++) {
		if (this->entries[i].text != NULL) {
			delete[] this->entries[i].text;
			this->entries[i].text = NULL;
		}
	}
}

// Address: 0x000FDFB0
// Status: matching
// Shows a row of the transmission table, spoken by character: makes the transmission window (6) when there is
// none; a window with a row of lower priority is asked for the new one. notInStory picks the window with the
// scrolling line, else it is the one with the text box.
void CMessageWindowManager::ShowTransmission(int row, int character, UINT flagsLeft, BOOL notInStory) {
	if (this->windows[eMESSAGEWINDOW_TRANSMISSION] == eACTID_NOTINDEXED) {
		this->windows[eMESSAGEWINDOW_TRANSMISSION] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		if (notInStory == 1) {
			new CScrollingTransmission(this, this->windows[eMESSAGEWINDOW_TRANSMISSION], eACTFLAG_SORTED2, eMESSAGEWINDOW_TRANSMISSION, row, character, flagsLeft);
		} else {
			new CTextBoxTransmission(this, this->windows[eMESSAGEWINDOW_TRANSMISSION], eACTFLAG_SORTED2, eMESSAGEWINDOW_TRANSMISSION, row, character, flagsLeft);
		}
	} else {
		DJKTransmissionInfo * rows = g_djkTransmissionInfo[g_Language.Get()];
		if (notInStory == 1) {
			CScrollingTransmission * window = (CScrollingTransmission *)g_lpActMan->GetAction(this->windows[eMESSAGEWINDOW_TRANSMISSION]);
			if (rows[row].priority > window->GetPriority()) {
				window->RequestRow(row, character, flagsLeft);
			}
		} else {
			CTextBoxTransmission * window = (CTextBoxTransmission *)g_lpActMan->GetAction(this->windows[eMESSAGEWINDOW_TRANSMISSION]);
			if (rows[row].priority > window->GetPriority()) {
				StopVoiceLine();
				window->RequestRow(row, character, flagsLeft);
			}
		}
	}
}

// Address: 0x000FE160
// Status: matching
// Asks the window of a kind to end.
void CMessageWindowManager::EndWindowOfKind(int kind) {
	eACTID id = this->windows[kind];
	if (id != eACTID_NOTINDEXED) {
		CMessageWindow * window = (CMessageWindow *)g_lpActMan->GetAction(id);
		if (window != NULL) {
			window->RequestEnd();
		}
	}
}

// Address: 0x000FE190
// Status: matching
// Deletes every window and drops the entries that wait.
void CMessageWindowManager::DeleteWindows() {
	for (int i = 0; i < 7; i++) {
		if (this->windows[i] != eACTID_NOTINDEXED) {
			CActBase * window = g_lpActMan->GetAction(this->windows[i]);
			if (window != NULL) {
				window->SetDelete(window);
				window->SetDeleteChild(window->m_lpChild);
			}
			this->windows[i] = eACTID_NOTINDEXED;
		}
		if (this->pending[i] != -1) {
			if (this->entries[i].text != NULL) {
				delete[] this->entries[i].text;
				this->entries[i].text = NULL;
			}
			this->pending[i] = -1;
		}
	}
}

// Address: 0x000FE210
// Status: matching
// Deletes the window of kind 0 if it shows iconCharacter. The entry that waits is dropped if it shows
// iconCharacter, else its window is made now.
void CMessageWindowManager::CloseSpeakerWindow(int iconCharacter) {
	if (this->windows[eMESSAGEWINDOW_BALLOON] != eACTID_NOTINDEXED) {
		CMessageWindow * window = (CMessageWindow *)g_lpActMan->GetAction(this->windows[eMESSAGEWINDOW_BALLOON]);
		if (window != NULL && window->iconCharacter == iconCharacter) {
			window->SetDelete(window);
			window->SetDeleteChild(window->m_lpChild);
			this->windows[eMESSAGEWINDOW_BALLOON] = eACTID_NOTINDEXED;
		}
	}
	if (this->pending[eMESSAGEWINDOW_BALLOON] != -1) {
		if (this->entries[eMESSAGEWINDOW_BALLOON].iconCharacter == iconCharacter) {
			if (this->entries[eMESSAGEWINDOW_BALLOON].text != NULL) {
				delete[] this->entries[eMESSAGEWINDOW_BALLOON].text;
				this->entries[eMESSAGEWINDOW_BALLOON].text = NULL;
			}
			this->pending[eMESSAGEWINDOW_BALLOON] = -1;
			return;
		}
		this->windows[eMESSAGEWINDOW_BALLOON] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		new CMessageWindow(this, this->windows[eMESSAGEWINDOW_BALLOON], eACTFLAG_SORTED2, eMESSAGEWINDOW_BALLOON, this->entries[eMESSAGEWINDOW_BALLOON].iconCharacter, this->entries[eMESSAGEWINDOW_BALLOON].charDelay, this->entries[eMESSAGEWINDOW_BALLOON].text, this->entries[eMESSAGEWINDOW_BALLOON].canSkip, this->entries[eMESSAGEWINDOW_BALLOON].choices);
		this->pending[eMESSAGEWINDOW_BALLOON] = -1;
		if (this->entries[eMESSAGEWINDOW_BALLOON].text != NULL) {
			delete[] this->entries[eMESSAGEWINDOW_BALLOON].text;
			this->entries[eMESSAGEWINDOW_BALLOON].text = NULL;
		}
	}
}

// Address: 0x000FE370
// Status: matching
// A window of this kind has ended: makes the one that waits, if there is one.
void CMessageWindowManager::WindowEnded(int kind) {
	if (this->pending[kind] == -1) {
		this->windows[kind] = eACTID_NOTINDEXED;
		return;
	}
	this->windows[kind] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
	new CMessageWindow(this, this->windows[kind], eACTFLAG_SORTED2, kind, this->entries[kind].iconCharacter, this->entries[kind].charDelay, this->entries[kind].text, this->entries[kind].canSkip, this->entries[kind].choices);
	this->pending[kind] = -1;
	if (this->entries[kind].text != NULL) {
		delete[] this->entries[kind].text;
		this->entries[kind].text = NULL;
	}
}

// Address: 0x000FE480
// Status: matching
// The state of the window of a kind, eWINDOWSTATE.
UINT CMessageWindowManager::WindowState(int kind) {
	eACTID id = this->windows[kind];
	if (id != eACTID_NOTINDEXED) {
		CMessageWindow * window = (CMessageWindow *)g_lpActMan->GetAction(id);
		if (window != NULL) {
			if (window->flags & CMessageWindow::FLAG_WAITS) {
				return window->flags & CMessageWindow::FLAG_LAST_LINE ? eWINDOWSTATE_WAITSLAST : eWINDOWSTATE_WAITS;
			}
			return eWINDOWSTATE_WRITES;
		}
		this->windows[kind] = eACTID_NOTINDEXED;
	}
	return eWINDOWSTATE_NONE;
}

// Address: 0x000FE4E0
// Status: matching
// Shows a clip of the transmission table; three clip numbers are redirected.
void playProfKClip(UINT clipID, UINT character, UINT flagsLeft) {
	BOOL notInStory = g_lpActMan->GetGlobal(eGLOBAL_CHAPTER) >= 0x14;
	if (clipID == ePROFKCLIP_GOTFLAG) {
		clipID = 0x5E;
	} else if (clipID == ePROFKCLIP_GOTBALL) {
		clipID = 0x5F;
	} else if (clipID == ePROFKCLIP_BALLHITSGROUND) {
		clipID = 0x60;
	}
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL) {
		manager->ShowTransmission(clipID, character, flagsLeft, notInStory);
	}
}

// Address: 0x000FE550
// Status: matching
// Asks the window of kind `kind` to end.
void EndWindow(int kind) {
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL && manager->windows[kind] != eACTID_NOTINDEXED) {
		CMessageWindow * window = (CMessageWindow *)g_lpActMan->GetAction(manager->windows[kind]);
		if (window != NULL) {
			window->RequestEnd();
		}
	}
}

// Address: 0x000FE590
// Status: matching
void ClearWindows() {
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL) {
		manager->DeleteWindows();
	}
}

// Address: 0x000FE5B0
// Status: matching
void ReleaseSpeakerWindow(int iconCharacter) {
	CActBase * manager = g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL) {
		((CMessageWindowManager *)manager)->CloseSpeakerWindow(iconCharacter);
	}
}

// Address: 0x000FE5E0
// Status: matching
void TurnPage(int kind) {
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL && manager->windows[kind] != eACTID_NOTINDEXED) {
		CMessageWindow * window = (CMessageWindow *)g_lpActMan->GetAction(manager->windows[kind]);
		if (window != NULL) {
			window->RequestNextLine();
		}
	}
}

// Layout: stand-in (inline on a virtual defined between the global functions)
inline void CMessageWindowManager::DrawListFreezeCam(unsigned phase) {
	DrawListDefault(phase);
}

// Address: 0x000FE620
// Status: matching
int GetWindowState(int kind) {
	int result = 0;
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL) {
		result = manager->WindowState(kind);
	}
	return result;
}

// Address: 0x000FE650
// Status: matching
// A number that the code $v of a text writes, by the kind of the window and the index.
int GetTextNumber(int row, int index) {
	int result = 0;
	CMessageWindowManager * manager = (CMessageWindowManager *)g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER);
	if (manager != NULL) {
		result = manager->textNumbers[row][index];
	}
	return result;
}

// Address: 0x000FE8A0
// Status: matching
// Shows a message as the kind kind: makes the window, or has the message wait and asks the window of that
// kind to end. Any other kind than 6 also takes away the transmission window.
void CMessageWindowManager::ShowKindMessage(int kind, int iconCharacter, UINT charDelay, char * str, BOOL canSkip, int * choices) {
	if (kind != eMESSAGEWINDOW_TRANSMISSION) {
		if (this->windows[eMESSAGEWINDOW_TRANSMISSION] != eACTID_NOTINDEXED) {
			CActBase * window = g_lpActMan->GetAction(this->windows[eMESSAGEWINDOW_TRANSMISSION]);
			if (window != NULL) {
				StopVoiceLine();
				window->SetDelete(window);
				window->SetDeleteChild(window->m_lpChild);
			}
			this->windows[eMESSAGEWINDOW_TRANSMISSION] = eACTID_NOTINDEXED;
		}
		if (this->pending[eMESSAGEWINDOW_TRANSMISSION] != -1) {
			if (this->entries[eMESSAGEWINDOW_TRANSMISSION].text != NULL) {
				delete[] this->entries[eMESSAGEWINDOW_TRANSMISSION].text;
				this->entries[eMESSAGEWINDOW_TRANSMISSION].text = NULL;
			}
			this->pending[eMESSAGEWINDOW_TRANSMISSION] = -1;
		}
	}
	if (this->windows[kind] == eACTID_NOTINDEXED) {
		this->windows[kind] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
		new CMessageWindow(this, this->windows[kind], eACTFLAG_SORTED2, kind, iconCharacter, charDelay, str, canSkip, choices);
	} else {
		this->pending[kind] = kind;
		this->entries[kind].iconCharacter = iconCharacter;
		this->entries[kind].charDelay = charDelay;
		if (this->entries[kind].text != NULL) {
			delete[] this->entries[kind].text;
			this->entries[kind].text = NULL;
		}
		UINT length = TextLength(str);
		char * copy = new char[length];
		this->entries[kind].text = copy;
		memcpy(copy, str, length);
		this->entries[kind].canSkip = canSkip;
		this->entries[kind].choices = choices;
		eACTID id = this->windows[kind];
		if (id != eACTID_NOTINDEXED) {
			CMessageWindow * window = (CMessageWindow *)g_lpActMan->GetAction(id);
			if (window != NULL) {
				window->RequestEnd();
			}
		}
	}
}

// Address: 0x000FE690
// Status: matching
// The length of a text with its end code ("$r" and a zero), which the copies keep
inline UINT TextLength(char * text) {
	UINT i = 0;
	for (;;) {
		if (text[i++] != '$') {
			continue;
		}
		if (text[i++] != 'r') {
			continue;
		}
		if (text[i++] == 0) {
			break;
		}
	}
	return i;
}

// Address: 0x000FE6C0
// Status: matching
// Makes the box of two choices (CChoiceBox) as a child of the action.
void MakeChoiceBox(int * answer, int * choice) {
	new CChoiceBox(g_lpActMan->GetAction(eACTID_MESSAGEWINDOWMANAGER), eACTID_NOTINDEXED, eACTFLAG_SORTED2, answer, choice, 0, NULL, 0);
}

// Address: 0x000FE880
// Status: matching
// CMessageWindowManager::`scalar_deleting_destructor', generated with the vtable.
