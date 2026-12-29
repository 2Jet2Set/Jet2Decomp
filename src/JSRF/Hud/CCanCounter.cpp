/* JSRF Decompilation: JSRF/Hud/CCanCounter.cpp
CCanCounter, the counter of the spray cans in a player's window.
*/

#include "CCanCounter.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
#include "../Effect/LightStack.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x0010D820
// Status: matching
// Makes the counter of the cans of the owner ownerId. The result of the quad object is not tested.
CCanCounter::CCanCounter(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->state = STATE_NEW;
	this->quad = NULL;
	this->sprite = NULL;
	this->texIndex = -1;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(ownerId);
	this->startCans = this->shown = this->value = owner->GetPlayerWord(ePLAYERWORD_CANS);
	this->down = 0;
	this->up = 0;
	WriteDigits(this->value, 2, this->digits, 0);
	this->limit = owner->GetPlayerWord(ePLAYERWORD_CANSMAX);
	this->player = owner->GetViewportIndex();
	this->pending = 0;
	g_drawFactory->CreateQuadBatch(0x14, 0, &this->quad);
	for (int i = 0; i < 4; i++) {
		this->vertices[i].colour = -1;
		this->vertices[i].specular = 0xFFFFFF;
	}
	this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_TEXTURE, 0));
	this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x3C);
	if (this->sprite != NULL) {
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_CULLED, FALSE);
	}
	this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 6);
	this->frame = 0.0f;
	this->counter = 0;
	this->scale = 1.0f;
}

// Address: 0x0010D9D0
// Status: matching
CCanCounter::~CCanCounter() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x0010DA30
// Status: matching
// Follows the cans of the owner. When the number changes, sprites fly from the counter: one for each can
// gained, one for a single can lost, else one for every five. State 2 plays the animation of the can once.
// The cans of AddCans come one every 30 frames, up to the limit.
void CCanCounter::Exec0Default() {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	int cans = owner->GetPlayerWord(ePLAYERWORD_CANS);
	int shown = this->shown;
	this->value = cans;
	if (shown != cans) {
		if (shown < cans) {
			this->up = cans - shown;
			for (int i = 0; i < (int)this->up; i++) {
				MakeWindowThrowOrFall(this->ownerId, 0, 0, 30.0f - (float)i * 40.0f);
			}
		} else {
			this->down = shown - cans;
			if (this->down == 1) {
				MakeWindowThrowOrFall(this->ownerId, 1, 3, 0.0f);
			} else {
				this->down = (int)this->down / 5;
				for (int i = 0; i < (int)this->down; i++) {
					MakeWindowThrowOrFall(this->ownerId, 1, 3, (float)i * 60.0f);
				}
			}
		}
		this->shown = this->value;
	}
	WriteDigits(this->value, 2, this->digits, 0);
	switch (this->state) {
	case STATE_PLAYS_ANIMATION:
		this->frame += 1.0f;
		if (this->frame > (float)this->animation->frames - 1.0f) {
			this->frame = 0.0f;
			this->state = STATE_WAITS;
		}
		return;
	case STATE_NEW:
		this->player = owner->GetViewportIndex();
		if (g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) > 1) {
			this->scale = 1.4f;
		}
		this->counter = 0;
		this->state = STATE_WAITS;
	case STATE_WAITS:
		if (this->pending != 0 && ++this->counter >= 30) {
			if (this->value < this->limit) {
				this->shown++;
				this->value++;
				owner->SetPlayerWord(ePLAYERWORD_CANS, this->value);
				this->pending--;
			} else {
				this->pending = 0;
			}
			this->counter = 0;   // here, not in both arms
		}
		break;
	}
}

// Address: 0x0010DC60
// Status: matching
// Draws the two digits, then the can sprite: red when empty, white below the limit, green when full; bigger
// with more than one camera.
void CCanCounter::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2:
		if (owner->partFlags & eWINDOWPART_CANS) {
			BOOL blend = g_alphaBlendEnabled;
			if (g_alphaBlendEnabled != TRUE) {
				g_alphaBlendEnabled = TRUE;
				g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
			}
			if (this->quad != NULL) {
				if (g_texIndexPerStage[1] != -1) {
					g_texIndexPerStage[1] = -1;
					g_pMGameGLInterface->setTextureByIndex(1, -1);
				}
				if (g_texIndexPerStage[0] != this->texIndex) {
					g_texIndexPerStage[0] = this->texIndex;
					g_pMGameGLInterface->setTextureByIndex(0, this->texIndex);
				}
				if (this->quad->BeginBatch() >= 0) {
					for (int i = 0; i < 2; i++) {
						this->vertices[0].x = (float)i * 16.0f + g_canCounterPlaces[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x + g_canCounterX;
						this->vertices[0].y = g_canCounterY + g_canCounterPlaces[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].y;
						this->vertices[1].x = this->vertices[0].x + 16.0f;
						this->vertices[1].y = this->vertices[0].y;
						this->vertices[2].x = this->vertices[0].x;
						this->vertices[2].y = this->vertices[0].y + 19.0f;
						this->vertices[3].x = this->vertices[0].x + 16.0f;
						this->vertices[3].y = this->vertices[2].y;
						this->vertices[0].u = g_hudDigitGlyphs[this->digits[i]].u0;
						this->vertices[0].v = g_hudDigitGlyphs[this->digits[i]].v0;
						this->vertices[1].u = g_hudDigitGlyphs[this->digits[i]].u1;
						this->vertices[1].v = g_hudDigitGlyphs[this->digits[i]].v0;
						this->vertices[2].u = g_hudDigitGlyphs[this->digits[i]].u0;
						this->vertices[2].v = g_hudDigitGlyphs[this->digits[i]].v1;
						this->vertices[3].u = g_hudDigitGlyphs[this->digits[i]].u1;
						this->vertices[3].v = g_hudDigitGlyphs[this->digits[i]].v1;
						this->quad->WriteQuad(this->vertices, FALSE);
					}
					this->quad->SetDepth(1.4f, 0.0f);
					this->saved = this->quad->EndBatch();
					this->quad->DrawQuads(this->saved);
				}
			}
			if (this->sprite != NULL) {
				this->sprite->entryList->ResetTextureTransform(0);
				g_pMGameGLInterface->SetDepthBias(-24.9f);
				PushIdentityMatrix();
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
				TranslateCoord(&this->position.x);
				if (this->value <= 0) {
					this->sprite->SetPartColour(0xFFFF0000);
				} else if (this->value >= this->limit) {
					this->sprite->SetPartColour(0xFF32FF64);
				} else {
					this->sprite->SetPartColour(0xFFFFFFFF);
				}
				PushMatrix();
				if (this->scale > 1.0f) {
					TranslateCoord(&g_canSpriteOffsets[this->player + g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED) * 4].x);
					TranslateCoord(&this->sprite->meshes->placement.position.x);
					Scale(this->scale, this->scale, this->scale);
					TranslateNegativeCoord(&this->sprite->meshes->placement.position.x);
				}
				this->sprite->Draw(this->animation, this->frame);
				PopMatrix();
				if (this->value <= 0) {
					this->sprite->SetPartColour(0xFFFFFFFF);
				}
				g_lightStack.PopPart();
				PopMatrix();
				g_pMGameGLInterface->SetDepthBias(0.0f);
			}
			if (g_alphaBlendEnabled != blend) {
				g_alphaBlendEnabled = blend;
				g_pMGameGLInterface->setAlphaBlendEnabled(blend);
			}
		}
		break;
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}
}

// Address: 0x0010E070
// Status: matching
// Plays the sound of a can and starts the animation of the sprite.
void CCanCounter::PlayCanAnimation() {
	playSound(eSFXFILE_SYS, eSYSSOUND_FAIL, NULL);
	this->frame = 0.0f;
	this->state = STATE_PLAYS_ANIMATION;
}

// Address: 0x0010E0A0
// Status: matching
// Adds cans that will appear one by one.
void CCanCounter::AddCans(int count) {
	this->pending += count;
}

// Address: 0x0010E0C0
// Status: matching
// Sets the number of cans, here and in the owner.
void CCanCounter::SetCanCount(UINT cans) {
	this->value = this->shown = cans;
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	owner->SetPlayerWord(ePLAYERWORD_CANS, this->value);
}

// Address: 0x0010E100
// Status: matching
// Symbol: ??_GCCanCounter@@UAEPAXI@Z

// Address: 0x00221248
float g_canCounterX = 502.0f;

// Address: 0x0022124C
float g_canCounterY = 86.0f;

// Address: 0x00221250
D3DVECTOR g_canCounterPlaces[20] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -280.0f, -28.0f, 0.0f }, { 0.0f, -28.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -280.0f, -35.0f, 0.0f }, { 40.0f, -35.0f, 0.0f }, { -120.0f, 190.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -280.0f, -35.0f, 0.0f }, { 38.0f, -35.0f, 0.0f }, { -280.0f, 190.0f, 0.0f }, { 38.0f, 190.0f, 0.0f } };

// Address: 0x00221340
D3DVECTOR g_canSpriteOffsets[20] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -7.0f, 20.0f, 0.0f }, { -15.0f, 20.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -7.0f, -2.0f, 0.0f }, { -8.0f, -2.0f, 0.0f }, { -7.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { -7.0f, -2.0f, 0.0f }, { -8.0f, -2.0f, 0.0f }, { -7.0f, 1.0f, 0.0f }, { -8.0f, 1.0f, 0.0f } };
