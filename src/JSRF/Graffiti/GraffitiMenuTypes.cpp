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
		if (menu->cursorPulse <= 0x32) {
			menu->cursorPulse = 0x32;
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
	memset(&menu->wallShown[0x00], 0, 12);
	memset(&menu->listShown[0x00], 0, 137);
	menu->wallShown[0x00] = 1;
	menu->modelShown[0x00] = 0;
	menu->wallShown[0x01] = 1;
	menu->wallShown[g_wallByTagSize[menu->tagSize]] = 1;
	switch (menu->cursorMode) {
	case eGRAFFITICURSOR_STAMP:
		menu->modelShown[0x15] = 1;
		break;
	case eGRAFFITICURSOR_ERASER:
		menu->modelShown[0x13] = 1;
		break;
	case eGRAFFITICURSOR_BRUSH:
		menu->modelShown[0x14] = 1;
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
			menu->listShown[0x0A] = 1;
			menu->listShown[0x00] = 1;
			menu->listShown[0x01] = 1;
			break;
		case eGRAFFITIMODE_LETTERS:
			menu->modelShown[0x52] = 1;
			menu->modelShown[0x53] = 1;
			menu->modelShown[0x7F] = 1;
			menu->modelShown[0x3D] = 1;
			menu->sceneDepth = g_partsSceneDepths[this->tagSize];
			break;
		case eGRAFFITIMODE_BRUSH:
			if (menu->padState == 0) {
				menu->StepEditor();
			}
			menu->modelShown[0x11] = 1;
			menu->modelShown[0x12] = 1;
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
			menu->listShown[0x0A] = 1;
			menu->listShown[0x00] = 1;
			menu->listShown[0x01] = 1;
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
						menu->pageBoxEntry = 1;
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
					menu->pageBoxEntry = 0;
					menu->PlayMenuSound(eSYSSOUND_CURSOR);
				}
				if (g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) {
					menu->pageBoxEntry = 1;
					menu->PlayMenuSound(eSYSSOUND_CURSOR);
				}
				if (menu->pageBoxEntry < 0 || menu->pageBoxEntry > 1) {
					menu->pageBoxEntry = 1;
				}
				if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
					if (menu->pageBoxEntry == 0) {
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
			menu->modelShown[0x52] = 1;
			menu->modelShown[0x53] = 1;
			if (menu->screen == eGRAFFITISCREEN_FONT) {
				menu->modelShown[0x7E] = 1;
			} else if (menu->screen == eGRAFFITISCREEN_PERSPECTIVE) {
				menu->modelShown[0x7F] = 1;
			} else if (menu->screen != eGRAFFITISCREEN_KEYBOARD) {
				menu->modelShown[0x7D] = 1;
			}
			menu->modelShown[0x3D] = 1;
			menu->sceneDepth = g_partsSceneDepths[this->tagSize];
			break;
		case eGRAFFITIMODE_BRUSH:
			menu->modelShown[0x11] = 1;
			menu->modelShown[0x12] = 1;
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
			menu->modelShown[0x20] = 1;
			menu->modelShown[0x24] = 1;
			menu->modelShown[0x23] = 1;
			menu->modelShown[0x1E] = 1;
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
		menu->modelShown[0x16] = 1;
		return;
	case eGRAFFITISCREEN_ERASER:
		if (menu->padState == 0) {
			menu->StepBrushSize();
			menu->cursorMode = eGRAFFITICURSOR_ERASER;
		}
		return;
	case eGRAFFITISCREEN_ZOOM:
		menu->modelShown[0x39] = 1;
		menu->modelShown[0x3B] = 1;
		menu->modelShown[0x3C] = 1;
		menu->motion[0x3C] = 0;
		menu->frame[0x3C] = (float)menu->zoom;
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
	if ((g_activeControllerInput.pressedButtonMask & ePAD_LEFT) || menu->holdLeft > 0x19) {
		menu->PlayMenuSound(eSYSSOUND_CURSOR);
		if (menu->holdLeft > 0x19) {
			menu->holdLeft = 0x14;
		}
		if (--this->cursor < 0) {
			this->cursor = last;
		}
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) || menu->holdRight > 0x19) {
		menu->PlayMenuSound(eSYSSOUND_CURSOR);
		if (menu->holdRight > 0x19) {
			menu->holdRight = 0x14;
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
			menu->pageBoxEntry = 1;
			break;
		case eGRAFFITISCREEN_LEAVE:
			menu->leaveBoxEntry = 1;
			break;
		case eGRAFFITISCREEN_ERASEALL:
			menu->eraseAllBoxEntry = 1;
			break;
		case eGRAFFITISCREEN_KEYBOARD:
			menu->keyboardPage = 0;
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
		menu->leaveBoxEntry = 1;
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
		menu->modelShown[0x52] = 1;
		menu->modelShown[0x53] = 1;
		menu->modelShown[0x3D] = 1;
		menu->modelShown[0x40] = 1;
		menu->modelShown[0x42] = 1;
		menu->modelShown[0x44] = 1;
		menu->modelShown[0x46] = 1;
		menu->modelShown[0x4A] = 1;
		menu->modelShown[0x4C] = 1;
		menu->modelShown[0x50] = 1;
		menu->modelShown[0x4E] = 1;
		if (entry == eGRAFFITISCREEN_KEYBOARD) {
			menu->modelShown[0x47] = 1;
			menu->modelShown[0x46] = 0;
		} else if (entry == eGRAFFITISCREEN_FONT) {
			menu->modelShown[0x41] = 1;
			menu->modelShown[0x40] = 0;
		} else if (entry == eGRAFFITISCREEN_PERSPECTIVE) {
			menu->modelShown[0x43] = 1;
			menu->modelShown[0x42] = 0;
		} else if (entry == eGRAFFITISCREEN_DESIGN) {
			menu->modelShown[0x45] = 1;
			menu->modelShown[0x44] = 0;
		} else if (entry == eGRAFFITISCREEN_TURN) {
			menu->modelShown[0x4B] = 1;
			menu->modelShown[0x4A] = 0;
		} else if (entry == eGRAFFITISCREEN_SCALE) {
			menu->modelShown[0x4D] = 1;
			menu->modelShown[0x4C] = 0;
		} else if (entry == eGRAFFITISCREEN_MOVE) {
			menu->modelShown[0x51] = 1;
			menu->modelShown[0x50] = 0;
		} else if (entry == eGRAFFITISCREEN_CLEAR) {
			menu->modelShown[0x4F] = 1;
			menu->modelShown[0x4E] = 0;
		}
		menu->modelShown[0x01] = 1;
		menu->modelShown[0x03] = 1;
		menu->modelShown[0x05] = 1;
		menu->modelShown[0x07] = 1;
		menu->modelShown[0x09] = 1;
		menu->modelShown[0x0B] = 1;
		menu->modelShown[0x0D] = 1;
		menu->modelShown[0x10] = 1;
		break;
	}
	case eGRAFFITIMODE_BRUSH: {
		int entry = g_mainEntryScreens[this->cursor];
		menu->modelShown[0x03] = 1;
		menu->modelShown[0x05] = 1;
		menu->modelShown[0x07] = 1;
		menu->modelShown[0x09] = 1;
		menu->modelShown[0x0B] = 1;
		menu->modelShown[0x0D] = 1;
		menu->modelShown[0x0F] = 1;
		if (this->state != STATE_TOOL || menu->screen != eGRAFFITISCREEN_LEAVE) {
			if (entry == eGRAFFITISCREEN_SPRAY) {
				menu->modelShown[0x03] = 0;
				menu->modelShown[0x04] = 1;
			} else if (entry == eGRAFFITISCREEN_STAMP) {
				menu->modelShown[0x0D] = 0;
				menu->modelShown[0x0E] = 1;
			} else if (entry == eGRAFFITISCREEN_ERASER) {
				menu->modelShown[0x07] = 0;
				menu->modelShown[0x08] = 1;
			} else if (entry == eGRAFFITISCREEN_ZOOM) {
				menu->modelShown[0x09] = 0;
				menu->modelShown[0x0A] = 1;
			} else if (entry == eGRAFFITISCREEN_ERASEALL) {
				menu->modelShown[0x05] = 0;
				menu->modelShown[0x06] = 1;
			} else if (entry == eGRAFFITISCREEN_LETTERS) {
				menu->modelShown[0x0F] = 0;
				menu->modelShown[0x10] = 1;
			} else if (entry == eGRAFFITISCREEN_SAVE) {
				menu->modelShown[0x0C] = 1;
				menu->modelShown[0x0B] = 0;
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
					menu->listShown[0x79] = 1;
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
					menu->listShown[0x79] = 1;
					CGraffitiPicker * picker = (CGraffitiPicker *)g_lpActMan->GetAction(eACTID_GRAFFITIPICKER);
					g_pMGameGLInterface->SetDepthBias(-9.0f);
					picker->DrawListModels(0);
					g_pMGameGLInterface->SetDepthBias(0.0f);
				}
				if (menu->screen == eGRAFFITISCREEN_KEYBOARD) {
					if (menu->padState == 0 && menu->keyboardPhase == eGRAFFITIKEYBOARD_INPUT) {
						menu->modelShown[0x5D] = 1;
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
		if (g_alphaBlendEnabled != 1) {
			g_alphaBlendEnabled = 1;
			g_pMGameGLInterface->setAlphaBlendEnabled(1);
		}
		if (g_lighting != 1) {
			g_lighting = 1;
			g_pMGameGLInterface->setLighting(1);
		}
		if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
			g_textureOps[0] = eTEXTUREOP_MODULATE;
			g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
		}
		if (g_textureOps[1] != eTEXTUREOP_DISABLE) {
			g_textureOps[1] = eTEXTUREOP_DISABLE;
			g_pMGameGLInterface->setTextureOps(1, eTEXTUREOP_DISABLE);
		}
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
		LookAt(&camera->eye.x, &camera->target.x, 0);
		for (int i = 0; i < 12; i++) {
			if (menu->wallShown[i] != 0) {
				PushMatrix();
				menu->wallModels[i]->entryList->SetTextureTransformKind(0, 0);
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
					if (g_texIndexPerStage[0] != -1) {
						g_texIndexPerStage[0] = -1;
						g_pMGameGLInterface->setTextureByIndex(0, -1);
					}
					g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
				}
				menu->wallModels[i]->entryList->ResetTextureTransform(0);
				PopMatrix();
			}
		}
		camera->SetFarViewCamera();
		PopMatrix();
		for (int i = 0; i < 0x80; i++) {
			if (menu->modelShown[i] == 0) {
				continue;
			}
			menu->models[i]->entryList->SetTextureTransformKind(0, 0);
			menu->models[i]->drawMode = eMODELDRAW_PLAIN;
			menu->models[i]->SetPartColour(0xFFFFFFFF);
			SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
			switch (i) {
			case 0x13:
			case 0x14:
			case 0x15: {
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
				if (i != 0x13 || i == 0x14) {
					model->SetPartColour((((menu->colourR | 0xFFFFFF00) << 8 | menu->colourG) << 8) | menu->colourB);
				}
				menu->models[i]->drawMode = eMODELDRAW_PLAIN;
				if (i == 0x14) {
					if (menu->still == 0x4BF) {
						menu->PlayMenuSound(7);
					}
					if (menu->still >= 0x4B0 && menu->sprayDelay == 0) {
						menu->models[0x14]->Draw(menu->motionDat[1], g_cursorMotionFrame);
						if (menu->still >= 0x4EC) {
							menu->still = 0;
						}
					} else {
						menu->models[0x14]->Draw(0, 0);
					}
				} else {
					menu->models[i]->Draw(0, 0);
				}
				g_lightStack.PopPart();
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			}
			case 0x30:
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				g_stampU = g_stampOffsets[menu->stamp].u;
				g_stampV = g_stampOffsets[menu->stamp].v;
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
				menu->models[i]->entryList->SetTextureTransformKind(0, 7);
				menu->models[i]->entryList->SetTextureTransform(0, g_stampTexTransform);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->Draw(0, 0);
				menu->models[i]->entryList->ResetTextureTransform(0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			case 0x54:
			case 0x55:
			case 0x5D: {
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
			case 0xB:
			case 0xD:
			case 0xF: {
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
			case 0x40:
			case 0x42:
			case 0x44:
			case 0x46:
			case 0x4A:
			case 0x4C:
			case 0x4E:
			case 0x50: {
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->drawMode = eMODELDRAW_PLAIN;
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, FALSE);
				CModel * model = menu->models[i];
				if (menu->mode == eGRAFFITIMODE_LETTERS) {
					if (this->partCount == 0 && i != 0x46) {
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
			case 0xA:
			case 0xC:
			case 0xE:
			case 0x10:
			case 0x11:
			case 0x12:
			case 0x18:
			case 0x1C:
			case 0x1F:
			case 0x23:
			case 0x26:
			case 0x2A:
			case 0x41:
			case 0x43:
			case 0x45:
			case 0x47:
			case 0x4B:
			case 0x4D:
			case 0x4F:
			case 0x51:
			case 0x52:
			case 0x53:
				PushMatrix();
				g_pMGameGLInterface->SetDepthBias(-9.0f);
				Translate(menu->partsX, menu->partsY, menu->partsZ);
				menu->models[i]->drawMode = eMODELDRAW_BYMATERIAL;
				SET_MODEL_FLAG(menu->models[i], eMODELFLAG_LIT, TRUE);
				menu->models[i]->Draw(0, 0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
				break;
			case 0x17:
			case 0x1B:
			case 0x1E:
			case 0x22:
			case 0x25:
			case 0x29:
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
		if (menu->selectionModel >= 0x58 && menu->selectionModel <= 0x5C) {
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
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		return;
	case eGRAFFITIMODE_BRUSH:
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
		this->RenderPaintPage();
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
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
		index = 0x11;
	}
	if (g_screenHasText[index] != 0 && menu->mode != eGRAFFITIMODE_SAVE) {
		D3DRECT strip = {0x50, 0x26, 0x230, 0x44};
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
			menu->keyboard[i]->entryList->SetTextureTransformKind(0, 7);
			if (i >= 1 && i <= 0x3C && menu->keyboardPage != 0) {
				if (menu->keyboardPage == 1) {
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
	menu->listShown[0x71] = 1;
	menu->listShown[0x86] = 1;
	menu->listShown[0x87] = 1;
	if (menu->driveSlot >= eGRAFFITIDRIVE_HARDDISK) {
		menu->listShown[0x72] = 1;
		menu->listShown[0x07] = 1;
		menu->listShown[0x6F] = 1;
		menu->listShown[0x08] = 1;
		menu->listShown[0x75] = 1;
		menu->listShown[0x76] = 1;
	}
	switch (menu->boardState) {
	case eGRAFFITIBOARD_SAVE:
		menu->listShown[0x79] = 1;
		break;
	case eGRAFFITIBOARD_NOTREAD:
	case eGRAFFITIBOARD_NOTWRITTEN:
	case eGRAFFITIBOARD_DISKFULL:
		menu->listShown[0x79] = 1;
		break;
	default:
		menu->listShown[0x7B] = 1;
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
			if (g_texIndexPerStage[0] != -1) {
				g_texIndexPerStage[0] = -1;
				g_pMGameGLInterface->setTextureByIndex(0, -1);
			}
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
		menu->modelShown[0x20] = 1;
		menu->modelShown[0x24] = 1;
		if (menu->pageBoxEntry == 0) {
			menu->modelShown[0x23] = 1;
			menu->modelShown[0x1E] = 1;
		} else {
			menu->modelShown[0x22] = 1;
			menu->modelShown[0x1F] = 1;
		}
		menu->DrawYesNoModels();
		if (menu->slotGood[menu->cellIndex] != 0) {
			drawTextNow(48.0f, 378.0f, 1.0f, 0xFFFFFFFF, 0.8f, 0.8f, g_saveHintTexts[g_Language.Get()][1]);
			if (menu->padState == 0 && menu->boardState != eGRAFFITIBOARD_SAVE) {
				g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
				g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
				menu->RenderPictureUnlit(this->pickedSize);
				menu->DrawPreviewQuadWithMenuAlpha(this->pickedSize);
				if (g_texIndexPerStage[0] != -1) {
					g_texIndexPerStage[0] = -1;
					g_pMGameGLInterface->setTextureByIndex(0, -1);
				}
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
	if (g_alphaBlendEnabled != 1) {
		g_alphaBlendEnabled = 1;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
	if (g_lighting != 1) {
		g_lighting = 1;
		g_pMGameGLInterface->setLighting(TRUE);
	}
	if (g_pMGameGLInterface->setRenderTargetFromArray(g_textureSlots.getTexIndex(menu->renderKey)) >= 0) {
		rect.x1 = 0;
		rect.y1 = 0;
		rect.x2 = (int)g_pictureFrames[menu->tagSize].width;
		rect.y2 = (int)g_pictureFrames[menu->tagSize].height;
		g_pMGameGLInterface->setViewport(&rect);
		g_pMGameGLInterface->setClearColour(0);
		g_pMGameGLInterface->clear(0xFFFFFFFF);
		if (g_pMGameGLInterface->BeginScene() >= 0) {
			if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
				g_textureOps[0] = eTEXTUREOP_MODULATE;
				g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
			}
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
	if (g_alphaBlendEnabled != 1) {
		g_alphaBlendEnabled = 1;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
	if (g_lighting != 0) {
		g_lighting = 0;
		g_pMGameGLInterface->setLighting(FALSE);
	}
	if (g_pMGameGLInterface->setRenderTargetFromArray(g_textureSlots.getTexIndex(menu->renderKey)) >= 0) {
		rect.x1 = 0;
		rect.y1 = 0;
		rect.x2 = (int)g_pictureFrames[menu->tagSize].width;
		rect.y2 = (int)g_pictureFrames[menu->tagSize].height;
		g_pMGameGLInterface->setViewport(&rect);
		g_pMGameGLInterface->setClearColour(0);
		g_pMGameGLInterface->clear(0xFFFFFFFF);
		if (g_pMGameGLInterface->BeginScene() >= 0) {
			if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
				g_textureOps[0] = eTEXTUREOP_MODULATE;
				g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
			}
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
			menu->modelShown[0x6D + i] = 1;
		}
		break;
	case eGRAFFITISCREEN_FONT:
	case eGRAFFITISCREEN_MOVE:
	case eGRAFFITISCREEN_SCALE:
	case eGRAFFITISCREEN_TURN:
	case eGRAFFITISCREEN_DESIGN:
	case eGRAFFITISCREEN_CLEAR:
		for (int k = 0; k < 15; k++) {
			menu->modelShown[0x5E + k] = 1;
		}
		break;
	}
	if (menu->screen != eGRAFFITISCREEN_KEYBOARD || (menu->padState == 0 && menu->keyboardPhase == eGRAFFITIKEYBOARD_INPUT)) {
		menu->DrawGlyphs();
	}
}

extern int g_mainEntryScreens[8];

extern DWORD g_partsEntryScreens[10];

extern ScenePosition g_scenePositions[15];

extern BYTE g_cameraFollowsBrush[3][5];

extern float g_partsSceneDepths[5];

extern BYTE g_screenHasText[20];

extern float g_stampTexTransform[7];

extern StampOffset g_stampOffsets[64];

extern UINT g_pulseAlpha;

extern float g_keyboardPage0Transform[6];

extern float g_keyboardPage1Transform[6];

extern float g_keyboardPage2Transform[6];

extern int g_wallByTagSize[5];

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
