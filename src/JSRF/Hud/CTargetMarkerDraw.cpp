/* JSRF Decompilation: JSRF/Hud/CTargetMarkerDraw.cpp
CTargetMarker: the drawing.
*/

#include "CTargetMarker.hpp"
#include "../Effect/LightStack.hpp"
#include "../Event/PlayerCamera.hpp"

// Address: 0x001068E0
// Status: matching
// Draws the sprite, tinted, at the projected point when it is in front of the camera and the owner shows it
// (or with FLAG_ALWAYS_SHOWN). A marker that follows a point ends when the owner lets it go.
void CTargetMarker::DrawListDefault(unsigned phase) {
	CMissionWindow * owner = (CMissionWindow *)g_lpActMan->GetAction(this->ownerId);
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(owner->cameraId);
	if (this->state != STATE_ENDS) {
		switch (phase) {
		case eDRAWPHASE_OPAQUE1:
		case eDRAWPHASE_SORTED1:
		case eDRAWPHASE_OPAQUE2:
		case eDRAWPHASE_SORTED2:
			if (!(this->flags & FLAG_STAYS) && owner->IsSpriteOn(this->m_ActID) == 0) {
				this->state = STATE_ENDS;
				return;
			}
			if ((owner->partFlags & eWINDOWPART_TARGETMARKERS) || (this->flags & FLAG_ALWAYS_SHOWN)) {
				if (this->sprite != NULL) {
					BOOL front = FALSE;
					D3DVECTOR position;
					PushIdentityMatrix();
					g_pMGameGLInterface->SetProjection(camera->finalFov, 1.0f, 4000.0f);
					LookAt(&camera->cameraPosition.x, &camera->cameraTarget.x, camera->cameraRoll);
					TransformVertex(&position.x, &this->position.x);
					if (position.z > 1.0f) {
						front = TRUE;
					}
					g_pMGameGLInterface->ProjectToScreen(this->screen, &position);
					PopMatrix();
					g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
					if (front) {
						g_pMGameGLInterface->SetDepthBias(-25.0f);
						LightSettings light = *g_lightStack.currentPart;
						light.lightDirection1.x = 0.0f;
						light.lightDirection1.y = 0.0f;
						light.lightDirection1.z = 1.0f;
						light.fogEnable = FALSE;
						light.lightColour = 0xFFFFFF;
						light.ambient = 0xFFFFFF;
						g_lightStack.PushPart();
						g_lightStack.SetPart(&light);
						g_lightStack.ApplyPartLights(FALSE);
						PushIdentityMatrix();
						TranslateCoord(&this->offset.x);
						this->PlaceSprite(&position.x);
						TranslateCoord(&position.x);
						Scale(this->scale, this->scale, 1.0f);
						if (this->alpha > 0.0f) {
							this->sprite->alphaOverride = this->alpha;
							g_pMGameGLInterface->SetMaterialPart(this->sprite->wholeMesh->parts[1].texture, eMATERIALPART_DIFFUSE, this->colour);
							this->sprite->Draw(this->animation, this->frame);
							g_pMGameGLInterface->SetMaterialPart(this->sprite->wholeMesh->parts[1].texture, eMATERIALPART_DIFFUSE, 0xFFFFD600);
							this->sprite->alphaOverride = -1.0f;
						}
						g_lightStack.PopPart();
						PopMatrix();
						g_pMGameGLInterface->SetDepthBias(0.0f);
					}
				}
			}
			break;
		case eDRAWPHASE_DEPTH1:
		case eDRAWPHASE_DEPTH2:
			this->m_fZ = 0.9f;
			break;
		}
	}
}
