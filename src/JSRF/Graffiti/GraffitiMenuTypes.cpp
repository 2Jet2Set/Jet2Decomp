/* JSRF Decompilation: JSRF/Graffiti/GraffitiMenuTypes.cpp
CGraffitiCreator, the page that makes a tag: its tools for the brush and for the letters, its scene and its
save page.
*/

#include "GraffitiMenuTypes.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00128FD0
// Status: matching
// When a tag was picked for editing (hasPicture) the page starts in the editor with that tag loaded.
CGraffitiCreator::CGraffitiCreator(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) : CActBase(lpParent, ActID, ActFlag) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED2);
	this->state = STATE_START;
	this->tagSize = 0;
	this->cursor = 0;
	this->pageOffset = 0;
	this->mainCursor = 0;
	this->unused_0x5C = 0;
	this->editorRestored = 0;
	menu->alpha = 1.0f;
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 5; j++) {
			this->tags[i].selected[j] = menu->tags[i].selected[j];
		}
	}
	menu->ClearEditor();
	menu->ClearColourPicker();
	menu->CreatePreviewQuads();
	if (menu->hasPicture != 0) {
		this->ShowList();
		menu->phase = eGRAFFITIPHASE_FADEOUT;
		menu->mode = eGRAFFITIMODE_NONE;
		this->tagSize = menu->tagSize;
		menu->StepEditor();
		menu->ResetLayer();
		menu->screen = eGRAFFITISCREEN_LIST;
		menu->sceneX = g_scenePositions[this->tagSize].x;
		menu->sceneY = g_scenePositions[this->tagSize].y;
		menu->sceneDepth = g_scenePositions[this->tagSize].depth;
		menu->LoadTag(menu->tagFromHardDisk, menu->tagIndex);
	}
}

// Address: 0x00127E60
// Status: matching
// Frees the editor and gives the menu its selected tags back.
CGraffitiCreator::~CGraffitiCreator() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	if (menu->canvasKey != 0xFFFFFFFF) {
		g_textureSlots.ReleaseTexture(menu->canvasKey);
	}
	if (menu->renderKey != 0xFFFFFFFF) {
		g_textureSlots.ReleaseTexture(menu->renderKey);
	}
	if (menu->brushKey != 0xFFFFFFFF) {
		g_textureSlots.ReleaseTexture(menu->brushKey);
	}
	if (menu->pickerKey != 0xFFFFFFFF) {
		g_textureSlots.ReleaseTexture(menu->pickerKey);
	}
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 5; j++) {
			menu->tags[i].selected[j] = this->tags[i].selected[j];
		}
	}
	menu->FreeColourPicker();
	menu->ReleasePreviewQuads();
	menu->FreeEditor();
}

// Address: 0x00129160
// Status: matching
// CGraffitiCreator::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00127F70
// Status: matching
// The thread that saves the tag: to the drive and the slot that eGLOBAL_TAGHARDDISK and eGLOBAL_TAGCELL name.
void SaveThread() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	DWORD first = g_lpActMan->GetGlobal(eGLOBAL_TAGHARDDISK);
	DWORD second = g_lpActMan->GetGlobal(eGLOBAL_TAGCELL);
	menu->SaveTag(first, second);
	g_lpActMan->SetGlobal(eGLOBAL_TAGSAVEDONE, 1);
	ExitThread(0);
}

// Address: 0x00129180
// Status: matching
// State 1 opens the page by menu->phase: 1 fades, 4 moves the camera in, 5 fades the texts in, 0 picks the
// tag size, 6 says that the disk is full, 2 leaves. State 2 is the list of tools, 3 the tool that was picked
// (menu->screen; the save page is menu->mode 4), 4 asks whether to leave and 5 fades to the list.
void CGraffitiCreator::Exec0Default() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	CGraffitiPicker * picker = (CGraffitiPicker *)g_lpActMan->GetAction(eACTID_GRAFFITIPICKER);
	CGraffitiMenu * page;
	int result;
	int choice;

	menu->cursorPulse2 = 0xFF;
	if (menu->cursorPulseFalling == 0) {
		menu->cursorPulse++;
		if (menu->cursorPulse >= 0xFF) {
			menu->cursorPulse = 0xFF;
			menu->cursorPulseFalling = 1;
		}
	} else {
		menu->cursorPulse--;
		if (menu->cursorPulse <= 50) {
			menu->cursorPulse = 50;
			menu->cursorPulseFalling = 0;
		}
	}
	for (int i = 0; i < 128; i++) {
		menu->modelShown[i] = 0;
		menu->frame[i] = 0;
		menu->motion[i] = 0;
	}
	for (int key = 0; key < 70; key++) {
		menu->keyboardShown[key] = 0;
	}
	memset(&menu->wallShown[0], 0, 12);
	memset(&menu->listShown[0], 0, 137);
	menu->wallShown[0] = 1;
	menu->modelShown[0] = 0;
	menu->wallShown[1] = 1;
	menu->wallShown[g_wallByTagSize[menu->tagSize]] = 1;
	switch (menu->cursorMode) {
	case eGRAFFITICURSOR_STAMP:
		menu->modelShown[21] = 1;
		break;
	case eGRAFFITICURSOR_ERASER:
		menu->modelShown[19] = 1;
		break;
	case eGRAFFITICURSOR_BRUSH:
		menu->modelShown[20] = 1;
		break;
	}
	if (menu->screen != eGRAFFITISCREEN_ZOOM || menu->zoomAnimation == eGRAFFITIZOOM_REST) {
		menu->sceneDepth = g_scenePositions[menu->zoom * 5 + this->tagSize].depth;
	}
	this->partCount = 0;
	for (int row = 0; row < 3; row++) {
		for (int part = 0; part < 5; part++) {
			if (menu->parts[row * 5 + part].id >= 0) {
				this->partCount++;
			}
		}
	}

	switch (this->state) {
	case STATE_START:
		this->state = STATE_TAG_SIZE;
		menu->cameraFrame = 0.0f;
		menu->phase = eGRAFFITIPHASE_FADEOUT;
		return;
	case STATE_ASK_TO_LEAVE:
		result = menu->InputLeaveBox(0);
		if (result == 1) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			return;
		}
		if (result == -1) {
			this->state = this->previousState;
		}
		return;
	case STATE_TAG_SIZE:
		switch (menu->phase) {
		case eGRAFFITIPHASE_FADEOUT:
			if (IsFadeOver()) {
				menu->phase = eGRAFFITIPHASE_CAMERA;
				menu->cameraFrame = 0.0f;
				menu->skipCamera = 0;
				SetFadeEndColour(0, 1.0f / 60.0f);
			}
			return;
		case eGRAFFITIPHASE_CAMERA:
			if ((menu->cameraFrame += 1.0f) > 299.0f) {
				menu->phase = eGRAFFITIPHASE_FADEIN;
				menu->alpha = 0.0f;
				menu->cameraFrame = 299.0f;
				return;
			}
			if (menu->cameraFrame > 30.0f && menu->padState == 0 && (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
				menu->cameraFrame = 298.0f;
				menu->skipCamera = 1;
				menu->PlayMenuSound(eSYSSOUND_OK);
			}
			if (menu->padState != 0) {
				menu->cameraFrame = 299.0f;
				menu->skipCamera = 1;
			}
			return;
		case eGRAFFITIPHASE_FADEIN:
			menu->alpha += 0.08f;
			if (menu->alpha >= 1.0f || menu->skipCamera != 0) {
				menu->alpha = 1.0f;
				menu->skipCamera = 0;
				menu->phase = eGRAFFITIPHASE_INPUT;
				this->InputTagSize();
			}
			return;
		case eGRAFFITIPHASE_INPUT:
			result = this->InputTagSize();
			if (result < 0) {
				SetFadeEndColour(0xFF000000, 0.05f);
				menu->phase = eGRAFFITIPHASE_LEAVE;
				return;
			}
			if (result <= 0) {
				return;
			}
			if (menu->CheckHardDiskSpace(this->tagSize) != TRUE) {
				menu->phase = eGRAFFITIPHASE_DISKFULL;
				return;
			}
			page = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
			this->state = STATE_LIST;
			page->scroll = -482.0f;
			this->pageOffset = 0;
			this->cursor = 0;
			menu->tagSize = this->tagSize;
			menu->mode = eGRAFFITIMODE_NONE;
			menu->StepEditor();
			menu->ResetLayer();
			menu->screen = eGRAFFITISCREEN_LIST;
			menu->sceneX = g_scenePositions[this->tagSize].x;
			menu->sceneY = g_scenePositions[this->tagSize].y;
			menu->sceneDepth = g_scenePositions[this->tagSize].depth;
			SetFadeEndColour(0xFF000000, 0.05f);
			this->state = STATE_FADE_TO_LIST;
			break;
		case eGRAFFITIPHASE_DISKFULL:
			if (!(g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
				if (g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK)) {
					menu->PlayMenuSound(eSYSSOUND_BACK);
					LD_LAUNCH_DASHBOARD launch;
					launch.dwReason = XLD_LAUNCH_DASHBOARD_MEMORY;
					launch.dwContext = 0;
					launch.dwParameter1 = 0;
					launch.dwParameter2 = 0;
					XLaunchNewImage(NULL, (LAUNCH_DATA *)&launch);
				}
				return;
			}
			menu->PlayMenuSound(eSYSSOUND_OK);
			menu->phase = eGRAFFITIPHASE_INPUT;
			this->ShowList();
			this->pageOffset = 0;
			this->cursor = 0;
			menu->tagSize = this->tagSize;
			menu->mode = eGRAFFITIMODE_NONE;
			menu->StepEditor();
			menu->ResetLayer();
			menu->screen = eGRAFFITISCREEN_LIST;
			menu->sceneX = g_scenePositions[this->tagSize].x;
			menu->sceneY = g_scenePositions[this->tagSize].y;
			menu->sceneDepth = g_scenePositions[this->tagSize].depth;
			SetFadeEndColour(0xFF000000, 0.05f);
			this->state = STATE_FADE_TO_LIST;
			break;
		case eGRAFFITIPHASE_LEAVE:
			if (IsFadeOver()) {
				this->SetDelete(this);
				this->SetDeleteChild(this->m_lpChild);
			}
			return;
		}
		return;
	case STATE_FADE_TO_LIST:
		if (IsFadeOver()) {
			this->state = STATE_LIST;
			SetFadeEndColour(0, 1.0f / 60.0f);
		}
		return;
	case STATE_LIST:
		menu->cursorMode = eGRAFFITICURSOR_NONE;
		switch (menu->mode) {
		case eGRAFFITIMODE_SAVE:
			menu->listShown[10] = 1;
			menu->listShown[0] = 1;
			menu->listShown[1] = 1;
			break;
		case eGRAFFITIMODE_LETTERS:
			menu->modelShown[82] = 1;
			menu->modelShown[83] = 1;
			menu->modelShown[127] = 1;
			menu->modelShown[61] = 1;
			menu->sceneDepth = g_partsSceneDepths[this->tagSize];
			break;
		case eGRAFFITIMODE_BRUSH:
			if (menu->padState == 0) {
				menu->StepEditor();
			}
			menu->modelShown[17] = 1;
			menu->modelShown[18] = 1;
			break;
		}
		menu->screen = eGRAFFITISCREEN_LIST;
		if (menu->phase == eGRAFFITIPHASE_INPUT && menu->padState == 0) {
			this->ReadEntryInput();
		}
		this->ShowEntries();
		if (menu->phase == eGRAFFITIPHASE_FADEOUT && IsFadeOver()) {
			menu->phase = eGRAFFITIPHASE_INPUT;
			SetFadeEndColour(0, 1.0f / 60.0f);
		}
		return;
	case STATE_TOOL:
		menu->cursorMode = eGRAFFITICURSOR_NONE;
		switch (menu->mode) {
		case eGRAFFITIMODE_SAVE:
			menu->listShown[10] = 1;
			menu->listShown[0] = 1;
			menu->listShown[1] = 1;
			menu->tagType = eGRAFFITITAGTYPE_CUSTOM;
			switch (menu->boardState) {
			case eGRAFFITIBOARD_START:
				if (IsFadeOver()) {
					menu->StartScan(eGRAFFITIDRIVE_HARDDISK);
					menu->boardState = eGRAFFITIBOARD_WAITFORSCAN;
				}
				break;
			case eGRAFFITIBOARD_WAITFORSCAN:
				if (g_lpActMan->GetGlobal(eGLOBAL_TAGSCANDONE)) {
					SetFadeEndColour(0, 1.0f / 60.0f);
					menu->SaveCanvas(this->tagSize);
					menu->CapturePicture(this->tagSize);
					menu->FreeEditor();
					menu->CreateTextures();
					menu->CreatePictureBackgroundQuads();
					menu->boardState = eGRAFFITIBOARD_PICK;
				}
				break;
			case eGRAFFITIBOARD_LEAVE:
				if (IsFadeOver() && this->editorRestored != 0) {
					SetFadeEndColour(0, 1.0f / 60.0f);
					menu->boardState = eGRAFFITIBOARD_PICK;
					page = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
					this->state = STATE_LIST;
					page->scroll = -482.0f;
					menu->mode = eGRAFFITIMODE_BRUSH;
				} else if (this->editorRestored == 0) {
					this->editorRestored = 1;
					menu->FreeTextures();
					menu->ReleasePictureBackgroundQuads();
					menu->CreateEditor();
					menu->RestoreCanvas(this->tagSize);
				}
				break;
			case eGRAFFITIBOARD_SCAN:
				menu->driveSlot = eGRAFFITIDRIVE_HARDDISK;
				menu->slotScanned[8] = menu->ScanHardDisk(eGRAFFITIDRIVE_HARDDISK);
				menu->ResetBoardCursor();
				picker->ShowSavedTags();
				menu->boardState = eGRAFFITIBOARD_PICK;
				break;
			case eGRAFFITIBOARD_PICK:
				if (menu->padState != 0) {
					goto screen;
				}
				result = menu->InputBoardCell();
				if (result < 0) {
					SetFadeEndColour(0xFF000000, 0.05f);
					menu->boardState = eGRAFFITIBOARD_LEAVE;
					this->editorRestored = 0;
					return;
				}
				if (result > 0) {
					if (menu->column < 0 || menu->column > 6) {
						if (menu->driveSlot == eGRAFFITIDRIVE_HARDDISK) {
							if (menu->column == -1) {
								menu->page--;
								if (menu->page < 0) {
									menu->page = 0;
								}
							}
							if (menu->column == 7) {
								menu->page++;
								if (menu->page > 9) {
									menu->page = 9;
								}
							}
						}
					} else {
						menu->boardState = eGRAFFITIBOARD_ASK;
						menu->pageBoxEntry = CGraffitiMenu::ANSWER_NO;
						if (menu->driveSlot < eGRAFFITIDRIVE_HARDDISK) {
							menu->cellIndex = menu->row * 7 + menu->column;
							menu->fromHardDisk = 0;
						} else {
							menu->cellIndex = (menu->row + menu->page * 4) * 7 + menu->column;
							menu->fromHardDisk = 1;
						}
						this->pickedSize = menu->slotTagSize[menu->cellIndex];
						if (menu->slotGood[menu->cellIndex] == 0) {
							this->pickedSize = -1;
						}
						if (menu->HasRoomFor(this->tagSize, this->pickedSize) != TRUE) {
							menu->boardState = eGRAFFITIBOARD_DISKFULL;
							return;
						}
						if (menu->slotGood[menu->cellIndex] != 0) {
							menu->boardState = eGRAFFITIBOARD_LOAD;
						}
					}
				}
				break;
			case eGRAFFITIBOARD_NOTREAD:
			case eGRAFFITIBOARD_NOTWRITTEN:
			case eGRAFFITIBOARD_DISKFULL:
				if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
					menu->PlayMenuSound(eSYSSOUND_OK);
					menu->boardState = eGRAFFITIBOARD_SCAN;
				}
				break;
			case eGRAFFITIBOARD_LOAD:
				menu->tagSize = this->pickedSize = menu->slotTagSize[menu->cellIndex];
				if (menu->LoadTagPicture(menu->fromHardDisk, menu->cellIndex) == 0) {
					menu->boardState = eGRAFFITIBOARD_NOTREAD;
					return;
				}
				this->previousTag = menu->tags[0].selected[menu->tagSize];
				menu->tags[0].selected[menu->tagSize] = menu->cellIndex;
				menu->tagSize = this->tagSize;
				menu->boardState = eGRAFFITIBOARD_SHOWTAG;
				menu->tagFade = 0.0f;
				break;
			case eGRAFFITIBOARD_SHOWTAG:
				menu->tagFade += 0.08f;
				if (menu->tagFade >= 1.0f) {
					menu->tagFade = 1.0f;
					menu->boardState = eGRAFFITIBOARD_ASK;
				}
				break;
			case eGRAFFITIBOARD_HIDETAG:
				menu->tagFade -= 0.08f;
				if (menu->tagFade <= 0.0f) {
					menu->tagFade = 0.0f;
					menu->boardState = eGRAFFITIBOARD_PICK;
				}
				break;
			case eGRAFFITIBOARD_ASK:
				choice = 0;
				if (menu->padState != 0) {
					goto screen;
				}
				if (g_activeControllerInput.pressedButtonMask & ePAD_LEFT) {
					menu->pageBoxEntry = CGraffitiMenu::ANSWER_YES;
					menu->PlayMenuSound(eSYSSOUND_CURSOR);
				}
				if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
					menu->pageBoxEntry = CGraffitiMenu::ANSWER_NO;
					menu->PlayMenuSound(eSYSSOUND_CURSOR);
				}
				if (menu->pageBoxEntry < 0 || menu->pageBoxEntry > 1) {
					menu->pageBoxEntry = CGraffitiMenu::ANSWER_NO;
				}
				if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
					if (menu->pageBoxEntry == CGraffitiMenu::ANSWER_YES) {
						choice = 1;
						menu->PlayMenuSound(eSYSSOUND_OK);
					} else {
						choice = -1;
						menu->PlayMenuSound(eSYSSOUND_BACK);
					}
				}
				if (g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK)) {
					menu->PlayMenuSound(eSYSSOUND_BACK);
					menu->boardState = this->pickedSize == -1 ? 0 : 11;
					// a defect, also twice below: for an empty cell pickedSize is -1 and
					// the word in front is written
					menu->tags[0].selected[this->pickedSize] = this->previousTag;
				} else {
					if (choice == 1) {
						DWORD threadId;
						menu->boardState = eGRAFFITIBOARD_SAVE;
						g_lpActMan->SetGlobal(eGLOBAL_TAGHARDDISK, menu->fromHardDisk);
						g_lpActMan->SetGlobal(eGLOBAL_TAGCELL, menu->cellIndex);
						g_lpActMan->SetGlobal(eGLOBAL_TAGSAVEDONE, 0);
						CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)SaveThread, NULL, 0, &threadId);
						return;
					}
					if (choice >= 0) {
						break;
					}
					menu->boardState = this->pickedSize == -1 ? 0 : 11;
					menu->tags[0].selected[this->pickedSize] = this->previousTag;
				}
				break;
			case eGRAFFITIBOARD_SAVE:
				if (g_lpActMan->GetGlobal(eGLOBAL_TAGSAVEDONE)) {
					menu->tags[0].selected[this->pickedSize] = this->previousTag;
					SetFadeEndColour(0xFF000000, 0.05f);
					menu->boardState = eGRAFFITIBOARD_LEAVE;
					this->editorRestored = 0;
					return;
				}
				break;
			}
			break;
		case eGRAFFITIMODE_LETTERS:
			menu->modelShown[82] = 1;
			menu->modelShown[83] = 1;
			if (menu->screen == eGRAFFITISCREEN_FONT) {
				menu->modelShown[126] = 1;
			} else if (menu->screen == eGRAFFITISCREEN_PERSPECTIVE) {
				menu->modelShown[127] = 1;
			} else if (menu->screen != eGRAFFITISCREEN_KEYBOARD) {
				menu->modelShown[125] = 1;
			}
			menu->modelShown[61] = 1;
			menu->sceneDepth = g_partsSceneDepths[this->tagSize];
			break;
		case eGRAFFITIMODE_BRUSH:
			menu->modelShown[17] = 1;
			menu->modelShown[18] = 1;
			break;
		}
		if (menu->padState == 0) {
			menu->StepEditor();
			if (menu->mode != eGRAFFITIMODE_SAVE && menu->screen != eGRAFFITISCREEN_SAVE && menu->screen != eGRAFFITISCREEN_KEYBOARD &&
			    (menu->screen != eGRAFFITISCREEN_ZOOM || menu->zoomAnimation == eGRAFFITIZOOM_REST) &&
			    (g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK))) {
				this->ShowList();
				menu->PlayMenuSound(eSYSSOUND_BACK);
				return;
			}
		}
		break;
	default:
		return;
	}

screen:
	this->ShowEntries();
	switch (menu->screen) {
	case eGRAFFITISCREEN_ERASEALL:
		result = menu->InputEraseAllBox();
		if (result == 1) {
			menu->EraseAll();
			break;
		}
		if (result != -1) {
			return;
		}
		break;
	case eGRAFFITISCREEN_SAVE:
		if (menu->mode == eGRAFFITIMODE_SAVE) {
			return;
		}
		if (menu->boardState == -1) {
			if (!IsFadeOver()) {
				return;
			}
			SetFadeEndColour(0, 1.0f / 60.0f);
			menu->mode = eGRAFFITIMODE_SAVE;
			menu->boardState = -1;
			menu->tagType = eGRAFFITITAGTYPE_CUSTOM;
			menu->driveSlot = eGRAFFITIDRIVE_HARDDISK;
			menu->ResetBoardCursor();
			SetFadeEndColour(0xFF000000, 0.05f);
			return;
		}
		result = menu->InputSaveBox();
		if (result == 1) {
			menu->boardState = -1;
			SetFadeEndColour(0xFF000000, 0.05f);
			menu->driveSlot = eGRAFFITIDRIVE_HARDDISK;
			menu->ResetBoardCursor();
			return;
		}
		if (result != -1) {
			return;
		}
		break;
	case eGRAFFITISCREEN_LEAVE:
		if (menu->phase == eGRAFFITIPHASE_FADEOUT) {
			menu->modelShown[32] = 1;
			menu->modelShown[36] = 1;
			menu->modelShown[35] = 1;
			menu->modelShown[30] = 1;
			if (IsFadeOver()) {
				this->SetDelete(this);
				this->SetDeleteChild(this->m_lpChild);
			}
			return;
		}
		result = menu->InputLeaveBox(1);
		if (result == 1) {
			SetFadeEndColour(0xFF000000, 0.05f);
			menu->phase = eGRAFFITIPHASE_FADEOUT;
			return;
		}
		if (result != -1) {
			return;
		}
		break;
	case eGRAFFITISCREEN_STAMP:
		menu->StepStamp();
		if (menu->padState == 0) {
			menu->cursorMode = eGRAFFITICURSOR_STAMP;
		}
		return;
	case eGRAFFITISCREEN_KEYBOARD:
		switch (menu->keyboardPhase) {
		case eGRAFFITIKEYBOARD_FADEOUT:
			this->keyboardFade -= 0.08f;
			if (this->keyboardFade <= 0.0f) {
				this->keyboardFade = 0.0f;
				goto back;
			}
			break;
		case eGRAFFITIKEYBOARD_INPUT:
			menu->showKeyGlyph = 1;
			if (menu->padState == 0 && menu->InputKeyboard()) {
				menu->keyboardPhase = eGRAFFITIKEYBOARD_FADEOUT;
				this->keyboardFade = 1.0f;
			}
			break;
		case eGRAFFITIKEYBOARD_FADEIN:
			this->keyboardFade += 0.08f;
			if (this->keyboardFade >= 1.0f) {
				this->keyboardFade = 1.0f;
				menu->keyboardPhase = eGRAFFITIKEYBOARD_INPUT;
			}
			menu->ShowKeyboard();
			return;
		default:
			return;
		}
		menu->ShowKeyboard();
		return;
	case eGRAFFITISCREEN_DESIGN:
		if (menu->padState == 0) {
			menu->SelectPart();
			menu->StepPartDesign();
		}
		return;
	case eGRAFFITISCREEN_FONT:
		if (menu->padState == 0) {
			menu->SelectPart();
			menu->StepPartFont();
		}
		return;
	case eGRAFFITISCREEN_MOVE:
		if (menu->padState == 0) {
			menu->SelectPart();
			menu->InputMove();
		}
		return;
	case eGRAFFITISCREEN_SCALE:
		if (menu->padState == 0) {
			menu->SelectPart();
			menu->InputScale();
		}
		return;
	case eGRAFFITISCREEN_TURN:
		if (menu->padState == 0) {
			menu->SelectPart();
			menu->InputTurn();
		}
		return;
	case eGRAFFITISCREEN_CLEAR:
		if (this->partCount == 0) {
			break;
		}
		if (menu->padState == 0) {
			menu->SelectPart();
			menu->ClearPart();
		}
		return;
	case eGRAFFITISCREEN_PERSPECTIVE:
		if (menu->padState == 0) {
			menu->StepPerspective();
		}
		return;
	case eGRAFFITISCREEN_SPRAY:
		if (menu->padState == 0) {
			menu->StepBrushSize();
			menu->InputColourPicker();
			menu->cursorMode = eGRAFFITICURSOR_BRUSH;
		}
		menu->modelShown[22] = 1;
		return;
	case eGRAFFITISCREEN_ERASER:
		if (menu->padState == 0) {
			menu->StepBrushSize();
			menu->cursorMode = eGRAFFITICURSOR_ERASER;
		}
		return;
	case eGRAFFITISCREEN_ZOOM:
		menu->modelShown[57] = 1;
		menu->modelShown[59] = 1;
		menu->modelShown[60] = 1;
		menu->motion[60] = 0;
		menu->frame[60] = (float)menu->zoom;
		if (menu->zoomAnimation != eGRAFFITIZOOM_REST) {
			if (menu->zoomAnimation == eGRAFFITIZOOM_IN) {
				menu->sceneDepth -= 16.0f;
				if (menu->sceneDepth <= g_scenePositions[menu->zoom * 5 + this->tagSize].depth) {
					menu->sceneDepth = g_scenePositions[menu->zoom * 5 + this->tagSize].depth;
					menu->zoomAnimation = eGRAFFITIZOOM_REST;
				}
			} else if (menu->zoomAnimation == eGRAFFITIZOOM_OUT) {
				menu->sceneDepth += 16.0f;
				if (menu->sceneDepth >= g_scenePositions[menu->zoom * 5 + this->tagSize].depth) {
					menu->sceneDepth = g_scenePositions[menu->zoom * 5 + this->tagSize].depth;
					menu->zoomAnimation = eGRAFFITIZOOM_REST;
				}
			}
			return;
		}
		if (menu->padState == 0) {
			if ((g_activeControllerInput.pressedButtonMask & ePAD_LEFT) && menu->zoom > 0) {
				menu->PlayMenuSound(eSYSSOUND_CURSOR);
				menu->zoomAnimation = eGRAFFITIZOOM_OUT;
				menu->scrollX *= 0.5f;
				menu->zoom--;
				menu->scrollY *= 0.5f;
				menu->brushX *= 0.5f;
				menu->brushY *= 0.5f;
				menu->lastBrushX *= 0.5f;
				menu->lastBrushY *= 0.5f;
			}
			if ((g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) && menu->zoom < 2) {
				menu->PlayMenuSound(eSYSSOUND_CURSOR);
				menu->zoomAnimation = eGRAFFITIZOOM_IN;
				menu->brushX += menu->brushX;
				menu->zoom++;
				menu->brushY += menu->brushY;
				menu->lastBrushX += menu->lastBrushX;
				menu->lastBrushY += menu->lastBrushY;
				menu->scrollX = menu->scrollX + menu->scrollX + menu->brushX * 0.5f;
				menu->scrollY = menu->scrollY + menu->scrollY + menu->brushY * 0.5f;
			}
		}
		if (g_pictureFrames[menu->zoom * 5 + menu->tagSize].width - g_pictureFrames[menu->zoom * 5 + menu->tagSize].left < menu->scrollX) {
			menu->scrollX = g_pictureFrames[menu->zoom * 5 + menu->tagSize].width - g_pictureFrames[menu->zoom * 5 + menu->tagSize].left;
		}
		if (menu->scrollX < 0.0f) {
			menu->scrollX = 0.0f;
		}
		if (g_pictureFrames[menu->zoom * 5 + menu->tagSize].height - g_pictureFrames[menu->zoom * 5 + menu->tagSize].top < menu->scrollY) {
			menu->scrollY = g_pictureFrames[menu->zoom * 5 + menu->tagSize].height - g_pictureFrames[menu->zoom * 5 + menu->tagSize].top;
		}
		if (menu->scrollY < 0.0f) {
			menu->scrollY = 0.0f;
		}
		menu->sceneX = g_scenePositions[this->tagSize + menu->zoom * 5].x;
		menu->sceneY = g_scenePositions[this->tagSize + menu->zoom * 5].y;
		menu->sceneDepth = g_scenePositions[this->tagSize + menu->zoom * 5].depth;
		menu->zoomAnimation = eGRAFFITIZOOM_REST;
		if (menu->padState != 0 || !(g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
			return;
		}
		menu->PlayMenuSound(eSYSSOUND_OK);
		break;
	default:
		return;
	}
back:
	this->ShowList();
}

// Address: 0x00127FD0
// Status: matching
// Moves the cursor over the tools of the brush (mode 2) or of the letters (mode 3), of which only the first
// can be picked while the tag has no letters.
void CGraffitiCreator::ReadEntryInput() {
	WORD last = 0;
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	if (menu->mode == eGRAFFITIMODE_BRUSH) {
		last = 6;
	} else if (menu->mode == eGRAFFITIMODE_LETTERS) {
		last = 7;
		if (this->partCount == 0) {
			last = 0;
		}
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		menu->holdLeft++;
	} else {
		menu->holdLeft = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		menu->holdRight++;
	} else {
		menu->holdRight = 0;
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_LEFT) || menu->holdLeft > 25) {
		menu->PlayMenuSound(eSYSSOUND_CURSOR);
		if (menu->holdLeft > 25) {
			menu->holdLeft = 20;
		}
		if (--this->cursor < 0) {
			this->cursor = last;
		}
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) || menu->holdRight > 25) {
		menu->PlayMenuSound(eSYSSOUND_CURSOR);
		if (menu->holdRight > 25) {
			menu->holdRight = 20;
		}
		if (++this->cursor > last) {
			this->cursor = 0;
		}
	}
	if (this->cursor > last) {
		this->cursor = 0;
	}
	if (!(g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK))) {
	if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
		menu->PlayMenuSound(eSYSSOUND_OK);
		WORD base = 0;
		if (menu->mode == eGRAFFITIMODE_LETTERS) {
			base = 8;
		}
		int entry = g_mainEntryScreens[base + this->cursor];
		if (entry == eGRAFFITISCREEN_LETTERS) {
			menu->mode = eGRAFFITIMODE_LETTERS;
			this->mainCursor = this->cursor;
			this->cursor = 0;
			return;
		}
		if (entry == eGRAFFITISCREEN_BRUSH) {
			menu->mode = eGRAFFITIMODE_BRUSH;
			this->cursor = this->mainCursor;
			return;
		}
		this->state = STATE_TOOL;
		menu->screen = entry;
		menu->zoomAnimation = eGRAFFITIZOOM_REST;
		menu->scroll = -482.0f;
		menu->phase = eGRAFFITIPHASE_INPUT;
		switch (entry) {
		case eGRAFFITISCREEN_ZOOM:
			menu->sceneX = g_scenePositions[this->tagSize + menu->zoom * 5].x;
			menu->sceneY = g_scenePositions[this->tagSize + menu->zoom * 5].y;
			menu->sceneDepth = g_scenePositions[this->tagSize + menu->zoom * 5].depth;
			break;
		case eGRAFFITISCREEN_SAVE:
			menu->unused_0x113C = 0;
			menu->pageBoxEntry = CGraffitiMenu::ANSWER_NO;
			break;
		case eGRAFFITISCREEN_LEAVE:
			menu->leaveBoxEntry = CGraffitiMenu::ANSWER_NO;
			break;
		case eGRAFFITISCREEN_ERASEALL:
			menu->eraseAllBoxEntry = CGraffitiMenu::ANSWER_NO;
			break;
		case eGRAFFITISCREEN_KEYBOARD:
			menu->keyboardPage = eKEYBOARDPAGE_LETTERS;
			menu->keyboardColumn = 0;
			menu->keyboardRow = 0;
			menu->keyboardPart = 0;
			menu->keyboardPhase = eGRAFFITIKEYBOARD_FADEIN;
			this->keyboardFade = 0;
			break;
		case eGRAFFITISCREEN_FONT:
		case eGRAFFITISCREEN_MOVE:
		case eGRAFFITISCREEN_SCALE:
		case eGRAFFITISCREEN_TURN:
		case eGRAFFITISCREEN_PERSPECTIVE:
		case eGRAFFITISCREEN_DESIGN:
		case eGRAFFITISCREEN_CLEAR:
			menu->selectedPart = 0;
			break;
		}
	}
	} else {
		if (menu->mode == eGRAFFITIMODE_LETTERS) {
			menu->mode = eGRAFFITIMODE_BRUSH;
			this->cursor = this->mainCursor;
			menu->PlayMenuSound(eSYSSOUND_BACK);
			return;
		}
		this->state = STATE_TOOL;
		menu->screen = eGRAFFITISCREEN_LEAVE;
		menu->zoomAnimation = eGRAFFITIZOOM_REST;
		menu->scroll = -482.0f;
		menu->phase = eGRAFFITIPHASE_INPUT;
		menu->leaveBoxEntry = CGraffitiMenu::ANSWER_NO;
		menu->PlayMenuSound(eSYSSOUND_BACK);
	}
}

// Address: 0x001282C0
// Status: matching
// Shows the icons of the tools, the one under the cursor lit.
void CGraffitiCreator::ShowEntries() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	switch (menu->mode) {
	case eGRAFFITIMODE_LETTERS: {
		int entry = g_mainEntryScreens[8 + this->cursor];
		menu->modelShown[82] = 1;
		menu->modelShown[83] = 1;
		menu->modelShown[61] = 1;
		menu->modelShown[64] = 1;
		menu->modelShown[66] = 1;
		menu->modelShown[68] = 1;
		menu->modelShown[70] = 1;
		menu->modelShown[74] = 1;
		menu->modelShown[76] = 1;
		menu->modelShown[80] = 1;
		menu->modelShown[78] = 1;
		if (entry == eGRAFFITISCREEN_KEYBOARD) {
			menu->modelShown[71] = 1;
			menu->modelShown[70] = 0;
		} else if (entry == eGRAFFITISCREEN_FONT) {
			menu->modelShown[65] = 1;
			menu->modelShown[64] = 0;
		} else if (entry == eGRAFFITISCREEN_PERSPECTIVE) {
			menu->modelShown[67] = 1;
			menu->modelShown[66] = 0;
		} else if (entry == eGRAFFITISCREEN_DESIGN) {
			menu->modelShown[69] = 1;
			menu->modelShown[68] = 0;
		} else if (entry == eGRAFFITISCREEN_TURN) {
			menu->modelShown[75] = 1;
			menu->modelShown[74] = 0;
		} else if (entry == eGRAFFITISCREEN_SCALE) {
			menu->modelShown[77] = 1;
			menu->modelShown[76] = 0;
		} else if (entry == eGRAFFITISCREEN_MOVE) {
			menu->modelShown[81] = 1;
			menu->modelShown[80] = 0;
		} else if (entry == eGRAFFITISCREEN_CLEAR) {
			menu->modelShown[79] = 1;
			menu->modelShown[78] = 0;
		}
		menu->modelShown[1] = 1;
		menu->modelShown[3] = 1;
		menu->modelShown[5] = 1;
		menu->modelShown[7] = 1;
		menu->modelShown[9] = 1;
		menu->modelShown[11] = 1;
		menu->modelShown[13] = 1;
		menu->modelShown[16] = 1;
		break;
	}
	case eGRAFFITIMODE_BRUSH: {
		int entry = g_mainEntryScreens[this->cursor];
		menu->modelShown[3] = 1;
		menu->modelShown[5] = 1;
		menu->modelShown[7] = 1;
		menu->modelShown[9] = 1;
		menu->modelShown[11] = 1;
		menu->modelShown[13] = 1;
		menu->modelShown[15] = 1;
		if (this->state != STATE_TOOL || menu->screen != eGRAFFITISCREEN_LEAVE) {
			if (entry == eGRAFFITISCREEN_SPRAY) {
				menu->modelShown[3] = 0;
				menu->modelShown[4] = 1;
			} else if (entry == eGRAFFITISCREEN_STAMP) {
				menu->modelShown[13] = 0;
				menu->modelShown[14] = 1;
			} else if (entry == eGRAFFITISCREEN_ERASER) {
				menu->modelShown[7] = 0;
				menu->modelShown[8] = 1;
			} else if (entry == eGRAFFITISCREEN_ZOOM) {
				menu->modelShown[9] = 0;
				menu->modelShown[10] = 1;
			} else if (entry == eGRAFFITISCREEN_ERASEALL) {
				menu->modelShown[5] = 0;
				menu->modelShown[6] = 1;
			} else if (entry == eGRAFFITISCREEN_LETTERS) {
				menu->modelShown[15] = 0;
				menu->modelShown[16] = 1;
			} else if (entry == eGRAFFITISCREEN_SAVE) {
				menu->modelShown[12] = 1;
				menu->modelShown[11] = 0;
			}
		}
		break;
	}
	}
}

// Back to the list (state 2), with the menu scrolled in from the left.
inline void CGraffitiCreator::ShowList() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	this->state = STATE_LIST;
	menu->scroll = -482.0f;
}

// Address: 0x0012B280
// Status: matching
// Draws the page by its state, the hints of the two buttons and the message for a missing controller.
void CGraffitiCreator::DrawListDefault(unsigned phase) {
	if (phase == eDRAWPHASE_AFTERSORTED2) {
		CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
		this->showOkHint = 0;
		this->showBackHint = 0;
		if (g_pMGameGLInterface->BeginScene() >= 0) {
			switch (this->state) {
			case STATE_TAG_SIZE:
			case STATE_FADE_TO_LIST:
				if (menu->phase == eGRAFFITIPHASE_DISKFULL) {
					menu->listShown[121] = 1;
				}
				this->DrawTagSizePage();
				break;
			case STATE_ASK_TO_LEAVE:
				this->DrawSceneWithHint();
				this->DrawPage();
				break;
			case STATE_LIST:
				this->showBackHint = 1;
				this->showOkHint = 1;
				this->DrawSceneWithHint();
				this->DrawPage();
				this->DrawScrollingText(menu->screen);
				break;
			case STATE_TOOL:
				this->showBackHint = 1;
				if (menu->screen == eGRAFFITISCREEN_LEAVE) {
					menu->listShown[121] = 1;
					CGraffitiPicker * picker = (CGraffitiPicker *)g_lpActMan->GetAction(eACTID_GRAFFITIPICKER);
					g_pMGameGLInterface->SetDepthBias(-9.0f);
					picker->DrawListModels(0);
					g_pMGameGLInterface->SetDepthBias(0.0f);
				}
				if (menu->screen == eGRAFFITISCREEN_KEYBOARD) {
					if (menu->padState == 0 && menu->keyboardPhase == eGRAFFITIKEYBOARD_INPUT) {
						menu->modelShown[93] = 1;
					}
					this->showBackHint = 0;
				}
				if (menu->mode == eGRAFFITIMODE_SAVE) {
					this->showBackHint = 0;
				}
				this->DrawSceneWithHint();
				this->DrawPage();
				this->DrawScrollingText(menu->screen);
				if (menu->screen == eGRAFFITISCREEN_LEAVE && menu->padState == 0) {
					drawTextNow(65.0f, 140.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, g_eraseWarningTexts[g_Language.Get()][0]);
				}
				break;
			}
			if (this->showBackHint != 0) {
				menu->backIconX = -25.0f;
				menu->backIconY = 15.0f;
				menu->backIconZ = 100.0f;
				menu->DrawHintIcon(1);
				drawTextNow(80.0f, 78.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, g_backHintTexts[g_Language.Get()][0]);
			}
			if (this->showOkHint != 0) {
				menu->okIconX = -16.0f;
				menu->okIconY = 15.0f;
				menu->okIconZ = 100.0f;
				menu->DrawHintIcon(0);
				drawTextNow(170.0f, 78.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, g_okHintTexts[g_Language.Get()][0]);
			}
			if (menu->padState != 0) {
				menu->showReconnectControllerMessage();
			}
			g_pMGameGLInterface->EndScene();
		}
	}
}

// Address: 0x0012B180
// Status: matching
// Draws the scene and the hint for the tool under the cursor.
void CGraffitiCreator::DrawSceneWithHint() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	switch (menu->mode) {
	case eGRAFFITIMODE_LETTERS: {
		this->DrawScene();
		int index = this->cursor + 8;
		if (this->state == STATE_TOOL) {
			if (menu->screen == eGRAFFITISCREEN_KEYBOARD) {
				return;
			}
			drawTextNow(68.0f, 376.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_entryHintTexts[g_Language.Get()][index]);
		} else {
			drawTextNow(68.0f, 376.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_entryHintTexts[g_Language.Get()][index]);
		}
		return;
	}
	case eGRAFFITIMODE_BRUSH:
		this->DrawScene();
		if ((this->state != STATE_TOOL || menu->screen != eGRAFFITISCREEN_LEAVE) && this->state != STATE_ASK_TO_LEAVE) {
			int index = this->cursor;
			drawTextNow(54.0f, 370.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_entryHintTexts[g_Language.Get()][index]);
		}
		return;
	}
}

// These two are static: as globals DrawScene compiles differently.
// Address: 0x00258FA0
static UINT  g_pulseRising = 0;   // whether g_pulseAlpha is rising
// Address: 0x00258FA4
static float g_cursorMotionFrame = 0.0f;         // the frame of the cursor's animation

// The middle of the brush's cursor, which is 80 by 96
inline float brushCentreX(CGraffitiMenu * menu) {
	return menu->brushX + 40.0f;
}
inline float brushCentreY(CGraffitiMenu * menu) {
	return menu->brushY + 48.0f;
}

// Address: 0x0012A640
// Status: matching
// Draws the walls, seen from the brush when the camera follows it, then the models that are shown.
void CGraffitiCreator::DrawScene() {
	UINT keys[2] = { 1, 0 };
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	CGraffitiCamera * camera = (CGraffitiCamera *)g_lpActMan->GetAction(eACTID_GRAFFITICAMERA);
	if (g_pulseRising == 0) {
		g_pulseAlpha -= 8;
		if (g_pulseAlpha <= 0x60) {
			g_pulseRising = 1;
		}
	} else {
		g_pulseAlpha += 8;
		if (g_pulseAlpha >= 0xFF) {
			g_pulseRising = 0;
		}
	}
	Motion * motion = menu->motionDat[1];
	if (motion != NULL) {
		g_cursorMotionFrame += 1.0f;
		if (g_cursorMotionFrame >= (float)motion->frames) {
			g_cursorMotionFrame = 0.0f;
		}
	}
	if (g_pMGameGLInterface->BeginScene() >= 0) {
		SET_ALPHA_BLEND(TRUE);
		SET_LIGHTING(TRUE);
		SET_TEXTURE_OP(0, eTEXTUREOP_MODULATE);
		SET_TEXTURE_OP(1, eTEXTUREOP_DISABLE);
		g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
		g_pMGameGLInterface->setRenderTargetFromArray(-1);
		g_pMGameGLInterface->setViewport(NULL);
		float x = 0.0f;
		float y = 0.0f;
		if (menu->mode != eGRAFFITIMODE_LETTERS) {
			if (g_cameraFollowsBrush[menu->zoom][menu->tagSize] != 0) {
				x = brushCentreX(menu);
				y = brushCentreY(menu);
				if (menu->zoom == 1) {
					x = x * 0.5f;
				}
				if (menu->zoom == 2) {
					x = x * 0.25f;
				}
				if (menu->zoom == 1) {
					y = y * 0.5f;
				}
				if (menu->zoom == 2) {
					y = y * 0.25f;
				}
				x = x - g_pictureFrames[menu->tagSize].width * 0.5f;
				y = y - g_pictureFrames[menu->tagSize].height * 0.5f;
			}
		}
		x = x * g_pictureScales[menu->tagSize].x;
		y = -(y * g_pictureScales[menu->tagSize].y);
		PushMatrix();
		camera->target.x = camera->eye.x = x;
		camera->target.y = camera->eye.y = y;
		LookAt(&camera->eye, &camera->target, 0);
		for (int i = 0; i < 12; i++) {
			if (menu->wallShown[i] != 0) {
				PushMatrix();
				menu->wallModels[i]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_NONE);
				if (i == 0 || i == 1) {
					TranslateZ(menu->sceneDepth);
					SET_MODEL_FLAG(menu->wallModels[i], eMODELFLAG_LIT, TRUE);
					menu->wallModels[i]->drawMode = eMODELDRAW_PLAIN;
					menu->wallModels[i]->Draw(0, 0);
				} else {
					g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
					keys[1] = menu->renderKey;
					menu->wallModels[i]->partTextures = keys;
					TranslateZ(menu->sceneDepth);
					SET_MODEL_FLAG(menu->wallModels[i], eMODELFLAG_LIT, FALSE);
					menu->wallModels[i]->drawMode = eMODELDRAW_PLAIN;
					menu->wallModels[i]->Draw(0, 0);
					SET_TEXTURE(0, -1);
					g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
				}
				menu->wallModels[i]->entryList->ResetTextureTransform(0);
				PopMatrix();
			}
		}
		camera->SetFarViewCamera();
		PopMatrix();
		for (int i = 0; i < 128; i++) {
			if (menu->modelShown[i] == 0) {
				continue;
			}
			menu->models[i]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_NONE);
			menu->models[i]->drawMode = eMODELDRAW_PLAIN;
			menu->models[i]->SetPartColour(0xFFFFFFFF);
			SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
			switch (i) {
			case 19:
			case 20:
			case 21: {
				PushIdentityMatrix();
				Translate(menu->cursorX - x, menu->cursorY - y, menu->sceneDepth);
				LightSettings light;
				g_lightStack.CopyDefaultPart(&light);
				light.fogEnable = FALSE;
				light.lightDirection1.x = 0.0f;
				light.lightDirection1.y = 0.0f;
				light.lightDirection1.z = 1.0f;
				light.lightColour = 0xFFFFFF;
				light.ambient = 0;
				g_lightStack.PushPart();
				g_lightStack.SetPart(&light);
				g_lightStack.ApplyPartLights(FALSE);
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
				CModel * model = menu->models[i];
				// the second test never decides, but without it the function compiles differently
				if (i != 19 || i == 20) {
					model->SetPartColour((((menu->colourR | 0xFFFFFF00) << 8 | menu->colourG) << 8) | menu->colourB);
				}
				menu->models[i]->drawMode = eMODELDRAW_PLAIN;
				if (i == 20) {
					if (menu->still == 0x4BF) {
						menu->PlayMenuSound(7);
					}
					if (menu->still >= 1200 && menu->sprayDelay == 0) {
						menu->models[20]->Draw(menu->motionDat[1], g_cursorMotionFrame);
						if (menu->still >= 1260) {
							menu->still = 0;
						}
					} else {
						menu->models[20]->Draw(0, 0);
					}
				} else {
					menu->models[i]->Draw(0, 0);
				}
				g_lightStack.PopPart();
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			}
			case 48:
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				g_stampU = g_stampOffsets[menu->stamp].u;
				g_stampV = g_stampOffsets[menu->stamp].v;
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
				menu->models[i]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_TEXCOORDS);
				menu->models[i]->entryList->SetTextureTransform(0, g_stampTexTransform);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->Draw(0, 0);
				menu->models[i]->entryList->ResetTextureTransform(0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			case 84:
			case 85:
			case 93: {
				PushMatrix();
				float f;
				if (menu->screen == eGRAFFITISCREEN_KEYBOARD) {
					f = (float)menu->keyboardPart;
					g_pMGameGLInterface->SetDepthBias(-11.0f);
				} else {
					f = (float)menu->selectedPart;
					g_pMGameGLInterface->SetDepthBias(-9.0f);
				}
				if (f < 0.0f) {
					if (f == -2.0f) {
						f = 0.0f;
					} else {
						f = 2.6f;
					}
				}
				float z = menu->partsZ - 0.01f;
				Translate(f + f + menu->partsX, menu->partsY, z);
				menu->models[i]->Draw(0, 0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			}
			case 1:
			case 3:
			case 5:
			case 7:
			case 9:
			case 11:
			case 13:
			case 15: {
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->drawMode = eMODELDRAW_PLAIN;
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
				CModel * model = menu->models[i];
				if (this->state == STATE_TOOL) {
					model->SetPartColour(0xFF606060);
				} else {
					model->SetPartColour(0xFFFFFFFF);
				}
				menu->models[i]->Draw(0, 0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			}
			case 64:
			case 66:
			case 68:
			case 70:
			case 74:
			case 76:
			case 78:
			case 80: {
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->drawMode = eMODELDRAW_PLAIN;
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
				CModel * model = menu->models[i];
				if (menu->mode == eGRAFFITIMODE_LETTERS) {
					if (this->partCount == 0 && i != 70) {
						model->SetPartColour(0xFF606060);
					}
				} else {
					model->SetPartColour(0xFFFFFFFF);
				}
				menu->models[i]->Draw(0, 0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			}
			case 4:
			case 6:
			case 8:
			case 10:
			case 12:
			case 14:
			case 16:
			case 17:
			case 18:
			case 24:
			case 28:
			case 31:
			case 35:
			case 38:
			case 42:
			case 65:
			case 67:
			case 69:
			case 71:
			case 75:
			case 77:
			case 79:
			case 81:
			case 82:
			case 83:
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->drawMode = eMODELDRAW_BYMATERIAL;
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, TRUE);
				menu->models[i]->Draw(0, 0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			case 23:
			case 27:
			case 30:
			case 34:
			case 37:
			case 41:
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->Draw(0, 0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			default:
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				if (menu->frame[i] == 0.0f) {
					menu->models[i]->Draw(0, 0);
				} else {
					menu->models[i]->Draw(menu->motionDat[menu->motion[i]], menu->frame[i]);
				}
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			}
			PopMatrix();
			menu->models[i]->entryList->ResetTextureTransform(0);
		}
		if (menu->selectionModel >= 88 && menu->selectionModel <= 92) {
			PushMatrix();
			TranslateZ(menu->sceneDepth);
			menu->models[menu->selectionModel]->drawMode = eMODELDRAW_PLAIN;
			SET_MODEL_FLAG(menu->models[menu->selectionModel], eMODELFLAG_LIT, FALSE);
			menu->models[menu->selectionModel]->SetPartColour((g_pulseAlpha | 0xFFFFFF00) << 16);
			menu->models[menu->selectionModel]->Draw(0, 0);
			PopMatrix();
		}
		if (this->state == STATE_TOOL && menu->screen == eGRAFFITISCREEN_KEYBOARD) {
			this->DrawKeyboardModels(this->keyboardFade);
		}
		g_pMGameGLInterface->EndScene();
	}
}

// Address: 0x0012B0A0
// Status: matching
// Draws the page of the mode: the brush (2), the letters (3) or the save page (4). The end is written twice:
// behind the switch it compiles differently.
void CGraffitiCreator::DrawPage() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	switch (menu->mode) {
	case eGRAFFITIMODE_SAVE:
		this->DrawSavePage();
		return;
	case eGRAFFITIMODE_LETTERS:
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
		this->RenderLetteringPage();
		SET_TEXTURE(0, -1);
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		return;
	case eGRAFFITIMODE_BRUSH:
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
		this->RenderPaintPage();
		SET_TEXTURE(0, -1);
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		return;
	}
}

// Address: 0x001284F0
// Status: matching
// Draws the hint of a tool as a line that runs to the left; a second copy follows the first.
void CGraffitiCreator::DrawScrollingText(int index) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	if (this->state == STATE_LIST) {
		index = 17;
	}
	if (g_screenHasText[index] != 0 && menu->mode != eGRAFFITIMODE_SAVE) {
		D3DRECT strip = {80, 38, 560, 68};
		g_pMGameGLInterface->setViewport(&strip);
		float textWidth = TextStringWidth(1.0f, g_screenDescriptions[g_Language.Get()][index]);
		int width = strip.x2 - strip.x1;
		menu->scroll += 1.0f;
		if (textWidth < menu->scroll) {
			menu->scroll = 0.0f;
		}
		drawTextNow(78.0f - menu->scroll, 42.0f, 1.0f, 0xFFFFFFFF, 1.0f, 1.0f, g_screenDescriptions[g_Language.Get()][index]);
		if (textWidth - menu->scroll < (float)width) {
			drawTextNow(78.0f - menu->scroll + textWidth, 42.0f, 1.0f, 0xFFFFFFFF, 1.0f, 1.0f, g_screenDescriptions[g_Language.Get()][index]);
		}
		g_pMGameGLInterface->setViewport(NULL);
	}
}

// Address: 0x00128680
// Status: matching
// Draws the keys of the keyboard that are shown, with the letters of its page.
void CGraffitiCreator::DrawKeyboardModels(float alpha) {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	D3DCOLOR colour = ((int)(alpha * 255.0f) << 24) | 0xFFFFFF;
	for (UINT i = 0; i < 70; i++) {
		if (menu->keyboardShown[i] != 0) {
			PushMatrix();
			g_pMGameGLInterface->SetDepthBias(-10.0f);
			LightSettings light;
			g_lightStack.CopyDefaultPart(&light);
			light.fogEnable = FALSE;
			light.lightDirection1.x = 0.0f;
			light.lightDirection1.y = 0.0f;
			light.lightDirection1.z = 1.0f;
			light.lightColour = 0xFFFFFF;
			light.ambient = 0xFFFFFF;
			g_lightStack.PushPart();
			g_lightStack.SetPart(&light);
			g_lightStack.ApplyPartLights(FALSE);
			menu->keyboard[i]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_TEXCOORDS);
			if (i >= 1 && i <= 60 && menu->keyboardPage != eKEYBOARDPAGE_LETTERS) {
				if (menu->keyboardPage == eKEYBOARDPAGE_KANA) {
					menu->keyboard[i]->entryList->SetTextureTransform(0, g_keyboardPage1Transform);
				} else {
					menu->keyboard[i]->entryList->SetTextureTransform(0, g_keyboardPage2Transform);
				}
			} else {
				menu->keyboard[i]->entryList->SetTextureTransform(0, g_keyboardPage0Transform);
			}
			Translate(menu->partsX, menu->partsY, menu->partsZ);
			menu->keyboard[i]->drawMode = eMODELDRAW_PLAIN;
			SET_MODEL_FLAG(menu->keyboard[i], eMODELFLAG_LIT, TRUE);
			menu->keyboard[i]->SetPartColour(colour);
			menu->keyboard[i]->Draw(0, 0);
			menu->keyboard[i]->entryList->ResetTextureTransform(0);
			g_lightStack.PopPart();
			g_pMGameGLInterface->SetDepthBias(0.0f);
			PopMatrix();
		}
	}
}

// Address: 0x00128820
// Status: matching
// Draws the save page: its board of saved tags and the hint or question of its state.
void CGraffitiCreator::DrawSavePage() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	CGraffitiPicker * picker = (CGraffitiPicker *)g_lpActMan->GetAction(eACTID_GRAFFITIPICKER);
	picker->ShowSavedTags();
	menu->listShown[113] = 1;
	menu->listShown[134] = 1;
	menu->listShown[135] = 1;
	if (menu->driveSlot >= eGRAFFITIDRIVE_HARDDISK) {
		menu->listShown[114] = 1;
		menu->listShown[7] = 1;
		menu->listShown[111] = 1;
		menu->listShown[8] = 1;
		menu->listShown[117] = 1;
		menu->listShown[118] = 1;
	}
	switch (menu->boardState) {
	case eGRAFFITIBOARD_SAVE:
		menu->listShown[121] = 1;
		break;
	case eGRAFFITIBOARD_NOTREAD:
	case eGRAFFITIBOARD_NOTWRITTEN:
	case eGRAFFITIBOARD_DISKFULL:
		menu->listShown[121] = 1;
		break;
	default:
		menu->listShown[123] = 1;
		break;
	}
	menu->backIconX = -24.0f;
	menu->backIconY = 5.4f;
	menu->backIconZ = 100.0f;
	picker->DrawListModels(FALSE);
	if (menu->boardState != eGRAFFITIBOARD_NOTREAD && menu->boardState != eGRAFFITIBOARD_NOTWRITTEN && menu->boardState != eGRAFFITIBOARD_DISKFULL && menu->boardState != eGRAFFITIBOARD_SAVE &&
		menu->padState == 0) {
		drawTextNow(90.0f, 173.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_backHintTexts[g_Language.Get()][0]);
	}
	menu->Nop0Arg();
	menu->DrawCellNumber();
	switch (menu->boardState) {
	case eGRAFFITIBOARD_PICK:
	case eGRAFFITIBOARD_SCAN:
		drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][0]);
		break;
	case eGRAFFITIBOARD_DISKFULL:
		if (menu->padState == 0) {
			menu->ShowSaveMessage(eGRAFFITIMESSAGE_DISKFULL);
			drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][0]);
		}
		break;
	case eGRAFFITIBOARD_NOTREAD:
		if (menu->padState == 0) {
			menu->ShowSaveMessage(eGRAFFITIMESSAGE_NOTREAD);
			drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][1]);
		}
		break;
	case eGRAFFITIBOARD_NOTWRITTEN:
		if (menu->padState == 0) {
			menu->ShowSaveMessage(eGRAFFITIMESSAGE_NOTWRITTEN);
			if (menu->slotGood[menu->cellIndex] != 0) {
				drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][1]);
			} else {
				drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][2]);
			}
		}
		break;
	case eGRAFFITIBOARD_SHOWTAG:
	case eGRAFFITIBOARD_HIDETAG:
		if (menu->padState == 0) {
			g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
			g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
			menu->RenderPictureUnlit(this->pickedSize);
			menu->DrawPreviewQuadWithAlpha(this->pickedSize, menu->tagFade);
			SET_TEXTURE(0, -1);
			g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
			g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		}
		break;
	case eGRAFFITIBOARD_SAVE:
		if (menu->padState == 0) {
			menu->ShowSaveMessage(eGRAFFITIMESSAGE_SAVES);
		}
	case eGRAFFITIBOARD_ASK:
		menu->HideYesNoModels();
		menu->modelShown[32] = 1;
		menu->modelShown[36] = 1;
		if (menu->pageBoxEntry == CGraffitiMenu::ANSWER_YES) {
			menu->modelShown[35] = 1;
			menu->modelShown[30] = 1;
		} else {
			menu->modelShown[34] = 1;
			menu->modelShown[31] = 1;
		}
		menu->DrawYesNoModels();
		if (menu->slotGood[menu->cellIndex] != 0) {
			drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][1]);
			if (menu->padState == 0 && menu->boardState != eGRAFFITIBOARD_SAVE) {
				g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
				menu->RenderPictureUnlit(this->pickedSize);
				menu->DrawPreviewQuadWithMenuAlpha(this->pickedSize);
				SET_TEXTURE(0, -1);
				g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
			}
		} else {
			drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][2]);
		}
		break;
	}
}

// Address: 0x00128C00
// Status: matching
// Draws the picture with the brush on it into its texture, and the colour picker while it is open (screen 0).
// rect is declared up here: in the block that uses it the function compiles differently.
void CGraffitiCreator::RenderPaintPage() {
	D3DRECT rect;
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	SET_ALPHA_BLEND(TRUE);
	SET_LIGHTING(TRUE);
	if (g_pMGameGLInterface->setRenderTargetFromArray(g_textureSlots.getTexIndex(menu->renderKey)) >= 0) {
		rect.x1 = 0;
		rect.y1 = 0;
		rect.x2 = (int)g_pictureFrames[menu->tagSize].width;
		rect.y2 = (int)g_pictureFrames[menu->tagSize].height;
		g_pMGameGLInterface->setViewport(&rect);
		g_pMGameGLInterface->setClearColour(0);
		g_pMGameGLInterface->clear(0xFFFFFFFF);
		if (g_pMGameGLInterface->BeginScene() >= 0) {
			SET_TEXTURE_OP(0, eTEXTUREOP_MODULATE);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			menu->DrawCanvasBackground();
			menu->DrawEditorPicture();
			menu->DrawLayer();
			if (menu->cursorMode != eGRAFFITICURSOR_NONE) {
				menu->DrawBrushCursor();
			}
			g_pMGameGLInterface->setRenderTargetFromArray(-1);
			g_pMGameGLInterface->setViewport(NULL);
			if (menu->screen == eGRAFFITISCREEN_SPRAY) {
				menu->DrawColourPicker();
			}
			g_pMGameGLInterface->EndScene();
		}
	}
}

// Address: 0x00128DA0
// Status: matching
// Draws the picture with its letters into its texture, then the letters under it for the tools that show
// them. The loops stay: with memset it compiles differently.
void CGraffitiCreator::RenderLetteringPage() {
	D3DRECT rect;
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	SET_ALPHA_BLEND(TRUE);
	SET_LIGHTING(FALSE);
	if (g_pMGameGLInterface->setRenderTargetFromArray(g_textureSlots.getTexIndex(menu->renderKey)) >= 0) {
		rect.x1 = 0;
		rect.y1 = 0;
		rect.x2 = (int)g_pictureFrames[menu->tagSize].width;
		rect.y2 = (int)g_pictureFrames[menu->tagSize].height;
		g_pMGameGLInterface->setViewport(&rect);
		g_pMGameGLInterface->setClearColour(0);
		g_pMGameGLInterface->clear(0xFFFFFFFF);
		if (g_pMGameGLInterface->BeginScene() >= 0) {
			SET_TEXTURE_OP(0, eTEXTUREOP_MODULATE);
			g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
			menu->DrawCanvasBackground();
			menu->DrawEditorPicture();
			menu->DrawLayer();
			g_pMGameGLInterface->setRenderTargetFromArray(-1);
			g_pMGameGLInterface->setViewport(NULL);
			g_pMGameGLInterface->EndScene();
		}
	}
	switch (menu->screen) {
	case eGRAFFITISCREEN_KEYBOARD:
		for (int i = 0; i < 15; i++) {
			menu->modelShown[109 + i] = 1;
		}
		break;
	case eGRAFFITISCREEN_FONT:
	case eGRAFFITISCREEN_MOVE:
	case eGRAFFITISCREEN_SCALE:
	case eGRAFFITISCREEN_TURN:
	case eGRAFFITISCREEN_DESIGN:
	case eGRAFFITISCREEN_CLEAR:
		for (int k = 0; k < 15; k++) {
			menu->modelShown[94 + k] = 1;
		}
		break;
	}
	if (menu->screen != eGRAFFITISCREEN_KEYBOARD || (menu->padState == 0 && menu->keyboardPhase == eGRAFFITIKEYBOARD_INPUT)) {
		menu->DrawGlyphs();
	}
}

// Address: 0x00227720
int g_mainEntryScreens[8] = {
	eGRAFFITISCREEN_SPRAY, eGRAFFITISCREEN_ERASER, eGRAFFITISCREEN_ZOOM, eGRAFFITISCREEN_STAMP,
	eGRAFFITISCREEN_LETTERS, eGRAFFITISCREEN_ERASEALL, eGRAFFITISCREEN_SAVE, eGRAFFITISCREEN_LEAVE
};

// Address: 0x00227740
DWORD g_partsEntryScreens[10] = {
	eGRAFFITISCREEN_KEYBOARD, eGRAFFITISCREEN_FONT, eGRAFFITISCREEN_MOVE, eGRAFFITISCREEN_SCALE,
	eGRAFFITISCREEN_TURN, eGRAFFITISCREEN_PERSPECTIVE, eGRAFFITISCREEN_DESIGN, eGRAFFITISCREEN_CLEAR,
	eGRAFFITISCREEN_BRUSH
};

// Address: 0x00227768
ScenePosition g_scenePositions[15] = {
	{ 0.0f, 0.0f, 256.0f },
	{ 0.0f, 0.0f, 256.0f },
	{ 0.0f, 0.0f, 256.0f },
	{ 0.0f, 0.0f, 256.0f },
	{ 0.0f, 0.0f, 256.0f },
	{ 0.0f, 0.0f, 128.0f },
	{ 0.0f, 0.0f, 128.0f },
	{ 0.0f, 0.0f, 128.0f },
	{ 0.0f, 0.0f, 128.0f },
	{ 0.0f, 0.0f, 128.0f },
	{ 0.0f, 0.0f, 64.0f },
	{ 0.0f, 0.0f, 64.0f },
	{ 0.0f, 0.0f, 64.0f },
	{ 0.0f, 0.0f, 64.0f },
	{ 0.0f, 0.0f, 64.0f }
};

// Address: 0x0022781C
BYTE g_cameraFollowsBrush[3][5] = { { 0, 0, 0, 0, 1 }, { 1, 1, 1, 1, 1 }, { 1, 1, 1, 1, 1 } };

// Address: 0x0022782C
float g_partsSceneDepths[5] = { 256.0f, 256.0f, 256.0f, 256.0f, 384.0f };

// Address: 0x00227840
BYTE g_screenHasText[20] = { 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 0 };

// Address: 0x00227854
float g_stampTexTransform[7] = {
	1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f
};

// Address: 0x00227870
StampOffset g_stampOffsets[64] = {
	{ 0.0f, 0.0f },
	{ 0.125f, 0.0f },
	{ 0.25f, 0.0f },
	{ 0.375f, 0.0f },
	{ 0.5f, 0.0f },
	{ 0.625f, 0.0f },
	{ 0.75f, 0.0f },
	{ 0.875f, 0.0f },
	{ 0.0f, 0.125f },
	{ 0.125f, 0.125f },
	{ 0.25f, 0.125f },
	{ 0.375f, 0.125f },
	{ 0.5f, 0.125f },
	{ 0.625f, 0.125f },
	{ 0.75f, 0.125f },
	{ 0.875f, 0.125f },
	{ 0.0f, 0.25f },
	{ 0.125f, 0.25f },
	{ 0.25f, 0.25f },
	{ 0.375f, 0.25f },
	{ 0.5f, 0.25f },
	{ 0.625f, 0.25f },
	{ 0.75f, 0.25f },
	{ 0.875f, 0.25f },
	{ 0.0f, 0.375f },
	{ 0.125f, 0.375f },
	{ 0.25f, 0.375f },
	{ 0.375f, 0.375f },
	{ 0.5f, 0.375f },
	{ 0.625f, 0.375f },
	{ 0.75f, 0.375f },
	{ 0.875f, 0.375f },
	{ 0.0f, 0.5f },
	{ 0.125f, 0.5f },
	{ 0.25f, 0.5f },
	{ 0.375f, 0.5f },
	{ 0.5f, 0.5f },
	{ 0.625f, 0.5f },
	{ 0.75f, 0.5f },
	{ 0.875f, 0.5f },
	{ 0.0f, 0.625f },
	{ 0.125f, 0.625f },
	{ 0.25f, 0.625f },
	{ 0.375f, 0.625f },
	{ 0.5f, 0.625f },
	{ 0.625f, 0.625f },
	{ 0.75f, 0.625f },
	{ 0.875f, 0.625f },
	{ 0.0f, 0.75f },
	{ 0.125f, 0.75f },
	{ 0.25f, 0.75f },
	{ 0.375f, 0.75f },
	{ 0.5f, 0.75f },
	{ 0.625f, 0.75f },
	{ 0.75f, 0.75f },
	{ 0.875f, 0.75f },
	{ 0.0f, 0.875f },
	{ 0.125f, 0.875f },
	{ 0.25f, 0.875f },
	{ 0.375f, 0.875f },
	{ 0.5f, 0.875f },
	{ 0.625f, 0.875f },
	{ 0.75f, 0.875f },
	{ 0.875f, 0.875f }
};

// Address: 0x00227A70
UINT g_pulseAlpha = 0xff;

// Address: 0x00227A74
float g_keyboardPage0Transform[6] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };

// Address: 0x00227A8C
float g_keyboardPage1Transform[6] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.20703125f };

// Address: 0x00227AA4
float g_keyboardPage2Transform[6] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.4140625f };

// Address: 0x00227ABC
int g_wallByTagSize[5] = {
	5, 4, 3, 2, 6
};
