/* JSRF Decompilation: JSRF/Graffiti/CGraffitiPicker.cpp
CGraffitiPicker's Exec0Default and DrawListDefault, the steps of the page that picks the tags to use.
*/

#include "GraffitiTagEdit.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Files/Files.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00124B20
// Status: matching
// Shows the list entries of the current tag size (or of the page of saved tags).
void CGraffitiPicker::ShowListEntries() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	if (menu->tagType == eGRAFFITITAGTYPE_CUSTOM) {
		menu->listShown[0x71] = TRUE;
		menu->listShown[0x86] = TRUE;
		menu->listShown[0x87] = TRUE;
		this->ShowSavedTags();
		menu->listShown[0x72] = TRUE;
		menu->listShown[0x07] = TRUE;
		menu->listShown[0x6F] = TRUE;
		menu->listShown[0x08] = TRUE;
		menu->listShown[0x75] = TRUE;
		menu->listShown[0x76] = TRUE;
		return;
	}
	menu->listShown[0x35] = TRUE;
	menu->listShown[0x88] = TRUE;
	menu->listShown[0x36] = TRUE;
	for (int i = 0; i < 28; i++) {
		if (g_SaveData.GetSoulCollectedByType((eTAGTYPE)menu->tagType, i) == TRUE) {
			menu->listShown[0x19 + i] = TRUE;
		}
	}
}

// Address: 0x00124BD0
// Status: matching
// Draws the page: the list models, the tag that is asked about (state 4) or being shown (0x10 and 0x11), and
// the texts. The states that load (0x16, 0x18 to 0x1A) draw nothing.
void CGraffitiPicker::DrawListDefault(unsigned phase) {
	if (phase != eDRAWPHASE_AFTERSORTED1) {
		return;
	}
	if (this->state == STATE_QUEUE_PRESSORS || this->state == STATE_WAIT_FOR_PRESSORS || this->state == STATE_END || this->state == STATE_LOAD_TAGS) {
		return;
	}
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	D3DCOLOR colour;
	if (menu->alpha >= 1.0f) {
		colour = 0xFFFFFFFF;
	} else {
		colour = ((int)(menu->alpha * 255.0f) << 24) | 0xFFFFFF;
	}
	int state = this->state;
	if (state != STATE_NOT_READ) {
		menu->listShown[0x7B] = TRUE;
		if (state == STATE_FADE_IN_TEXTS) {
			menu->listShown[0x14] = TRUE;
			menu->listShown[0x13] = TRUE;
			menu->listShown[0x11] = TRUE;
			menu->listShown[0x0F] = TRUE;
			menu->listShown[0x17] = TRUE;
			menu->listShown[0x0B] = TRUE;
		}
	} else {
		menu->listShown[0x79] = TRUE;
	}
	g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
	if (this->state == STATE_ASK) {
		menu->HideYesNoModels();
		menu->modelShown[0x20] = TRUE;
		menu->modelShown[0x24] = TRUE;
		if (menu->pageBoxEntry == CGraffitiMenu::ANSWER_YES) {
			menu->modelShown[0x23] = TRUE;
			menu->modelShown[0x1E] = TRUE;
		} else {
			menu->modelShown[0x22] = TRUE;
			menu->modelShown[0x1F] = TRUE;
		}
		if (g_pMGameGLInterface->BeginScene() >= 0) {
			menu->DrawYesNoModels();
			g_pMGameGLInterface->EndScene();
		}
		if (menu->padState == 0) {
			menu->RenderPicture(menu->tagSize);
			if (g_pMGameGLInterface->BeginScene() >= 0) {
				menu->DrawPreviewQuadWithMenuAlpha(menu->tagSize);
				if (menu->tagType < eGRAFFITITAGTYPE_CUSTOM) {
					menu->listShown[0x09] = TRUE;
				}
				g_pMGameGLInterface->EndScene();
			}
		}
	}
	if (this->state == STATE_SHOW_TAG || this->state == STATE_HIDE_TAG) {
		if (menu->tagType < eGRAFFITITAGTYPE_CUSTOM) {
			menu->listShown[0x09] = TRUE;
		}
	}
	if (g_texIndexPerStage[0] != -1) {
		g_texIndexPerStage[0] = -1;
		g_pMGameGLInterface->setTextureByIndex(0, -1);
	}
	g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
	g_pMGameGLInterface->setViewport(NULL);
	if (this->state == STATE_CAMERA) {
		CameraBlock camera;
		SampleCameraAnim(menu->cameraDat0, menu->cameraDat1, menu->cameraFrame, &camera);
		g_pMGameGLInterface->SetProjection(camera.fov, camera.nearZ, camera.farZ);
		LookAt(&camera.position.x, &camera.target.x, camera.roll);
	}
	if (g_pMGameGLInterface->BeginScene() < 0) {
		return;
	}
	if (this->state == STATE_CAMERA) {
		this->DrawListModels(TRUE);
	} else {
		this->DrawListModels(FALSE);
	}
	if (menu->padState != 0) {
		menu->showReconnectControllerMessage();
	}
	g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
	if (this->state != STATE_START && this->state != STATE_WAIT_FOR_SCAN) {
		for (int i = 0; i < 5; i++) {
			menu->RenderPicture(i);
		}
	}
	if (g_texIndexPerStage[0] != -1) {
		g_texIndexPerStage[0] = -1;
		g_pMGameGLInterface->setTextureByIndex(0, -1);
	}
	g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
	if (this->state == STATE_SHOW_TAG || this->state == STATE_HIDE_TAG) {
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
		menu->RenderPictureUnlit(menu->tagSize);
		menu->DrawPreviewQuadWithAlpha(menu->tagSize, menu->tagFade);
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
	}
	this->DrawPageCaption();
	if (this->state == STATE_ASK) {
		if (menu->padState == 0 && menu->tagType < eGRAFFITITAGTYPE_CUSTOM) {
			this->DrawTagName(1.0f);
		}
	} else if (this->state == STATE_SHOW_TAG || this->state == STATE_HIDE_TAG) {
		if (menu->tagType < eGRAFFITITAGTYPE_CUSTOM) {
			this->DrawTagName(menu->tagFade);
		}
	}
	if (this->state != STATE_CAMERA && this->state != STATE_START && menu->padState == 0) {
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
		state = this->state;
		if (state != STATE_LOAD_TAG && state != STATE_WAIT_FOR_TAG && state != 0xE && state != STATE_SHOW_TAG && state != STATE_HIDE_TAG && state != 0xF &&
			menu->tagType >= eTAGTYPE_SS && menu->tagType <= eTAGTYPE_XL && state != STATE_ASK) {
			menu->DrawPreviewQuadWithMenuAlpha(menu->tagType);
		}
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
	}
	if (this->state != STATE_NOT_READ) {
		if (menu->padState == 0) {
			drawTextNow(90.0f, 173.0f, 1.0f, colour, 0.8f, 0.8f, g_backHintTexts[g_Language.Get()][0]);
		}
	} else {
		menu->ShowSaveMessage(eGRAFFITIMESSAGE_NOTREAD);
	}
	state = this->state;
	if (state == STATE_PICK_CELL || state == STATE_LOAD_TAG || state == STATE_NOT_READ || state == STATE_SHOW_TAG || state == STATE_HIDE_TAG || state == STATE_ASK) {
		if (menu->tagType == eGRAFFITITAGTYPE_CUSTOM) {
			menu->Nop0Arg();
			menu->DrawCellNumber();
		} else {
			menu->DrawCellDigits();
		}
	}
	g_pMGameGLInterface->EndScene();
}

// Address: 0x00125100
// Status: matching
// Runs the page. States 0 and 1 wait for the scan of the saves and 0x16 loads the five selected tags; the
// camera moves in (0x14, 0x15); the player picks a size (2) and a tag of it (3) or a tag of their own (0xA,
// 0xB), which is loaded and shown (0xC to 0x10) and asked about (4). On leaving, 6 saves the choice and
// writes the tags' files, and 0x17 to 0x1A load the Mark press textures again.
void CGraffitiPicker::Exec0Default() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	menu->backIconX = -24.0f;
	menu->backIconY = 5.4f;
	menu->backIconZ = 100.0f;
	memset(menu->listShown, 0, sizeof(menu->listShown));
	menu->listShown[0x0A] = TRUE;
	menu->listShown[0x00] = TRUE;
	menu->listShown[0x01] = TRUE;
	menu->listShown[0x05] = TRUE;
	menu->listShown[0x04] = TRUE;
	menu->listShown[0x03] = TRUE;
	menu->listShown[0x02] = TRUE;
	menu->listShown[0x06] = TRUE;
	switch ((UINT)this->state) {
	case STATE_START:
		this->state = STATE_WAIT_FOR_SCAN;
		this->counter = 0;
		menu->tagType = eTAGTYPE_SS;
		menu->alpha = 0.0f;
		menu->ResetSavedLayers();
		menu->driveSlot = eGRAFFITIDRIVE_HARDDISK;
		menu->ResetBoardCursor();
		return;
	case STATE_WAIT_FOR_SCAN:
		if (g_lpActMan->GetGlobal(eGLOBAL_TAGSCANDONE)) {
			this->state = STATE_LOAD_TAGS;
			this->step = 0;
		}
		return;
	case STATE_LOAD_TAGS:
		switch ((UINT)this->step) {
		case 0:
			if (menu->tags[0].custom[eTAGTYPE_SS]) {
				menu->tagSize = eTAGTYPE_SS;
				int found = menu->LoadCustomTag(TRUE, menu->tags[0].selected[menu->tagSize]);
				this->loading = TRUE;
				if (found == 0) {
					int tag = g_defaultTags[0][0];
					FileQueue(eFILETYPE_MARKTEX, g_defaultTags[0][0]);
					menu->tags[0].custom[eTAGTYPE_SS] = FALSE;
					menu->tags[0].selected[eTAGTYPE_SS] = tag;
					this->loading = FALSE;
				}
			} else {
				FileQueue(eFILETYPE_MARKTEX, menu->tags[0].selected[eTAGTYPE_SS]);
				this->loading = FALSE;
			}
			this->step = 1;
		case 1:
			if (!FileCheck(eFILETYPE_MARKTEX, 0) && this->loading != TRUE) {
				return;
			}
			if (this->loading == FALSE) {
				menu->CopyFilePicture(eTAGTYPE_SS);
			}
			this->step = 2;
			if (menu->tags[0].custom[eTAGTYPE_S]) {
				menu->tagSize = eTAGTYPE_S;
				int found = menu->LoadCustomTag(TRUE, menu->tags[0].selected[menu->tagSize]);
				this->loading = TRUE;
				if (found == 0) {
					int tag = g_defaultTags[0][1];
					FileQueue(eFILETYPE_MARKTEX, g_defaultTags[0][1]);
					menu->tags[0].custom[eTAGTYPE_S] = FALSE;
					menu->tags[0].selected[eTAGTYPE_S] = tag;
					this->loading = FALSE;
				}
			} else {
				FileQueue(eFILETYPE_MARKTEX, menu->tags[0].selected[eTAGTYPE_S]);
				this->loading = FALSE;
			}
		case 2:
			if (!FileCheck(eFILETYPE_MARKTEX, 0) && this->loading != TRUE) {
				return;
			}
			if (this->loading == FALSE) {
				menu->CopyFilePicture(eTAGTYPE_S);
			}
			this->step = 3;
			if (menu->tags[0].custom[eTAGTYPE_M]) {
				menu->tagSize = eTAGTYPE_M;
				int found = menu->LoadCustomTag(TRUE, menu->tags[0].selected[menu->tagSize]);
				this->loading = TRUE;
				if (found == 0) {
					int tag = g_defaultTags[0][2];
					FileQueue(eFILETYPE_MARKTEX, g_defaultTags[0][2]);
					menu->tags[0].custom[eTAGTYPE_M] = FALSE;
					menu->tags[0].selected[eTAGTYPE_M] = tag;
					this->loading = FALSE;
				}
			} else {
				FileQueue(eFILETYPE_MARKTEX, menu->tags[0].selected[eTAGTYPE_M]);
				this->loading = FALSE;
			}
		case 3:
			if (!FileCheck(eFILETYPE_MARKTEX, 0) && this->loading != TRUE) {
				return;
			}
			if (this->loading == FALSE) {
				menu->CopyFilePicture(eTAGTYPE_M);
			}
			this->step = 4;
			if (menu->tags[0].custom[eTAGTYPE_L]) {
				menu->tagSize = eTAGTYPE_L;
				int found = menu->LoadCustomTag(TRUE, menu->tags[0].selected[menu->tagSize]);
				this->loading = TRUE;
				if (found == 0) {
					int tag = g_defaultTags[0][3];
					FileQueue(eFILETYPE_MARKTEX, g_defaultTags[0][3]);
					menu->tags[0].custom[eTAGTYPE_L] = FALSE;
					menu->tags[0].selected[eTAGTYPE_L] = tag;
					this->loading = FALSE;
				}
			} else {
				FileQueue(eFILETYPE_MARKTEX, menu->tags[0].selected[eTAGTYPE_L]);
				this->loading = FALSE;
			}
		case 4:
			if (!FileCheck(eFILETYPE_MARKTEX, 0) && this->loading != TRUE) {
				return;
			}
			if (this->loading == FALSE) {
				menu->CopyFilePicture(eTAGTYPE_L);
			}
			this->step = 5;
			if (menu->tags[0].custom[eTAGTYPE_XL]) {
				menu->tagSize = eTAGTYPE_XL;
				int found = menu->LoadCustomTag(TRUE, menu->tags[0].selected[menu->tagSize]);
				this->loading = TRUE;
				if (found == 0) {
					int tag = g_defaultTags[0][4];
					FileQueue(eFILETYPE_MARKTEX, g_defaultTags[0][4]);
					menu->tags[0].custom[eTAGTYPE_XL] = FALSE;
					menu->tags[0].selected[eTAGTYPE_XL] = tag;
					this->loading = FALSE;
				}
			} else {
				FileQueue(eFILETYPE_MARKTEX, menu->tags[0].selected[eTAGTYPE_XL]);
				this->loading = FALSE;
			}
		case 5:
			if (!FileCheck(eFILETYPE_MARKTEX, 0) && this->loading != TRUE) {
				return;
			}
			if (this->loading == FALSE) {
				menu->CopyFilePicture(eTAGTYPE_XL);
			}
			this->step = 6;
			this->state = STATE_FADE_IN;
			return;
		}
		return;
	case STATE_FADE_IN:
		if (IsFadeOver()) {
			SetFadeEndColour(0, (1.0f / 60.0f));
			this->state = STATE_CAMERA;
			menu->cameraFrame = 0.0f;
			menu->skipCamera = 0;
		}
		return;
	case STATE_CAMERA:
		menu->cameraFrame += 1.0f;
		if (menu->cameraFrame > 299.0f) {
			menu->cameraFrame = 299.0f;
			menu->alpha = 0.0f;
			this->state = STATE_FADE_IN_TEXTS;
			return;
		}
		if (menu->cameraFrame > 30.0f) {
			if (menu->padState != 0) {
				menu->cameraFrame = 299.0f;
				menu->skipCamera = 1;
				return;
			}
			if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
				menu->cameraFrame = 298.0f;
				menu->skipCamera = 1;
				menu->PlayMenuSound(eSYSSOUND_OK);
			}
		}
		if (menu->padState != 0) {
			menu->cameraFrame = 299.0f;
			menu->skipCamera = 1;
		}
		return;
	case STATE_FADE_IN_TEXTS:
		menu->alpha += 0.08f;
		if (menu->alpha >= 1.0f || menu->skipCamera != 0) {
			menu->skipCamera = 0;
			menu->alpha = 1.0f;
			this->state = STATE_PICK_TYPE;
			menu->InputTagSizePage();
		}
		return;
	case STATE_PICK_TYPE: {
		if (menu->padState != 0) {
			menu->InputTagSizePage();
			return;
		}
		int result = menu->InputTagSizePage();
		if (result < 0) {
			this->counter = 10;
			this->state = STATE_LEAVE;
			return;
		}
		if (result > 0) {
			this->state = menu->tagType == eGRAFFITITAGTYPE_CUSTOM ? STATE_SCAN : STATE_PICK_CELL;
			menu->column = 0;
			menu->row = 0;
		}
		return;
	}
	case STATE_SCAN:
		menu->slotScanned[menu->driveSlot] = menu->StartScan(menu->driveSlot);
		this->state = STATE_WAIT_FOR_RESCAN;
		return;
	case STATE_WAIT_FOR_RESCAN:
		if (g_lpActMan->GetGlobal(eGLOBAL_TAGSCANDONE)) {
			this->ShowSavedTags();
			this->state = STATE_PICK_CELL;
		}
		menu->ResetBoardCursor();
		return;
	case 0x13:
		menu->slotScanned[menu->driveSlot] = menu->ScanHardDisk(menu->driveSlot);
		menu->ResetBoardCursor();
		this->ShowSavedTags();
		this->state = STATE_PICK_TYPE;
		break;
	case STATE_PICK_CELL: {
		this->ShowCollectedTags();
		if (menu->padState != 0) {
			break;
		}
		int result = menu->InputBoardCell();
		if (result < 0) {
			this->state = STATE_PICK_TYPE;
		}
		if (result <= 0) {
			break;
		}
		if (menu->tagType == eGRAFFITITAGTYPE_CUSTOM) {
			int column = menu->column;
			if (column < 0 || column > 6) {
				if (menu->driveSlot != eGRAFFITIDRIVE_HARDDISK) {
					break;
				}
				if (menu->column == -1) {
					if (--menu->page < 0) {
						menu->page = 0;
					}
				}
				if (menu->column == 7) {
					if (++menu->page > 9) {
						menu->page = 9;
					}
				}
				break;
			}
			menu->tagIndex = column + (menu->row + menu->page * 4) * 7;
			menu->tagFromHardDisk = 1;
			if (menu->slotGood[menu->tagIndex] == 0) {
				this->ShowListEntries();
				return;
			}
		} else {
			menu->tagIndex = menu->row * 7 + menu->column;
			menu->tagFromHardDisk = 1;
			if (!g_SaveData.GetSoulCollectedByType((eTAGTYPE)menu->tagType, menu->tagIndex)) {
				break;
			}
			menu->tagIndex += menu->tagType * 28;
		}
		menu->pageBoxEntry = CGraffitiMenu::ANSWER_NO;
		if (menu->tagType == eGRAFFITITAGTYPE_CUSTOM) {
			menu->tagSize = menu->slotTagSize[menu->tagIndex];
		} else {
			menu->tagSize = menu->tagType;
		}
		if (menu->tagType == eGRAFFITITAGTYPE_CUSTOM) {
			this->backupIndex = 0;
		} else {
			this->backupIndex = 2;
		}
		if (menu->tagSize >= eTAGTYPE_XL) {
			this->backupIndex++;
		}
		menu->SaveLayer(menu->tagSize);
		menu->BackUpTagPixels(this->backupIndex);
		this->state = STATE_LOAD_TAG;
		if (menu->tagType == eGRAFFITITAGTYPE_CUSTOM) {
			menu->savedSelected[0] = menu->tags[0].selected[menu->tagSize];
			menu->savedCustom[0] = menu->tags[0].custom[menu->tagSize];
			menu->tags[0].selected[menu->tagSize] = menu->tagIndex;
			menu->tags[0].custom[menu->tagSize] = TRUE;
		} else {
			menu->savedSelected[0] = menu->tags[0].selected[menu->tagType];
			menu->savedCustom[0] = menu->tags[0].custom[menu->tagType];
			menu->tags[0].selected[menu->tagType] = menu->row * 7 + menu->column;
			menu->tags[0].selected[menu->tagType] += menu->tagType * 28;
			menu->tags[0].custom[menu->tagSize] = FALSE;
		}
		break;
	}
	case STATE_NOT_READ:
		if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
			menu->PlayMenuSound(eSYSSOUND_OK);
			this->state = STATE_HIDE_TAG;
		}
		break;
	case STATE_LOAD_TAG:
		if (menu->tagType == eGRAFFITITAGTYPE_CUSTOM) {
			if (menu->LoadCustomTag(menu->tagFromHardDisk, menu->tagIndex) == 0) {
				this->state = STATE_NOT_READ;
				return;
			}
			this->state = STATE_SHOW_TAG;
			menu->tagFade = 0.0f;
			break;
		}
		FileQueue(eFILETYPE_MARKTEX, menu->tagIndex);
		this->state = STATE_WAIT_FOR_TAG;
		break;
	case STATE_SHOW_TAG:
		menu->tagFade += 0.08f;
		if (menu->tagFade >= 1.0f) {
			menu->tagFade = 1.0f;
			this->state = STATE_ASK;
		}
		this->ShowListEntries();
		return;
	case STATE_HIDE_TAG:
		menu->tagFade -= 0.08f;
		if (menu->tagFade <= 0.0f) {
			menu->tagFade = 0.0f;
			menu->tags[0].selected[menu->tagSize] = menu->savedSelected[0];
			menu->tags[0].custom[menu->tagSize] = menu->savedCustom[0];
			menu->RestoreLayer(menu->tagSize);
			if (menu->tags[0].custom[menu->tagSize]) {
				menu->LoadCustomTag(menu->tags[0].custom[menu->tagSize], menu->tags[0].selected[menu->tagSize]);
			}
			menu->RestoreTagPixels(this->backupIndex);
			this->state = STATE_PICK_CELL;
		}
		this->ShowListEntries();
		return;
	case 0xE:
		if (FileCheck(eFILETYPE_MARKTEX, 0)) {
			menu->CopyFilePicture(menu->tagSize);
			this->state = STATE_PICK_CELL;
		}
		this->ShowListEntries();
		return;
	case STATE_WAIT_FOR_TAG:
		if (FileCheck(eFILETYPE_MARKTEX, 0)) {
			menu->CopyFilePicture(menu->tagType);
			this->state = STATE_SHOW_TAG;
			menu->tagFade = 0.0f;
		}
		this->ShowListEntries();
		return;
	case STATE_ASK: {
		if (menu->padState != 0) {
			this->ShowListEntries();
			return;
		}
		int result = menu->InputYesNo();
		if (result == 1) {
			this->state = STATE_PICK_TYPE;
		} else if (result == -1) {
			this->state = STATE_HIDE_TAG;
		}
		break;
	}
	case STATE_LEAVE:
		this->state = STATE_SAVE_CHOICE;
		return;
	case STATE_SAVE_CHOICE: {
		for (int i = 0; i < 5; i++) {
			BOOL custom = menu->tags[0].custom[i];
			g_SaveData.SetSelectedTag(0, (eTAGTYPE)i, menu->tags[0].selected[i], FALSE);
			g_SaveData.SetCustomTagSelected(0, (eTAGTYPE)i, custom, FALSE);
			if (custom) {
				this->WriteTagFile(i);
			}
		}
		this->state = STATE_FREE_TEXTURES;
		if (g_tagBufferSS != NULL) {
			delete[] g_tagBufferSS;
			g_tagBufferSS = NULL;
		}
		if (g_tagBufferS != NULL) {
			delete[] g_tagBufferS;
			g_tagBufferS = NULL;
		}
		if (g_tagBufferM != NULL) {
			delete[] g_tagBufferM;
			g_tagBufferM = NULL;
		}
		if (g_tagBufferL != NULL) {
			delete[] g_tagBufferL;
			g_tagBufferL = NULL;
		}
		if (g_tagBufferXL != NULL) {
			delete[] g_tagBufferXL;
			g_tagBufferXL = NULL;
		}
		g_lpProgress->Show(FALSE, TRUE);
		return;
	}
	case STATE_FREE_TEXTURES:
		this->state = STATE_QUEUE_PRESSORS;
		menu->FreeTextures();
		menu->ReleasePictureBackgroundQuads();
		menu->ReleasePreviewQuads();
		return;
	case STATE_QUEUE_PRESSORS:
		if (FileQueue(eFILETYPE_MARKPRESSORTEX, 4) == TRUE) {
			this->state = STATE_WAIT_FOR_PRESSORS;
		}
		return;
	case STATE_WAIT_FOR_PRESSORS:
		if (FileCheck(eFILETYPE_MARKPRESSORTEX, 0)) {
			this->state = STATE_END;
		}
		return;
	case STATE_END:
		g_lpProgress->Hide();
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		FileFree(eFILETYPE_MARKPRESSORTEX, 0);
		return;
	case 7:
		if (this->counter++ > 10 && IsFadeOver()) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		return;
	case 9:
		menu->listShown[0x14] = TRUE;
		menu->listShown[0x13] = TRUE;
		menu->listShown[0x11] = TRUE;
		menu->listShown[0x0F] = TRUE;
		menu->listShown[0x17] = TRUE;
		menu->listShown[0x0B] = TRUE;
		if (IsFadeOver()) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		return;
	default:
		return;
	}
	this->ShowListEntries();
}

