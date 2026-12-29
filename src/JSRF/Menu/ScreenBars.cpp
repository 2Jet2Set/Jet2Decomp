/* JSRF Decompilation: JSRF/Menu/ScreenBars.cpp
Object 0x000F74E0-0x000F7AED: the action CScreenBars (vtable 0x001CF338,
16 slots, 0x130 bytes; the exception handler 0x00189488 serves its
constructor and destructor), the bars that slide in from the top and the bottom
of the screen (a cut-scene border) and the functions that set it by its action
id 0x1164.
*/

#include "ScreenBars.hpp"

// Address: 0x000F7990
// Status: matching
CScreenBars::CScreenBars(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int target, float depth, UINT closeFlags) :
	CActBase(lpParent, ActID, ActFlag) {
	this->closeFlags = closeFlags;
	this->target = target;
	this->lastTarget = target;
	this->moveFrames = 1.0f;
	this->depth = depth;
	this->state = 0;
	this->unused_0x118 = 0;
	this->quads = NULL;
	this->alpha = 1.0f;
	if (g_drawFactory->CreateQuadBatch(2, 0, &this->quads) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quads = NULL;
	} else {
		for (int i = 0; i < 4; i++) {
			this->top[i].diffuse = 0xFF000000;
			this->top[i].specular = 0xFFFFFF;
			this->bottom[i].diffuse = 0xFF000000;
			this->bottom[i].specular = 0xFFFFFF;
		}
		this->SetBarVertices();
		if (this->quads->BeginBatch() >= 0) {
			this->quads->WriteQuad(&this->top[0], 0);
			this->quads->WriteQuad(&this->bottom[0], 0);
			this->quads->EndBatch();
		}
	}
}

// 0x000F7AD0 is the scalar deleting destructor (slot 0), a COMDAT that follows
// the object's code.

// Address: 0x000F74E0
// Status: matching
CScreenBars::~CScreenBars() {
	if (this->quads != NULL) {
		this->quads->Release();
		this->quads = NULL;
	}
}

// Address: 0x000F7540
// Status: matching
// The bars slide: the state 0 starts, the state 1 waits for a new place
// (target) and works out the step, the state 2 moves the four inner
// vertices until they arrive, the state 3 deletes the action.
void CScreenBars::Exec0Default() {
	switch (this->state) {
	case 0:
		this->state = 1;
		break;
	case 1:
		if (this->target != this->lastTarget) {
			this->state = 2;
			switch (this->target) {
			case 0:
				this->moveEnd = 0.0f;
				this->step = this->top[2].y / this->moveFrames;
				break;
			case 1:
				this->moveEnd = 100.0f;
				this->step = (this->top[2].y - 100.0f) / this->moveFrames;
				break;
			case 2:
				this->moveEnd = 240.0f;
				this->step = (this->top[2].y - 240.0f) / this->moveFrames;
				break;
			default:
				this->state = 1;
				this->lastTarget = this->target;
				break;
			}
		}
		break;
	case 2: {
		this->top[2].y = this->top[2].y - this->step;
		this->top[3].y = this->top[3].y - this->step;
		this->bottom[0].y = this->step + this->bottom[0].y;
		this->bottom[1].y = this->step + this->bottom[1].y;
		BOOL arrived = FALSE;
		if (this->step < 0.0f) {
			if (this->top[2].y >= this->moveEnd) {
				arrived = TRUE;
			}
		} else if (this->top[2].y <= this->moveEnd) {
			arrived = TRUE;
		}
		if (arrived) {
			this->top[2].y = this->moveEnd;
			this->top[3].y = this->moveEnd;
			this->bottom[0].y = 480.0f - this->moveEnd;
			this->bottom[1].y = 480.0f - this->moveEnd;
			this->state = (this->closeFlags & 0x80000000) ? 3 : 1;
			this->lastTarget = this->target;
		}
		DWORD alpha = (DWORD)rint(this->alpha * 255.0f) << 24;
		for (int i = 0; i < 4; i++) {
			this->top[i].diffuse = alpha;
			this->bottom[i].diffuse = alpha;
		}
		break;
	}
	case 3:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x000F7720
// Status: matching
void CScreenBars::DrawListDefault(unsigned phase) {
	switch (phase) {
	case 0:
	case 8:
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1, -1);
		}
		if (g_texIndexPerStage[0] != -1) {
			g_texIndexPerStage[0] = -1;
			g_pMGameGLInterface->setTextureByIndex(0, -1);
		}
		this->quads->SetDepth(this->depth, 0);
		if (this->quads->BeginBatch() >= 0) {
			this->quads->WriteQuad(&this->top[0], 0);
			this->quads->WriteQuad(&this->bottom[0], 0);
			this->quads->EndBatch();
			this->quads->DrawQuads(2);
		}
		break;
	case 7:
		this->m_fZ = this->depth;
		break;
	}
}

// Address: 0x000F77F0
// Status: matching
// Every case writes its four inner vertices in full: VC7 counts the uses of 640.0f before it merges the copies, so
// 640.0f takes edx and the place esi.
// Places the outer vertices and the inner ones for the place target
// (0: off the screen, 1: bars of 100 pixels, 2: the screen is covered; see Exec0Default).
void CScreenBars::SetBarVertices() {
	int place = this->target;
	this->top[0].x = 0.0f;
	this->top[0].y = 0.0f;
	this->top[1].x = 640.0f;
	this->top[1].y = 0.0f;
	this->bottom[2].x = 0.0f;
	this->bottom[2].y = 480.0f;
	this->bottom[3].x = 640.0f;
	this->bottom[3].y = 480.0f;
	switch (place) {
	case 2:
		this->top[2].x = 0.0f;
		this->top[2].y = 240.0f;
		this->top[3].x = 640.0f;
		this->top[3].y = 240.0f;
		this->bottom[0].x = 0.0f;
		this->bottom[0].y = 240.0f;
		this->bottom[1].x = 640.0f;
		this->bottom[1].y = 240.0f;
		return;
	case 1:
		this->top[2].x = 0.0f;
		this->top[2].y = 100.0f;
		this->top[3].x = 640.0f;
		this->top[3].y = 100.0f;
		this->bottom[0].x = 0.0f;
		this->bottom[0].y = 380.0f;
		this->bottom[1].x = 640.0f;
		this->bottom[1].y = 380.0f;
		return;
	case 0:
		this->top[2].x = 0.0f;
		this->top[2].y = 0.0f;
		this->top[3].x = 640.0f;
		this->top[3].y = 0.0f;
		this->bottom[0].x = 0.0f;
		this->bottom[0].y = 480.0f;
		this->bottom[1].x = 640.0f;
		this->bottom[1].y = 480.0f;
		return;
	default:
		return;
	}
}

#define BARS() ((CScreenBars *)g_lpActMan->GetAction(eACTID_SCREENBARS))

// Address: 0x000F78C0
// Status: matching
// Sets where the bars should go.
void __cdecl SetBarsTarget(int target) {
	CScreenBars * bars = BARS();
	if (bars != NULL) {
		bars->target = target;
	}
}

// Address: 0x000F78E0
// Status: matching
// Sets how many frames the move takes.
void __cdecl SetBarsFrames(float frames) {
	CScreenBars * bars = BARS();
	if (bars != NULL) {
		bars->moveFrames = frames;
	}
}

// Address: 0x000F7900
// Status: matching
// Sets the alpha.
void __cdecl SetBarsAlpha(float alpha) {
	CScreenBars * bars = BARS();
	if (bars != NULL) {
		bars->alpha = alpha;
	}
}

// Address: 0x000F7920
// Status: matching
// Slides the bars off the screen in frames and has the action deleted
// behind them. The original looks the action up again for each of the three
// stores.
void __cdecl CloseBars(float frames) {
	if (BARS() != NULL) {
		CScreenBars * bars = BARS();
		if (bars != NULL) {
			bars->target = 0;
		}
		bars = BARS();
		if (bars != NULL) {
			bars->moveFrames = frames;
		}
		bars = BARS();
		if (bars != NULL) {
			bars->closeFlags |= 0x80000000;
		}
	}
}

// Address: 0x000F7AD0
// Status: matching
// CScreenBars::`scalar_deleting_destructor', generated with the vtable.
