/* JSRF Decompilation: JSRF/Menu/CTitleScreen.cpp
CTitleScreen, the title screen. CTitleScreenHost, which makes it, is in CTitleScreenHost.cpp.
*/

#include "CTitleScreen.hpp"
#include "../Files/LoadedFiles.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"
#include "../Event/ActSequence.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Mission/CProgress.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Files/CXboxSaveManager.hpp"
#include "../Files/Files.hpp"
#include "../Input/PadHost.hpp"
#include "../Sound/TrtSoundXbox.hpp"
#include "../../MUSASHI/CMGameGL.hpp"
#include "../Core/CBatchBuffer.hpp"
#include "../Mission/CProgressObject.hpp"

// The exec and the draw methods by state
static void (CTitleScreen::*g_titleStateExecs[])() = {
	&CTitleScreen::WaitOneSecond,
	&CTitleScreen::PlayAnimationForward,
	&CTitleScreen::WaitForPress,
	&CTitleScreen::PulsePressStart,
	&CTitleScreen::RunTitleMenu,
	&CTitleScreen::PlayAnimationBackward,
	&CTitleScreen::PulseUntilPress,
	&CTitleScreen::DeleteDemoWhenReady,
	&CTitleScreen::nop,
	NULL
};

static void (CTitleScreen::*g_titleStateDraws[])() = {
	&CTitleScreen::nop,
	&CTitleScreen::DrawAnimationFrame,
	&CTitleScreen::DrawAnimationFrame,
	&CTitleScreen::DrawPressStartScreen,
	&CTitleScreen::DrawMenuScreen,
	&CTitleScreen::DrawAnimationFrame,
	&CTitleScreen::DrawLogoParts,
	&CTitleScreen::DrawAnimationAtStart,
	&CTitleScreen::nop,
	NULL,
	&CTitleScreen::DrawPressStart,
	&CTitleScreen::DrawMenuItems
};

// The two ends of the line handed to LookAt, then a value for the graphics
// interface (-5.0) and twelve bytes that no code in this object reads
static D3DVECTOR g_titleEye = { 32.0f, -24.0f, -3900.0f };
static D3DVECTOR g_titleTarget = { 32.0f, -24.0f, 0.0f };
static float g_titleDepthBias[4] = { -5.0f, 0.0f, 0.0f, -50.0f };

// Address: 0x0007D5D0
// Status: matching
CTitleScreen::CTitleScreen(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->state = STATE_WAIT_ONE_SECOND;
	this->frameCount = 0;
	this->stateFrames = 0;
	this->pressSeen = 0;
	this->menuCursor = 0;
	this->unused_0x58 = 0;
	this->animFrame = 0;
	this->lastDirection = DIRECTION_NONE;
	this->directionFrames = 0;
	this->menuFrames = 0;
	this->chosen = 0;
	this->padConnected = 0;
	this->saveExists = g_XboxSaveManager.SaveDataExists(NULL);
	TitleFile * file = (TitleFile *)FileGet(eFILETYPE_TITLE, 0, eTITLEDATA_FILE, 0);
	this->models = file->models;
	this->motions = file->motions;
	g_lpProgress->Hide();
}

// Address: 0x0007D680
// Status: matching
CTitleScreen::~CTitleScreen() {
	if (this->chosen == 0) {
		FadeOutMusic(0);
	}
}

// Address: 0x0007D6E0
// Status: matching
void CTitleScreen::Exec0Default() {
	(this->*g_titleStateExecs[this->state])();
	this->frameCount++;
}

// Address: 0x0007DA30
// Status: matching
void CTitleScreen::DrawListDefault(unsigned) {
	BOOL fog = g_fogEnable;
	if (g_fogEnable) {
		g_fogEnable = FALSE;
		g_pMGameGLInterface->setFogEnable(FALSE);
	}
	this->SetView();
	(this->*g_titleStateDraws[this->state])();
	g_pMGameGLInterface->SetDepthBias(0);
	if (g_fogEnable != fog) {
		g_fogEnable = fog;
		g_pMGameGLInterface->setFogEnable(fog);
	}
}

// Address: 0x0007D700
// Status: matching
void CTitleScreen::WaitOneSecond() {
	if (this->stateFrames++ >= 60) {
		this->state = STATE_PLAY_FORWARD;
		this->stateFrames = 0;
		this->animFrame = 0;
		this->fadeStep = 1.0f / 60.0f;
		this->models[2]->alphaOverride = 0;
	}
}

// Address: 0x0007D730
// Status: matching
void CTitleScreen::PlayAnimationForward() {
	float frame = this->animFrame + 1.0f;
	this->animFrame = frame;
	if (!(g_inputs[0].pressedButtonMask & (ePAD_A | ePAD_START)) && !(g_inputs[1].pressedButtonMask & (ePAD_A | ePAD_START)) &&
		!(g_inputs[2].pressedButtonMask & (ePAD_A | ePAD_START)) && !(g_inputs[3].pressedButtonMask & (ePAD_A | ePAD_START))) {
		float last = (float)(*this->motions)->frames - 1.0f;
		if (last <= frame) {
			this->state = STATE_WAIT_FOR_PRESS;
			this->stateFrames = 0;
			this->animFrame = (float)(*this->motions)->frames - 1.0f;
		}
	} else {
		this->state = STATE_PULSE_PRESS_START;
		this->stateFrames = 0;
		this->animFrame = (float)(*this->motions)->frames - 1.0f;
	}
}

// Address: 0x0007D7F0
// Status: matching
void CTitleScreen::WaitForPress() {
	if (!(g_inputs[0].pressedButtonMask & ePAD_START) && !(g_inputs[1].pressedButtonMask & ePAD_START) &&
		!(g_inputs[2].pressedButtonMask & ePAD_START) && !(g_inputs[3].pressedButtonMask & ePAD_START)) {
		if (this->stateFrames++ >= 180) {
			this->stateFrames = 0;
			this->state = STATE_PULSE_PRESS_START;
			this->pressSeen = 0;
		}
	} else {
		this->stateFrames = 0;
		this->state = STATE_PULSE_PRESS_START;
		this->pressSeen = 1;
	}
}

// Address: 0x0007DAE0
// Status: matching
void CTitleScreen::PulsePressStart() {
	if (!(g_inputs[0].pressedButtonMask & ePAD_START) && !(g_inputs[1].pressedButtonMask & ePAD_START) &&
		!(g_inputs[2].pressedButtonMask & ePAD_START) && !(g_inputs[3].pressedButtonMask & ePAD_START)) {
		if (this->stateFrames++ >= 420) {
			this->state = STATE_PLAY_BACKWARD;
			this->UpdateControllerConnections();
			this->stateFrames = 0;
			this->pressSeen = 1;
			this->animFrame = (float)(*this->motions)->frames - 1.0f;
		}
	} else {
		this->state = STATE_MENU;
		this->stateFrames = 0;
		this->pressSeen = 1;
		playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
	}
	this->models[2]->alphaOverride = this->fadeStep + this->models[2]->alphaOverride;
	if (this->models[2]->alphaOverride > 1.0f) {
		this->models[2]->alphaOverride = 1.0f;
		this->fadeStep = -1.0f / 60.0f;
	}
	if (this->models[2]->alphaOverride < 0.0f) {
		this->models[2]->alphaOverride = 0;
		this->fadeStep = 1.0f / 60.0f;
	}
}

// Address: 0x0007DBD0
// Status: matching
// Up wins over down. With neither, A or start chooses the item, and after 600 idle frames the animation runs
// backward.
void CTitleScreen::RunTitleMenu() {
	this->menuFrames++;
	BOOL up = FALSE;
	BOOL down = FALSE;
	if ((g_inputs[0].heldButtonMask & ePAD_UP) || (g_inputs[1].heldButtonMask & ePAD_UP) ||
		(g_inputs[2].heldButtonMask & ePAD_UP) || (g_inputs[3].heldButtonMask & ePAD_UP)) {
		up = TRUE;
	} else {
		for (UINT i = 0; i < 4; i++) {
			if (g_inputs[i].lStickY <= -0.5f) {
				up = TRUE;
				break;
			}
		}
	}
	if (!up) {
		if ((g_inputs[0].heldButtonMask & ePAD_DOWN) || (g_inputs[1].heldButtonMask & ePAD_DOWN) ||
			(g_inputs[2].heldButtonMask & ePAD_DOWN) || (g_inputs[3].heldButtonMask & ePAD_DOWN)) {
			down = TRUE;
		} else {
			for (UINT i = 0; i < 4; i++) {
				if (g_inputs[i].lStickY >= 0.5f) {
					down = TRUE;
					break;
				}
			}
		}
	}
	if (!up && !down) {
		if ((g_inputs[0].pressedButtonMask & (ePAD_A | ePAD_START)) || (g_inputs[1].pressedButtonMask & (ePAD_A | ePAD_START)) ||
			(g_inputs[2].pressedButtonMask & (ePAD_A | ePAD_START)) || (g_inputs[3].pressedButtonMask & (ePAD_A | ePAD_START))) {
			for (UINT i = 0; i < 4; i++) {
				if (g_inputs[i].pressedButtonMask & (ePAD_A | ePAD_START)) {
					g_activeController = i;
					break;
				}
			}
			this->state = STATE_DELETE_DEMO;
			g_lpActMan->SetGlobal(eGLOBAL_NEXTSEQUENCEMETHOD, eSEQUENCE_PrepareHandleTitleMenuSelection);
			g_lpActMan->SetGlobal(eGLOBAL_TITLEMENUSELECTION, this->menuCursor);
			this->lastDirection = DIRECTION_NONE;
			SetFadeEndColour(0xFF000000, 1.0f / 60.0f);
			playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
			this->chosen = 1;
			setMusic(eSONG_G_PARK, 0);
		} else {
			if (this->stateFrames++ >= 600) {
				this->state = STATE_PLAY_BACKWARD;
				this->UpdateControllerConnections();
				this->stateFrames = 0;
				this->animFrame = (float)(*this->motions)->frames - 1.0f;
			}
			this->lastDirection = DIRECTION_NONE;
		}
		return;
	}
	if (down) {
		if (this->lastDirection != DIRECTION_DOWN || ++this->directionFrames > 10) {
			this->menuCursor++;
			if (this->menuCursor >= 3) {
				this->menuCursor = 0;
			}
			if (this->saveExists == 0 && this->menuCursor == 1) {
				this->menuCursor = 2;
			}
			this->stateFrames = 0;
			this->lastDirection = DIRECTION_DOWN;
			this->directionFrames = 0;
			playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
		}
	} else {
		if (this->lastDirection != DIRECTION_UP || ++this->directionFrames > 10) {
			this->menuCursor--;
			if (this->menuCursor < 0) {
				this->menuCursor = 2;
			}
			if (this->saveExists == 0 && this->menuCursor == 1) {
				this->menuCursor = 0;
			}
			this->stateFrames = 0;
			this->lastDirection = DIRECTION_UP;
			this->directionFrames = 0;
			playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
		}
	}
}

// Address: 0x0007DE20
// Status: matching
void CTitleScreen::PlayAnimationBackward() {
	this->animFrame -= 1.0f;
	if (!(g_inputs[0].pressedButtonMask & ePAD_ANYBUTTON) && !(g_inputs[1].pressedButtonMask & ePAD_ANYBUTTON) &&
		!(g_inputs[2].pressedButtonMask & ePAD_ANYBUTTON) && !(g_inputs[3].pressedButtonMask & ePAD_ANYBUTTON) &&
		!this->UpdateControllerConnections()) {
		if (this->animFrame <= 0.0f) {
			this->state = STATE_PULSE_UNTIL_PRESS;
			this->stateFrames = 0;
			this->animFrame = 0;
			this->models[1]->alphaOverride = 0;
			this->fadeStep = 1.0f / 60.0f;
		}
	} else {
		this->state = STATE_PULSE_PRESS_START;
		this->stateFrames = 0;
		this->animFrame = (float)(*this->motions)->frames - 1.0f;
		this->models[2]->alphaOverride = 0;
	}
}

// Address: 0x0007DED0
// Status: matching
void CTitleScreen::PulseUntilPress() {
	if ((g_inputs[0].pressedButtonMask & ePAD_ANYBUTTON) || (g_inputs[1].pressedButtonMask & ePAD_ANYBUTTON) ||
		(g_inputs[2].pressedButtonMask & ePAD_ANYBUTTON) || (g_inputs[3].pressedButtonMask & ePAD_ANYBUTTON) ||
		this->UpdateControllerConnections()) {
		this->state = STATE_PULSE_PRESS_START;
		this->models[2]->alphaOverride = 0;
		this->stateFrames = 0;
		this->animFrame = (float)(*this->motions)->frames - 1.0f;
	}
	this->models[1]->alphaOverride = this->fadeStep + this->models[1]->alphaOverride;
	if (this->models[1]->alphaOverride > 1.0f) {
		this->models[1]->alphaOverride = 1.0f;
		this->fadeStep = -1.0f / 60.0f;
	}
	if (this->models[1]->alphaOverride < 0.0f) {
		this->models[1]->alphaOverride = 0;
		this->fadeStep = 1.0f / 60.0f;
	}
}

// Address: 0x0007D850
// Status: matching
void CTitleScreen::DeleteDemoWhenReady() {
	if (IsFadeOver()) {
		CActBase * demo = g_lpActMan->GetAction(eACTID_PLAYDEMO);
		if (demo != NULL) {
			demo->SetDelete(demo);
			demo->SetDeleteChild(demo->m_lpChild);
		}
		this->state = STATE_DONE;
	}
}

// Address: 0x0007D890
// Status: matching
inline void CTitleScreen::DrawAnimationFrame() {
	this->models[3]->Draw(*this->motions, this->animFrame);
}

// Address: 0x0007DFA0
// Status: matching
void CTitleScreen::DrawPressStartScreen() {
	this->DrawAnimationFrame();
	this->DrawPressStart();
}

// Address: 0x0007DFD0
// Status: matching
void CTitleScreen::DrawMenuScreen() {
	this->models[3]->Draw(*this->motions, (float)(*this->motions)->frames - 1.0f);
	this->DrawMenuItems();
}

// Address: 0x0007D8B0
// Status: matching
void CTitleScreen::DrawLogoParts() {
	this->models[0]->Draw(NULL, 0);
	this->models[1]->Draw(NULL, 0);
}

// Address: 0x0007D8E0
// Status: matching
void CTitleScreen::DrawAnimationAtStart() {
	this->models[3]->Draw(NULL, 0);
}

// Address: 0x0007D8F0
// Status: matching
inline void CTitleScreen::DrawPressStart() {
	this->models[2]->Draw(NULL, 0);
}

// Address: 0x0007D900
// Status: matching
void CTitleScreen::DrawMenuItems() {
	for (int i = 0; i < 3; i++) {
		if (i != this->menuCursor) {
			this->models[4 + i]->SetPartColour(0xFF646464);
		} else {
			this->models[4 + i]->SetPartColour(0xFFFFA000);
		}
	}
	this->models[4]->Draw(NULL, 0);
	this->models[5]->Draw(NULL, 0);
	this->models[6]->Draw(NULL, 0);
}

// Address: 0x0007D970
// Status: matching
BOOL CTitleScreen::UpdateControllerConnections() {
	BOOL changed = FALSE;
	for (int i = 0; i < 4; i++) {
		UINT bit = 1 << i;
		if (g_inputs[i].connected) {
			if (!(this->padConnected & bit)) {
				changed = TRUE;
			}
			this->padConnected |= bit;
		} else {
			this->padConnected &= ~bit;
		}
	}
	return changed;
}

// The view of the title screen.
inline void CTitleScreen::SetView() {
	g_pMGameGLInterface->SetDepthBias(g_titleDepthBias[0]);
	g_pMGameGLInterface->SetProjection(0xB6, 1.0f, 4000.0f);
	LookAt((float *)&g_titleEye, (float *)&g_titleTarget, 0);
}

// Address: 0x0007DA10
// Status: matching
// CTitleScreen::`scalar_deleting_destructor', generated with the vtable.

void CTitleScreen::nop() {
}
