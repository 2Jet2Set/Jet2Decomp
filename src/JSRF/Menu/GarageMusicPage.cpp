/* JSRF Decompilation: JSRF/Menu/GarageMusicPage.cpp
CGarageMusicPage, the page of the full garage menu with the music.
*/

#include "GarageMusicPage.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"
#include "../Files/Files.hpp"
#include "../Effect/LightStack.hpp"
#include "../Sound/TrtSoundXbox.hpp"

// Address: 0x0011F3C0
// Status: matching
CGarageMusicPage::CGarageMusicPage(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	this->count = menu->songCount;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	this->state = STATE_NEW;
	this->unused_0x9C = 0;
	this->movable = TRUE;
	this->selected = menu->PageSelection(eROBOYPAGE_MUSIC);
	this->previous = this->selected;
	this->playing = this->selected;
	this->songSprite = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x40);
	if (this->songSprite != NULL) {
		SET_MODEL_FLAG(this->songSprite, eMODELFLAG_LIT, FALSE);
	}
	this->changeAnim = (Motion *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MOTION, 2);
	this->idleAnim = (Motion *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MOTION, 3);
	this->anim = this->idleAnim;
	this->frame = 0.0f;
	this->background = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x3F);
	if (this->background != NULL) {
		SET_MODEL_FLAG(this->background, eMODELFLAG_LIT, TRUE);
	}
	this->backgroundAnim = (Motion *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MOTION, 0);
	this->backgroundFrame = 0.0f;
	this->pageTitle = (CModel *)FileGet(eFILETYPE_GARAGE, 0, eGARAGEDATA_MODEL, 0x41);
	if (this->pageTitle != NULL) {
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->pageTitle, eMODELFLAG_CULLED, FALSE);
	}
	this->amount = 0;
	this->step = 1.0f;
	this->flash = 0.5f;
}

// Address: 0x0011F7B0
// Status: matching
// CGarageMusicPage::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0011F7D0
// Status: matching
// Draws the three sprites (the one with the animation backgroundAnim first, then the one of the current
// animation), the number of the song under the cursor (right aligned at 200), its title and its
// credit, and the title and credit of the song that plays, without their line breaks.
void CGarageMusicPage::DrawListDefault(unsigned phase) {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2: {
		LightSettings light = *g_lightStack.currentPart;
		char credit[64];
		char title[64];
		char number[128];
		light.fogEnable = FALSE;
		light.lightColour = 0xFFFFFF;
		light.ambient = 0x644600;
		light.lightDirection1.x = 0.0f;
		light.lightDirection1.y = 0.0f;
		light.lightDirection1.z = 1.0f;
		g_lightStack.PushPart();
		g_lightStack.SetPart(&light);
		g_lightStack.ApplyPartLights(FALSE);
		g_pMGameGLInterface->SetDepthBias(-25.0f);
		PushIdentityMatrix();
		TranslateCoord(&this->position.x);
		if (this->background) {
			this->background->Draw(this->backgroundAnim, this->backgroundFrame);
		}
		if (this->pageTitle) {
			this->pageTitle->Draw(NULL, 0.0f);
		}
		if (this->songSprite) {
			this->songSprite->Draw(this->anim, this->frame);
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		g_lightStack.PopPart();
		wsprintf(number, "%d", menu->ItemId(eROBOYPAGE_MUSIC, this->selected) + 1);
		float numberWidth = TextStringWidth(1.0f, number);
		drawText(200.0f - numberWidth, 138.0f, 1.1f, 0xFFFFFFFF, 1.0f, 1.0f, number);
		drawText(58.0f, 178.0f, 1.1f, 0xFFFFFFFF, 0.6f, 0.6f, g_songTitles[this->selected]);
		drawText(58.0f, 264.0f, 1.1f, 0xFFFFFFFF, 0.6f, 0.6f, g_songCredits[this->selected]);
		this->StripLineBreaks(g_songTitles[this->playing], title);
		drawText(64.0f, 64.0f, 1.1f, 0xFFFFFFFF, 0.9f, 0.9f, title);
		this->StripLineBreaks(g_songCredits[this->playing], credit);
		drawText(90.0f, 93.0f, 1.1f, 0xFFFFFFFF, 0.9f, 0.9f, credit);
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 1.0f;
		break;
	}
}

// Address: 0x0011F530
// Status: matching
// Not declared in the original: the implicit destructor.
CGarageMusicPage::~CGarageMusicPage() {
}

// Address: 0x0011F540
// Status: matching
// Follows the song under the cursor. When it changes, the idle animation runs to its end, then that
// of the change, and the new song plays.
void CGarageMusicPage::Exec0Default() {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	switch (this->state) {
	case STATE_NEW:
		this->state = STATE_FOLLOWS_CURSOR;
		this->selected = menu->PageSelection(eROBOYPAGE_MUSIC);
		this->previous = this->selected;
		this->frame = 0.0f;
		this->backgroundFrame = 0.0f;
	case STATE_FOLLOWS_CURSOR:
		this->selected = menu->PageSelection(eROBOYPAGE_MUSIC);
		if (this->selected != this->previous) {
			playSound(eSFXFILE_SYS, eSYSSOUND_CURSOR, NULL);
			this->previous = this->selected;
		}
		this->frame = this->frame + 1.0f;
		if (this->frame >= (float)this->idleAnim->frames - 1.0f) {
			this->frame = 0.0f;
		}
		break;
	case STATE_IDLE_ENDS:
		this->frame = this->frame + 1.0f;
		if (this->frame >= (float)this->idleAnim->frames - 1.0f) {
			this->frame = 0.0f;
			this->anim = this->changeAnim;
			FadeOutMusic(0x1E);
			this->state = STATE_CHANGES;
		}
		break;
	case STATE_CHANGES:
		this->frame = this->frame + 1.0f;
		if (this->frame >= (float)this->changeAnim->frames - 1.0f) {
			this->frame = 0.0f;
			this->anim = this->idleAnim;
			this->playing = this->selected;
			this->movable = TRUE;
			setMusic(menu->ItemValue(eROBOYPAGE_MUSIC, this->selected), 0);
			this->state = STATE_FOLLOWS_CURSOR;
		}
		break;
	}
	if (this->backgroundAnim != NULL) {
		this->backgroundFrame = this->backgroundFrame + 1.0f;
		if (this->backgroundFrame >= (float)this->backgroundAnim->frames) {
			this->backgroundFrame = 0.0f;
		}
	}
}

// Address: 0x0011F6F0
// Status: matching
// Copies a title without its "$n" line breaks; not used. A defect: each break leaves the test for the end two
// characters behind, so the copy runs past the end of the title.
void CGarageMusicPage::StripLineBreaks(char * source, char * dest) {
	int out = 0;
	int in = 0;
	while (*source != '\0') {
		if (source[in] == '$' && source[in + 1] == 'n') {
			in += 2;
		} else {
			dest[out] = source[in];
			out++;
			source++;
		}
	}
	dest[out] = '\0';
}

// Address: 0x0011F740
// Status: matching
// Called by the menu after it chose a song: when the cursor is free to move and the song under it is
// not the one that plays, plays a sound, locks the cursor and starts the change.
void CGarageMusicPage::StartSongChange() {
	CRoboyMenuFull * menu = (CRoboyMenuFull *)g_lpActMan->GetAction(eACTID_ROBOYMENUFULL);
	if (this->movable != 0) {
		this->selected = menu->PageSelection(eROBOYPAGE_MUSIC);
		if (this->playing != this->selected) {
			playSound(eSFXFILE_SYS, eSYSSOUND_OK, NULL);
			this->previous = this->selected;
			this->state = STATE_IDLE_ENDS;
			this->movable = FALSE;
		}
	}
}

// Address: 0x0011F7A0
// Status: matching
// Whether the cursor may move to another song.
BOOL CGarageMusicPage::IsMovable() {
	return this->movable;
}
