/* JSRF Decompilation: JSRF/Graffiti/GraffitiTagEdit.cpp
CGraffitiMenu's letters: 15 to a tag, each with its place, turn, scale, font and design, and the keyboard they
are typed on.
*/

#include "GraffitiTagEdit.hpp"
#include "../Input/PadHost.hpp"
#include "../../MUSASHI/MMath.hpp"

// Address: 0x00122240
// Status: matching
// Empties a letter and puts it back at its first place.
void CGraffitiMenu::ResetPart(int part) {
	this->parts[part].id = -1;
	this->parts[part].x = g_partPositions[this->tagSize][part][0];
	this->parts[part].y = g_partPositions[this->tagSize][part][1];
	this->parts[part].angleX = 0;
	this->parts[part].angleY = 0;
	this->parts[part].angleZ = 0;
	this->parts[part].depth = 10.0f;
	this->parts[part].scaleX = g_partScales[this->tagSize];
	this->parts[part].scaleY = g_partScales[this->tagSize];
	this->parts[part].scaleZ = g_partScales[this->tagSize];
	this->parts[part].font = 0;
	this->parts[part].textureIndex = 0;
	this->parts[part].voicingMark = 0;
}

// Address: 0x00122300
// Status: matching
// Empties all 15 letters and turns the view back.
void CGraffitiMenu::ResetLayer() {
	for (int i = 0; i < 15; i++) {
		this->ResetPart(i);
	}
	this->selectedPart = 0;
	this->layerX = 0;
	this->layerY = 0;
	this->layerZ = 0;
	this->keyboardPage = eKEYBOARDPAGE_LETTERS;
	this->keyboardColumn = 0;
	this->keyboardRow = 0;
	this->keyboardPart = 0;
	this->keyboardState = 0;
	this->showKeyGlyph = 0;
	this->letterFont = 0;
	this->kanaFont = 0;
	this->defaultTextureIndex = 0;
	this->view.angleX = 0;
	this->view.angleY = 0;
	this->view.angleZ = 0;
	this->keyboardHoldRight = 0;
	this->keyboardHoldLeft = 0;
	this->keyboardHoldDown = 0;
	this->keyboardHoldUp = 0;
	this->keyGlyph = -1;
	this->selectionModel = -1;
	this->view.perspective = 3;
}

// Address: 0x001223B0
// Status: matching
// Empties the letters of all five tag sizes.
void CGraffitiMenu::ResetSavedLayers() {
	for (int layer = 0; layer < 5; layer++) {
		int i = 0;
		do {
			this->layers[layer][i].id = -1;
			this->layers[layer][i].x = g_partPositions[this->tagSize][i][0];
			this->layers[layer][i].y = g_partPositions[this->tagSize][i][1];
			this->layers[layer][i].depth = 10.0f;
			this->layers[layer][i].angleX = 0;
			this->layers[layer][i].angleY = 0;
			this->layers[layer][i].angleZ = 0;
			this->layers[layer][i].scaleX = g_partScales[this->tagSize];
			this->layers[layer][i].scaleY = g_partScales[this->tagSize];
			this->layers[layer][i].scaleZ = g_partScales[this->tagSize];
			this->layers[layer][i].font = 0;
			this->layers[layer][i].textureIndex = 0;
			this->layers[layer][i].voicingMark = 0;
			i++;
		} while (i < 15);
		this->layerViews[layer].angleX = 0;
		this->layerViews[layer].angleY = 0;
		this->layerViews[layer].angleZ = 0;
		this->layerViews[layer].perspective = 3;
	}
}

// Address: 0x00122490
// Status: matching
// Moves the letters of a tag size to g_savedParts and empties them.
void CGraffitiMenu::SaveLayer(int layer) {
	int i = 0;
	do {
		g_savedParts[i].id = this->layers[layer][i].id;
		g_savedParts[i].x = this->layers[layer][i].x;
		g_savedParts[i].y = this->layers[layer][i].y;
		g_savedParts[i].depth = this->layers[layer][i].depth;
		g_savedParts[i].angleX = this->layers[layer][i].angleX;
		g_savedParts[i].angleY = this->layers[layer][i].angleY;
		g_savedParts[i].angleZ = this->layers[layer][i].angleZ;
		g_savedParts[i].scaleX = this->layers[layer][i].scaleX;
		g_savedParts[i].scaleY = this->layers[layer][i].scaleY;
		g_savedParts[i].scaleZ = this->layers[layer][i].scaleZ;
		g_savedParts[i].font = this->layers[layer][i].font;
		g_savedParts[i].textureIndex = this->layers[layer][i].textureIndex;
		g_savedParts[i].voicingMark = this->layers[layer][i].voicingMark;
		this->layers[layer][i].id = -1;
		this->layers[layer][i].x = g_partPositions[this->tagSize][i][0];
		this->layers[layer][i].y = g_partPositions[this->tagSize][i][1];
		this->layers[layer][i].depth = 10.0f;
		this->layers[layer][i].angleX = 0;
		this->layers[layer][i].angleY = 0;
		this->layers[layer][i].angleZ = 0;
		this->layers[layer][i].scaleX = g_partScales[this->tagSize];
		this->layers[layer][i].scaleY = g_partScales[this->tagSize];
		this->layers[layer][i].scaleZ = g_partScales[this->tagSize];
		this->layers[layer][i].font = 0;
		this->layers[layer][i].textureIndex = 0;
		this->layers[layer][i].voicingMark = 0;
		i++;
	} while (i < 15);
	g_savedView.angleX = this->layerViews[layer].angleX;
	g_savedView.angleY = this->layerViews[layer].angleY;
	g_savedView.angleZ = this->layerViews[layer].angleZ;
	g_savedView.perspective = this->layerViews[layer].perspective;
	this->layerViews[layer].angleX = 0;
	this->layerViews[layer].angleY = 0;
	this->layerViews[layer].angleZ = 0;
	this->layerViews[layer].perspective = 3;
}

// Address: 0x001225F0
// Status: matching
// Puts the letters of g_savedParts back.
void CGraffitiMenu::RestoreLayer(int layer) {
	int i = 0;
	do {
		this->layers[layer][i].id = g_savedParts[i].id;
		this->layers[layer][i].x = g_savedParts[i].x;
		this->layers[layer][i].y = g_savedParts[i].y;
		this->layers[layer][i].depth = g_savedParts[i].depth;
		this->layers[layer][i].angleX = g_savedParts[i].angleX;
		this->layers[layer][i].angleY = g_savedParts[i].angleY;
		this->layers[layer][i].angleZ = g_savedParts[i].angleZ;
		this->layers[layer][i].scaleX = g_savedParts[i].scaleX;
		this->layers[layer][i].scaleY = g_savedParts[i].scaleY;
		this->layers[layer][i].scaleZ = g_savedParts[i].scaleZ;
		this->layers[layer][i].font = g_savedParts[i].font;
		this->layers[layer][i].textureIndex = g_savedParts[i].textureIndex;
		this->layers[layer][i].voicingMark = g_savedParts[i].voicingMark;
		i++;
	} while (i < 15);
	this->layerViews[layer].angleX = g_savedView.angleX;
	this->layerViews[layer].angleY = g_savedView.angleY;
	this->layerViews[layer].angleZ = g_savedView.angleZ;
	this->layerViews[layer].perspective = g_savedView.perspective;
}

// Address: 0x001226B0
// Status: matching
// Steps the font of the selected part with the stick, or of all letters (six fonts) or all kana (two).
void CGraffitiMenu::StepPartFont() {
	int id = this->parts[this->selectedPart].id;
	if (id >= 0 || this->selectedPart < 0) {
		int count;
		if (this->selectedPart >= 0) {
			switch (GraffitiPartKind(id)) {
			case eKEYBOARDPAGE_LETTERS:
				count = 6;
				break;
			case eKEYBOARDPAGE_KANA:
				count = 2;
				break;
			default:
				return;
			}
		} else {
			count = this->selectedPart == PART_ALL_LETTERS ? 6 : 2;
		}
		int font;
		if (this->selectedPart < 0) {
			if (this->selectedPart == PART_ALL_LETTERS) {
				font = this->letterFont;
			} else {
				font = this->kanaFont;
			}
		} else {
			font = this->parts[this->selectedPart].font;
		}
		BOOL changed = FALSE;
		if (this->GetStickY() > 0) {
			changed = TRUE;
			font++;
			this->PlayMenuSound(eSYSSOUND_SET);
		}
		if (this->GetStickY() < 0) {
			changed = TRUE;
			font--;
			this->PlayMenuSound(eSYSSOUND_SET);
		}
		if (font < 0) {
			font = count - 1;
		}
		if (font >= count) {
			font = 0;
		}
		if (this->selectedPart < 0) {
			if (!changed) {
				return;
			}
			for (int i = 0; i < 15; i++) {
				id = this->parts[i].id;
				if (id < eGLYPH_COUNT && id >= 0 && id < eGLYPH_PICTURES) {
					if ((id < eGLYPH_KANA && this->selectedPart == PART_ALL_LETTERS) || (id >= eGLYPH_KANA && this->selectedPart == PART_ALL_KANA)) {
						this->parts[i].font = font;
					}
				}
			}
			if (this->selectedPart == PART_ALL_LETTERS) {
				this->letterFont = font;
			} else {
				this->kanaFont = font;
			}
		} else {
			this->parts[this->selectedPart].font = font;
			id = this->parts[this->selectedPart].id;
			if (id < eGLYPH_COUNT && id >= 0 && id < eGLYPH_PICTURES) {
				if (id < eGLYPH_KANA) {
					this->letterFont = font;
				} else {
					this->kanaFont = font;
				}
			}
		}
	}
}

// Address: 0x00122840
// Status: matching
// Turns the selected letter with the stick and the triggers, or the whole tag in steps of a degree.
void CGraffitiMenu::InputTurn() {
	if (this->selectedPart < 0) {
		if (g_activeControllerInput.heldButtonMask & ePAD_RTRIGGER) {
			if (--this->view.angleZ < 0) {
				this->view.angleZ = 0x167;
			}
		} else if (g_activeControllerInput.heldButtonMask & ePAD_LTRIGGER) {
			if (++this->view.angleZ > 359) {
				this->view.angleZ = 0;
			}
		}
	}
	if (this->selectedPart < 0) {
		if (g_activeControllerInput.lStickMagnitude < 0.7f) {
			return;
		}
		float x = -g_activeControllerInput.lStickX;
		float y = -g_activeControllerInput.lStickY;
		float stepX = x >= 0.7f ? 1.0f : (x <= -0.7f ? -1.0f : 0.0f);
		float stepY = y >= 0.7f ? 1.0f : (y <= -0.7f ? -1.0f : 0.0f);
		this->view.angleX += (int)stepY;
		this->view.angleY += (int)stepX;
		if (this->view.angleX < 0) {
			this->view.angleX = 0x167;
		}
		if (this->view.angleX > 359) {
			this->view.angleX = 0;
		}
		if (this->view.angleY < 0) {
			this->view.angleY = 0x167;
		}
		if (this->view.angleY > 359) {
			this->view.angleY = 0;
		}
		return;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RTRIGGER) {
		this->parts[this->selectedPart].angleZ -= DEG(2);
	} else if (g_activeControllerInput.heldButtonMask & ePAD_LTRIGGER) {
		this->parts[this->selectedPart].angleZ += DEG(2);
	}
	if (g_activeControllerInput.lStickMagnitude < 0.2) {
		return;
	}
	float x = -g_activeControllerInput.lStickX;
	float y = -g_activeControllerInput.lStickY;
	this->parts[this->selectedPart].angleX += DEG(y);
	this->parts[this->selectedPart].angleY += DEG(x);
}

// Address: 0x00122A50
// Status: matching
// A or START empties the selected letter, or all of them.
void CGraffitiMenu::ClearPart() {
	if (!(g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
		return;
	}
	this->PlayMenuSound(eSYSSOUND_OK);
	if (this->selectedPart < 0) {
		this->ResetLayer();
		return;
	}
	this->ResetPart(this->selectedPart);
	int i;
	for (i = 0; i < 15; i++) {
		if (this->parts[i].id >= 0) {
			break;
		}
	}
	if (i == 15) {
		this->ResetLayer();
	}
}

// Address: 0x00122AE0
// Status: matching
// Steps the perspective of the view, 1 to 7, with the stick.
void CGraffitiMenu::StepPerspective() {
	if (this->GetStickY() > 0 && this->view.perspective < 7) {
		this->view.perspective++;
		this->PlayMenuSound(eSYSSOUND_SET);
	}
	if (this->GetStickY() < 0 && this->view.perspective > 1) {
		this->view.perspective--;
		this->PlayMenuSound(eSYSSOUND_SET);
	}
}

// Address: 0x00122B30
// Status: matching
// Scales the selected letter with the stick (0.1 to 5) and its thickness with the triggers (0.5 to 5), or all
// letters and their distances.
void CGraffitiMenu::InputScale() {
	float d = 0.0f;
	if (g_activeControllerInput.heldButtonMask & ePAD_RTRIGGER) {
		d = 0.01f;
	} else if (g_activeControllerInput.heldButtonMask & ePAD_LTRIGGER) {
		d = -0.01f;
	}
	if (this->selectedPart < 0) {
		for (int i = 0; i < 15; i++) {
			float v = d + this->parts[i].scaleZ;
			this->parts[i].scaleZ = v;
			if (v < 0.5f) {
				this->parts[i].scaleZ = 0.5f;
			} else if (v > 5.0f) {
				this->parts[i].scaleZ = 5.0f;
			}
		}
	} else {
		this->parts[this->selectedPart].scaleZ += d;
		if (this->parts[this->selectedPart].scaleZ < 0.5f) {
			this->parts[this->selectedPart].scaleZ = 0.5f;
		}
		if (this->parts[this->selectedPart].scaleZ > 5.0f) {
			this->parts[this->selectedPart].scaleZ = 5.0f;
		}
	}
	if (g_activeControllerInput.lStickMagnitude < 0.2) {
		return;
	}
	float sx = g_activeControllerInput.lStickX;
	float sy = -g_activeControllerInput.lStickY;
	if (this->tagSize <= eTAGTYPE_S) {
		sx *= 0.01f;
		sy *= 0.01f;
	} else {
		sx *= 0.005f;
		sy *= 0.005f;
	}
	if (this->selectedPart < 0) {
		for (int i = 0; i < 15; i++) {
			float oldX = this->parts[i].scaleX;
			float oldY = this->parts[i].scaleY;
			this->parts[i].scaleX += sx;
			this->parts[i].scaleY += sy;
			if (this->parts[i].scaleX < 0.1f) {
				this->parts[i].scaleX = 0.1f;
			}
			if (this->parts[i].scaleY < 0.1f) {
				this->parts[i].scaleY = 0.1f;
			}
			if (this->parts[i].scaleX > 5.0f) {
				this->parts[i].scaleX = 5.0f;
			}
			if (this->parts[i].scaleY > 5.0f) {
				this->parts[i].scaleY = 5.0f;
			}
			this->parts[i].x = this->parts[i].scaleX / oldX * this->parts[i].x;
			this->parts[i].y = this->parts[i].scaleY / oldY * this->parts[i].y;
		}
		return;
	}
	this->parts[this->selectedPart].scaleX += sx;
	this->parts[this->selectedPart].scaleY += sy;
	if (this->parts[this->selectedPart].scaleX < 0.1f) {
		this->parts[this->selectedPart].scaleX = 0.1f;
	}
	if (this->parts[this->selectedPart].scaleY < 0.1f) {
		this->parts[this->selectedPart].scaleY = 0.1f;
	}
	if (this->parts[this->selectedPart].scaleX > 5.0f) {
		this->parts[this->selectedPart].scaleX = 5.0f;
	}
	if (this->parts[this->selectedPart].scaleY > 5.0f) {
		this->parts[this->selectedPart].scaleY = 5.0f;
	}
}

// Address: 0x00122E20
// Status: matching
// Moves the selected letter, or all of them, with the stick and in depth (9 to 14) with the triggers.
void CGraffitiMenu::InputMove() {
	float d = 0.0f;
	if (this->parts[this->selectedPart].id >= 0 || this->selectedPart < 0) {
		if (g_activeControllerInput.heldButtonMask & ePAD_RTRIGGER) {
			d = -0.05f;
		} else if (g_activeControllerInput.heldButtonMask & ePAD_LTRIGGER) {
			d = 0.05f;
		}
		if (this->selectedPart < 0) {
			for (int i = 0; i < 15; i++) {
				float v = d + this->parts[i].depth;
				this->parts[i].depth = v;
				if (v <= 9.0f) {
					this->parts[i].depth = 9.0f;
				} else if (v >= 14.0f) {
					this->parts[i].depth = 14.0f;
				}
			}
		} else {
			this->parts[this->selectedPart].depth += d;
			if (this->parts[this->selectedPart].depth <= 9.0f) {
				this->parts[this->selectedPart].depth = 9.0f;
			}
			if (this->parts[this->selectedPart].depth >= 14.0f) {
				this->parts[this->selectedPart].depth = 14.0f;
			}
		}
		if (g_activeControllerInput.lStickMagnitude < 0.2) {
			return;
		}
		float sx = g_activeControllerInput.lStickX * 0.05f;
		float sy = -g_activeControllerInput.lStickY;
		sy *= 0.05f;
		if (this->selectedPart < 0) {
			for (int i = 0; i < 15; i++) {
				if (this->parts[i].id >= 0) {
					this->parts[i].x += sx;
					this->parts[i].y += sy;
				}
			}
		} else {
			this->parts[this->selectedPart].x += sx;
			this->parts[this->selectedPart].y += sy;
		}
	}
}

// Address: 0x00123060
// Status: matching
// Steps the design of the selected letter, or of all of them, through the 80.
void CGraffitiMenu::StepPartDesign() {
	int design;
	if (this->selectedPart < 0) {
		design = this->defaultTextureIndex;
	} else {
		design = this->parts[this->selectedPart].textureIndex;
	}
	BOOL changed = FALSE;
	if (this->GetStickY() > 0) {
		changed = TRUE;
		design++;
		this->PlayMenuSound(eSYSSOUND_SET);
	}
	if (this->GetStickY() < 0) {
		changed = TRUE;
		design--;
		this->PlayMenuSound(eSYSSOUND_SET);
	}
	if (design >= 80) {
		design = 0;
	} else if (design < 0) {
		design = 0x4F;
	}
	if (this->selectedPart < 0) {
		if (changed) {
			for (int i = 0; i < 15; i++) {
				this->parts[i].textureIndex = design;
			}
			this->defaultTextureIndex = design;
		}
	} else {
		this->parts[this->selectedPart].textureIndex = design;
		this->defaultTextureIndex = design;
	}
}

// Address: 0x00123120
// Status: matching
// Picks a letter with left and right. In front of the first is -1 for all letters; in the font tool (screen
// 9) -1 and -2 are the letters of the second and first keyboard page.
void CGraffitiMenu::SelectPart() {
	int lowest = this->screen != eGRAFFITISCREEN_FONT ? -1 : -2;
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		this->holdLeft++;
	} else {
		this->holdLeft = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		this->holdRight++;
	} else {
		this->holdRight = 0;
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) || this->holdRight > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		if (this->holdRight > 25) {
			this->holdRight = 20;
		}
		if (++this->selectedPart > 14) {
			this->selectedPart = lowest;
		}
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_LEFT) || this->holdLeft > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		if (this->holdLeft > 25) {
			this->holdLeft = 20;
		}
		if (--this->selectedPart < lowest) {
			this->selectedPart = 14;
		}
	}
	if (this->selectedPart < 0) {
		if (this->screen == eGRAFFITISCREEN_FONT) {
			this->modelShown[85] = 1;
		} else {
			this->modelShown[124] = 1;
		}
	} else {
		this->modelShown[84] = 1;
	}
}

// Address: 0x00123240
// Status: matching
// Draws the letters in the 15 boxes of the page (of the keyboard on screen 8), each as a cell of one texture.
// A kana with a voicing mark has a cell of its own.
void CGraffitiMenu::DrawGlyphs() {
	UINT first;
	UINT last;
	if (this->screen == eGRAFFITISCREEN_KEYBOARD) {
		first = 0x6D;
		last = 0x7B;
	} else {
		first = 0x5E;
		last = 0x6C;
	}
	int i = 0;
	for (UINT k = first; k <= last; k++) {
		if (this->modelShown[k]) {
			PushMatrix();
			if (this->parts[i].id >= 0) {
				UINT glyph = this->parts[i].id;
				if (glyph < eGLYPH_PICTURES) {
					if (this->parts[i].voicingMark == eVOICINGMARK_VOICED) {
						glyph += 56;
					} else if (this->parts[i].voicingMark == eVOICINGMARK_HALFVOICED) {
						if (this->parts[i].id == eGLYPH_HA) {
							glyph = 148;
						}
						if (this->parts[i].id == eGLYPH_HI) {
							glyph = 149;
						}
						if (this->parts[i].id == eGLYPH_FU) {
							glyph = 150;
						}
						if (this->parts[i].id == eGLYPH_HE) {
							glyph = 151;
						}
						if (this->parts[i].id == eGLYPH_HO) {
							glyph = 152;
						}
					} else if (glyph == 0x5D) {
						glyph = 91;
					}
				} else {
					glyph += 59;
				}
				g_pMGameGLInterface->SetDepthBias(-11.0f);
				g_glyphTextureMatrix[2] = g_glyphCells[glyph][0];
				g_glyphTextureMatrix[5] = g_glyphCells[glyph][1];
				this->models[k]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_TEXCOORDS);
				this->models[k]->entryList->SetTextureTransform(0, g_glyphTextureMatrix);
				Translate(this->partsX, this->partsY, this->partsZ);
				this->models[k]->Draw(0, 0);
				this->models[k]->entryList->ResetTextureTransform(0);
				g_pMGameGLInterface->setTexCoordIndex(0, 0);
				g_pMGameGLInterface->SetDepthBias(0.0f);
			}
			PopMatrix();
		}
		i++;
	}
	this->models[0]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_NONE);
	this->models[0]->entryList->ResetTextureTransform(0);
}

// Address: 0x00123410
// Status: matching
// The model of the letter under the keyboard's cursor in the current font, or -1.
int CGraffitiMenu::GlyphModel() {
	if (this->keyGlyph < 0) {
		return -1;
	}
	if (this->keyboardPage == eKEYBOARDPAGE_LETTERS) {
		return this->keyGlyph + this->letterFont * 36;
	}
	if (this->keyboardPage == eKEYBOARDPAGE_KANA) {
		return this->keyGlyph + this->kanaFont * 0x3A + 0xB4;
	}
	return this->keyGlyph + 0xEE;
}

// Address: 0x00123460
// Status: matching
// Draws a letter at its place on the sphere that the view turns, with its design and its voicing mark. tmp
// and the order of `0 <= part->id` matter: written plainly the function compiles differently.
void CGraffitiMenu::DrawPart(GraffitiPart * part, GraffitiView * view) {
	float y;
	float x;
	UINT keys[3];
	keys[1] = 0;
	keys[2] = 0;
	keys[0] = 2;
	g_pMGameGLInterface->SetProjection(g_perspectiveAngles[view->perspective], 0.005f, 10000.0f);
	float d = part->depth - 10.0f;
	x = part->x;
	y = part->y;
	float r = Hypot(d, x);
	int a = ATan(x, d);
	a += DEG(view->angleY);
	float tmp = Cos(a);
	d = (tmp * r);
	x = Sin(a) * r;
	r = Hypot(y, d);
	a = ATan(d, y);
	a += DEG(view->angleX);
	y = (Cos(a) * r);
	float z = Sin(a) * r;
	Translate(x + this->layerX, y + this->layerY, (g_perspectiveDepths[view->perspective] + this->layerZ) + z + 9.0f);
	RotateZ(part->angleZ);
	RotateY(part->angleY + DEG(view->angleY));
	RotateX(part->angleX + DEG(view->angleX));
	ScaleX(part->scaleX);
	ScaleY(part->scaleY);
	ScaleZ(part->scaleZ);
	if (0 <= part->id) {
		int glyph;
		switch (GraffitiPartKind(part->id)) {
		case eKEYBOARDPAGE_LETTERS:
			glyph = part->font * 36;
			break;
		case eKEYBOARDPAGE_KANA:
			glyph = part->font * 58 + 180;
			break;
		default:
			glyph = 238;
			break;
		}
		int base = glyph;
		glyph += part->id;
		this->font1Models[glyph]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_NONE);
		keys[1] = this->textures2[part->textureIndex];
		keys[2] = this->textures1[part->textureIndex];
		this->font1Models[glyph]->partTextures = keys;
		this->font1Models[glyph]->Draw(0, 0);
		this->font1Models[glyph]->entryList->ResetTextureTransform(0);
		if (part->voicingMark == eVOICINGMARK_VOICED) {
			this->font1Models[base + 91]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_NONE);
			this->font1Models[base + 91]->partTextures = keys;
			this->font1Models[base + 91]->Draw(0, 0);
			this->font1Models[base + 91]->entryList->ResetTextureTransform(0);
		} else if (part->voicingMark == eVOICINGMARK_HALFVOICED) {
			this->font1Models[base + 92]->entryList->SetTextureTransformKind(0, eTEXTURETRANSFORM_NONE);
			this->font1Models[base + 92]->partTextures = keys;
			this->font1Models[base + 92]->Draw(0, 0);
			this->font1Models[base + 92]->entryList->ResetTextureTransform(0);
		}
	}
}

// Address: 0x00123740
// Status: matching
// Puts a letter into a part.
void CGraffitiMenu::SetGlyph(int part, int id) {
	if (this->parts[part].id < 0) {
		this->ResetPart(part);
	}
	this->parts[part].id = id;
	this->parts[part].font = 0;
	this->parts[part].voicingMark = 0;
	this->parts[part].textureIndex = this->defaultTextureIndex;
}

// Address: 0x001237A0
// Status: matching
// Draws the letters, the one under the keyboard's cursor on the selected part, and the
// blinking cursor of that part.
void CGraffitiMenu::DrawLayer() {
	UINT keys[3];
	keys[0] = 2;
	keys[1] = 0;
	keys[2] = 0;
	D3DMATRIX matrix;
	g_lpActMan->GetAction(eACTID_GRAFFITICAMERA);
	if (g_cursorBlinkRising == 0) {
		g_cursorBlinkLevel -= 8;
		if (g_cursorBlinkLevel <= 96) {
			g_cursorBlinkRising = 1;
		}
	} else {
		g_cursorBlinkLevel += 8;
		if (g_cursorBlinkLevel >= 0xFF) {
			g_cursorBlinkRising = 0;
		}
	}
	g_cursorBlinkFrame = (g_cursorBlinkFrame + 1) & 0x3F;
	int sel = -1;
	this->selectionModel = -1;
	int model = 62;
	if (this->mode == eGRAFFITIMODE_LETTERS && g_cursorBlinkFrame < 48) {
		switch (this->screen) {
		case eGRAFFITISCREEN_KEYBOARD:
			sel = this->keyboardPart;
			model = 62;
			break;
		case eGRAFFITISCREEN_FONT:
		case eGRAFFITISCREEN_DESIGN:
			sel = this->selectedPart;
			model = 63;
			if (sel < 0) {
				this->selectionModel = 0x5C;
			}
			break;
		case eGRAFFITISCREEN_MOVE:
		case eGRAFFITISCREEN_SCALE:
		case eGRAFFITISCREEN_TURN:
		case eGRAFFITISCREEN_CLEAR:
			sel = this->selectedPart;
			model = 62;
			if (sel < 0) {
				this->selectionModel = g_allPartsModels[this->tagSize];
			}
			break;
		case eGRAFFITISCREEN_PERSPECTIVE:
			this->selectionModel = 0x5C;
		default:
			sel = 100;
			break;
		}
		if (!(g_activeControllerInput.lStickMagnitude <= 0.2f && sel >= 0 && sel < 100) && this->screen != eGRAFFITISCREEN_KEYBOARD) {
			sel = -1;
		}
	}
	PushMatrix();
	RotateZ(DEG(this->view.angleZ));
	for (int i = 0; i < 15; i++) {
		if ((this->parts[i].id >= 0 || i == sel) && this->parts[i].id < eGLYPH_COUNT) {
			PushMatrix();
			this->DrawPart(&this->parts[i], &this->view);
			if (i == sel) {
				if (this->showKeyGlyph && this->keyGlyph != -1) {
					if (g_cursorBlinkFrame < 48) {
						PushMatrix();
						g_pMGameGLInterface->SetDepthBias(-0.5f);
						keys[1] = this->textures2[this->defaultTextureIndex];
						keys[2] = this->textures1[this->defaultTextureIndex];
						int glyph = this->GlyphModel();
						this->font1Models2[glyph]->partTextures = keys;
						this->font1Models2[glyph]->drawMode = eMODELDRAW_PLAIN;
						SET_MODEL_FLAG(this->font1Models2[glyph], eMODELFLAG_LIT, FALSE);
						this->font1Models2[glyph]->alphaOverride = 0.7f;
						this->font1Models2[glyph]->Draw(0, 0);
						g_pMGameGLInterface->SetDepthBias(0.0f);
						PopMatrix();
					}
					this->showKeyGlyph = 0;
				}
				StoreMatrix(&matrix);
			}
			g_pMGameGLInterface->SetProjection(DEG(35), 1.0f, 20000.0f);
			PopMatrix();
		}
	}
	if (sel >= 0 && sel < 15) {
		LoadMatrix(&matrix);
		g_pMGameGLInterface->SetProjection(g_perspectiveAngles[this->view.perspective], 0.005f, 10000.0f);
		Scale(0.15f, 0.15f, 0.15f);
		g_pMGameGLInterface->SetDepthBias(-2.0f);
		this->models[model]->drawMode = eMODELDRAW_PLAIN;
		SET_MODEL_FLAG(this->models[model], eMODELFLAG_LIT, FALSE);
		this->models[model]->SetPartColour((g_cursorBlinkLevel | 0xFFFFFF00) << 16);
		this->models[model]->Draw(0, 0);
		g_pMGameGLInterface->SetDepthBias(0.0f);
		g_pMGameGLInterface->SetProjection(DEG(35), 1.0f, 20000.0f);
	}
	PopMatrix();
}

// Address: 0x00123B50
// Status: matching
// Shows the keyboard with the key under the cursor lit.
void CGraffitiMenu::ShowKeyboard() {
	this->keyboardShown[0] = 1;
	this->keyboardShown[69] = 1;
	for (int i = 1; i <= 68; i++) {
		this->keyboard[i]->partTextures = this->keyboardKeysA[i];
		this->keyboardShown[i] = 1;
	}
	int key = g_keyCodes[g_keyboardLayout[this->keyboardPage][this->keyboardRow][this->keyboardColumn]][0];
	if (key >= 1 && key <= 0x44) {
		this->keyboard[key]->partTextures = this->keyboardKeysB[key];
	}
}

// Address: 0x00123BE0
// Status: matching
// Gives the voicing mark to the letter, or if it takes none to the one before it.
void CGraffitiMenu::SetVoicingMark(int voicingMark) {
	if (this->parts[this->keyboardPart].id >= 0 && GraffitiPartTakesVoicingMark(this->parts[this->keyboardPart].id, voicingMark)) {
		this->parts[this->keyboardPart].voicingMark = voicingMark;
		return;
	}
	if (this->keyboardPart != 0 && GraffitiPartTakesVoicingMark(this->parts[this->keyboardPart - 1].id, voicingMark)) {
		this->parts[this->keyboardPart - 1].voicingMark = voicingMark;
	}
}

// The code of the key under the cursor: a glyph, or an eKEYCODE of a key with a function (InputKeyboard)
// or of a gap that the cursor skips.
#define KEYBOARD_CODE() g_keyCodes[g_keyboardLayout[this->keyboardPage][this->keyboardRow][this->keyboardColumn]][this->keyboardPage + 1]

// Address: 0x00123C80
// Status: matching
// Runs the keyboard: the stick picks the letter and steps the font, the d-pad moves the cursor, A or START
// presses the key, B or BACK goes to the end key. Returns 1 when that is pressed.
int CGraffitiMenu::InputKeyboard() {
	if (this->GetStickX() > 0) {
		if (++this->keyboardPart > 14) {
			this->keyboardPart = 0;
		}
		return 0;
	}
	if (this->GetStickX() < 0) {
		if (--this->keyboardPart < 0) {
			this->keyboardPart = 14;
		}
		return 0;
	}
	if (this->showKeyGlyph && this->keyGlyph != -1) {
		int font;
		int count;
		if (this->keyboardPage == eKEYBOARDPAGE_LETTERS) {
			font = this->letterFont;
			count = 6;
		}
		if (this->keyboardPage == eKEYBOARDPAGE_KANA) {
			font = this->kanaFont;
			count = 2;
		}
		if (this->keyboardPage != eKEYBOARDPAGE_PICTURES) {
			if (this->GetStickY() > 0) {
				font++;
			}
			if (this->GetStickY() < 0) {
				font--;
			}
			if (font < 0) {
				font = count - 1;
			}
			if (font >= count) {
				font = 0;
			}
			if (this->keyboardPage == eKEYBOARDPAGE_LETTERS) {
				this->letterFont = font;
			} else {
				this->kanaFont = font;
			}
		}
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_UP) {
		this->keyboardHoldUp++;
	} else {
		this->keyboardHoldUp = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_DOWN) {
		this->keyboardHoldDown++;
	} else {
		this->keyboardHoldDown = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_LEFT) {
		this->keyboardHoldLeft++;
	} else {
		this->keyboardHoldLeft = 0;
	}
	if (g_activeControllerInput.heldButtonMask & ePAD_RIGHT) {
		this->keyboardHoldRight++;
	} else {
		this->keyboardHoldRight = 0;
	}
	if ((g_activeControllerInput.pressedButtonMask & ePAD_RIGHT) || this->keyboardHoldRight > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		this->keyboardColumn++;
		if (this->keyboardHoldRight > 25) {
			this->keyboardHoldRight = 20;
		}
		if (this->keyboardColumn > 17) {
			this->keyboardColumn = 0;
		}
		if (KEYBOARD_CODE() == eKEYCODE_GAPRIGHTOFKEY) {
			this->keyboardColumn++;
		}
		while (KEYBOARD_CODE() == eKEYCODE_GAP) {
			this->keyboardColumn++;
		}
	} else if ((g_activeControllerInput.pressedButtonMask & ePAD_LEFT) || this->keyboardHoldLeft > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		this->keyboardColumn--;
		if (this->keyboardHoldLeft > 25) {
			this->keyboardHoldLeft = 20;
		}
		if (this->keyboardColumn < 0) {
			this->keyboardColumn = 17;
		}
		if (KEYBOARD_CODE() == eKEYCODE_GAPLEFTOFKEY) {
			this->keyboardColumn--;
		}
		while (KEYBOARD_CODE() == eKEYCODE_GAP) {
			this->keyboardColumn--;
		}
	} else if ((g_activeControllerInput.pressedButtonMask & ePAD_DOWN) || this->keyboardHoldDown > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		this->keyboardRow++;
		if (this->keyboardHoldDown > 25) {
			this->keyboardHoldDown = 20;
		}
		if (this->keyboardRow > 3) {
			this->keyboardRow = 0;
		}
		if (KEYBOARD_CODE() == eKEYCODE_GAPRIGHTOFKEY) {
			this->keyboardRow = 0;
		}
		while (KEYBOARD_CODE() == eKEYCODE_GAP) {
			if (++this->keyboardRow > 3) {
				this->keyboardRow = 0;
			}
		}
	} else if ((g_activeControllerInput.pressedButtonMask & ePAD_UP) || this->keyboardHoldUp > 25) {
		this->PlayMenuSound(eSYSSOUND_CURSOR);
		this->keyboardRow--;
		if (this->keyboardHoldUp > 25) {
			this->keyboardHoldUp = 20;
		}
		if (this->keyboardRow < 0) {
			this->keyboardRow = 3;
		}
		if (KEYBOARD_CODE() == eKEYCODE_GAPRIGHTOFKEY) {
			this->keyboardRow--;
		}
		while (KEYBOARD_CODE() == eKEYCODE_GAP) {
			if (--this->keyboardRow < 0) {
				this->keyboardRow = 3;
			}
		}
	}
	if (KEYBOARD_CODE() == eKEYCODE_GAPLEFTOFKEY) {
		this->keyboardColumn++;
	}
	if (KEYBOARD_CODE() == eKEYCODE_GAPRIGHTOFKEY) {
		if (--this->keyboardColumn < 0) {
			this->keyboardColumn = 17;
		}
	}
	if (!(g_activeControllerInput.pressedButtonMask & (ePAD_B | ePAD_BACK))) {
		int code = KEYBOARD_CODE();
		if (code >= eKEYCODE_NONE) {
			code = -1;
		}
		this->keyGlyph = code;
		if (!(g_activeControllerInput.pressedButtonMask & (ePAD_A | ePAD_START))) {
			return 0;
		}
		this->PlayMenuSound(eSYSSOUND_SET);
		code = KEYBOARD_CODE();
		switch (code) {
		case -1:
		case eKEYCODE_NONE:
			return 0;
		case eKEYCODE_LETTERS:
			this->keyboardPage = eKEYBOARDPAGE_LETTERS;
			return 0;
		case eKEYCODE_KANA:
			this->keyboardPage = eKEYBOARDPAGE_KANA;
			return 0;
		case eKEYCODE_PICTURES:
			this->keyboardPage = eKEYBOARDPAGE_PICTURES;
			return 0;
		case eKEYCODE_END:
			return 1;
		case eKEYCODE_DELETE:
			this->parts[this->keyboardPart].id = -1;
			return 0;
		case eKEYCODE_NEXT:
			if (++this->keyboardPart > 14) {
				this->keyboardPart = 0;
			}
			return 0;
		case eKEYCODE_PREVIOUS:
			if (--this->keyboardPart < 0) {
				this->keyboardPart = 14;
			}
			return 0;
		case eKEYCODE_SPACE:
			this->parts[this->keyboardPart].id = -1;
			break;
		case eKEYCODE_VOICED:
			this->SetVoicingMark(eVOICINGMARK_VOICED);
			return 0;
		case eKEYCODE_HALFVOICED:
			if (this->parts[this->keyboardPart].id >= 0 && this->parts[this->keyboardPart].id >= eGLYPH_HA && this->parts[this->keyboardPart].id <= eGLYPH_HO) {
				this->parts[this->keyboardPart].voicingMark = eVOICINGMARK_HALFVOICED;
				return 0;
			}
			if (this->keyboardPart != 0 && this->parts[this->keyboardPart - 1].id >= eGLYPH_HA && this->parts[this->keyboardPart - 1].id <= eGLYPH_HO) {
				this->parts[this->keyboardPart - 1].voicingMark = eVOICINGMARK_HALFVOICED;
			}
			return 0;
		default:
			this->SetGlyph(this->keyboardPart, code);
			if (this->keyboardPage == eKEYBOARDPAGE_LETTERS) {
				this->parts[this->keyboardPart].font = this->letterFont;
			}
			if (this->keyboardPage == eKEYBOARDPAGE_KANA) {
				this->parts[this->keyboardPart].font = this->kanaFont;
			}
			break;
		}
		if (this->keyboardPart < 14) {
			this->keyboardPart++;
		}
	} else {
		this->PlayMenuSound(eSYSSOUND_BACK);
		this->keyboardColumn = 17;
		this->keyboardRow = 3;
	}
	return 0;
}

// Address: 0x00225DE8
float g_partPositions[5][15][2] = {
	{
		{ -2.2f, 1.6f },
		{ -1.1f, 1.6f },
		{ 0.0f, 1.6f },
		{ 1.1f, 1.6f },
		{ 2.2f, 1.6f },
		{ -2.2f, 0.0f },
		{ -1.1f, 0.0f },
		{ 0.0f, 0.0f },
		{ 1.1f, 0.0f },
		{ 2.2f, 0.0f },
		{ -2.2f, -1.6f },
		{ -1.1f, -1.6f },
		{ 0.0f, -1.6f },
		{ 1.1f, -1.6f },
		{ 2.2f, -1.6f }
	},
	{
		{ -2.2f, 1.6f },
		{ -1.1f, 1.6f },
		{ 0.0f, 1.6f },
		{ 1.1f, 1.6f },
		{ 2.2f, 1.6f },
		{ -2.2f, 0.0f },
		{ -1.1f, 0.0f },
		{ 0.0f, 0.0f },
		{ 1.1f, 0.0f },
		{ 2.2f, 0.0f },
		{ -2.2f, -1.6f },
		{ -1.1f, -1.6f },
		{ 0.0f, -1.6f },
		{ 1.1f, -1.6f },
		{ 2.2f, -1.6f }
	},
	{
		{ -2.4f, 1.2f },
		{ -1.2f, 1.2f },
		{ 0.0f, 1.2f },
		{ 1.2f, 1.2f },
		{ 2.4f, 1.2f },
		{ -2.4f, 0.0f },
		{ -1.2f, 0.0f },
		{ 0.0f, 0.0f },
		{ 1.2f, 0.0f },
		{ 2.4f, 0.0f },
		{ -2.4f, -1.2f },
		{ -1.2f, -1.2f },
		{ 0.0f, -1.2f },
		{ 1.2f, -1.2f },
		{ 2.4f, -1.2f }
	},
	{
		{ -2.0f, 1.0f },
		{ -1.0f, 1.0f },
		{ 0.0f, 1.0f },
		{ 1.0f, 1.0f },
		{ 2.0f, 1.0f },
		{ -2.0f, 0.0f },
		{ -1.0f, 0.0f },
		{ 0.0f, 0.0f },
		{ 1.0f, 0.0f },
		{ 2.0f, 0.0f },
		{ -2.0f, -1.0f },
		{ -1.0f, -1.0f },
		{ 0.0f, -1.0f },
		{ 1.0f, -1.0f },
		{ 2.0f, -1.0f }
	},
	{
		{ -1.4f, 0.5f },
		{ -0.7f, 0.5f },
		{ 0.0f, 0.5f },
		{ 0.7f, 0.5f },
		{ 1.4f, 0.5f },
		{ -1.4f, 0.0f },
		{ -0.7f, 0.0f },
		{ 0.0f, 0.0f },
		{ 0.7f, 0.0f },
		{ 1.4f, 0.0f },
		{ -1.4f, -0.5f },
		{ -0.7f, -0.5f },
		{ 0.0f, -0.5f },
		{ 0.7f, -0.5f },
		{ 1.4f, -0.5f }
	}
};

// Address: 0x00226040
float g_partScales[6] = { 0.7f, 0.7f, 0.6f, 0.5f, 0.3f, 0.0f };

// Address: 0x00226058
float g_glyphCells[209][2] = {
	{ 0.0f, 0.0f }, { 0.05078125f, 0.0f }, { 0.1015625f, 0.0f }, { 0.15234375f, 0.0f }, { 0.203125f, 0.0f },
	{ 0.25390625f, 0.0f }, { 0.3046875f, 0.0f }, { 0.35546875f, 0.0f }, { 0.40625f, 0.0f }, { 0.45703125f, 0.0f },
	{ 0.5078125f, 0.0f }, { 0.55859375f, 0.0f }, { 0.609375f, 0.0f }, { 0.66015625f, 0.0f }, { 0.7109375f, 0.0f },
	{ 0.76171875f, 0.0f }, { 0.8125f, 0.0f }, { 0.86328125f, 0.0f }, { 0.9140625f, 0.0f }, { 0.0f, 0.05078125f },
	{ 0.05078125f, 0.05078125f }, { 0.1015625f, 0.05078125f }, { 0.15234375f, 0.05078125f },
	{ 0.203125f, 0.05078125f }, { 0.25390625f, 0.05078125f }, { 0.3046875f, 0.05078125f },
	{ 0.35546875f, 0.05078125f }, { 0.40625f, 0.05078125f }, { 0.45703125f, 0.05078125f },
	{ 0.5078125f, 0.05078125f }, { 0.55859375f, 0.05078125f }, { 0.609375f, 0.05078125f },
	{ 0.66015625f, 0.05078125f }, { 0.7109375f, 0.05078125f }, { 0.76171875f, 0.05078125f }, { 0.8125f, 0.05078125f },
	{ 0.86328125f, 0.05078125f }, { 0.9140625f, 0.05078125f }, { 0.0f, 0.1015625f }, { 0.05078125f, 0.1015625f },
	{ 0.1015625f, 0.1015625f }, { 0.15234375f, 0.1015625f }, { 0.203125f, 0.1015625f }, { 0.25390625f, 0.1015625f },
	{ 0.3046875f, 0.1015625f }, { 0.35546875f, 0.1015625f }, { 0.40625f, 0.1015625f }, { 0.45703125f, 0.1015625f },
	{ 0.5078125f, 0.1015625f }, { 0.55859375f, 0.1015625f }, { 0.609375f, 0.1015625f }, { 0.66015625f, 0.1015625f },
	{ 0.7109375f, 0.1015625f }, { 0.76171875f, 0.1015625f }, { 0.8125f, 0.1015625f }, { 0.86328125f, 0.1015625f },
	{ 0.9140625f, 0.1015625f }, { 0.0f, 0.15234375f }, { 0.05078125f, 0.15234375f }, { 0.1015625f, 0.15234375f },
	{ 0.15234375f, 0.15234375f }, { 0.203125f, 0.15234375f }, { 0.25390625f, 0.15234375f },
	{ 0.3046875f, 0.15234375f }, { 0.35546875f, 0.15234375f }, { 0.40625f, 0.15234375f },
	{ 0.45703125f, 0.15234375f }, { 0.5078125f, 0.15234375f }, { 0.55859375f, 0.15234375f },
	{ 0.609375f, 0.15234375f }, { 0.66015625f, 0.15234375f }, { 0.7109375f, 0.15234375f },
	{ 0.76171875f, 0.15234375f }, { 0.8125f, 0.15234375f }, { 0.86328125f, 0.15234375f }, { 0.9140625f, 0.15234375f },
	{ 0.0f, 0.203125f }, { 0.05078125f, 0.203125f }, { 0.1015625f, 0.203125f }, { 0.15234375f, 0.203125f },
	{ 0.203125f, 0.203125f }, { 0.25390625f, 0.203125f }, { 0.3046875f, 0.203125f }, { 0.35546875f, 0.203125f },
	{ 0.40625f, 0.203125f }, { 0.45703125f, 0.203125f }, { 0.5078125f, 0.203125f }, { 0.55859375f, 0.203125f },
	{ 0.609375f, 0.203125f }, { 0.66015625f, 0.203125f }, { 0.7109375f, 0.203125f }, { 0.76171875f, 0.203125f },
	{ 0.8125f, 0.203125f }, { 0.86328125f, 0.203125f }, { 0.9140625f, 0.203125f }, { 0.0f, 0.25390625f },
	{ 0.05078125f, 0.25390625f }, { 0.1015625f, 0.25390625f }, { 0.15234375f, 0.25390625f },
	{ 0.203125f, 0.25390625f }, { 0.25390625f, 0.25390625f }, { 0.3046875f, 0.25390625f },
	{ 0.35546875f, 0.25390625f }, { 0.40625f, 0.25390625f }, { 0.45703125f, 0.25390625f },
	{ 0.5078125f, 0.25390625f }, { 0.55859375f, 0.25390625f }, { 0.609375f, 0.25390625f },
	{ 0.66015625f, 0.25390625f }, { 0.7109375f, 0.25390625f }, { 0.76171875f, 0.25390625f }, { 0.8125f, 0.25390625f },
	{ 0.86328125f, 0.25390625f }, { 0.9140625f, 0.25390625f }, { 0.0f, 0.3046875f }, { 0.05078125f, 0.3046875f },
	{ 0.1015625f, 0.3046875f }, { 0.15234375f, 0.3046875f }, { 0.203125f, 0.3046875f }, { 0.25390625f, 0.3046875f },
	{ 0.3046875f, 0.3046875f }, { 0.35546875f, 0.3046875f }, { 0.40625f, 0.3046875f }, { 0.45703125f, 0.3046875f },
	{ 0.5078125f, 0.3046875f }, { 0.55859375f, 0.3046875f }, { 0.609375f, 0.3046875f }, { 0.66015625f, 0.3046875f },
	{ 0.7109375f, 0.3046875f }, { 0.76171875f, 0.3046875f }, { 0.8125f, 0.3046875f }, { 0.86328125f, 0.3046875f },
	{ 0.9140625f, 0.3046875f }, { 0.0f, 0.35546875f }, { 0.05078125f, 0.35546875f }, { 0.1015625f, 0.35546875f },
	{ 0.15234375f, 0.35546875f }, { 0.203125f, 0.35546875f }, { 0.25390625f, 0.35546875f },
	{ 0.3046875f, 0.35546875f }, { 0.35546875f, 0.35546875f }, { 0.40625f, 0.35546875f },
	{ 0.45703125f, 0.35546875f }, { 0.5078125f, 0.35546875f }, { 0.55859375f, 0.35546875f },
	{ 0.609375f, 0.35546875f }, { 0.66015625f, 0.35546875f }, { 0.7109375f, 0.35546875f },
	{ 0.76171875f, 0.35546875f }, { 0.8125f, 0.35546875f }, { 0.86328125f, 0.35546875f }, { 0.9140625f, 0.35546875f },
	{ 0.0f, 0.40625f }, { 0.05078125f, 0.40625f }, { 0.1015625f, 0.40625f }, { 0.15234375f, 0.40625f },
	{ 0.203125f, 0.40625f }, { 0.25390625f, 0.40625f }, { 0.3046875f, 0.40625f }, { 0.35546875f, 0.40625f },
	{ 0.40625f, 0.40625f }, { 0.45703125f, 0.40625f }, { 0.5078125f, 0.40625f }, { 0.55859375f, 0.40625f },
	{ 0.609375f, 0.40625f }, { 0.66015625f, 0.40625f }, { 0.7109375f, 0.40625f }, { 0.76171875f, 0.40625f },
	{ 0.8125f, 0.40625f }, { 0.86328125f, 0.40625f }, { 0.9140625f, 0.40625f }, { 0.0f, 0.45703125f },
	{ 0.05078125f, 0.45703125f }, { 0.1015625f, 0.45703125f }, { 0.15234375f, 0.45703125f },
	{ 0.203125f, 0.45703125f }, { 0.25390625f, 0.45703125f }, { 0.3046875f, 0.45703125f },
	{ 0.35546875f, 0.45703125f }, { 0.40625f, 0.45703125f }, { 0.45703125f, 0.45703125f },
	{ 0.5078125f, 0.45703125f }, { 0.55859375f, 0.45703125f }, { 0.609375f, 0.45703125f },
	{ 0.66015625f, 0.45703125f }, { 0.7109375f, 0.45703125f }, { 0.76171875f, 0.45703125f }, { 0.8125f, 0.45703125f },
	{ 0.86328125f, 0.45703125f }, { 0.9140625f, 0.45703125f }, { 0.0f, 0.5078125f }, { 0.05078125f, 0.5078125f },
	{ 0.1015625f, 0.5078125f }, { 0.15234375f, 0.5078125f }, { 0.203125f, 0.5078125f }, { 0.25390625f, 0.5078125f },
	{ 0.3046875f, 0.5078125f }, { 0.35546875f, 0.5078125f }, { 0.40625f, 0.5078125f }, { 0.45703125f, 0.5078125f },
	{ 0.5078125f, 0.5078125f }, { 0.55859375f, 0.5078125f }, { 0.609375f, 0.5078125f }, { 0.66015625f, 0.5078125f },
	{ 0.7109375f, 0.5078125f }, { 0.76171875f, 0.5078125f }, { 0.8125f, 0.5078125f }, { 0.86328125f, 0.5078125f },
	{ 0.9140625f, 0.5078125f }
};

// Address: 0x002266E0
float g_glyphTextureMatrix[6] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };

// Address: 0x002266F8
DWORD g_perspectiveAngles[8] = { DEG(5), DEG(20), DEG(35), DEG(50), DEG(65), DEG(80), DEG(100), DEG(130) };

// Address: 0x00226718
float g_perspectiveDepths[8] = { 86.6f, 14.63f, 4.27f, 0.0f, -2.34f, -3.89f, -5.32f, -6.84f };

// Address: 0x00226738
int g_allPartsModels[5] = { 88, 88, 89, 90, 91 };

// Address: 0x0022674C
UINT g_cursorBlinkLevel = 0xff;

// Address: 0x00226750
int g_keyboardLayout[3][4][18] = {
	{
		{ 61, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 72, 72, 72, 72, 72, 64, 65 },
		{ 62, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 72, 72, 72, 72, 72, 70, 66 },
		{ 63, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 72, 72, 72, 72, 72, 70, 67 },
		{ 71, 46, 47, 48, 49, 50, 51, 72, 72, 72, 72, 72, 72, 72, 72, 72, 70, 68 }
	},
	{
		{ 61, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 64, 65 },
		{ 62, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 72, 72, 70, 66 },
		{ 63, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 70, 67 },
		{ 71, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 70, 68 }
	},
	{
		{ 61, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 64, 65 },
		{ 62, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 70, 66 },
		{ 63, 31, 32, 33, 34, 35, 36, 37, 38, 72, 72, 72, 72, 72, 72, 72, 70, 67 },
		{ 71, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 72, 70, 68 }
	}
};

// Address: 0x00226AB0
int g_keyCodes[73][4] = {
	{ -1, -1, -1, -1 },
	{ 1, 1, 36, 94 },
	{ 2, 2, 37, 95 },
	{ 3, 3, 38, 96 },
	{ 4, 4, 39, 97 },
	{ 5, 5, 40, 98 },
	{ 6, 6, 56, 99 },
	{ 7, 7, 57, 100 },
	{ 8, 8, 58, 101 },
	{ 9, 9, 59, 102 },
	{ 10, 0, 60, 103 },
	{ 11, -1, 74, 104 },
	{ 12, -1, 75, 105 },
	{ 13, -1, 76, 106 },
	{ 14, -1, 77, 107 },
	{ 15, -1, 78, 108 },
	{ 16, 10, 41, 109 },
	{ 17, 11, 42, 110 },
	{ 18, 12, 43, 111 },
	{ 19, 13, 44, 112 },
	{ 20, 14, 45, 113 },
	{ 21, 15, 61, 114 },
	{ 22, 16, 62, 115 },
	{ 23, 17, 63, 116 },
	{ 24, 18, 64, 117 },
	{ 25, 19, 65, 118 },
	{ 26, -1, 79, 119 },
	{ 27, -1, 80, 120 },
	{ 28, -1, 81, 121 },
	{ 29, -1, -1, 122 },
	{ 30, -1, -1, 123 },
	{ 31, 20, 46, 124 },
	{ 32, 21, 47, 125 },
	{ 33, 22, 48, 126 },
	{ 34, 23, 49, 127 },
	{ 35, 24, 50, 128 },
	{ 36, 25, 66, 129 },
	{ 37, 26, 67, 130 },
	{ 38, 27, 68, 131 },
	{ 39, 28, 69, -1 },
	{ 40, 29, 70, -1 },
	{ 41, -1, 82, -1 },
	{ 42, -1, 83, -1 },
	{ 43, -1, 84, -1 },
	{ 44, -1, 85, -1 },
	{ 45, -1, 86, -1 },
	{ 46, 30, 51, -1 },
	{ 47, 31, 52, -1 },
	{ 48, 32, 53, -1 },
	{ 49, 33, 54, -1 },
	{ 50, 34, 55, -1 },
	{ 51, 35, 71, -1 },
	{ 52, -1, 72, -1 },
	{ 53, -1, 73, -1 },
	{ 54, -1, eKEYCODE_VOICED, -1 },
	{ 55, -1, eKEYCODE_HALFVOICED, -1 },
	{ 56, -1, 87, -1 },
	{ 57, -1, 88, -1 },
	{ 58, -1, 89, -1 },
	{ 59, -1, 90, -1 },
	{ 60, -1, 93, -1 },
	{ 64, eKEYCODE_KANA, eKEYCODE_KANA, eKEYCODE_KANA },
	{ 61, eKEYCODE_LETTERS, eKEYCODE_LETTERS, eKEYCODE_LETTERS },
	{ 62, eKEYCODE_PICTURES, eKEYCODE_PICTURES, eKEYCODE_PICTURES },
	{ 63, eKEYCODE_PREVIOUS, eKEYCODE_PREVIOUS, eKEYCODE_PREVIOUS },
	{ 66, eKEYCODE_NEXT, eKEYCODE_NEXT, eKEYCODE_NEXT },
	{ 68, eKEYCODE_DELETE, eKEYCODE_DELETE, eKEYCODE_DELETE },
	{ 65, eKEYCODE_SPACE, eKEYCODE_SPACE, eKEYCODE_SPACE },
	{ 67, eKEYCODE_END, eKEYCODE_END, eKEYCODE_END },
	{ -1, -1, -1, -1 },
	{ -1, eKEYCODE_GAPLEFTOFKEY, eKEYCODE_GAPLEFTOFKEY, eKEYCODE_GAPLEFTOFKEY },
	{ -1, eKEYCODE_GAPRIGHTOFKEY, eKEYCODE_GAPRIGHTOFKEY, eKEYCODE_GAPRIGHTOFKEY },
	{ -1, eKEYCODE_GAP, eKEYCODE_GAP, eKEYCODE_GAP }
};

// Address: 0x00258C88
GraffitiPart g_savedParts[15] = { 0 };

// Address: 0x00258F58
GraffitiView g_savedView = { 0 };

// Address: 0x00258F68
BYTE g_cursorBlinkFrame = 0;

// Address: 0x00258F6C
int g_cursorBlinkRising = 0;

// Address: 0x00258F70
// Layout: stand-in (a variable that nothing reads: this object's last or
// GraffitiPicker's first)
int g_unusedWordB = 0;
