/* JSRF Decompilation: JSRF/Graffiti/CGraffitiTagBoard.cpp
CGraffitiTagBoard's Exec0Default and DrawListDefault, the steps of the board of saved tags.
*/

#include "GraffitiMenuPictures.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/CTrtSoundXbox.hpp"


// Address: 0x00121980
// Status: matching
// States: 0 fades in, 1 waits for the menu, 2 moves the camera in (299 frames, or A or START after 30), 3
// fades the board in, 4 picks a cell, 5 loads its tag, 6 and 7 show and hide it, 8 asks whether to edit it, 9
// fades out and deletes the page, 10 and 11 scan the saves again. 12 says that the tag could not be read.
void CGraffitiTagBoard::Exec0Default() {
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	CGraffitiPicker * picker = (CGraffitiPicker *)g_lpActMan->GetAction(eACTID_GRAFFITIPICKER);
	menu->backIconX = -24.0f;
	menu->backIconY = 5.4f;
	menu->backIconZ = 100.0f;
	memset(menu->listShown, 0, sizeof(menu->listShown));
	menu->listShown[0x0A] = 1;
	menu->listShown[0x00] = 1;
	menu->listShown[0x01] = 1;
	menu->listShown[0x71] = 1;
	menu->listShown[0x86] = 1;
	menu->listShown[0x87] = 1;
	picker->ShowSavedTags();
	menu->listShown[0x72] = 1;
	menu->listShown[0x07] = 1;
	menu->listShown[0x6F] = 1;
	menu->listShown[0x08] = 1;
	menu->listShown[0x75] = 1;
	menu->listShown[0x76] = 1;
	switch (this->state) {
	case STATE_START:
		this->state = STATE_WAIT_FOR_SCAN;
		SetFadeEndColour(0xFF000000, 0.05f);
		menu->phase = eGRAFFITIPHASE_INPUT;
		menu->alpha = 0.0f;
		menu->ResetSavedLayers();
		menu->driveSlot = eGRAFFITIDRIVE_HARDDISK;
		menu->tagType = eGRAFFITITAGTYPE_CUSTOM;
		menu->ResetBoardCursor();
		menu->slotScanned[menu->driveSlot] = menu->StartScan(menu->driveSlot);
		break;
	case STATE_WAIT_FOR_SCAN:
		if (IsFadeOver() && g_lpActMan->GetGlobal(eGLOBAL_TAGSCANDONE)) {
			SetFadeEndColour(0, (1.0f / 60.0f));
			this->state = STATE_CAMERA;
			menu->cameraFrame = 0.0f;
			menu->skipCamera = 0;
		}
		break;
	case STATE_CAMERA:
		menu->cameraFrame += 1.0f;
		if (menu->cameraFrame > 299.0f) {
			menu->cameraFrame = 299.0f;
			menu->alpha = 0.0f;
			this->state = STATE_FADE_IN_TEXTS;
			break;
		}
		if (menu->cameraFrame > 30.0f && menu->padState == 0 && (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
			menu->cameraFrame = 298.0f;
			menu->skipCamera = 1;
			menu->PlayMenuSound(eSYSSOUND_OK);
		}
		if (menu->padState != 0) {
			menu->skipCamera = 1;
			menu->cameraFrame = 299.0f;
		}
		break;
	case STATE_FADE_IN_TEXTS:
		menu->alpha += 0.08f;
		if (menu->alpha >= 1.0f || menu->skipCamera) {
			menu->alpha = 1.0f;
			menu->skipCamera = 0;
			this->state = STATE_PICK_CELL;
		}
		break;
	case STATE_SCAN:
		menu->slotScanned[menu->driveSlot] = menu->StartScan(menu->driveSlot);
		this->state = STATE_WAIT_FOR_RESCAN;
		break;
	case STATE_WAIT_FOR_RESCAN:
		if (g_lpActMan->GetGlobal(eGLOBAL_TAGSCANDONE)) {
			menu->ResetBoardCursor();
			picker->ShowSavedTags();
			this->state = STATE_PICK_CELL;
		}
		break;
	case STATE_NOT_READ:
		if (g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START)) {
			menu->PlayMenuSound(eSYSSOUND_OK);
			this->state = STATE_SCAN;
		}
		break;
	case STATE_PICK_CELL: {
		menu->tagType = eGRAFFITITAGTYPE_CUSTOM;
		if (menu->padState != 0) {
			break;
		}
		int picked = menu->InputBoardCell();
		if (picked < 0) {
			this->state = STATE_LEAVE;
			SetFadeEndColour(0xFF000000, 0.05f);
		}
		if (picked <= 0) {
			break;
		}
		if (menu->column >= 0 && menu->column <= 6) {
			if (menu->driveSlot < eGRAFFITIDRIVE_HARDDISK) {
				menu->tagIndex = menu->row * 7 + menu->column;
				menu->tagFromHardDisk = 0;
			} else {
				menu->tagIndex = (menu->row + menu->page * 4) * 7 + menu->column;
				menu->tagFromHardDisk = 1;
			}
			if (menu->slotGood[menu->tagIndex]) {
				this->state = STATE_LOAD_TAG;
				menu->pageBoxEntry = 1;
			}
		} else if (menu->driveSlot == eGRAFFITIDRIVE_HARDDISK) {
			if (menu->column == -1 && --menu->page < 0) {
				menu->page = 0;
			}
			if (menu->column == 7 && ++menu->page > 9) {
				menu->page = 9;
			}
		}
		break;
	}
	case STATE_LOAD_TAG:
		menu->tagSize = menu->slotTagSize[menu->tagIndex];
		if (!menu->LoadTagPicture(menu->tagFromHardDisk, menu->tagIndex)) {
			this->state = STATE_NOT_READ;
			break;
		}
		menu->savedSelected[0] = menu->tags[0].selected[menu->tagSize];
		menu->tags[0].selected[menu->tagSize] = menu->tagIndex;
		this->state = STATE_SHOW_TAG;
		menu->pageBoxEntry = 1;
		menu->tagFade = 0.0f;
		break;
	case STATE_SHOW_TAG:
		menu->tagFade += 0.08f;
		if (menu->tagFade >= 1.0f) {
			menu->tagFade = 1.0f;
			this->state = STATE_ASK;
		}
		break;
	case STATE_HIDE_TAG:
		menu->tagFade -= 0.08f;
		if (menu->tagFade <= 0.0f) {
			menu->tagFade = 0.0f;
			this->state = STATE_PICK_CELL;
		}
		break;
	case STATE_ASK: {
		if (menu->padState != 0) {
			break;
		}
		int answer = menu->InputYesNoBare();
		if (answer == 1) {
			menu->hasPicture = 1;
			this->state = STATE_LEAVE;
			SetFadeEndColour(0xFF000000, 0.05f);
		} else if (answer == -1) {
			this->state = STATE_HIDE_TAG;
			menu->tags[0].selected[menu->tagSize] = menu->savedSelected[0];
		}
		break;
	}
	case STATE_LEAVE:
		if (IsFadeOver()) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		break;
	}
}

// Address: 0x00121F10
// Status: matching
// Draws the board, the tag that is shown (6, 7) or asked about (8), and the texts.
void CGraffitiTagBoard::DrawListDefault(unsigned phase) {
	if (phase != eDRAWPHASE_AFTERSORTED2) {
		return;
	}
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	CGraffitiPicker * picker = (CGraffitiPicker *)g_lpActMan->GetAction(eACTID_GRAFFITIPICKER);
	D3DCOLOR colour;
	if (menu->alpha >= 1.0f) {
		colour = 0xFFFFFFFF;
	} else {
		colour = ((int)(menu->alpha * 255.0f) << 24) | 0xFFFFFF;
	}
	if (this->state != STATE_NOT_READ) {
		menu->listShown[0x7B] = 1;
	} else {
		menu->listShown[0x79] = 1;
	}
	if (g_pMGameGLInterface->BeginScene() >= 0) {
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_CLAMP);
		if (this->state == STATE_ASK) {
			menu->HideYesNoModels();
			if (menu->padState == 0) {
				menu->modelShown[0x20] = 1;
				menu->modelShown[0x24] = 1;
				if (menu->pageBoxEntry == 0) {
					menu->modelShown[0x23] = 1;
					menu->modelShown[0x1E] = 1;
				} else {
					menu->modelShown[0x22] = 1;
					menu->modelShown[0x1F] = 1;
				}
				menu->RenderPictureUnlit(menu->tagSize);
				menu->DrawPreviewQuadWithMenuAlpha(menu->tagSize);
			}
		}
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
		g_pMGameGLInterface->SetAddressMode(1, eADDRESSMODE_WRAP);
		g_pMGameGLInterface->setViewport(NULL);
		if (this->state == STATE_CAMERA) {
			CameraBlock camera;
			SampleCameraAnim(menu->cameraDat0, menu->cameraDat1, menu->cameraFrame, &camera);
			g_pMGameGLInterface->SetProjection(camera.fov, camera.nearZ, camera.farZ);
			LookAt(&camera.position.x, &camera.target.x, camera.roll);
		}
		if (this->state == STATE_CAMERA) {
			picker->DrawListModels(TRUE);
		} else {
			picker->DrawListModels(FALSE);
		}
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
		this->DrawStateHint();
		if (this->state != STATE_CAMERA) {
			menu->Nop0Arg();
		}
		if (this->state != STATE_CAMERA) {
			menu->DrawCellNumber();
		}
		if (this->state == STATE_ASK) {
			menu->DrawYesNoModels();
		}
		if (this->state != STATE_NOT_READ) {
			if (menu->padState == 0) {
				drawTextNow(90.0f, 173.0f, 1.0f, colour, 0.8f, 0.8f, g_backHintTexts[g_Language.Get()][0]);
			}
		} else {
			menu->ShowSaveMessage(eGRAFFITIMESSAGE_NOTREAD);
		}
		g_pMGameGLInterface->EndScene();
	}
	if (menu->padState != 0) {
		menu->showReconnectControllerMessage();
	}
}

extern char * g_backHintJapanese[1];

extern char * g_backHintEnglish[1];

extern char * g_backHintFrench[1];

extern char * g_backHintGerman[1];

extern char * g_backHintSpanish[1];

extern char * g_backHintItalian[1];

extern char ** g_backHintTexts[6];
