/* JSRF Decompilation: JSRF/Hud/BallMarker.cpp
CBallMarker, the marker of the ball.
*/

#include "BallMarker.hpp"
#include "../Mission/CMissionOverlay.hpp"

#include "../Player/CCarriedBall.hpp"
#include "../Files/Files.hpp"
#include "../Effect/LightStack.hpp"

// Address: 0x000F7280
// Status: matching
CBallMarker::CBallMarker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CActBase(lpParent, ActID, ActFlag) {
	this->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x103);
	if (this->sprite != NULL) {
		SET_MODEL_FLAG(this->sprite, eMODELFLAG_LIT, TRUE);
	}
	this->animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x30);
	this->frame = 0.0f;
}

// Address: 0x000F7320
// Status: matching
// Clears the id that CMissionOverlay keeps of it.
CBallMarker::~CBallMarker() {
	CMissionOverlay * holder = (CMissionOverlay *)g_lpActMan->GetAction(eACTID_MISSIONOVERLAY);
	holder->children[3] = eACTID_ACTSEQUENCE;
}

// Address: 0x000F7390
// Status: matching
// Steps the frame and wraps it after the last frame of the animation.
void CBallMarker::Exec0Default() {
	if (this->animation != NULL) {
		this->frame += 1.0f;
		if (this->frame >= (float)this->animation->frames - 1.0f) {
			this->frame = 0.0f;
		}
	}
}

// Address: 0x000F73D0
// Status: matching
// Draws the sprite at the point that g_CarriedBall gives (pass 0 only), lit
// from the front.
void CBallMarker::DrawListDefault(unsigned phase) {
	if (g_CarriedBall.IsActive() != 0 && phase == eDRAWPHASE_OPAQUE1) {
		if (g_CarriedBall.GetPosition(&this->position) && this->sprite != NULL) {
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
			PushMatrix();
			TranslateCoord(&this->position.x);
			IdentityRotate();
			this->sprite->Draw(this->animation, this->frame);
			PopMatrix();
			g_lightStack.PopPart();
		}
	}
}

// Address: 0x000F74C0
// Status: matching
// CBallMarker::`scalar_deleting_destructor', generated with the vtable.
