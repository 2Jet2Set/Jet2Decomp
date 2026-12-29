/* JSRF Decompilation: JSRF/Mission/CRaceMarkers.cpp
CRaceMarkers: the frame of each marker's animations is the progress of its player.
*/

#include <string.h>
#include "CRaceMarkers.hpp"
#include "../Files/Files.hpp"
#include "../Menu/CVersusMenu.hpp"

extern BOOL g_alphaBlendEnabled;

// Address: 0x0010ABD0
// Status: matching
// Sets the team of each marker by eGLOBAL_VERSUSTEAMS, then its kind: from the characters of the players in
// practice, else from the numbers of the pads (eGLOBAL_VERSUSNUMBER_PAD1 on). A defect: carrierTeam is not
// set, and Exec0Default may read it before a change of carrier sets it.
CRaceMarkers::CRaceMarkers(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	memset(this->markers, 0, sizeof(this->markers));
	this->frameA = NULL;
	this->position[0] = -32.0f;
	this->position[1] = 24.0f;
	this->position[2] = 1220.0f;
	this->versusMode = g_lpActMan->GetGlobal(eGLOBAL_VERSUSGAME);
	this->versusPlayerCount = g_lpActMan->GetGlobal(eGLOBAL_VERSUSPLAYERS);
	this->teamSetup = g_lpActMan->GetGlobal(eGLOBAL_VERSUSTEAMS);
	if (this->teamSetup >= eVERSUSTEAMS_PRACTICE1 && this->teamSetup <= eVERSUSTEAMS_PRACTICE2) {
		int present = 0;
		UINT absent = 0;
		for (int i = 0; i < 4; i++) {
			int character = (int)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + i));
			if (character >= 0) {
				switch (present) {
				case 1:
					this->markers[i].kind = eBADGE_PLAYER2;
					break;
				case 2:
					this->markers[i].kind = eBADGE_PLAYER3;
					break;
				case 3:
					this->markers[i].kind = eBADGE_PLAYER4;
					break;
				default:
					this->markers[i].kind = eBADGE_PLAYER1;
					break;
				}
				present++;
			} else {
				if (this->teamSetup == eVERSUSTEAMS_PRACTICE1 && absent > 0) {
					this->markers[i].kind = eBADGE_NONE;
				} else {
					switch (absent) {
					case 0:
						this->markers[i].kind = eBADGE_COMPUTER1;
						break;
					case 1:
						this->markers[i].kind = eBADGE_COMPUTER2;
						break;
					}
				}
				absent++;
			}
		}
	} else {
		for (int i = 0; i < 4; i++) {
			switch (g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_VERSUSNUMBER_PAD1 + i))) {
			case 3:
				this->markers[i].kind = eBADGE_PLAYER3;
				break;
			case 0:
				this->markers[i].kind = eBADGE_COMPUTER1;
				break;
			case 1:
				this->markers[i].kind = eBADGE_PLAYER1;
				break;
			case 2:
				this->markers[i].kind = eBADGE_PLAYER2;
				break;
			case 4:
				this->markers[i].kind = eBADGE_PLAYER4;
				break;
			case 0xFFFFFFFF:
				this->markers[i].kind = eBADGE_NONE;
				break;
			}
		}
	}
	switch (this->teamSetup) {
	case eVERSUSTEAMS_NONE:
	case eVERSUSTEAMS_PRACTICE1:
		this->markers[0].team = 0;
		this->markers[1].team = 0;
		this->markers[2].team = 0;
		this->markers[3].team = 0;
		break;
	case eVERSUSTEAMS_12AGAINST34:
	case eVERSUSTEAMS_PRACTICE2:
		this->markers[0].team = 1;
		this->markers[1].team = 1;
		this->markers[2].team = 2;
		this->markers[3].team = 2;
		break;
	case eVERSUSTEAMS_13AGAINST24:
		this->markers[0].team = 1;
		this->markers[1].team = 2;
		this->markers[2].team = 1;
		this->markers[3].team = 2;
		break;
	case eVERSUSTEAMS_14AGAINST23:
		this->markers[0].team = 1;
		this->markers[1].team = 2;
		this->markers[2].team = 2;
		this->markers[3].team = 1;
		break;
	}
	this->frameA = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8F);
	if (this->frameA != NULL) {
		SET_MODEL_FLAG(this->frameA, eMODELFLAG_LIT, TRUE);
		SET_MODEL_FLAG(this->frameA, eMODELFLAG_CULLED, FALSE);
	}
	this->frameB = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0xEF);
	if (this->frameB != NULL) {
		SET_MODEL_FLAG(this->frameB, eMODELFLAG_LIT, TRUE);
	}
	this->phase = PHASE_COUNTS;
	this->carrierProgress = -1.0f;
	this->carrierPlayer = -1;
}

// Address: 0x0010AF00
// Status: matching
CRaceMarkers::~CRaceMarkers() {
}

// Address: 0x0010AF10
// Status: matching
// Waits until every marker's player has a character and moves the used markers to the front, makes their
// plates and icons, then follows each player's progress along the lap, and that of the player
// who carries the ball.
void CRaceMarkers::Exec0Default() {
	int found = 0;
	int multiple = 0;
	switch (this->phase) {
	case PHASE_FOLLOWS: {
		int lapLength = g_RacePathManager.getLapLength();
		for (int i = 0; i < 4; i++) {
			CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(this->markers[i].player + eACTID_PLAYERINPUT_MIN));
			if (state != NULL) {
				CPlayer * player = (CPlayer *)g_lpActMan->GetAction(state->childActID);
				if (player != NULL && player->racePathMember != NULL) {
					this->markers[i].progress = (float)player->racePathMember->section / lapLength;
				}
			}
		}
		int player;
		int team;
		if (g_CarriedBall.GetCarrier(&player, &team)) {
			if (team != this->carrierTeam) {
				this->carrierPlayer = player;
				this->carrierTeam = team;
				for (int k = 0; k < 4; k++) {
					if ((int)this->markers[k].player == player) {
						this->carrierProgress = this->markers[k].progress;
					}
				}
			}
		} else if (g_CarriedBall.GetState() == CCarriedBall::STATE_FREE) {
			this->carrierProgress = -1.0f;
			this->carrierPlayer = -1;
			this->carrierTeam = -1;
		}
		break;
	}
	case PHASE_MAKES: {
		this->phase = PHASE_FOLLOWS;
		RaceMarker * marker = this->markers;
		for (int n = 4; n != 0; n--, marker++) {
			switch (marker->kind) {
			case eBADGE_PLAYER1:
				marker->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x88);
				marker->colour = 0xFFFA9C37;
				break;
			case eBADGE_PLAYER2:
				marker->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x89);
				marker->colour = 0xFFB4D400;
				break;
			case eBADGE_PLAYER3:
				marker->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8A);
				marker->colour = 0xFF007DB8;
				break;
			case eBADGE_PLAYER4:
				marker->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8B);
				marker->colour = 0xFF00AB4A;
				break;
			case eBADGE_COMPUTER1:
				marker->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8C);
				marker->colour = 0xFFFF6400;
				break;
			case eBADGE_COMPUTER2:
				marker->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x8D);
				marker->colour = 0xFF00FFFF;
				break;
			}
			if (marker->sprite != NULL) {
				SET_MODEL_FLAG(marker->sprite, eMODELFLAG_LIT, TRUE);
			}
			if (marker->team == 1) {
				marker->colour = 0xFFDCB400;
			} else if (marker->team == 2) {
				marker->colour = 0xFF009696;
			}
			marker->icon = (CModel *)FileGet(eFILETYPE_CHARICON, g_charIconIds[marker->portrait], 0, 0);
			if (marker->icon != NULL) {
				SET_MODEL_FLAG(marker->icon, eMODELFLAG_LIT, TRUE);
				SET_MODEL_FLAG(marker->icon, eMODELFLAG_CULLED, FALSE);
			}
		}
		break;
	}
	case PHASE_COUNTS: {
		CMission * mission = (CMission *)g_lpActMan->GetAction(eACTID_MISSION);
		if (mission != NULL && (multiple = mission->bin->multipleControllers) != 0) {
			switch (this->teamSetup) {
			case eVERSUSTEAMS_PRACTICE1:
				this->players = 2;
				break;
			case eVERSUSTEAMS_PRACTICE2:
				this->players = 4;
				break;
			default:
				this->players = g_lpActMan->GetGlobal(eGLOBAL_NUMBEROFPLAYERCAMERASALLOCATED);
				break;
			}
		} else {
			this->players = 4;
		}
		for (int i = 0; i < 4; i++) {
			CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction((eACTID)(i + eACTID_PLAYERINPUT_MIN));
			if (state != NULL) {
				CPlayer * player = (CPlayer *)g_lpActMan->GetAction(state->childActID);
				if (player != NULL) {
					this->markers[i].portrait = g_charPortraitIds[player->charID];
					this->markers[i].player = player->controllerIndex;
					found++;
				}
			}
		}
		if (found == this->players && found != 0 && this->players != 0) {
			this->phase = PHASE_MAKES;
			if (multiple == 0 || this->players <= 2 || (this->teamSetup >= eVERSUSTEAMS_PRACTICE1 && this->teamSetup <= eVERSUSTEAMS_PRACTICE2)) {
				this->layout = 0;
			} else {
				this->layout = 1;
			}
			this->yOffset = 0.0f;
			if (this->layout == 0) {
				this->yOffset = -18.7013f;
				this->markers[0].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x22);
				this->markers[0].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1A);
				this->markers[1].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x23);
				this->markers[1].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1B);
				this->markers[2].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x24);
				this->markers[2].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1C);
				this->markers[3].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x25);
				this->markers[3].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1D);
			} else if (this->layout == 1) {
				this->markers[0].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1E);
				this->markers[0].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x16);
				this->markers[1].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x1F);
				this->markers[1].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x17);
				this->markers[2].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x20);
				this->markers[2].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x18);
				this->markers[3].animation = (Motion *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x21);
				this->markers[3].iconAnim = FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MOTION, 0x19);
			}
			for (int i = 0; i < 4; i++) {
				if (this->markers[i].kind != eBADGE_NONE) {
					for (int n = 0; n < i; n++) {
						if (this->markers[n].kind == eBADGE_NONE) {
							this->markers[n] = this->markers[i];
							memset(&this->markers[i], 0, sizeof(RaceMarker));
							break;
						}
					}
				}
			}
		}
		break;
	}
	}
}

// Address: 0x0010B430
// Status: matching
// Draws a frame, each marker's tinted plate and icon at its player's progress, and a second frame at the
// progress of the player with the ball.
void CRaceMarkers::DrawListDefault(unsigned phase) {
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
		if (this->frameA != NULL) {
			PushMatrix();
			TranslateY(this->yOffset);
			this->frameA->Draw(NULL, 0.0f);
			PopMatrix();
		}
		for (int i = 0; i < 4; i++) {
			RaceMarker * marker = &this->markers[i];
			if (marker->sprite != NULL && marker->icon != NULL && marker->kind != eBADGE_NONE) {
				DWORD material;
				PushMatrix();
				g_pMGameGLInterface->GetMaterialPart(marker->sprite->meshes->parts->texture, eMATERIALPART_DIFFUSE, &material);
				g_pMGameGLInterface->SetMaterialPart(marker->sprite->meshes->parts->texture, eMATERIALPART_DIFFUSE, marker->colour);
				marker->sprite->Draw(marker->animation, marker->progress);
				g_pMGameGLInterface->SetMaterialPart(marker->sprite->meshes->parts->texture, eMATERIALPART_DIFFUSE, material);
				PopMatrix();
				PushMatrix();
				marker->icon->Animate((Motion *)marker->iconAnim, marker->progress);
				LoadMatrix(marker->icon->matrices->m);
				TranslateNegativeCoord(marker->icon->meshes->nodeMatrix.m);
				TranslateCoord(&marker->icon->meshes->sphere.x);
				TranslateCoord(marker->icon->meshes->nodeMatrix.m);
				Scale(0.3f, 0.3f, 0.3f);
				TranslateNegativeCoord(marker->icon->meshes->nodeMatrix.m);
				TranslateNegativeCoord(&marker->icon->meshes->sphere.x);
				StoreMatrix(marker->icon->matrices->m);
				marker->icon->DrawAt(marker->icon);
				PopMatrix();
			}
		}
		if (this->frameB != NULL) {
			PushMatrix();
			this->frameB->Draw(this->markers[0].animation, this->carrierProgress);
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

// Address: 0x0010B720
// Status: matching
// CRaceMarkers::`scalar_deleting_destructor', generated with the vtable.
