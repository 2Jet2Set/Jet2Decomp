/* JSRF Decompilation: JSRF/Menu/VersusModeSelect.cpp
CVersusModeSelect, the first page of the versus menu. Its input is in Input/VersusModeSelectInput.cpp.
*/

#include "VersusModeSelect.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00139970
// Status: matching
// Sets up the page: the lighting and the blend of the 2D pass, the buttons and the animated background.
CVersusModeSelect::CVersusModeSelect(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED2);
	this->state = STATE_START;
	this->step = STEP_KIND;
	LightSettings part;
	g_lightStack.CopyDefaultPart(&part);
	part.shadowColour2 = 0xFFFFFF;
	part.shadowColour1 = 0xFFFFFF;
	part.lightDirection1.x = 0.0f;
	part.lightDirection1.y = 0.0f;
	part.lightDirection1.z = 1.0f;
	part.fogEnable = 0;
	part.lightColour = 0xFFFFFF;
	part.ambient = 0;
	g_lightStack.SetPart(&part);
	g_lightStack.ApplyPartLights(0);
	if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
		g_textureOps[0] = eTEXTUREOP_MODULATE;
		g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
	}
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	this->pulseRate = 1.0f;
	this->pulse = 0.0f;
	this->colour[3] = 100;
	this->colour[2] = 100;
	this->colour[1] = 100;
	this->colour[0] = 100;
	for (int i = 0; i < 5; i++) {
		this->picks[i] = 0;
	}
	this->LayoutButtons();
	this->repeatDelay = 0;
	this->created = 0;
	for (int j = 0; j < 4; j++) {
		this->players[j] = 0;
	}
	this->secondPlayer = this->firstPlayer = -1;
	this->motion = (Motion *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MOTION, 0);
	this->model = (CModel *)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_MODEL, 0xD);
	this->frame = 0.0f;
}

// Address: 0x001379E0
// Status: matching
// Not declared in the original: the implicit destructor.
CVersusModeSelect::~CVersusModeSelect() {
}

// Address: 0x001379F0
// Status: matching
// Merges the four pads into buttons, a byte of eMENUBUTTON for each. A held direction repeats after 15
// frames, then every 10. With one test for START and A together the loop is laid out differently.
void CVersusModeSelect::MergePadButtons() {
	this->buttons = 0;
	for (UINT pad = 0; pad < 4; pad++) {
		if ((g_inputs[pad].pressedButtonMask & ePAD_START) || (g_inputs[pad].pressedButtonMask & ePAD_A)) {
			this->buttons |= eMENUBUTTON_CONFIRM << pad * 8;
		}
		if (g_inputs[pad].pressedButtonMask & (ePAD_B | ePAD_BACK)) {
			this->buttons |= eMENUBUTTON_CANCEL << pad * 8;
		}
		if (g_inputs[pad].pressedButtonMask & ePAD_UP) {
			this->repeatDelay = 15;
			this->buttons |= eMENUBUTTON_UP << pad * 8;
		}
		if (g_inputs[pad].pressedButtonMask & ePAD_DOWN) {
			this->repeatDelay = 15;
			this->buttons |= eMENUBUTTON_DOWN << pad * 8;
		}
		if (g_inputs[pad].pressedButtonMask & ePAD_LEFT) {
			this->repeatDelay = 15;
			this->buttons |= eMENUBUTTON_LEFT << pad * 8;
		}
		if (g_inputs[pad].pressedButtonMask & ePAD_RIGHT) {
			this->repeatDelay = 15;
			this->buttons |= eMENUBUTTON_RIGHT << pad * 8;
		}
		if ((g_inputs[pad].heldButtonMask & ePAD_UP) && this->repeatDelay == 0) {
			this->repeatDelay = 10;
			this->buttons |= eMENUBUTTON_UP << pad * 8;
		}
		if ((g_inputs[pad].heldButtonMask & ePAD_DOWN) && this->repeatDelay == 0) {
			this->repeatDelay = 10;
			this->buttons |= eMENUBUTTON_DOWN << pad * 8;
		}
		if ((g_inputs[pad].heldButtonMask & ePAD_LEFT) && this->repeatDelay == 0) {
			this->repeatDelay = 10;
			this->buttons |= eMENUBUTTON_LEFT << pad * 8;
		}
		if ((g_inputs[pad].heldButtonMask & ePAD_RIGHT) && this->repeatDelay == 0) {
			this->repeatDelay = 10;
			this->buttons |= eMENUBUTTON_RIGHT << pad * 8;
		}
	}
	if (this->repeatDelay > 0) {
		this->repeatDelay--;
	}
}

// Address: 0x00138070
// Status: matching
// Makes the 0x3A quad objects, once.
void CVersusModeSelect::MakeQuads() {
	if (this->created == 0) {
		for (int i = 0; i < 0x3A; i++) {
			g_drawFactory->CreateQuadBatch(1, 0, (CQuadBatch * *)&this->quads[i]);
		}
		this->created = 1;
	}
}

// Address: 0x001380C0
// Status: matching
// Releases them.
void CVersusModeSelect::ReleaseQuads() {
	for (int i = 0; i < 0x3A; i++) {
		if (this->quads[i] != NULL) {
			this->quads[i]->Release();
			this->quads[i] = NULL;
		}
	}
	this->created = 0;
}

// Address: 0x00138100
// Status: matching
// Lays out the rectangles of the 28 buttons of the page: 2 and 5 across the top, 3 and 3 and 3 on the
// right, 4 and 4 below and 4 along the bottom, each as wide as a step less 0x25 (0x29 and 0x5E steps).
void CVersusModeSelect::LayoutButtons() {
	UINT x;
	int i;
	for (x = 0x68, i = 0; x < 0xB2; x += 0x25, i++) {
		this->rects[i].x0 = x - 0x25;
		this->rects[i].y0 = 0x4A;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0x6F;
	}
	for (x = 0x68, i = 2; x < 0x121; x += 0x25, i++) {
		this->rects[i].x0 = x - 0x25;
		this->rects[i].y0 = 0xAF;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0xD4;
	}
	for (x = 0x135, i = 7; x < 0x1B0; x += 0x29, i++) {
		this->rects[i].x0 = x - 0x25;
		this->rects[i].y0 = 0x108;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0x12D;
	}
	for (x = 0x135, i = 10; x < 0x1B0; x += 0x29, i++) {
		this->rects[i].x0 = x - 0x25;
		this->rects[i].y0 = 0x130;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0x155;
	}
	for (x = 0x1AF, i = 13; x < 0x22A; x += 0x29, i++) {
		this->rects[i].x0 = x - 0x25;
		this->rects[i].y0 = 0x130;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0x155;
	}
	for (x = 0x68, i = 16; x < 0xFC; x += 0x25, i++) {
		this->rects[i].x0 = x - 0x25;
		this->rects[i].y0 = 0x115;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0x13A;
	}
	for (x = 0x68, i = 20; x < 0xFC; x += 0x25, i++) {
		this->rects[i].x0 = x - 0x25;
		this->rects[i].y0 = 0x115;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0x13A;
	}
	for (x = 0x99, i = 24; x < 0x211; x += 0x5E, i++) {
		this->rects[i].x0 = x - 0x55;
		this->rects[i].y0 = 0x160;
		this->rects[i].x1 = x;
		this->rects[i].y1 = 0x1B2;
	}
}

// Address: 0x00138290
// Status: matching
// Sets how each button looks (VsModeButton::look). Every step frees more of them: the stages that the game
// allows, then the players whose pads are connected, then the team settings.
void CVersusModeSelect::SetButtonLooks() {
	// Address: 0x0022D78C
	// Symbol: ?gameStageMasks@?1??SetButtonLooks@CVersusModeSelect@@QAEXXZ@4PAIA
	// The stages that each game allows
	static UINT gameStageMasks[5] = {
		1 << eVERSUSSTAGE_EXPOSTADIUM | 1 << eVERSUSSTAGE_SECONDSTADIUM | 1 << eVERSUSSTAGE_REGULATORYDISTRICT | 1 << eVERSUSSTAGE_CHUOSTREET,
		1 << eVERSUSSTAGE_EXPOSTADIUM | 1 << eVERSUSSTAGE_SECONDSTADIUM | 1 << eVERSUSSTAGE_REGULATORYDISTRICT,
		1 << eVERSUSSTAGE_SHOWAPARK | 1 << eVERSUSSTAGE_RADENPARK | 1 << eVERSUSSTAGE_TSUZURAPARK,
		1 << eVERSUSSTAGE_SHOWAPARK | 1 << eVERSUSSTAGE_RADENPARK | 1 << eVERSUSSTAGE_TSUZURAPARK,
		1 << eVERSUSSTAGE_SHOWAPARK | 1 << eVERSUSSTAGE_RADENPARK | 1 << eVERSUSSTAGE_TSUZURAPARK
	};
	for (int i = 0; i < 7; i++) {
		this->rects[i].look = LOOK_PLAIN;
	}
	for (int i = 7; i < 28; i++) {
		this->rects[i].look = LOOK_COVERED;
	}
	if (this->step >= STEP_GAME) {
		this->stageMask = gameStageMasks[this->game];
		if (this->stageMask & (1 << eVERSUSSTAGE_CHUOSTREET)) {
			this->stageMask |= 1 << eVERSUSSTAGE_CHUOSTREET | 1 << eVERSUSSTAGE_SEWAGEBOTTOM | 1 << eVERSUSSTAGE_HIGHWAYZERO;
		}
		for (UINT i = 0; i < 9; i++) {
			if (this->stageMask & (1 << i)) {
				this->rects[7 + i].look = LOOK_PLAIN;
			} else {
				this->rects[7 + i].look = LOOK_BLACK;
			}
		}
	}
	if (this->step >= STEP_STAGE && (this->kind != eVERSUSKIND_PRACTICE || this->game == eVERSUSGAME_BALLHOG)) {
		for (int i = 0; i < 4; i++) {
			if (this->pads[i] != 0) {
				this->rects[16 + i].look = LOOK_BLACK;
				this->rects[20 + i].look = LOOK_PLAIN;
			} else {
				this->rects[16 + i].look = LOOK_TEAL_SHADE;
				this->rects[20 + i].look = LOOK_TEAL;
			}
		}
	}
	if (this->step >= STEP_PLAYERS && (this->kind != eVERSUSKIND_PRACTICE || this->game == eVERSUSGAME_BALLHOG)) {
		if (this->kind == eVERSUSKIND_PRACTICE) {
			if (this->playerCount == 2) {
				this->rects[24].look = LOOK_BLACK;
				this->rects[25].look = LOOK_PLAIN;
			} else if (this->playerCount == 1) {
				this->rects[24].look = LOOK_PLAIN;
				this->rects[25].look = LOOK_BLACK;
			} else {
				for (int i = 0; i < 2; i++) {
					this->rects[24 + i].look = LOOK_BLACK;
				}
			}
		} else if (this->stage >= eVERSUSSTAGE_CHUOSTREET) {
			this->rects[24].look = (1 < this->playerCount) ? LOOK_PLAIN : LOOK_BLACK;
		} else if (this->playerCount > 2) {
			if (this->game != eVERSUSGAME_CITYRUSH) {
				UINT n = this->kind == eVERSUSKIND_BATTLE ? 4 : 2;
				for (UINT i = 0; i < n; i++) {
					this->rects[24 + i].look = LOOK_PLAIN;
				}
			} else {
				UINT n = this->kind == eVERSUSKIND_BATTLE ? 4 : 2;
				for (UINT i = 0; i < n; i++) {
					this->rects[24 + i].look = LOOK_BLACK;
				}
			}
		} else {
			UINT n = this->kind == eVERSUSKIND_BATTLE ? 4 : 2;
			for (UINT i = 0; i < n; i++) {
				this->rects[24 + i].look = LOOK_BLACK;
			}
		}
	}
	switch (this->step) {
	case STEP_PLAYERS:
	case STEP_TEAMS:
		this->rects[this->stage + 7].look = LOOK_RED;
		for (int i = 0; i < 4; i++) {
			if (this->players[i] != 0) {
				this->rects[16 + i].look = LOOK_RED;
			}
		}
	case STEP_STAGE:
		this->rects[this->game + 2].look = LOOK_RED;
	case STEP_GAME:
		this->rects[this->kind].look = LOOK_RED;
	}
	switch (this->step) {
	case STEP_KIND:
		this->rects[this->kind].look = LOOK_PULSING;
		break;
	case STEP_GAME:
		this->rects[this->game + 2].look = LOOK_PULSING;
		break;
	case STEP_STAGE:
		this->rects[this->stage + 7].look = LOOK_PULSING;
		break;
	case STEP_TEAMS:
		this->rects[this->teams + 24].look = LOOK_PULSING;
		break;
	}
}

// Address: 0x00138540
// Status: matching
// Steps the frame of the motion (half a frame a call, back to 0 at its end) and draws the sprite in the
// bottom right corner at depth z.
void CVersusModeSelect::DrawMotionSprite(float z) {
	if (this->motion != NULL) {
		this->frame += 0.5f;
		if (this->frame >= (float)this->motion->frames) {
			this->frame = 0.0f;
		}
	}
	if (this->model != NULL) {
		PushMatrix();
		this->model->entryList->SetTextureTransformKind(0, 0);
		TranslateX(0.76f);
		TranslateY(-0.88f);
		TranslateZ(z);
		ProportionalScale(0.07f);
		this->model->drawMode = eMODELDRAW_PLAIN;
		SET_MODEL_FLAG(this->model, eMODELFLAG_LIT, FALSE);
		this->model->Draw(this->motion, this->frame);
		this->model->entryList->ResetTextureTransform(0);
		PopMatrix();
	}
}

// Address: 0x00138620
// Status: matching
// Draws the labels of the page at depth z: the name of the kind of game, the game below it, the stage
// (a little higher and smaller outside Japanese), the line of the players and the one of the buttons.
void CVersusModeSelect::DrawLabels(float z) {
	// Address: 0x0022D8FC
	// Symbol: ?kindLabels@?1??DrawLabels@CVersusModeSelect@@QAEXM@Z@4PAPADA
	// Two per language, by the kind of game
	static char * kindLabels[11] = {
		"\221\316\220\355\202\267\202\351",
		"\227\373\217K\202\267\202\351",
		"Battle mode",
		"Practice mode",
		"Battle mode(Fr)",
		"Plactice mode(Fr)",
		"Battle mode(Gr)",
		"Plactice mode(Gr)",
		"Battle mode(Esp)",
		"Plactice mode(Esp)",
		0
	};
	// Address: 0x0022D898
	// Symbol: ?gameLabels@?1??DrawLabels@CVersusModeSelect@@QAEXM@Z@4PAPADA
	// Five per language, by the game
	static char * gameLabels[25] = {
		"\203_\203b\203V\203\205",
		"\203f\203X\203{\203E\203\213",
		"\203t\203\211\203b\203O",
		"\203o\203g\203\213\203O\203\211\203t\203B\203e\203B",
		"\203e\203C\203\213\203g\203D\203m\201[\203Y",
		"City Rush",
		"Ball Hog",
		"Flag",
		"Graffiti Wars",
		"Tagger's Tag",
		"City Rush(Fr)",
		"Ball Hog(Fr)",
		"Flag(Fr)",
		"Graffiti Wars(Fr)",
		"Tagger's Tag(Fr)",
		"City Rush(Gr)",
		"Ball Hog(Gr)",
		"Flag(Gr)",
		"Graffiti Wars(Gr)",
		"Tagger's Tag(Gr)",
		"City Rush(Esp)",
		"Ball Hog(Esp)",
		"Flag(Esp)",
		"Graffiti Wars(Esp)",
		"Tagger's Tag(Esp)"
	};
	// Address: 0x0022D7E0
	// Symbol: ?stageLabels@?1??DrawLabels@CVersusModeSelect@@QAEXM@Z@4PAPADA
	// Nine per language, by the entry
	static char * stageLabels[46] = {
		"\203V\203\207\203E\203\217\203p\201[\203N",
		"\203\211\203f\203\223\203p\201[\203N",
		"\203c\203d\203\211\203p\201[\203N",
		"\226\234\224\216\203X\203^\203W\203A\203\200\227\\\222\350\222n",
		"\221\346\202Q\203X\203^\203W\203A\203\200",
		"\203g\201[\203L\203\207\201[\222n\211\272\211\272\220\205\216{\220\335\222\262\220\256\213\346",
		"\203`\203\205\203E\203I\203E\212X",
		"\203g\201[\203L\203\207\201[\222n\211\272\211\272\220\205\216{\220\335\215\305\220[\225\224",
		"\215\221\223\271\203[\203\215\215\206",
		"Showa Park",
		"Raden Park",
		"Tsuzura Park",
		"The future site of$n    Rokkaku Expo Stadium",
		"Secondary Stadium of$n          Rokkaku Expo",
		"Tokyo Underground Sewage$n    Facility Regulatory District",
		"Chuo street",
		"The bottom point of$n         Sewage Facility",
		"Highway Zero",
		"Showa Park",
		"Raden Park",
		"Tsuzura Park",
		"The future site of$n    Rokkaku Expo Stadium",
		"Secondary Stadium of$n          Rokkaku Expo",
		"Tokyo Underground Sewage$n    Facility Regulatory District",
		"Chuo street",
		"The bottom point of$n         Sewage Facility",
		"Highway Zero",
		"Showa Park",
		"Raden Park",
		"Tsuzura Park",
		"The future site of$n    Rokkaku Expo Stadium",
		"Secondary Stadium of$n          Rokkaku Expo",
		"Tokyo Underground Sewage$n    Facility Regulatory District",
		"Chuo street",
		"The bottom point of$n         Sewage Facility",
		"Highway Zero",
		"Showa Park",
		"Raden Park",
		"Tsuzura Park",
		"The future site of$n    Rokkaku Expo Stadium",
		"Secondary Stadium of$n          Rokkaku Expo",
		"Tokyo Underground Sewage$n    Facility Regulatory District",
		"Chuo street",
		"The bottom point of$n         Sewage Facility",
		"Highway Zero",
		0
	};
	// Address: 0x0022D7B4
	// Symbol: ?playerCountLabels@?1??DrawLabels@CVersusModeSelect@@QAEXM@Z@4PAPADA
	// Two per language, the second used
	static char * playerCountLabels[11] = {
		"\202Q\220l\202\334\202\305\221\316\220\355\211\302\224\\",
		"\202Q\220l\221\316\220\355\220\352\227p",
		"One or Two Players",
		"2P Only",
		"One or Two Players(Fr)",
		"2P Only(Fr)",
		"One or Two Players(Gr)",
		"2P Only(Gr)",
		"One or Two Players(Esp)",
		"2P Only(Esp)",
		NULL
	};
	// Address: 0x0022D7A0
	// Symbol: ?backLabels@?1??DrawLabels@CVersusModeSelect@@QAEXM@Z@4PAPADA
	// One per language
	static char * backLabels[5] = {
		"\203\202\203h\203\213",
		"Back",
		"Back(Fr)",
		"Back(Gr)",
		"Back(Esp)"
	};
	drawTextNow(70.0f, 113.0f, z, 0xFFFF0000, 0.8f, 0.8f, kindLabels[this->kind + g_Language.Get() * 2]);
	if (this->step >= STEP_GAME) {
		drawTextNow(70.0f, 215.0f, z, 0xFFFF0000, 0.8f, 0.8f, gameLabels[g_Language.Get() * 5 + this->game]);
	}
	if (this->step >= STEP_STAGE) {
		float y = 0.0f;
		float scale = 0.8f;
		if (g_Language.Get() != eLANGUAGE_JA) {
			y = -20.0f;
			scale = 0.7f;
		}
		drawTextNow(292.0f, y + 233.0f, z, 0xFF000000, scale, scale, stageLabels[g_Language.Get() * 9 + this->stage]);
		if (this->kind != eVERSUSKIND_PRACTICE && this->stage >= eVERSUSSTAGE_CHUOSTREET) {
			drawTextNow(70.0f, 316.0f, z, 0xFFFFFFFF, 0.8f, 0.8f, playerCountLabels[g_Language.Get() * 2 + 1]);
		}
	}
	drawTextNow(495.0f, 405.0f, z, 0xFFFFFFFF, 1.0f, 1.0f, backLabels[g_Language.Get()]);
}

// Address: 0x001387A0
// Status: matching
// Fills the slots of the team settings in a battle: a row per player, a column per setting, black for a
// player who has joined, teal for one who has not.
void CVersusModeSelect::DrawTeamSlots(float z) {
	// Address: 0x0022D928
	// Symbol: ?slotCorners@?1??DrawTeamSlots@CVersusModeSelect@@QAEXM@Z@4PAUVsModePoint@@A
	// The corners of the 16 grid cells
	static VsModePoint slotCorners[16] = {
		{ 75.0f, 365.0f },
		{ 169.0f, 365.0f },
		{ 263.0f, 365.0f },
		{ 357.0f, 365.0f },
		{ 116.0f, 365.0f },
		{ 210.0f, 365.0f },
		{ 263.0f, 406.0f },
		{ 357.0f, 406.0f },
		{ 75.0f, 406.0f },
		{ 169.0f, 406.0f },
		{ 304.0f, 365.0f },
		{ 398.0f, 406.0f },
		{ 116.0f, 406.0f },
		{ 210.0f, 406.0f },
		{ 304.0f, 406.0f },
		{ 398.0f, 365.0f }
	};
	if (this->kind == eVERSUSKIND_BATTLE && this->stage < eVERSUSSTAGE_CHUOSTREET) {
		for (UINT row = 0; row < 4; row++) {
			D3DCOLOR colour = 0xFF008080;
			if (this->players[row] != 0) {
				colour = 0xFF000000;
			}
			for (UINT column = 0; column < 4; column++) {
				if (this->quads[8 + row * 4 + column]->BeginBatch() >= 0) {
					if (g_texIndexPerStage[0] != -1) {
						g_texIndexPerStage[0] = -1;
						g_pMGameGLInterface->setTextureByIndex(0, -1);
					}
					MenuVertex v[2];
					v[0].x = slotCorners[row * 4 + column].x;
					v[0].y = slotCorners[row * 4 + column].y;
					v[1].x = slotCorners[row * 4 + column].x + 28.0f;
					v[1].y = slotCorners[row * 4 + column].y + 15.0f;
					v[0].v = v[0].u = 0.0f;
					v[1].v = v[1].u = 0.0f;
					v[0].specular = v[1].specular = 0;
					v[0].colour = v[1].colour = colour;
					this->quads[8 + row * 4 + column]->SetDepth(z, -0.1f);
					this->quads[8 + row * 4 + column]->WriteQuad(v, TRUE);
					this->quads[8 + row * 4 + column]->EndBatch();
				}
				this->quads[8 + row * 4 + column]->DrawQuads(1);
			}
		}
	}
}

// Address: 0x001388F0
// Status: matching
// Draws the numbers of the players next to their choices, six pictures from the strip of the garage file: the
// picks of the first two players and four more that depend on the game (-1: not shown).
void CVersusModeSelect::DrawPlayerNumbers(float z) {
	// Address: 0x0022D9A8
	// Symbol: ?numberPositions@?1??DrawPlayerNumbers@CVersusModeSelect@@QAEXM@Z@4PAUVsModePoint@@A
	// The positions of the six number pictures
	static VsModePoint numberPositions[6] = {
		{ 96.0f, 362.0f },
		{ 96.0f, 403.0f },
		{ 169.0f, 362.0f },
		{ 210.0f, 362.0f },
		{ 169.0f, 403.0f },
		{ 210.0f, 403.0f }
	};
	if (this->kind != eVERSUSKIND_BATTLE || this->stage >= eVERSUSSTAGE_CHUOSTREET) {
		UINT a[6];
		a[5] = a[4] = a[3] = a[2] = -1;
		// a[0] is set in both arms: ahead of them the stores come in another order
		if (this->game == eVERSUSGAME_CITYRUSH) {
			a[0] = this->firstPlayer;
			a[1] = this->secondPlayer;
		} else {
			a[0] = this->firstPlayer;
			a[1] = 4;
			a[2] = a[0];
			a[3] = this->secondPlayer;
			a[5] = a[4] = 4;
		}
		for (UINT i = 0; i < 6; i++) {
			UINT number = a[i];
			if (number != -1) {
				if (this->quads[24 + i]->BeginBatch() >= 0) {
					int texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TEXTURE2, 2));
					if (g_texIndexPerStage[0] != texIndex) {
						g_texIndexPerStage[0] = texIndex;
						g_pMGameGLInterface->setTextureByIndex(0, texIndex);
					}
					MenuVertex v[4];
					v[0].x = v[2].x = numberPositions[i].x;
					v[0].y = v[1].y = numberPositions[i].y;
					v[1].x = v[3].x = numberPositions[i].x + 29.0f;
					v[2].y = v[3].y = numberPositions[i].y + 21.0f;
					v[0].u = v[2].u = (float)number * 0.029296875f + 0.626953125f;
					v[0].v = v[1].v = 0.001953125f;
					v[2].v = v[3].v = 0.0234375f;
					v[1].u = v[3].u = (float)number * 0.029296875f + 0.65625f;
					v[0].colour = v[1].colour = v[2].colour = v[3].colour = 0xFFFFFFFF;
					v[0].specular = v[1].specular = v[2].specular = v[3].specular = 0;
					this->quads[24 + i]->SetDepth(z, -0.1f);
					this->quads[24 + i]->WriteQuad(v, FALSE);
					this->quads[24 + i]->EndBatch();
				}
				this->quads[24 + i]->DrawQuads(1);
			}
		}
	}
}

// Address: 0x00138AF0
// Status: matching
// Draws the backdrop over the whole screen: the picture of the garage file (1, 1, 3) for the stage list
// and (1, 1, 2) for the other pages, the bottom half of it for the first.
void CVersusModeSelect::DrawBackdrop(float z) {
	if (this->quads[0]->BeginBatch() >= 0) {
		int texIndex;
		float range[4];
		if (this->kind == eVERSUSKIND_BATTLE && this->stage < eVERSUSSTAGE_CHUOSTREET) {
			texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TEXTURE2, 3));
			range[1] = 0.4658203125f;
			range[3] = 0.9345703125f;
		} else {
			texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TEXTURE2, 2));
			range[1] = 0.0f;
			range[3] = 0.46875f;
		}
		if (g_texIndexPerStage[0] != texIndex) {
			g_texIndexPerStage[0] = texIndex;
			g_pMGameGLInterface->setTextureByIndex(0, texIndex);
		}
		MenuVertex v[4];
		v[0].x = v[2].x = 0.0f;
		v[0].y = v[1].y = 0.0f;
		v[1].x = v[3].x = 640.0f;
		v[2].y = v[3].y = 480.0f;
		v[0].u = v[2].u = 0.0f;
		v[0].v = v[1].v = range[1];
		v[1].u = v[3].u = 0.625f;
		v[2].v = v[3].v = range[3];
		v[0].colour = v[1].colour = v[2].colour = v[3].colour = 0xFFFFFFFF;
		v[0].specular = v[1].specular = v[2].specular = v[3].specular = 0;
		this->quads[0]->SetDepth(z, -0.1f);
		this->quads[0]->WriteQuad(v, FALSE);
		this->quads[0]->EndBatch();
	}
	this->quads[0]->DrawQuads(1);
}

// Address: 0x00138C80
// Status: matching
// Fills the rectangle of each of the 28 buttons that is lit (look 1 in the pulse colour, 2 in red, 6 in
// teal), in the quad of the button (30 on).
void CVersusModeSelect::DrawButtonHighlights(float z) {
	CQuadBatch ** quad = &this->quads[30];
	VsModeButton * rect = this->rects;
	for (int i = 0x1C; i != 0; i--, quad++, rect++) {
		D3DCOLOR colour;
		switch (rect->look) {
		case LOOK_TEAL:
			colour = 0xFF006464;
			break;
		case LOOK_RED:
			colour = 0xFF640000;
			break;
		case LOOK_PULSING:
			colour = (((0xFFFFFF00 | this->colour[1]) << 8 | this->colour[2]) << 8) | this->colour[3];
			break;
		default:
			continue;
		}
		if ((*quad)->BeginBatch() >= 0) {
			if (g_texIndexPerStage[0] != -1) {
				g_texIndexPerStage[0] = -1;
				g_pMGameGLInterface->setTextureByIndex(0, -1);
			}
			MenuVertex v[2];
			v[0].x = (float)rect->x0;
			v[0].y = (float)rect->y0;
			v[1].x = (float)rect->x1;
			v[1].y = (float)rect->y1;
			v[0].v = v[0].u = 0.0f;
			v[1].v = v[1].u = 0.0f;
			v[0].colour = v[1].colour = colour;
			v[0].specular = v[1].specular = 0;
			(*quad)->SetDepth(z, -0.1f);
			(*quad)->WriteQuad(v, TRUE);
			(*quad)->EndBatch();
		}
		(*quad)->DrawQuads(1);
	}
}

// Address: 0x00138DC0
// Status: matching
// Draws the buttons that are greyed out or shaded (looks 3, 4 and 5): a rectangle taken in by 2 on each
// side for the looks 4 and 5, in teal (3), black with some alpha (4) or teal with some alpha (5).
void CVersusModeSelect::DrawButtonShades(float z) {
	CQuadBatch ** quad = &this->quads[30];
	VsModeButton * rect = this->rects;
	for (int i = 0x1C; i != 0; i--, quad++, rect++) {
		D3DCOLOR colour;
		float inset;
		switch (rect->look) {
		case LOOK_TEAL_SHADE:
			colour = 0xC0006464;
			inset = 2.0f;
			break;
		case LOOK_BLACK:
			colour = 0xA0000000;
			inset = 2.0f;
			break;
		case LOOK_COVERED:
			colour = 0xFF006464;
			inset = 0.0f;
			break;
		default:
			continue;
		}
		if ((*quad)->BeginBatch() >= 0) {
			if (g_texIndexPerStage[0] != -1) {
				g_texIndexPerStage[0] = -1;
				g_pMGameGLInterface->setTextureByIndex(0, -1);
			}
			MenuVertex v[2];
			v[0].x = (float)rect->x0 + inset;
			v[0].y = (float)rect->y0 + inset;
			v[1].x = (float)rect->x1 - inset;
			v[1].y = (float)rect->y1 - inset;
			v[0].v = v[0].u = 0.0f;
			v[1].v = v[1].u = 0.0f;
			v[0].colour = v[1].colour = colour;
			v[0].specular = v[1].specular = 0;
			(*quad)->SetDepth(z, -0.1f);
			(*quad)->WriteQuad(v, TRUE);
			(*quad)->EndBatch();
		}
		(*quad)->DrawQuads(1);
	}
}

// Address: 0x00138F00
// Status: matching
// Draws the picture of the chosen stage. When the choice changes, the old one (drawnStage) fades out by 8 a
// frame, then the new one fades in. The picture sits 14 higher outside Japanese.
void CVersusModeSelect::DrawStagePicture(float z) {
	if (this->step >= STEP_STAGE) {
		if (this->fadingOut != 0) {
			if (this->fadeAlpha > 8) {
				this->fadeAlpha -= 8;
			} else {
				this->fadingOut = 0;
				this->drawnStage = this->stage;
			}
		} else if (this->fadeAlpha < 0xF8) {
			this->fadeAlpha += 8;
		} else {
			this->drawnStage = this->stage;
		}
		if (this->lastStage == -1) {
			this->drawnStage = this->stage;
		} else if (this->fadingOut == 0 && this->stage != this->lastStage) {
			this->fadingOut = 1;
			this->drawnStage = this->lastStage;
		}
		this->lastStage = this->stage;
		if (this->quads[2]->BeginBatch() >= 0) {
			int texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TEXTURE2, 2));
			if (g_texIndexPerStage[0] != texIndex) {
				g_texIndexPerStage[0] = texIndex;
				g_pMGameGLInterface->setTextureByIndex(0, texIndex);
			}
			float shift = 0.0f;
			if (g_Language.Get() != eLANGUAGE_JA) {
				shift = -14.0f;
			}
			MenuVertex v[4];
			v[0].x = v[2].x = 292.0f;
			v[0].y = v[1].y = 70.0f + shift;
			v[1].x = v[3].x = 558.0f;
			v[2].y = v[3].y = shift + 222.0f;
			ldiv_t cell = ldiv(this->drawnStage, 3);
			v[0].u = v[2].u = (float)cell.rem * 0.259765625f;
			v[0].colour = v[1].colour = v[2].colour = v[3].colour = (this->fadeAlpha << 24) | 0xFFFFFF;
			v[0].specular = v[1].specular = v[2].specular = v[3].specular = 0;
			v[0].v = v[1].v = (float)cell.quot * 0.1484375f + 0.470703125f;
			v[1].u = v[3].u = (float)cell.rem * 0.259765625f + 0.259765625f;
			v[2].v = v[3].v = (float)cell.quot * 0.1484375f + 0.619140625f;
			this->quads[2]->SetDepth(z, -0.1f);
			this->quads[2]->WriteQuad(v, FALSE);
			this->quads[2]->EndBatch();
		}
		this->quads[2]->DrawQuads(1);
	} else {
		this->lastStage = -1;
		this->drawnStage = -1;
		this->fadeAlpha = 7;
		this->fadingOut = 0;
	}
}

// Address: 0x00139150
// Status: matching
// Shades the panels of the rows that have not been reached yet (from the one of the current step on,
// none in step 4): the rectangles of panels, in grey with some alpha.
void CVersusModeSelect::DrawPanelShades(float z) {
	// Address: 0x0022D9D8
	// Symbol: ?panels@?1??DrawPanelShades@CVersusModeSelect@@QAEXM@Z@4PAUVsModeRect@@A
	// The panels of the rows
	static VsModeRect panels[5] = {
		{ 62.0f, 149.0f, 256.0f, 241.0f },
		{ 266.0f, 48.0f, 582.0f, 343.0f },
		{ 62.0f, 251.0f, 256.0f, 343.0f },
		{ 62.0f, 353.0f, 438.0f, 434.0f },
		{ 438.0f, 353.0f, 582.0f, 395.0f }
	};
	if (this->step != STEP_TEAMS) {
		for (UINT i = 0; i < 5; i++) {
			if (i >= this->step) {
				if (this->quads[3 + i]->BeginBatch() >= 0) {
					if (g_texIndexPerStage[0] != -1) {
						g_texIndexPerStage[0] = -1;
						g_pMGameGLInterface->setTextureByIndex(0, -1);
					}
					MenuVertex v[2];
					v[0].x = panels[i].x0;
					v[0].y = panels[i].y0;
					v[1].x = panels[i].x1;
					v[1].y = panels[i].y1;
					v[0].v = v[0].u = 0.0f;
					v[1].v = v[1].u = 0.0f;
					v[0].specular = v[1].specular = 0;
					v[0].colour = v[1].colour = 0x96000000;
					this->quads[3 + i]->WriteQuad(v, TRUE);
					this->quads[3 + i]->EndBatch();
				}
				this->quads[3 + i]->SetDepth(z, -0.1f);
				this->quads[3 + i]->DrawQuads(1);
			}
		}
	}
}

// Address: 0x00139260
// Status: matching
// Draws the notice that a pad was taken out: the frame (the same picture and place as the Roboy
// menu's) and the lines of noticeLines that belong to the current language, 24 apart.
void CVersusModeSelect::DrawPadNotice(float z) {
	// Address: 0x0022DA28
	// Symbol: ?noticeLines@?1??DrawPadNotice@CVersusModeSelect@@QAEXM@Z@4PAUVsModeLabel@@A
	// The lines of the notice, each with its language; ends with -1
	static VsModeLabel noticeLines[9] = {
		{ 0, "\203R\203\223\203g\203\215\201[\203\211\202\360\220\332\221\261\202\265\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B" },
		{ 1, "Please reconnect the controller." },
		{ 2, "No Pad Connect.(Fr)" },
		{ 2, "Connect Pad.(Fr)" },
		{ 3, "No Pad Connect.(Gr)" },
		{ 3, "Connect Pad.(Gr)" },
		{ 4, "No Pad Connect.(Esp)" },
		{ 4, "Connect Pad.(Esp)" },
		{ -1, 0 }
	};
	if (this->state == STATE_NO_PAD) {
		if (this->quads[1]->BeginBatch() >= 0) {
			int texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_GARAGE, 1, eGARAGEDATA_TEXTURE2, 3));
			if (g_texIndexPerStage[0] != texIndex) {
				g_texIndexPerStage[0] = texIndex;
				g_pMGameGLInterface->setTextureByIndex(0, texIndex);
			}
			MenuVertex v[4];
			v[0].x = v[2].x = 145.0f;
			v[0].y = v[1].y = 140.0f;
			v[1].x = v[3].x = 495.0f;
			v[2].y = v[3].y = 340.0f;
			v[0].u = v[2].u = 0.642578125f;
			v[0].v = v[1].v = 0.015625f;
			v[1].u = v[3].u = 0.9853515625f;
			v[2].v = v[3].v = 0.2119140625f;
			v[0].colour = v[1].colour = v[2].colour = v[3].colour = 0xFFFFFFFF;
			v[0].specular = v[1].specular = v[2].specular = v[3].specular = 0;
			this->quads[1]->SetDepth(z, -0.1f);
			this->quads[1]->WriteQuad(v, FALSE);
			this->quads[1]->EndBatch();
		}
		this->quads[1]->DrawQuads(1);
		UINT row = 0;
		for (int i = 0; noticeLines[i].language != -1; i++) {
			if (noticeLines[i].language == g_Language.Get()) {
				drawTextNow(160.0f, (float)row + 155.0f, z, 0xFF000000, 0.7f, 0.8f, noticeLines[i].text);
				row += 0x18;
			}
		}
	}
}

// Address: 0x00139430
// Status: matching
// Reads which pads are connected. Returns 1 when there are fewer than the last time; when none is left the
// page goes to STATE_NO_PAD.
int CVersusModeSelect::ReadPads() {
	int result = 0;
	DWORD * pad = this->pads;
	DWORD devices = XGetDevices(&XDEVICE_TYPE_GAMEPAD_TABLE);
	for (int i = 0; i < 4; i++) {
		pad[i] = devices & (1 << i);
	}
	this->padCount = 0;
	if (pad[0] != 0) {
		this->padCount = 1;
	}
	if (pad[1] != 0) {
		this->padCount++;
	}
	if (pad[2] != 0) {
		this->padCount++;
	}
	if (pad[3] != 0) {
		this->padCount++;
	}
	UINT count = this->padCount;
	if (count < g_lastPadCount) {
		if (count == 0) {
			this->state = STATE_NO_PAD;
			this->padWaitKind = 0;
		}
		result = 1;
	}
	g_lastPadCount = count;
	return result;
}

// Address: 0x001394F0
// Status: matching
// Advances the pulse (0..1, bounces at both ends) and derives the highlight colour bytes from it
// (the same as AdvancePulse of the Roboy menu).
void CVersusModeSelect::StepPulse() {
	this->pulse += this->pulseRate * (1.0f / 30.0f);
	if (this->pulseRate > 0.0f) {
		if (this->pulse >= 1.0f) {
			this->pulse = 1.0f;
			this->pulseRate = this->pulseRate * -1.0f;
		}
	} else if (this->pulse <= 0.0f) {
		this->pulse = 0.0f;
		this->pulseRate = this->pulseRate * -1.0f;
	}
	this->colour[1] = (BYTE)(rint(this->pulse * 110.0f) + 50.0f);
	this->colour[2] = (BYTE)(rint(this->pulse * -50.0f) + 50.0f);
	this->colour[3] = (BYTE)(rint(this->pulse * -50.0f) + 50.0f);
}

// Address: 0x001395F0
// Status: matching
// Hands the choices to the versus game in the globals eGLOBAL_VERSUSKIND to eGLOBAL_VERSUSSTARTS_PAD4.
// The mission is the row of g_vsModeGames, from 1. A pad that has not joined has the number -1; in
// practice the first of those has 0.
void CVersusModeSelect::SetGameGlobals() {
	// Address: 0x0022DAF8
	// Symbol: ?gameGlobals@?1??SetGameGlobals@CVersusModeSelect@@QAEXXZ@4PAKA
	// By the game picked
	static DWORD gameGlobals[6] = {
		eVERSUSGAME_CITYRUSH, eVERSUSGAME_BALLHOG, eVERSUSGAME_FLAG,
		eVERSUSGAME_GRAFFITIWARS, eVERSUSGAME_TAGGERSTAG, eVERSUSGAME_BALLHOG
	};
	// Address: 0x0022DAE0
	// Symbol: ?teamSets@?1??SetGameGlobals@CVersusModeSelect@@QAEXXZ@4PAKA
	// By the team setting + the kind * 4
	static DWORD teamSets[6] = {
		eVERSUSTEAMS_NONE, eVERSUSTEAMS_12AGAINST34, eVERSUSTEAMS_13AGAINST24, eVERSUSTEAMS_14AGAINST23,
		eVERSUSTEAMS_PRACTICE1, eVERSUSTEAMS_PRACTICE2
	};
	// Address: 0x0022DA70
	// Symbol: ?padFlagOffsets@?1??SetGameGlobals@CVersusModeSelect@@QAEXXZ@4PAKA
	// By the pad + the team set * 4
	static DWORD padFlagOffsets[28] = { 0, 1, 2, 3, 0, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSGAME, gameGlobals[this->game]);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSKIND, this->kind);
	int row = 0;
	DWORD count;
	if (this->kind == eVERSUSKIND_PRACTICE) {
		int number = 1;
		if (this->game == eVERSUSGAME_BALLHOG && this->teams == 1) {
			number = 2;
		}
		count = number + 1;
	} else {
		count = this->playerCount;
	}
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSCHARACTERS, count);
	while (g_vsModeGames[row].game != this->game || g_vsModeGames[row].kind != this->kind ||
		g_vsModeGames[row].stage != this->stage || g_vsModeGames[row].count != this->playerCount) {
		row++;
		if (row == 0x6F) {
			row = 0xD;
		}
	}
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSMISSION, row + 1);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSPLAYERS, this->playerCount);
	DWORD set = teamSets[this->teams + this->kind * 4];
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSTEAMS, set);
	int slots[4];
	DWORD next = 1;
	for (UINT i = 0; i < 4; i++) {
		if (this->players[i] == 0) {
			slots[i] = -1;
		} else {
			slots[i] = next;
			next++;
		}
	}
	if (this->kind == eVERSUSKIND_PRACTICE) {
		UINT wanted = 1;
		if (this->game == eVERSUSGAME_BALLHOG && this->teams == 1) {
			wanted = 2;
		}
		UINT given = 0;
		for (UINT i = 0; i < 4; i++) {
			if (given < wanted && slots[i] == -1) {
				slots[i] = 0;
				given++;
			}
		}
	}
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSNUMBER_PAD1, slots[0]);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSNUMBER_PAD2, slots[1]);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSNUMBER_PAD3, slots[2]);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSNUMBER_PAD4, slots[3]);
	for (int i = 0, base = 0; base < 0x24; i++) {
		for (int j = 0; j < 4; j++) {
			g_SaveData.WriteStateFlagUnpacked(eFLAGLIST_CHAPTER, j + i * 8, 0);
			g_SaveData.WriteStateFlagUnpacked(eFLAGLIST_CHAPTER, j + 4 + i * 8, 0);
		}
		if (slots[i] > 0) {
			g_SaveData.WriteStateFlagUnpacked(eFLAGLIST_CHAPTER, base, 1);
			g_SaveData.WriteStateFlagUnpacked(eFLAGLIST_CHAPTER, padFlagOffsets[i + set * 4] + 4 + i * 8, 1);
		}
		base += 9;
	}
	DWORD start[4];
	memset(start, 0, sizeof(start));
	if (this->kind == eVERSUSKIND_BATTLE) {
		switch (this->teams) {
		case eVERSUSTEAMS_NONE:
			for (UINT i = 0; i < 4; i++) {
				if (slots[i] != -1) {
					start[i] = 1;
				}
			}
			break;
		case eVERSUSTEAMS_12AGAINST34:
			if (slots[0] == -1) {
				start[1] = 1;
				start[2] = 1;
			} else {
				start[0] = 1;
				if (slots[2] == -1) {
					start[3] = 1;
				} else {
					start[2] = 1;
				}
			}
			break;
		case eVERSUSTEAMS_13AGAINST24:
			if (slots[0] == -1) {
				start[1] = 1;
				start[2] = 1;
			} else {
				start[0] = 1;
				if (slots[1] == -1) {
					start[3] = 1;
				} else {
					start[1] = 1;
				}
			}
			break;
		case eVERSUSTEAMS_14AGAINST23:
			if (slots[0] == -1) {
				start[1] = 1;
				start[3] = 1;
			} else {
				start[0] = 1;
				if (slots[1] == -1) {
					start[2] = 1;
				} else {
					start[1] = 1;
				}
			}
			break;
		default:
			g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD1, start[0]);
			g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD2, start[1]);
			g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD3, start[2]);
			g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD4, start[3]);
			return;
		}
	} else {
		for (UINT i = 0; i < 4; i++) {
			if (slots[i] == 1) {
				start[i] = 1;
			}
		}
	}
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD1, start[0]);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD2, start[1]);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD3, start[2]);
	g_lpActMan->SetGlobal(eGLOBAL_VERSUSSTARTS_PAD4, start[3]);
}

// Address: 0x00139B30
// Status: matching
// CVersusModeSelect::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0022CEE0
VsModeGame g_vsModeGames[0x6F] = {
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 2, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 3, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 4, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 2, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 3, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 4, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 2, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 3, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 4, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_CHUOSTREET, 2, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SEWAGEBOTTOM, 2, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_BATTLE, eVERSUSSTAGE_HIGHWAYZERO, 2, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_EXPOSTADIUM, 1, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SECONDSTADIUM, 1, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_REGULATORYDISTRICT, 1, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_CHUOSTREET, 1, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SEWAGEBOTTOM, 1, 0 },
	{ eVERSUSGAME_CITYRUSH, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_HIGHWAYZERO, 1, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 2, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 3, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 3, 1 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 4, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 4, 1 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 2, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 3, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 3, 1 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 4, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 4, 1 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 2, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 3, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 3, 1 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 4, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 4, 1 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_EXPOSTADIUM, 1, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_EXPOSTADIUM, 2, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SECONDSTADIUM, 1, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SECONDSTADIUM, 2, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_REGULATORYDISTRICT, 1, 0 },
	{ eVERSUSGAME_BALLHOG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_REGULATORYDISTRICT, 2, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 2, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 3, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 3, 1 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 4, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 4, 1 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 2, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 3, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 3, 1 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 4, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 4, 1 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 2, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 3, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 3, 1 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 4, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 4, 1 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SHOWAPARK, 1, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_RADENPARK, 1, 0 },
	{ eVERSUSGAME_FLAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_TSUZURAPARK, 1, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 2, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 3, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 3, 1 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 4, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 4, 1 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 2, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 3, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 3, 1 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 4, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 4, 1 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 2, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 3, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 3, 1 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 4, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 4, 1 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SHOWAPARK, 1, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_RADENPARK, 1, 0 },
	{ eVERSUSGAME_GRAFFITIWARS, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_TSUZURAPARK, 1, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 2, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 3, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 3, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 4, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_EXPOSTADIUM, 4, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 2, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 3, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 3, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 4, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SECONDSTADIUM, 4, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 2, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 3, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 3, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 4, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_REGULATORYDISTRICT, 4, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 2, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 3, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 3, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 4, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_SHOWAPARK, 4, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 2, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 3, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 3, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 4, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_RADENPARK, 4, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 2, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 3, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 3, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 4, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_BATTLE, eVERSUSSTAGE_TSUZURAPARK, 4, 1 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_EXPOSTADIUM, 1, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SECONDSTADIUM, 1, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_REGULATORYDISTRICT, 1, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_SHOWAPARK, 1, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_RADENPARK, 1, 0 },
	{ eVERSUSGAME_TAGGERSTAG, eVERSUSKIND_PRACTICE, eVERSUSSTAGE_TSUZURAPARK, 1, 0 }
};

// Address: 0x0025ED2C
UINT g_lastPadCount;

