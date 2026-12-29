/* JSRF Decompilation: JSRF/Hud/CResultCounters.cpp
CResultCounters: its constructor and destructor and the turning of the digits. The rest is in ResultGlyph.cpp.
*/
#include "ComboScore.hpp"
#include "CResultCounters.hpp"
#include "../Mission/CRaceMarkers.hpp"
#include "../Stage/CSysTagManager.hpp"
#include "CTextRenderer.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
UINT PlayerFlagCount(UINT playerIndex);
void FillTextGlyph(char * str, struct TextGlyph * out);
extern D3DRECT g_resultViewports[];
extern float g_resultDigitX[2];
extern float g_resultRowY[4];

// Address: 0x0010FD30
// Status: matching
CResultCounters::CResultCounters(CActBase * parent, eACTID id, eACTFLAG flags, UINT kind, UINT layout) : CActBase(parent,id,flags) {
	this->kind = kind;
	this->layout = layout;
	for (int i=0;i<4;i++) {
		this->rows[i].character = -1;
		this->rows[i].state = 0;
		this->rows[i].value = 0;
	}
	this->state = STATE_NEW;
	this->counter = 0;
	this->count = 0;
	for (int i=0;i<4;i++) {
		CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(i+eACTID_PLAYERINPUT_MIN));
		if (state != NULL) {
			CPlayer * player = (CPlayer *)g_lpActMan->GetAction(state->childActID);
			if (player != NULL) {
				this->rows[this->count].character = player->charID;
				switch (this->kind) {
				case 1: this->rows[this->count].value = g_lpTagManager.countTagsByPlayer(i,FALSE); break;
				case 0: this->rows[this->count].value = PlayerFlagCount(i); break;
				}
				this->count++;
			}
		}
	}
	this->quad = NULL;
	if (g_drawFactory->CreateQuadBatch(0x10,0,&this->quad) < 0) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		this->quad = NULL;
	} else {
		this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_FONT,3,0,0));
		for (int i=0;i<4;i++) {
			this->vertices[i].colour = 0xFFFFFFFF;
			this->vertices[i].specular = 0xFFFFFF;
		}
	}
}

// Address: 0x0010FEC0
// Status: matching
CResultCounters::~CResultCounters() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x0010FF20
// Status: matching
void CResultCounters::ResetRows() {
	for (int i=0;i<this->count;i++) {
		this->rows[i].digit = 1;
		this->rows[i].cycles = 0;
		this->rows[i].current = 0;
		this->rows[i].digitCount = 0;
		WriteDigits(this->rows[i].value,2,this->rows[i].digits,0);
		for (int n=1;n>=0;n--) {
			if (this->rows[i].digits[n] == -1) break;
			this->rows[i].digitCount++;
		}
		WriteDigits(0,2,this->rows[i].shown,0);
		WriteDigits(1,2,this->rows[i].next,1);
		// a defect without effect: the digits are copied onto themselves
		for (int n=0;n<2;n++) {
			this->rows[i].shown[n] = this->rows[i].shown[n];
			this->rows[i].next[n] = this->rows[i].next[n];
		}
		this->rows[i].counter = 0;
	}
}

// Address: 0x0010FFD0
// Status: matching
// Turns the digit of a row by a step of five frames; after a full turn it stops on its place, from the right.
void CResultCounters::StepRow(int row) {
	if (this->rows[row].character != -1 && this->rows[row].state != 3) {
		this->rows[row].counter++;
		this->rows[row].slide = ((float)this->rows[row].counter * 0.2f) * g_fontSheets[0].cellHeight;
		if (this->rows[row].counter >= 5) {
			this->rows[row].slide = 0.0f;
			this->rows[row].counter = 0;
			this->rows[row].current++;
			if (this->rows[row].current > 9) {
				this->rows[row].current = 0;
				this->rows[row].cycles++;
			}
			WriteDigits(this->rows[row].current,2,this->rows[row].shown,this->rows[row].current);
			int digit = (this->rows[row].current + 1) % 10;
			WriteDigits(digit,2,this->rows[row].next,digit);
			// once both digits stand, digit is -1 and this reads slide, which is 0: the row ends at the turn's 0
			if (this->rows[row].cycles > 0 && this->rows[row].current == this->rows[row].digits[this->rows[row].digit]) {
				if (this->rows[row].digit < 0) {
					this->rows[row].digit = 0;
					this->rows[row].state = 3;
				}
				this->rows[row].cycles = 0;
				this->rows[row].digit--;
			}
			for (int n=1;n>=this->rows[row].digit+1;n--) {
				this->rows[row].shown[n] = this->rows[row].digits[n];
				this->rows[row].next[n] = this->rows[row].digits[n];
			}
			for (int n=0;n<2;n++) {
				if (this->rows[row].next[n] == this->rows[row].shown[n]) {
					this->rows[row].next[n] = -1;
				}
			}
		}
	}
}

// Address: 0x00110150
// Status: matching
void CResultCounters::FinishRows() {
	if (this->state < STATE_DONE) {
		for (int i=0;i<this->count;i++) {
			WriteDigits(this->rows[i].value,2,this->rows[i].shown,0);
			for (int n=0;n<2;n++) this->rows[i].next[n] = -1;
			this->rows[i].state = 3;
		}
		this->state = STATE_DONE;
	}
}

// Address: 0x001101B0
// Status: matching
int CResultCounters::IsFinished() {
	return this->state == STATE_DONE;
}

// Address: 0x001101C0
// Status: matching
// Symbol: ??_GCResultCounters@@UAEPAXI@Z


// Address: 0x0022174C
float g_resultDigitX[2] = {400.0f,426.0f};

// Address: 0x00221754
float g_resultRowY[4] = {200.0f,240.0f,280.0f,320.0f};
