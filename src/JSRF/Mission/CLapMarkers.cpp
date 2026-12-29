/* JSRF Decompilation: JSRF/Mission/CLapMarkers.cpp
CLapMarkers, which shows how far each player of a versus race has got.
*/
#include "CLapMarkers.hpp"
#include "../Files/Files.hpp"
#include "../Menu/CVersusMenu.hpp"
#include "../Player/CPlayer.hpp"

extern BOOL g_alphaBlendEnabled;

// Address: 0x0010B740
// Status: matching
// Sets the team of each marker by eGLOBAL_VERSUSTEAMS, then its kind: from the characters of the players in
// practice, else from the numbers of the pads (eGLOBAL_VERSUSNUMBER_PAD1 on).
CLapMarkers::CLapMarkers(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	UINT players;
	UINT empty;
	this->ownerId = ownerId;
	for (int i = 0; i < 4; i++) {
		this->sprites[i] = NULL;
		this->icons[i] = NULL;
		this->animations[i] = NULL;
		this->iconAnims[i] = NULL;
		this->progress[i] = 0.0f;
		this->colours[i] = 0;
		this->portraits[i] = 0;
		this->kinds[i] = eBADGE_NONE;
		this->slots[i] = 0;
		this->players[i] = 0;
	}
	this->frame = NULL;
	this->position[0] = -32.0f;
	this->position[1] = 24.0f;
	this->position[2] = 1220.0f;
	this->versusMode = g_lpActMan->GetGlobal(eGLOBAL_VERSUSGAME);
	this->versusPlayerCount = g_lpActMan->GetGlobal(eGLOBAL_VERSUSPLAYERS);
	this->teamSetup = g_lpActMan->GetGlobal(eGLOBAL_VERSUSTEAMS);
	switch ((int)this->teamSetup) {
	case eVERSUSTEAMS_NONE:
	case eVERSUSTEAMS_PRACTICE1:
		this->slots[0] = 0;
		this->slots[1] = 0;
		this->slots[2] = 0;
		this->slots[3] = 0;
		break;
	case eVERSUSTEAMS_12AGAINST34:
		this->slots[0] = 1;
		this->slots[1] = 1;
		this->slots[2] = this->slots[3] = 2;
		break;
	case eVERSUSTEAMS_13AGAINST24:
		this->slots[0] = 1;
		this->slots[1] = 2;
		this->slots[2] = 1;
		this->slots[3] = 2;
		break;
	case eVERSUSTEAMS_14AGAINST23:
		this->slots[0] = 1;
		this->slots[1] = 2;
		this->slots[3] = 1;
		this->slots[2] = 2;
		break;
	}
	switch (this->teamSetup) {
	case eVERSUSTEAMS_PRACTICE1:
	case eVERSUSTEAMS_PRACTICE2:
		players = 0;
		empty = 0;
		for (int i = 0; i < 4; i++) {
			int character = (int)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + i));
			if (character >= 0) {
				switch (players) {
				case 1:
					this->kinds[i] = eBADGE_PLAYER2;
					break;
				case 2:
					this->kinds[i] = eBADGE_PLAYER3;
					break;
				case 3:
					this->kinds[i] = eBADGE_PLAYER4;
					break;
				default:
					this->kinds[i] = eBADGE_PLAYER1;
					break;
				}
				players++;
			} else {
				if (this->teamSetup == eVERSUSTEAMS_PRACTICE1 && empty > 0) {
					this->kinds[i] = eBADGE_NONE;
				} else {
					this->kinds[i] = eBADGE_COMPUTER1;
				}
				empty++;
			}
		}
		break;
	default:
		for (int i = 0; i < 4; i++) {
			switch (g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_VERSUSNUMBER_PAD1 + i))) {
			case 3:
				this->kinds[i] = eBADGE_PLAYER3;
				break;
			case 0:
				this->kinds[i] = eBADGE_COMPUTER1;
				break;
			case 1:
				this->kinds[i] = eBADGE_PLAYER1;
				break;
			case 2:
				this->kinds[i] = eBADGE_PLAYER2;
				break;
			case 4:
				this->kinds[i] = eBADGE_PLAYER4;
				break;
			case 0xFFFFFFFF:
				this->kinds[i] = eBADGE_NONE;
				break;
			}
		}
		break;
	}
	this->frame = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8F);
	if (this->frame != NULL) {
		SET_MODEL_FLAG(this->frame, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->frame, eMODELFLAG_CULLED, FALSE);
	}
	this->phase = PHASE_COUNTS;
}

// Address: 0x0010BA40
// Status: matching
CLapMarkers::~CLapMarkers() {}

// Address: 0x0010BA50
// Status: matching
// Waits until every marker's player has a character and moves the used markers to the front, makes their
// plates and icons, then follows each player's progress over all the laps.
void CLapMarkers::Exec0Default() {
	int found = 0;
	int multiple = 0;
	switch (this->phase) {
	case PHASE_FOLLOWS: {
		int lapLength = g_RacePathManager.getLapLength();
		for (int i = 0; i < 4; i++) {
			CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(this->players[i] + eACTID_PLAYERINPUT_MIN));
			if (state != NULL) {
				CPlayer * player = (CPlayer *)g_lpActMan->GetAction(state->childActID);
				if (player != NULL && player->racePathMember != NULL) {
					int section = clamp(player->racePathMember->section, 0, lapLength);
					if (player->racePathMember->lap < 0) {
						this->progress[i] = 0.0f;
					} else if (player->racePathMember->lap >= (int)this->laps) {
						this->progress[i] = 1.0f;
					} else {
						this->progress[i] = (float)(player->lap * lapLength + section) / this->raceLength;
					}
				}
			}
		}

		break;
	}
	case PHASE_MAKES: {
		for (int i = 0; i < 4; i++) {
			switch (this->kinds[i]) {
			case eBADGE_PLAYER1:
				this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x88);
				this->colours[i] = 0xFFFA9C37;
				break;
			case eBADGE_PLAYER2:
				this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x89);
				this->colours[i] = 0xFFB4D400;
				break;
			case eBADGE_PLAYER3:
				this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8A);
				this->colours[i] = 0xFF007DB8;
				break;
			case eBADGE_PLAYER4:
				this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8B);
				this->colours[i] = 0xFF00AB4A;
				break;
			case eBADGE_COMPUTER1:
				this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8C);
				this->colours[i] = 0xFFFF6400;
				break;
			case eBADGE_COMPUTER2:
				this->sprites[i] = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8D);
				this->colours[i] = 0xFF00FFFF;
				break;
			}
			if (this->slots[i] == 1) {
				this->colours[i] = 0xFFDCB400;
			} else if (this->slots[i] == 2) {
				this->colours[i] = 0xFF009696;
			}
			this->icons[i] = (CModel *)FileGet(eFILETYPE_CHARICON, g_charIconIds[this->portraits[i]], 0, 0);
			if (this->icons[i] != NULL) {
				SET_MODEL_FLAG(this->icons[i], eMODELFLAG_LIT, TRUE);
				SET_MODEL_FLAG(this->icons[i], eMODELFLAG_CULLED, FALSE);
			}
			if (this->sprites[i] != NULL) {
				SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_LIT, TRUE);
				SET_MODEL_FLAG(this->sprites[i], eMODELFLAG_CULLED, FALSE);
			}
		}
		this->phase = PHASE_FOLLOWS;
		break;
	}
	case PHASE_COUNTS: {
		CMission * mission = (CMission *)g_lpActMan->GetAction(eACTID_MISSION);
		if (mission != NULL && (multiple = mission->bin->multipleControllers) != 0) {
			switch ((int)this->teamSetup) {
			case eVERSUSTEAMS_PRACTICE1:
				this->playerCount = 2;
				break;
			case eVERSUSTEAMS_PRACTICE2:
				this->playerCount = 4;
				break;
			default:
				this->playerCount = g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED);
				break;
			}
		} else {
			this->playerCount = 4;
		}
		for (int i = 0; i < 4; i++) {
			CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(i + eACTID_PLAYERINPUT_MIN));
			if (state != NULL) {
				CPlayer * player = (CPlayer *)g_lpActMan->GetAction(state->childActID);
				if (player != NULL) {
					this->portraits[i] = g_charPortraitIds[player->charID];
					this->players[i] = player->controllerIndex;
					found++;
				}
			}
		}
		if (found == this->playerCount && this->playerCount != 0 && found != 0) {
			this->phase = PHASE_MAKES;
			if (multiple == 0 || (int)this->playerCount <= 2) {
				this->layout = 0;
			} else {
				this->layout = 1;
			}
			if (this->layout == 0) {
				this->yOffset = -18.7013f;
				this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x22);
				this->iconAnims[0] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1A);
				this->animations[1] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x23);
				this->iconAnims[1] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1B);
				this->animations[2] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x24);
				this->iconAnims[2] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1C);
				this->animations[3] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x25);
				this->iconAnims[3] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1D);
			} else if (this->layout == 1) {
				this->yOffset = 0.0f;
				this->animations[0] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1E);
				this->iconAnims[0] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x16);
				this->animations[1] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1F);
				this->iconAnims[1] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x17);
				this->animations[2] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x20);
				this->iconAnims[2] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x18);
				this->animations[3] = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x21);
				this->iconAnims[3] = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x19);
			}
			for (int i = 0; i < 4; i++) {
				if (this->kinds[i] != eBADGE_NONE) {
					for (int n = 0; n < i; n++) {
						if (this->kinds[n] == eBADGE_NONE) {
							this->kinds[n] = this->kinds[i];
							this->slots[n] = this->slots[i];
							this->portraits[n] = this->portraits[i];
							this->players[n] = this->players[i];
							this->kinds[i] = eBADGE_NONE;
							this->slots[i] = 0;
							this->portraits[i] = 0;
							this->players[i] = 0;
							break;
						}
					}
				}
			}
			MissionStats missionBlock;
			FillPauseSummary(&missionBlock);
			this->laps = missionBlock.pauseOptions->lapCount;
			if (this->laps == 0) this->laps = 3;
			this->raceLength = (float)(g_RacePathManager.getLapLength() * this->laps);
			if (this->teamSetup == eVERSUSTEAMS_PRACTICE1) {
				this->kinds[1] = eBADGE_COMPUTER1;
				this->layout = 0;
			}
		}
		break;
	}
	}
}

// Address: 0x0010BF90
// Status: matching
// Draws each plate tinted with its player colour and the character icon at the
// player's progress, then draws the common frame.
void CLapMarkers::DrawListDefault(unsigned phase) {
	if (this->phase == PHASE_FOLLOWS) {
	switch (phase) {
	case eDRAWPHASE_OPAQUE1:
	case eDRAWPHASE_SORTED1:
	case eDRAWPHASE_OPAQUE2:
	case eDRAWPHASE_SORTED2: {
		BOOL blend = g_alphaBlendEnabled;
		if (g_alphaBlendEnabled != TRUE) {
			g_alphaBlendEnabled = TRUE;
			g_pMGameGLInterface->setAlphaBlendEnabled(TRUE);
		}
		g_pMGameGLInterface->SetDepthBias(-24.9f);
		PushIdentityMatrix();
		TranslateCoord(this->position);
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

		for (int i = 0; i < 4; i++) {
			if (this->sprites[i] != NULL && this->icons[i] != NULL && this->kinds[i] != eBADGE_NONE) {
				DWORD material;
				PushMatrix();
				g_pMGameGLInterface->GetMaterialPart(this->sprites[i]->meshes->parts->texture, eMATERIALPART_DIFFUSE, &material);
				g_pMGameGLInterface->SetMaterialPart(this->sprites[i]->meshes->parts->texture, eMATERIALPART_DIFFUSE, this->colours[i]);
				this->sprites[i]->Draw(this->animations[i], this->progress[i]);
				g_pMGameGLInterface->SetMaterialPart(this->sprites[i]->meshes->parts->texture, eMATERIALPART_DIFFUSE, material);
				PopMatrix();
				PushMatrix();
				this->icons[i]->Animate((Motion *)this->iconAnims[i], this->progress[i]);
				LoadMatrix(this->icons[i]->matrices->m);
				TranslateNegativeCoord(this->icons[i]->meshes->nodeMatrix.m);
				TranslateCoord(&this->icons[i]->meshes->sphere.x);
				TranslateCoord(this->icons[i]->meshes->nodeMatrix.m);
				Scale(0.3f, 0.3f, 0.3f);
				TranslateNegativeCoord(this->icons[i]->meshes->nodeMatrix.m);
				TranslateNegativeCoord(&this->icons[i]->meshes->sphere.x);
				StoreMatrix(this->icons[i]->matrices->m);
				this->icons[i]->DrawAt(this->icons[i]);
				PopMatrix();
			}
		}
		if (this->frame != NULL) {
			PushMatrix();
			TranslateY(this->yOffset);
			this->frame->Draw(NULL, 0.0f);
			PopMatrix();
		}
		g_lightStack.PopPart();
		PopMatrix();
		g_pMGameGLInterface->SetDepthBias(0.0f);
		if (g_alphaBlendEnabled != blend) {
			g_alphaBlendEnabled = blend;
			g_pMGameGLInterface->setAlphaBlendEnabled(blend);
		}
		break;
	}
	case eDRAWPHASE_DEPTH1:
	case eDRAWPHASE_DEPTH2:
		this->m_fZ = 0.9f;
		break;
	}	}
}

// Address: 0x0010C260
// Status: matching
// Symbol: ??_GCLapMarkers@@UAEPAXI@Z
