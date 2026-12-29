/* JSRF Decompilation: JSRF/Hud/ResultGlyph.cpp
CResultCounters: its states and the drawing.
*/

#include "ComboScore.hpp"
#include "CTextRenderer.hpp"
#include "CResultCounters.hpp"
#include "../Mission/CRaceMarkers.hpp"
#include "../Stage/CSysTagManager.hpp"
#include "../Files/Language.hpp"
#include "../SharedTables.hpp"
UINT PlayerFlagCount(UINT playerIndex);
void FillTextGlyph(char * str, struct TextGlyph * out);
extern D3DRECT g_resultViewports[];
extern float g_resultDigitX[2];
extern float g_resultRowY[4];

// Address: 0x001101E0
// Status: matching
// Lets the rows start one after the other, five frames apart, and turns them until all have stopped.
void CResultCounters::Exec0Default() {
	switch (this->state) {
	case STATE_NEW:
		this->counter = 0;
		this->index = 0;
		this->rows[this->index].state++;
		this->state = STATE_ROWS_START;
	case STATE_ROWS_START:
		this->counter++;
		if (this->counter >= 5) {
			this->counter = 0;
			this->index++;
			if (this->index >= this->count-1) {
				this->rows[this->index].state++;
				// a defect without effect: only the last row, not each
				for (int i=0;i<this->count;i++) this->rows[this->index].state = 2;
				this->ResetRows();
				this->state = STATE_ROWS_TURN;
				return;
			} else {
				this->rows[this->index].state++;
				return;
			}
		}
		break;
	case STATE_ROWS_TURN: {
		int done = 0;
		for (int i=0;i<this->count;i++) {
			this->StepRow(i);
			if (this->rows[i].state == 3) done++;
		}
		if (done >= this->count) this->state = STATE_DONE;
		break;
	}
	case STATE_DONE: break;
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x00110330
// Status: matching
void CResultCounters::DrawListDefault(unsigned phase) {
	D3DRECT viewport = {0,0,640,480};
	TextGlyph glyph;
	char text[3];
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		if (g_texIndexPerStage[0] != this->texIndex) {
			g_texIndexPerStage[0] = this->texIndex;
			g_pMGameGLInterface->setTextureByIndex(0,this->texIndex);
		}
		if (g_texIndexPerStage[1] != -1) {
			g_texIndexPerStage[1] = -1;
			g_pMGameGLInterface->setTextureByIndex(1,-1);
		}
		if (this->state >= STATE_ROWS_TURN) {
			this->quad->SetDepth(1.4f,0.0f);
			for (int i=0;i<this->count;i++) {
				if (this->quad->BeginBatch() >= 0) {
					g_pMGameGLInterface->setViewport(&g_resultViewports[i]);
					for (int n=0;n<2;n++) {
						if (this->rows[i].next[n] == -1) {
							short code = (char)this->rows[i].shown[n] - 0x7DB1;
							text[2] = 0;
							text[0] = (char)((unsigned short)code >> 8);
							text[1] = (char)code;
							FillTextGlyph(text, &glyph);
							this->vertices[0].x = g_resultDigitX[n];
							this->vertices[0].y = g_resultRowY[i];
							this->vertices[1].x = glyph.width + this->vertices[0].x;
							this->vertices[1].y = this->vertices[0].y;
							this->vertices[2].x = this->vertices[0].x;
							this->vertices[2].y = glyph.height + this->vertices[0].y;
							this->vertices[3].x = glyph.width + this->vertices[0].x;
							this->vertices[3].y = glyph.height + this->vertices[0].y;
							this->vertices[0].u = glyph.u0;
							this->vertices[0].v = glyph.v0;
							this->vertices[1].u = glyph.u1;
							this->vertices[1].v = glyph.v0;
							this->vertices[2].u = glyph.u0;
							this->vertices[2].v = glyph.v1;
							this->vertices[3].u = glyph.u1;
							this->vertices[3].v = glyph.v1;
							this->quad->WriteQuad(this->vertices,FALSE);
						} else {
							short code = (char)this->rows[i].shown[n] - 0x7DB1;
							text[2] = 0;
							text[0] = (char)((unsigned short)code >> 8);
							text[1] = (char)code;
							FillTextGlyph(text, &glyph);
							this->vertices[0].x = g_resultDigitX[n];
							this->vertices[0].y = g_resultRowY[i] - this->rows[i].slide;
							this->vertices[1].x = glyph.width + this->vertices[0].x;
							this->vertices[1].y = this->vertices[0].y;
							this->vertices[2].x = this->vertices[0].x;
							this->vertices[2].y = glyph.height + this->vertices[0].y;
							this->vertices[3].x = glyph.width + this->vertices[0].x;
							this->vertices[3].y = glyph.height + this->vertices[0].y;
							this->vertices[0].u = glyph.u0;
							this->vertices[0].v = glyph.v0;
							this->vertices[1].u = glyph.u1;
							this->vertices[1].v = glyph.v0;
							this->vertices[2].u = glyph.u0;
							this->vertices[2].v = glyph.v1;
							this->vertices[3].u = glyph.u1;
							this->vertices[3].v = glyph.v1;
							this->quad->WriteQuad(this->vertices,FALSE);
							// a local for both reads: with next[n] in the test and below it compiles differently
							int next = this->rows[i].next[n];
							if (next <= 9) {
								text[2] = 0;
								short code = (char)next - 0x7DB1;
								text[0] = (char)((unsigned short)code >> 8);
								text[1] = (char)code;
								FillTextGlyph(text, &glyph);
								this->vertices[0].x = g_resultDigitX[n];
								this->vertices[0].y = (glyph.height + g_resultRowY[i]) - this->rows[i].slide;
							this->vertices[1].x = glyph.width + this->vertices[0].x;
							this->vertices[1].y = this->vertices[0].y;
							this->vertices[2].x = this->vertices[0].x;
							this->vertices[2].y = glyph.height + this->vertices[0].y;
							this->vertices[3].x = glyph.width + this->vertices[0].x;
							this->vertices[3].y = glyph.height + this->vertices[0].y;
							this->vertices[0].u = glyph.u0;
							this->vertices[0].v = glyph.v0;
							this->vertices[1].u = glyph.u1;
							this->vertices[1].v = glyph.v0;
							this->vertices[2].u = glyph.u0;
							this->vertices[2].v = glyph.v1;
							this->vertices[3].u = glyph.u1;
							this->vertices[3].v = glyph.v1;
							this->quad->WriteQuad(this->vertices,FALSE);
							}
						}
					}
					this->saved = this->quad->EndBatch();
					this->quad->DrawQuads(this->saved);
				}
			}
		}
		g_pMGameGLInterface->setViewport(&viewport);
		for (int i=0;i<this->count;i++) {
			if (this->rows[i].state >= 1) {
				drawText(170.0f,g_resultRowY[i],1.1f,0xFFFFFFFF,1.0f,1.0f,charNames[g_Language.Get()][this->rows[i].character]);
			}
		}
		break;
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x00221764
float g_unusedResultPlaces[10] = {
	0.0f, 190.0f, 204.7f, 219.4f, 233.7f, 248.4f,
	230.0f, 260.0f, 290.0f, 320.0f
};

// Address: 0x0018C810
// Status: matching
// Symbol: _$E1
// The viewports of the four rows
// Address: 0x002588A0
D3DRECT g_resultViewports[4] = {
	{ (LONG)g_resultDigitX[0], (LONG)g_resultRowY[0], (LONG)(g_resultDigitX[1] + 24.0f), (LONG)(g_resultRowY[0] + 26.0f) },
	{ (LONG)g_resultDigitX[0], (LONG)g_resultRowY[1], (LONG)(g_resultDigitX[1] + 24.0f), (LONG)(g_resultRowY[1] + 26.0f) },
	{ (LONG)g_resultDigitX[0], (LONG)g_resultRowY[2], (LONG)(g_resultDigitX[1] + 24.0f), (LONG)(g_resultRowY[2] + 26.0f) },
	{ (LONG)g_resultDigitX[0], (LONG)g_resultRowY[3], (LONG)(g_resultDigitX[1] + 24.0f), (LONG)(g_resultRowY[3] + 26.0f) },
};
