/* JSRF Decompilation: JSRF/Menu/PauseMapItems.cpp
CPauseMap: the pins of the mission, the players and the drawing of the whole map.
*/

#include "PauseMap.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x001145F0
// Status: matching
// Deletes the map when the pause screen is gone; pulses the fade between 0 and 1.5; while the pause screen is
// open the right stick tilts the map (x clamps, y wraps); steps the path.
void CPauseMap::Exec0CoveredPause() {
	CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (owner == NULL) {
		if (this != NULL) {
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
		}
		return;
	}
	this->fade = this->fadeStep * (1.0f / 30.0f) + this->fade;
	if (this->fadeStep > 0.0f) {
		if (this->fade >= 1.5f) {
			this->fade = 1.5f;
			this->fadeStep = -1.0f;
		}
	} else if (this->fade <= 0.0f) {
		this->fade = 0.0f;
		this->fadeStep = 1.0f;
	}
	if (owner->state == CPauseScreen::STATE_RUNS) {
		float y = g_activeControllerInput.rStickY1;
		if (FAbs(y) >= 0.5f) {
			this->tiltX += y * 0.01f;
			if (this->tiltX > 1.0f) {
				this->tiltX = 1.0f;
			}
			if (this->tiltX < -1.0f) {
				this->tiltX = -1.0f;
			}
		}
		float x = g_activeControllerInput.rStickX2;
		if (FAbs(x) >= 0.5f) {
			this->tiltY += x * 0.01f;
			if (this->tiltY > 1.0f) {
				this->tiltY = -1.0f;
			}
			if (this->tiltY < -1.0f) {
				this->tiltY = 1.0f;
			}
		}
	}
	this->StepPath();
}

static inline MapObject & MapItem(PauseOptions * settings, UINT i) {
	MapObject * items = settings->mapObjects;
	return items[i];
}

// Address: 0x00114790
// Status: matching
// Quality: stand-in (every pin is read through a helper whose own copy the linker's sort counts)
// Draws the pins of the mission at their places: the flat ones (kinds 1, 2) and the standing
// ones (0xC-0x22) are projected to the screen and drawn in front of the map, a line (kind 3)
// is drawn from this point to the next one if that is a line too (then both are used).
// settings->mapObjects[i] at each read gives the same bytes when the sprites and the offset are pointers of the
// function (`CModel * * sprites = this->sprites; D3DVECTOR * offset = &this->offset;`), and leaves no helper.
void CPauseMap::DrawMapItems() {
	D3DVECTOR zero = { 0.0f, 0.0f, 0.0f };
	D3DVECTOR position;
	CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	PauseOptions * settings;
	if (owner != NULL && (settings = owner->pauseOptions) != NULL) {
		D3DVECTOR projected;
		float screen[2];
		for (UINT i = 0; i < settings->mapObjectCnt; i++) {
			PushMatrix();
			position.x = MapItem(settings, i).position.x * 0.01f;
			position.y = MapItem(settings, i).position.y * 0.01f;
			position.z = MapItem(settings, i).position.z * 0.01f;
			TranslateCoord(&position.x);
			switch (MapItem(settings, i).type) {
			case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12: case 0x13:
			case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
			case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21: case 0x22:
				TransformVertex(&projected.x, &zero.x);
				g_pMGameGLInterface->ProjectToScreen(screen, &projected);
				PushIdentityMatrix();
				TranslateCoord(&this->offset.x);
				TranslateX(screen[0] * 0.1f);
				TranslateY(screen[1] * -0.1f);
				TranslateZ(1.0f);
				g_pMGameGLInterface->SetDepthBias(-25.0f);
				Scale(1.4f, 1.4f, 0.0f);
				if (this->sprites[MapItem(settings, i).type] != NULL) {
					this->sprites[MapItem(settings, i).type]->Draw(NULL, 0.0f);
				}
				g_pMGameGLInterface->SetDepthBias(0.0f);
				PopMatrix();
				break;
			case 1: case 2:
				TransformVertex(&projected.x, &zero.x);
				g_pMGameGLInterface->ProjectToScreen(screen, &projected);
				PushIdentityMatrix();
				TranslateCoord(&this->offset.x);
				TranslateX(screen[0] * 0.1f);
				TranslateY(screen[1] * -0.1f);
				g_pMGameGLInterface->SetDepthBias(-25.0f);
				if (this->sprites[MapItem(settings, i).type] != NULL) {
					this->sprites[MapItem(settings, i).type]->Draw(NULL, 0.0f);
				}
				g_pMGameGLInterface->SetDepthBias(0.0f);
				PopMatrix();
				break;
			case 3: {
				g_pMGameGLInterface->SetDepthBias(0.0f);
				MapObject * item = &MapItem(settings, i);
				if (item[1].type == 3) {
					int angle = this->HeadingBetween(&item->position.x, &item[1].position.x);
					if (this->sprites[MapItem(settings, i).type] != NULL) {
						PushMatrix();
						RotateY(angle);
						this->sprites[MapItem(settings, i).type]->Draw(NULL, 0.0f);
						PopMatrix();
					}
					i++;
				} else if (this->sprites[MapItem(settings, i).type] != NULL) {
					PushMatrix();
					this->sprites[MapItem(settings, i).type]->Draw(NULL, 0.0f);
					PopMatrix();
				}
				break;
			}
			}
			PopMatrix();
		}
	}
}

// Address: 0x00114A80
// Status: matching
// Draws the map with the tilt of the stick, the markers, the pins of the mission, the other players and then
// the first, who is drawn turned. The rounding of the fade has no effect.
void CPauseMap::DrawListCoveredPause(unsigned phase) {
	D3DVECTOR zero = { 0.0f, 0.0f, 0.0f };
	D3DVECTOR position;
	float fade = this->fade;
	if (fade > 1.0f) {
		fade = 1.0f;
	}
	rint(fade * 255.0f);
	D3DRECT viewport = { 0, 0, 640, 480 };
	g_pMGameGLInterface->SetDepthBias(0.0f);
	g_pMGameGLInterface->setViewport(&viewport);
	g_pMGameGLInterface->SetProjection(0x3555, 1.0f, 4000.0f);
	g_lpActMan->DrawChildren();
	CPauseScreen * owner = (CPauseScreen *)g_lpActMan->GetAction(eACTID_PAUSESCREEN);
	if (owner == NULL) {
		return;
	}
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED2:
	case eDRAWPHASE_CAMERA: {
		PushIdentityMatrix();
		LookAt(&this->target.x, &zero.x, 0);
		TranslateCoord(&this->position.x);
		RotateCoord(this->angles, 0);
		if (StageIndex(owner->stageId) != eSTAGE_DOGENZAKAHILL && StageIndex(owner->stageId) != eSTAGE_SEWAGEBOTTOM) {
			float tiltX = this->tiltX * 90.0f;
			RotateX((int)(tiltX * (65536.0f / 360.0f)));
			float tiltY = this->tiltY * 360.0f;
			RotateY((int)(tiltY * (65536.0f / 360.0f)));
		}
		PushMatrix();
		if (this->map != NULL) {
			TranslateCoord(&this->map->meshes[1].placement.position.x);
		}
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
		this->DrawMapItems();
		this->DrawTagMarkers();
		this->DrawTalkMarkers();
		this->DrawSoulMarkers();
		this->DrawPath();
		this->DrawBallMarker();
		this->DrawFlagMarker();
		for (int i = 0; i < owner->mapObjectCnt; i++) {
			PushMatrix();
			position.x = owner->mapObjects[i].position.x * 0.01f;
			position.y = owner->mapObjects[i].position.y * 0.01f;
			position.z = owner->mapObjects[i].position.z * 0.01f;
			TranslateCoord(&position.x);
			Scale(this->scale, this->scale, this->scale);
			switch (owner->mapObjects[i].type) {
			case eENEMY_HAYASHI: case eENEMY_ARMED: case eENEMY_KIGURUMI: case eENEMY_HARRIER: case eENEMY_FIREKAIJIN:
			case eENEMY_ARMKAIJIN: case eENEMY_ROBO: case eENEMY_TRAIN: case eENEMY_UNUSED14:
			case eENEMY_EFFECT: case eENEMY_AKUMU: case eENEMY_LASTSTAGE: case eENEMY_TOWER: case eENEMY_SWITCH:
				if (this->sprites[eMAPSPRITE_STAR] != NULL) this->sprites[eMAPSPRITE_STAR]->Draw(NULL, 0.0f);
				break;
			default:
				if (this->sprites[eMAPSPRITE_ENEMY] != NULL) this->sprites[eMAPSPRITE_ENEMY]->Draw(NULL, 0.0f);
				break;
			}
			PopMatrix();
		}
		for (int i = 0; i < owner->playerCount; i++) {
			if (owner->players[i].charId != (int)g_lpActMan->GetGlobal(eGLOBAL_CHARID_P1)) {
				PushMatrix();
					position.x = owner->players[i].position.x * 0.01f;
				position.y = owner->players[i].position.y * 0.01f;
				position.z = owner->players[i].position.z * 0.01f;
				TranslateCoord(&position.x);
				Scale(this->scale, this->scale, this->scale);
				if (this->sprites[eMAPSPRITE_PERSON] != NULL) this->sprites[eMAPSPRITE_PERSON]->Draw(NULL, 0.0f);
				if (owner->pauseOptions->missionKind == eMISSIONTYPE_BALLHOG && g_CarriedBall.IsCarriedBy(owner->players[i].charId) && this->sprites[eMAPSPRITE_BALL] != NULL) {
					this->sprites[eMAPSPRITE_BALL]->Draw(NULL, 0.0f);
				}
				PopMatrix();
			}
		}
		for (int i = 0; i < owner->playerCount; i++) {
			if (owner->players[i].charId == (int)g_lpActMan->GetGlobal(eGLOBAL_CHARID_P1)) {
				PushMatrix();
					position.x = owner->players[i].position.x * 0.01f;
				position.y = owner->players[i].position.y * 0.01f;
				position.z = owner->players[i].position.z * 0.01f;
				TranslateCoord(&position.x);
				RotateY(owner->players[i].angle + 0x8000);
				Scale(this->scale, this->scale, this->scale);
				if (this->sprites[eMAPSPRITE_PLAYER] != NULL) this->sprites[eMAPSPRITE_PLAYER]->Draw(NULL, 0.0f);
				if (owner->pauseOptions->missionKind == eMISSIONTYPE_BALLHOG && g_CarriedBall.IsCarriedBy(owner->players[i].charId) && this->sprites[eMAPSPRITE_BALL] != NULL) {
					this->sprites[eMAPSPRITE_BALL]->Draw(NULL, 0.0f);
				}
				PopMatrix();
			}
		}
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		if (this->map != NULL) this->map->Draw(NULL, 0.0f);
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		break;
	}
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 5.0f;
		break;
	}
}
