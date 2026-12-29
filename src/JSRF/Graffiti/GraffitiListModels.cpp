/* JSRF Decompilation: JSRF/Graffiti/GraffitiListModels.cpp
The models of List.dat, drawn for the pages of the graffiti menu that pick tags.
*/

#include "GraffitiTagEdit.hpp"

// Address: 0x00227510
float g_tagTextureMatrix[6] = {
	1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f
};

// Address: 0x00227528
float g_tagTextureOffsets[5][2] = { { 0.0f, 0.0f }, { 0.5f, 0.0f }, { 0.0f, 0.25f }, { 0.5f, 0.25f }, { 0.0f, 0.5f } };


// Address: 0x00227550
// The brightness of the cursor, which pulses between 0x60 and 0xFF
static UINT g_cursorPulseLevel = 0xFF;
// Address: 0x00258F88
static BOOL g_cursorPulseRising = 0;
// Address: 0x00258F8C
// The frame of the animation of the hints' icons
static float g_listMotion2Frame = 0.0f;
// Address: 0x00258F90
static float g_okIconFrame = 0.0f;
// Address: 0x00258F94
static float g_backIconFrame = 0.0f;

// Address: 0x00125DF0
// Status: matching
// Draws the models of List.dat that are shown: the frame (0 to 6), the tags to collect (0x19 to 0x34), the
// cells of the saved tags (0x37 to 0x52) with the arrows beside them (0x75, 0x76), of which the one under
// the cursor pulses, the icons of the hints (0x7A, 0x7B) and the number of the page (0x87). With
// openingCamera only the frame.
void CGraffitiPicker::DrawListModels(BOOL openingCamera) {
	UINT keys[2] = { 1, 0 };
	CGraffitiMenu * menu = (CGraffitiMenu *)g_lpActMan->GetAction(eACTID_GRAFFITIMENU);
	Motion * motion = menu->motionDat[2];
	if (motion != NULL) {
		g_listMotion2Frame += 1.0f;
		if (g_listMotion2Frame >= motion->frames) {
			g_listMotion2Frame = 0.0f;
		}
	}
	if (g_alphaBlendEnabled != TRUE) {
		g_alphaBlendEnabled = TRUE;
		g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
	}
	if (g_lighting != FALSE) {
		g_lighting = FALSE;
		g_pMGameGLInterface->setLighting(FALSE);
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
	if (g_cursorPulseRising == FALSE) {
		g_cursorPulseLevel -= 8;
		if (g_cursorPulseLevel <= 0x60) {
			g_cursorPulseRising = TRUE;
		}
	} else {
		g_cursorPulseLevel += 8;
		if (g_cursorPulseLevel >= 0xFF) {
			g_cursorPulseRising = FALSE;
		}
	}
	for (int i = 0; i < 137; i++) {
		if (!menu->listShown[i]) {
			continue;
		}
		PushMatrix();
		menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
		menu->listModels[i]->SetPartColour(0xFFFFFFFF);
		SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
		CModel * model = menu->listModels[i];
		switch (i) {
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
			menu->wallModels[i]->entryList->SetTextureTransformKind(0, 0);
			g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_CLAMP);
			keys[1] = menu->pictureKey;
			menu->listModels[i]->partTextures = keys;
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, TRUE);
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			TranslateZ(menu->listDepth);
			menu->listModels[i]->Draw(0, 0);
			if (g_texIndexPerStage[0] != -1) {
				g_texIndexPerStage[0] = -1;
				g_pMGameGLInterface->setTextureByIndex(0, -1);
			}
			g_pMGameGLInterface->SetAddressMode(0, eADDRESSMODE_WRAP);
			break;
		case 0:
		case 1:
			menu->wallModels[i]->entryList->SetTextureTransformKind(0, 0);
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, TRUE);
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			TranslateZ(menu->listDepth);
			menu->listModels[i]->Draw(0, 0);
			break;
		case 0x36:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			g_pMGameGLInterface->SetDepthBias(-1.0f);
			if (menu->column >= 0 && menu->listShown[0x74] == 0) {
				int cell = menu->row * 7 + menu->column;
				TranslateX(g_gridCellOffsets[cell][0]);
				TranslateY(g_gridCellOffsets[cell][1]);
				TranslateZ(100.0f);
				menu->listModels[i]->Draw(0, 0);
			}
			g_pMGameGLInterface->SetDepthBias(0.0f);
			break;
		case 0x71:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			g_pMGameGLInterface->SetDepthBias(-1.0f);
			if (menu->column >= 0 && menu->listShown[0x74] == 0) {
				int cell = menu->row * 7 + menu->column;
				TranslateX(g_cursorCellOffsets[cell][0]);
				TranslateY(g_cursorCellOffsets[cell][1]);
				TranslateZ(100.0f);
				menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
				menu->listModels[i]->Draw(0, 0);
			}
			g_pMGameGLInterface->SetDepthBias(0.0f);
			break;
		case 0x74:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			g_pMGameGLInterface->SetDepthBias(-1.0f);
			if (menu->column < 0) {
				TranslateX(11.9678698f);
			} else {
				TranslateX(26.2878704f);
			}
			TranslateY(-14.73419f);
			TranslateZ(100.0f);
			menu->listModels[i]->Draw(0, 0);
			g_pMGameGLInterface->SetDepthBias(0.0f);
			break;
		case 0x79:
			if (openingCamera != FALSE) {
				break;
			}
			TranslateZ(100.0f);
			menu->listModels[i]->alphaOverride = menu->alpha;
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			menu->listModels[i]->Draw(0, 0);
			g_pMGameGLInterface->SetDepthBias(0.0f);
			break;
		case 7:
		case 8:
			if (openingCamera != FALSE) {
				break;
			}
			TranslateZ(100.0f);
			menu->listModels[i]->alphaOverride = menu->alpha;
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			menu->listModels[i]->Draw(0, 0);
			break;
		case 9:
			if (openingCamera != FALSE) {
				break;
			}
			TranslateZ(100.0f);
			menu->listModels[i]->alphaOverride = menu->tagFade;
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			menu->listModels[i]->Draw(0, 0);
			break;
		case 0x70:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			TranslateZ(100.0f);
			if (menu->slotScanned[menu->driveSlot] != 1) {
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
				menu->listModels[i]->SetPartColour(0xFF5C5C5C);
			} else {
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
				menu->listModels[i]->SetPartColour(0xFFFFFFFF);
			}
			menu->listModels[i]->Draw(0, 0);
			break;
		case 0x72:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			TranslateZ(100.0f);
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			menu->listModels[i]->Draw(0, 0);
			break;
		case 0x7A:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			if (menu->alpha >= 1.0f) {
				menu->listModels[i]->drawMode = eMODELDRAW_BYMATERIAL;
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, TRUE);
			} else {
				menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			}
			TranslateX(menu->okIconX);
			TranslateY(menu->okIconY);
			TranslateZ(menu->okIconZ);
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			menu->listModels[i]->Draw(menu->motionDat[2], g_listMotion2Frame);
			break;
		case 0x7B:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			if (menu->alpha >= 1.0f) {
				menu->listModels[i]->drawMode = eMODELDRAW_BYMATERIAL;
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, TRUE);
			} else {
				menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			}
			TranslateX(menu->backIconX);
			TranslateY(menu->backIconY);
			TranslateZ(menu->backIconZ);
			menu->listModels[i]->Draw(menu->motionDat[2], g_listMotion2Frame);
			break;
		case 0x77:
		case 0x78:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, TRUE);
			menu->listModels[i]->SetPartColour((g_cursorPulseLevel | 0xFFFF0000) << 8);
			TranslateZ(100.0f);
			menu->listModels[i]->Draw(0, 0);
			break;
		case 0x86:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			if (menu->alpha >= 1.0f) {
				menu->listModels[i]->drawMode = eMODELDRAW_BYMATERIAL;
			} else {
				menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			}
			// a defect: undoes the choice just made
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			TranslateZ(100.0f);
			menu->listModels[i]->Draw(0, 0);
			break;
		case 0x87:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
			TranslateZ(100.0f);
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			menu->listModels[i]->Draw(menu->motionDat[4], (float)menu->page);
			break;
		case 0x0A:
		case 0x0C:
		case 0x10:
		case 0x12:
		case 0x15:
		case 0x16:
		case 0x18:
			if (openingCamera != FALSE) {
				break;
			}
			if (menu->alpha >= 1.0f) {
				model->drawMode = eMODELDRAW_BYMATERIAL;
			} else {
				model->drawMode = eMODELDRAW_PLAIN;
			}
			TranslateZ(100.0f);
			SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
			menu->listModels[i]->Draw(0, 0);
			break;
		case 0x73:
			break;
		default:
			if (openingCamera != FALSE) {
				break;
			}
			model->alphaOverride = menu->alpha;
			if (i >= 0x19 && i <= 0x34) {
				g_pMGameGLInterface->SetDepthBias(-0.5f);
				g_tagTextureMatrix[2] = g_tagTextureOffsets[menu->tagType][0];
				g_tagTextureMatrix[5] = g_tagTextureOffsets[menu->tagType][1];
				menu->listModels[i]->entryList->SetTextureTransformKind(0, 7);
				menu->listModels[i]->entryList->SetTextureTransform(0, g_tagTextureMatrix);
				TranslateZ(100.0f);
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
				menu->listModels[i]->Draw(0, 0);
				menu->listModels[i]->entryList->ResetTextureTransform(0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
			} else if (i == 0x75 || i == 0x76 || (i >= 0x53 && i <= 0x6E) || (i >= 0x37 && i <= 0x52)) {
				if ((menu->driveSlot < eGRAFFITIDRIVE_HARDDISK && i == menu->row * 7 + menu->column + 0x53) ||
					(menu->driveSlot == eGRAFFITIDRIVE_HARDDISK && menu->column < 7 && menu->column != -1 && i == menu->row * 7 + menu->column + 0x37) ||
					(menu->driveSlot == eGRAFFITIDRIVE_HARDDISK && menu->column == -1 && i == 0x75) ||
					(menu->driveSlot == eGRAFFITIDRIVE_HARDDISK && menu->column == 7 && i == 0x76)) {
					menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
					SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
					menu->listModels[i]->SetPartColour((((g_cursorPulseLevel | 0xFFFFFF00) << 8) | g_cursorPulseLevel) << 8 | g_cursorPulseLevel);
					TranslateZ(100.0f);
					menu->listModels[i]->Draw(0, 0);
				} else {
					menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
					SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
					menu->listModels[i]->SetPartColour(0xFFC0C0C0);
					TranslateZ(100.0f);
					menu->listModels[i]->Draw(0, 0);
				}
			} else {
				menu->listModels[i]->drawMode = eMODELDRAW_PLAIN;
				TranslateZ(100.0f);
				SET_MODEL_FLAG(menu->listModels[i], eMODELFLAG_LIT, FALSE);
				menu->listModels[i]->Draw(0, 0);
			}
			break;
		}
		PopMatrix();
	}
}

// Address: 0x00126920
// Status: matching
// Draws the icon of the OK or, with back, of the Back hint.
void CGraffitiMenu::DrawHintIcon(BOOL back) {
	PushMatrix();
	g_pMGameGLInterface->SetDepthBias(-10.0f);
	if (back == FALSE) {
		TranslateX(this->okIconX);
		TranslateY(this->okIconY);
		TranslateZ(this->okIconZ);
		Motion * motion = this->motionDat[2];
		if (motion != NULL) {
			g_okIconFrame += 1.0f;
			if (g_okIconFrame >= motion->frames) {
				g_okIconFrame = 0.0f;
			}
		}
		this->listModels[0x7A]->SetPartColour(0xFFFFFFFF);
		this->listModels[0x7A]->alphaOverride = 1.0f;
		this->listModels[0x7A]->drawMode = eMODELDRAW_PLAIN;
		SET_MODEL_FLAG(this->listModels[0x7A], eMODELFLAG_LIT, FALSE);
		this->listModels[0x7A]->Draw(this->motionDat[2], g_okIconFrame);
	} else {
		TranslateX(this->backIconX);
		TranslateY(this->backIconY);
		TranslateZ(this->backIconZ);
		Motion * motion = this->motionDat[2];
		if (motion != NULL) {
			g_backIconFrame += 1.0f;
			if (g_backIconFrame >= motion->frames) {
				g_backIconFrame = 0.0f;
			}
		}
		this->listModels[0x7B]->SetPartColour(0xFFFFFFFF);
		this->listModels[0x7B]->alphaOverride = 1.0f;
		this->listModels[0x7B]->drawMode = eMODELDRAW_PLAIN;
		SET_MODEL_FLAG(this->listModels[0x7B], eMODELFLAG_LIT, FALSE);
		this->listModels[0x7B]->Draw(this->motionDat[2], g_backIconFrame);
	}
	g_pMGameGLInterface->SetDepthBias(0.0f);
	PopMatrix();
}

// Address: 0x00227558
float g_cursorCellOffsets[28][2] = { { 13.607876f, -11.974193f }, { 15.447876f, -11.974193f }, { 17.287874f, -11.974193f }, { 19.127874f, -11.974193f }, { 20.967875f, -11.974193f }, { 22.807873f, -11.974193f }, { 24.647873f, -11.974193f }, { 13.607876f, -13.814191f }, { 15.447876f, -13.814191f }, { 17.287874f, -13.814191f }, { 19.127874f, -13.814191f }, { 20.967875f, -13.814191f }, { 22.807873f, -13.814191f }, { 24.647873f, -13.814191f }, { 13.607876f, -15.654191f }, { 15.447876f, -15.654191f }, { 17.287874f, -15.654191f }, { 19.127874f, -15.654191f }, { 20.967875f, -15.654191f }, { 22.807873f, -15.654191f }, { 24.647873f, -15.654191f }, { 13.607876f, -17.49419f }, { 15.447876f, -17.49419f }, { 17.287874f, -17.49419f }, { 19.127874f, -17.49419f }, { 20.967875f, -17.49419f }, { 22.807873f, -17.49419f }, { 24.647873f, -17.49419f } };

// Address: 0x00227638
float g_gridCellOffsets[28][2] = { { 12.200012f, -12.150002f }, { 14.500008f, -12.150002f }, { 16.80001f, -12.150002f }, { 19.10001f, -12.150002f }, { 21.40001f, -12.150002f }, { 23.700012f, -12.150002f }, { 26.000008f, -12.150002f }, { 12.200012f, -14.449997f }, { 14.500008f, -14.449997f }, { 16.80001f, -14.449997f }, { 19.10001f, -14.449997f }, { 21.40001f, -14.449997f }, { 23.700012f, -14.449997f }, { 26.000008f, -14.449997f }, { 12.200012f, -16.75f }, { 14.500008f, -16.75f }, { 16.80001f, -16.75f }, { 19.10001f, -16.75f }, { 21.40001f, -16.75f }, { 23.700012f, -16.75f }, { 26.000008f, -16.75f }, { 12.200012f, -19.049995f }, { 14.500008f, -19.049995f }, { 16.80001f, -19.049995f }, { 19.10001f, -19.049995f }, { 21.40001f, -19.049995f }, { 23.700012f, -19.049995f }, { 26.000008f, -19.049995f } };
