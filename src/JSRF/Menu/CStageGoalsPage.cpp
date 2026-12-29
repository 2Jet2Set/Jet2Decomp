/* JSRF Decompilation: JSRF/Menu/CStageGoalsPage.cpp
Object 0x00114FD0-0x0011576D: the action CStageGoalsPage (vtable 0x001D2B68, 16 slots), the page of
the pause menu with the goals of a stage.
*/

#include <string.h>
#include "CStageGoalsPage.hpp"
#include "../Files/Files.hpp"
#include "../Files/Language.hpp"

// Address: 0x00115510
// Status: matching
// Looks up the pause screen (the page deletes itself without it), takes the index of the stage and
// the flags, loads the sprites of the page (two of them with the flag bit set) and makes the
// CCaption of the page.
CStageGoalsPage::CStageGoalsPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int stage, DWORD flags) :
	CDrawBase(lpParent, ActID, ActFlag) {
	CActBase * owner = g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (owner == NULL) {
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		return;
	}
	this->stage = stage;
	this->flags = flags;
	this->position.x = g_spriteOrigins[1][0].x;
	this->position.y = g_spriteOrigins[1][0].y;
	this->position.z = g_spriteOrigins[1][0].z;
	this->unused_0xF8 = 0;
	this->unused_0xFC = 0;
	this->noiseBottom = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 4);
	this->graffitiBand = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x9F);
	this->linesBand = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0xA0);
	this->title = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0xA1);
	for (int i = 0; i < 5; i++) {
		this->lines[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0xA2 + i);
	}
	this->arrows = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x9E);
	if (this->arrows != NULL) {
		this->arrows->flags &= ~1;
		this->arrows->flags |= 1;
	}
	this->clearedStamp = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0xFF);
	if (this->clearedStamp != NULL) {
		this->clearedStamp->flags &= ~1;
		this->clearedStamp->flags |= 1;
	}
	this->corners = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x6B);
	this->anim = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, 2, 0x12);
	this->frame = 0.0f;
	this->background = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, 1, 0x80);
	this->unused_0xD4 = 0;
	this->unused_0xD8 = 1.0f;
	this->unused_0xDC = 0.5f;
	new CCaption(this, eACTID_NOTINDEXED, (eACTFLAG)0x100, this->stage + 0xF, NULL, 0x80000000, -1);
}

// 0x00115750 is the scalar deleting destructor (slot 0), generated with the destructor.

// Address: 0x00114FD0
// Status: matching
CStageGoalsPage::~CStageGoalsPage() {
}

// Address: 0x00114FE0
// Status: matching
// Steps the animation frame and wraps it before the last frame.
void CStageGoalsPage::Exec0CoveredPause() {
	this->frame += 1.0f;
	if (this->frame >= (float)this->anim->frames - 1.0f) {
		this->frame = 0.0f;
	}
}

// 0x00115750 is the scalar deleting destructor (slot 0), generated with the destructor.

// Address: 0x00115030
// Status: matching
// The grey test of a line is a flag set in a switch on the line number: each case's
// `if (flags & mask)` becomes a test of the flags in memory with one shared je (a mask
// variable or a bool expression tests once). The y of the text is a float local, which
// puts its fadd after the constant pushes.
// Draws the page (phases 0 and 8): its sprites, the main goal of the stage and, when the top bit of
// the flags is clear, its five other goals. Each goal is drawn on a sprite; when its text is
// empty, or the flags grey it, the sprite is tinted. Phase 7 sets the draw order key.
void CStageGoalsPage::DrawListCoveredPause(unsigned phase) {
	g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	switch (phase) {
	case 0:
	case 8: {
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		LightSettings light = *g_lightStack.currentPart;
		light.lightDirection1.x = 0.0f;
		light.lightDirection1.y = 0.0f;
		light.lightDirection1.z = 1.0f;
		light.fogEnable = FALSE;
		light.lightColour = 0xFFFFFF;
		light.ambient = 0;
		g_lightStack.PushPart();
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		if (this->background != NULL) this->background->Draw(NULL, 0.0f);
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		if (this->corners != NULL) this->corners->Draw(this->anim, this->frame);
		if (this->noiseBottom != NULL) this->noiseBottom->Draw(NULL, 0.0f);
		if (this->graffitiBand != NULL) this->graffitiBand->Draw(NULL, 0.0f);
		if (this->arrows != NULL) this->arrows->Draw(NULL, 0.0f);
		if (this->title != NULL) {
			unsigned length = strlen((*g_stageGoals[g_Language.Get()])[this->stage * 6]);
			if (length != 0) {
				if (this->flags & 0x2000000) {
					this->title->SetPartColour(0xFF646464);
					this->title->Draw(NULL, 0.0f);
					this->title->SetPartColour(-1);
					if (this->clearedStamp != NULL) {
						PushMatrix();
						TranslateCoord(&g_pausePositions[g_Language.Get()][5].x);
						this->clearedStamp->Draw(NULL, 0.0f);
						PopMatrix();
					}
				} else {
					this->title->Draw(NULL, 0.0f);
				}
				drawText(90.0f, 170.0f, 1.265f, 0xFF005064, 0.8f, 0.8f, (*g_stageGoals[g_Language.Get()])[this->stage * 6]);
			} else {
				this->title->SetPartColour(0xFF646464);
				this->title->Draw(NULL, 0.0f);
				this->title->SetPartColour(-1);
			}
		}
		if (this->flags & 0x80000000) {
			if (this->linesBand != NULL) this->linesBand->Draw(NULL, 0.0f);
			for (int i = 0; i < 5; i++) {
				if (this->lines[i] != NULL) {
					unsigned length = strlen((*g_stageGoals[g_Language.Get()])[i + this->stage * 6 + 1]);
					if (length != 0) {
						BOOL grey = FALSE;
						switch (i) {
						case 0: if (this->flags & 0x40000000) grey = TRUE; break;
						case 1: if (this->flags & 0x20000000) grey = TRUE; break;
						case 2: if (this->flags & 0x10000000) grey = TRUE; break;
						case 3: if (this->flags & 0x8000000) grey = TRUE; break;
						case 4: if (this->flags & 0x4000000) grey = TRUE; break;
						}
						if (grey) {
							this->lines[i]->SetPartColour(0xFF646464);
							this->lines[i]->Draw(NULL, 0.0f);
							this->lines[i]->SetPartColour(-1);
							if (this->clearedStamp != NULL) {
								PushMatrix();
								TranslateCoord(&g_pausePositions[g_Language.Get()][i].x);
								this->clearedStamp->Draw(NULL, 0.0f);
								PopMatrix();
							}
						} else {
							this->lines[i]->Draw(NULL, 0.0f);
						}
						float y = (float)i * 29.0f;
						drawText(90.0f, y + 260.0f, 1.265f, 0xFF005064, 0.8f, 0.8f, (*g_stageGoals[g_Language.Get()])[i + this->stage * 6 + 1]);
					} else {
						this->lines[i]->SetPartColour(0xFF646464);
						this->lines[i]->Draw(NULL, 0.0f);
						this->lines[i]->SetPartColour(-1);
					}
				}
			}
		}
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		float width = TextStringWidth(0.7f, g_backLineTexts[g_Language.Get()]);
		drawText(576.0f - width, 410.0f, 1.1f, 0xFFFFFFFF, 0.7f, 0.7f, g_backLineTexts[g_Language.Get()]);
		break;
	}
	case 7:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x00115750
// Status: matching
// CStageGoalsPage::`scalar_deleting_destructor', generated with the vtable.
