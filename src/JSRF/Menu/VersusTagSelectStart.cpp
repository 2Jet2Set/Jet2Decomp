/* JSRF Decompilation: JSRF/Menu/VersusTagSelectStart.cpp
CVersusTagSelect: its constructor, the pads, the drawing of the page, and the request to connect a pad in each
language.
*/

#include "VersusTagSelectStart.hpp"
#include "../Files/Language.hpp"
#include "../Effect/LightStack.hpp"

// Address: 0x001346F0
// Status: matching
CVersusTagSelect::CVersusTagSelect(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_AFTERSORTED2);
	this->state = STATE_START;
	new CVersusTagCamera(this, eACTID_GRAFFITICAMERA, eACTFLAG_CAMERA);
	LightSettings part;
	g_lightStack.CopyDefaultPart(&part);
	part.fogEnable = 0;
	part.shadowColour2 = 0xFFFFFF;
	part.shadowColour1 = 0xFFFFFF;
	part.lightDirection1.x = 0.0f;
	part.lightDirection1.y = 0.0f;
	part.lightDirection1.z = 1.0f;
	part.lightColour = 0xFFFFFF;
	part.ambient = 0;
	g_lightStack.SetPart(&part);
	g_lightStack.ApplyPartLights(0);
	if (g_textureOps[0] != eTEXTUREOP_MODULATE) {
		g_textureOps[0] = eTEXTUREOP_MODULATE;
		g_pMGameGLInterface->setTextureOps(0, eTEXTUREOP_MODULATE);
	}
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	this->pulseAlpha = 100;
	this->pulseRed = 100;
	this->pulseGreen = 100;
	this->pulseBlue = 100;
	this->highlightAlpha = 100;
	this->mountedPort = 0;
	this->mountedSlot = 0;
	this->mountedDrive = 0;
	this->pulse = 0.0f;
	this->highlightFading = 0;
	this->pulseRate = 1.0f;
	for (int i = 0; i < 0x118; i++) {
		this->loaded[i] = 0;
	}
}

// Address: 0x00134880
// Status: matching
CVersusTagSelect::~CVersusTagSelect() {
}

// Address: 0x00134890
// Status: matching
// Looks for a player whose pad is missing: a player in the game (the global of the player, 0x1C0 to
// 0x1C3, is not zero) needs its bit of XGetDevices. Sets missingPad to the first player
// without one and returns 0, or returns 1.
int CVersusTagSelect::HasAllPads() {
	DWORD devices = XGetDevices(&XDEVICE_TYPE_GAMEPAD_TABLE);
	UINT present[4];
	if (g_lpActMan->GetGlobal(eGLOBAL_VERSUSSTARTS_PAD1) != 0) {
		present[0] = devices & XDEVICE_PORT0_MASK;
	} else {
		present[0] = 1;
	}
	if (g_lpActMan->GetGlobal(eGLOBAL_VERSUSSTARTS_PAD2) != 0) {
		present[1] = devices & XDEVICE_PORT1_MASK;
	} else {
		present[1] = 1;
	}
	if (g_lpActMan->GetGlobal(eGLOBAL_VERSUSSTARTS_PAD3) != 0) {
		present[2] = devices & XDEVICE_PORT2_MASK;
	} else {
		present[2] = 1;
	}
	if (g_lpActMan->GetGlobal(eGLOBAL_VERSUSSTARTS_PAD4) != 0) {
		present[3] = devices & XDEVICE_PORT3_MASK;
	} else {
		present[3] = 1;
	}
	UINT i = 0;
	do {
		if (present[i] == 0) {
			this->missingPad = i;
			return 0;
		}
		i++;
	} while (i < 4);
	return 1;
}

// Address: 0x00134970
// Status: matching
// Reads the pads again and clears the table of the tags in use; finds the first tag of the table
// that was read (loaded) and starts every player without a pick.
void CVersusTagSelect::ResetPicks() {
	this->devices = XGetDevices(&XDEVICE_TYPE_GAMEPAD_TABLE);
	for (int j = 0; j < 8; j++) {
		this->unused_0x6C[j] = 0;
	}
	for (int k = 0; k < 0x118; k++) {
		this->loaded[k] = 0;
	}
	this->hasLoadedTags = this->ReadHardDiskTags(8);
	int i = 0;
	while (i < 0x118 && !this->loaded[i]) {
		i++;
	}
	if (i == 0x118) {
		this->hasLoadedTags = 0;
	}
	for (int player = 0; player < 4; player++) {
		for (int j = 0; j < 5; j++) {
			this->tags[player].driveSlot[j] = -1;
			if (this->players[player].number < 0) {
				this->tags[player].selected[j] = -1;
			} else {
				this->tags[player].selected[j] = player;
			}
		}
	}
}

// Address: 0x00134AB0
// Status: matching
// Reads the numbers of the players (-1 for a player who is not in the game), puts every player in state 0 and
// runs its step once, then sets up the rest.
void CVersusTagSelect::StartSelection() {
	for (int i = 0; i < 4; i++) {
		DWORD number = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_VERSUSNUMBER_PAD1 + i));
		if (number >= 0xFF000000) {
			this->players[i].number = -1;
		} else if (number == 0) {
			this->players[i].number = -1;
		} else {
			this->players[i].number = number;
		}
	}
	for (int i = 0; i < 4; i++) {
		this->players[i].state = PLAYER_START;
		this->StepPlayer(i);
	}
	this->MakeQuads();
	this->MakeTagSurfaces();
	this->ResetPicks();
}

// Address: 0x00134B30
// Status: matching
// Draws, in pass 9 once the menu shows this page, the rows of the players in the game while they pick, or in
// STATE_NO_PAD the request to reconnect the first missing pad (there is no text for it in German and Spanish).
void CVersusTagSelect::DrawListDefault(unsigned phase) {
	CVersusMenu * menu = (CVersusMenu *)g_lpActMan->GetAction(eACTID_VERSUSMENU);
	if (menu->ShownPage() != eVERSUSPAGE_TAGS || phase != eDRAWPHASE_AFTERSORTED2) {
		return;
	}
	g_pMGameGLInterface->setClearColour(0);
	g_pMGameGLInterface->clear(-1);
	if (g_pMGameGLInterface->BeginScene() < 0) {
		return;
	}
	switch (this->state) {
	case STATE_PICK:
	case STATE_PICKED:
	case STATE_SAVE:
	case STATE_NO_PAD:
		for (int i = 0; i < 4; i++) {
			if (this->players[i].number >= 0) {
				this->DrawPlayerBar(i);
				this->DrawSizeMarks(i);
			}
		}
		this->DrawBackground();
		for (int i = 0; i < 4; i++) {
			if (this->players[i].number >= 0) {
				this->DrawTags(i);
				this->DrawPlayerRow(i);
			} else {
				this->DrawPlayerBar(i);
			}
		}
		break;
	}
	if (this->state == STATE_NO_PAD) {
		this->DrawMessageBox();
		switch (g_Language.Get()) {
		case eLANGUAGE_JA:
			switch (this->missingPad) {
			case 0:
				drawTextNow(170.0f, 170.0f, 1.0f, 0xFF000000, 0.7f, 0.8f, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202P\202\311\220\332\221\261\202\265$n\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B");
				break;
			case 1:
				drawTextNow(170.0f, 170.0f, 1.0f, 0xFF000000, 0.7f, 0.8f, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202Q\202\311\220\332\221\261\202\265$n\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B");
				break;
			case 2:
				drawTextNow(170.0f, 170.0f, 1.0f, 0xFF000000, 0.7f, 0.8f, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202R\202\311\220\332\221\261\202\265$n\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B");
				break;
			case 3:
				drawTextNow(170.0f, 170.0f, 1.0f, 0xFF000000, 0.7f, 0.8f, "\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202S\202\311\220\332\221\261\202\265$n\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B");
				break;
			}
			break;
		case eLANGUAGE_EN:
			switch (this->missingPad) {
			case 0:
				drawTextNow(170.0f, 194.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "to the controller port 1.");
				break;
			case 1:
				drawTextNow(170.0f, 194.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "to the controller port 2.");
				break;
			case 2:
				drawTextNow(170.0f, 194.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "to the controller port 3.");
				break;
			case 3:
				drawTextNow(170.0f, 194.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "to the controller port 4.");
				break;
			}
			if (this->missingPad >= 0 && this->missingPad <= 3) {
				drawTextNow(170.0f, 170.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Please reconnect the controller");
			}
			break;
		case eLANGUAGE_FR:
			if (this->missingPad >= 0 && this->missingPad <= 3) {
				drawTextNow(170.0f, 170.0f, 1.0f, 0xFF000000, 0.8f, 0.8f, "Pour continuer, rebrancher la manette et appuyer sur START.");
			}
			break;
		}
	}
	g_pMGameGLInterface->EndScene();
}

// Address: 0x00134D50
// Status: matching
// CVersusTagSelect::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0022C66C
char * g_reconnectTextJa[4] = {
	"\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202P\202\311\220\332\221\261\202\265\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B",
	"\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202Q\202\311\220\332\221\261\202\265\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B",
	"\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202R\202\311\220\332\221\261\202\265\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B",
	"\203R\203\223\203g\203\215\201[\203\211\202\360\203|\201[\203g\202S\202\311\220\332\221\261\202\265\222\274\202\265\202\304\202\255\202\276\202\263\202\242\201B"
};

// Address: 0x0022C67C
char * g_reconnectTextEn[4] = {
	"to the controller port 1.",
	"to the controller port 2.",
	"to the controller port 3.",
	"to the controller port 4."
};

// Address: 0x0022C68C
char * g_reconnectTextFr[4] = {
	"Pour continuer, rebrancher la manette et appuyer sur START.",
	"Pour continuer, rebrancher la manette et appuyer sur START.",
	"Pour continuer, rebrancher la manette et appuyer sur START.",
	"Pour continuer, rebrancher la manette et appuyer sur START."
};

// Address: 0x0022C69C
char * g_reconnectTextDe[4] = {
	"to the controller port 1.",
	"to the controller port 2.",
	"to the controller port 3.",
	"to the controller port 4."
};

// Address: 0x0022C6AC
char * g_reconnectTextEs[4] = {
	"to the controller port 1.",
	"to the controller port 2.",
	"to the controller port 3.",
	"to the controller port 4."
};

// Address: 0x0022C6BC
char * g_reconnectTextIt[4] = {
	"to the controller port 1.",
	"to the controller port 2.",
	"to the controller port 3.",
	"to the controller port 4."
};

// Address: 0x0022C6CC
char ** reconnectController[6] = {
	g_reconnectTextJa,
	g_reconnectTextEn,
	g_reconnectTextFr,
	g_reconnectTextDe,
	g_reconnectTextEs,
	g_reconnectTextIt
};
