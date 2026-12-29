/* JSRF Decompilation: JSRF/Hud/CPlayerBadges.cpp
CPlayerBadges, the badges of the players in a versus game.
*/

#include <string.h>
#include "CPlayerBadges.hpp"
#include "../Core/CTextureSlots.hpp"
#include "../Files/Files.hpp"
#include "../Menu/CVersusMenu.hpp"

// Address: 0x0010C280
// Status: matching
// Not %: it compiles to other code.
int CPlayerBadges::LastDigit(int number) {
	return number - number / 10 * 10;
}

// Address: 0x0010C2B0
// Status: matching
// Sets the kind (the team's colour) of each badge by the teams of the versus game, then its type.
CPlayerBadges::CPlayerBadges(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID ownerId) :
	CActBase(lpParent, ActID, ActFlag) {
	this->ownerId = ownerId;
	this->quad = NULL;
	this->unused_0x468 = 0;
	this->unused_0x464 = 0;
	this->position.x = -32.0f;
	this->position.y = 24.0f;
	this->position.z = 1220.0f;
	memset(this->badges, 0, sizeof(this->badges));
	this->versusMode = g_lpActMan->GetGlobal(eGLOBAL_VERSUSGAME);
	this->versusPlayerCount = g_lpActMan->GetGlobal(eGLOBAL_VERSUSPLAYERS);
	this->teamSetup = g_lpActMan->GetGlobal(eGLOBAL_VERSUSTEAMS);
	switch (this->teamSetup) {
	case eVERSUSTEAMS_NONE:
	case eVERSUSTEAMS_PRACTICE1:
		this->badges[0].kind = PlayerBadge::TEAM_NONE;
		this->badges[1].kind = PlayerBadge::TEAM_NONE;
		this->badges[2].kind = PlayerBadge::TEAM_NONE;
		this->badges[3].kind = PlayerBadge::TEAM_NONE;
		break;
	case eVERSUSTEAMS_12AGAINST34:
		this->badges[0].kind = PlayerBadge::TEAM_FIRST;
		this->badges[1].kind = PlayerBadge::TEAM_FIRST;
		this->badges[2].kind = PlayerBadge::TEAM_SECOND;
		this->badges[3].kind = PlayerBadge::TEAM_SECOND;
		break;
	case eVERSUSTEAMS_13AGAINST24:
		this->badges[0].kind = PlayerBadge::TEAM_FIRST;
		this->badges[1].kind = PlayerBadge::TEAM_SECOND;
		this->badges[2].kind = PlayerBadge::TEAM_FIRST;
		this->badges[3].kind = PlayerBadge::TEAM_SECOND;
		break;
	case eVERSUSTEAMS_14AGAINST23:
		this->badges[0].kind = PlayerBadge::TEAM_FIRST;
		this->badges[1].kind = PlayerBadge::TEAM_SECOND;
		this->badges[2].kind = PlayerBadge::TEAM_SECOND;
		this->badges[3].kind = PlayerBadge::TEAM_FIRST;
		break;
	case eVERSUSTEAMS_1AGAINSTREST:
		this->badges[0].kind = PlayerBadge::TEAM_FIRST;
		this->badges[1].kind = PlayerBadge::TEAM_SECOND;
		this->badges[2].kind = PlayerBadge::TEAM_SECOND;
		this->badges[3].kind = PlayerBadge::TEAM_SECOND;
		break;
	}
	// a second switch on the same value: with an if the whole function is laid out differently
	switch (this->teamSetup) {
	case eVERSUSTEAMS_PRACTICE1:
	case eVERSUSTEAMS_PRACTICE2: {
		int found = 0;
		UINT absent = 0;
		for (int i = 0; i < 4; i++) {
			int character = (int)g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_CHARID_P1 + i));
			if (character >= 0) {
				switch (found) {
				case 1:
					this->badges[i].type = eBADGE_PLAYER2;
					break;
				case 2:
					this->badges[i].type = eBADGE_PLAYER3;
					break;
				case 3:
					this->badges[i].type = eBADGE_PLAYER4;
					break;
				default:
					this->badges[i].type = eBADGE_PLAYER1;
					break;
				}
				found++;
			} else {
				if (this->teamSetup == eVERSUSTEAMS_PRACTICE1 && absent > 0) {
					this->badges[i].type = eBADGE_NONE;
				} else {
					this->badges[i].type = eBADGE_COMPUTER1;
				}
				absent++;
			}
		}
		break;
	}
	default:
		for (int i = 0; i < 4; i++) {
			DWORD value = g_lpActMan->GetGlobal((eGLOBAL)(eGLOBAL_VERSUSNUMBER_PAD1 + i));
			switch (value) {
			case 0:
				this->badges[i].type = eBADGE_COMPUTER1;
				break;
			case 1:
				this->badges[i].type = eBADGE_PLAYER1;
				break;
			case 2:
				this->badges[i].type = eBADGE_PLAYER2;
				break;
			case 3:
				this->badges[i].type = eBADGE_PLAYER3;
				break;
			case 4:
				this->badges[i].type = eBADGE_PLAYER4;
				break;
			case 0xFFFFFFFF:
				this->badges[i].type = eBADGE_NONE;
				break;
			}
		}
		break;
	}
	g_drawFactory->CreateQuadBatch(8, 0, &this->quad);
	this->texIndex = g_textureSlots.getTexIndex((UINT)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_TEXTURE, 0));
	this->phase = PHASE_COUNTS;
}

// Address: 0x0010C5B0
// Status: matching
CPlayerBadges::~CPlayerBadges() {
	if (this->quad != NULL) {
		this->quad->Release();
		this->quad = NULL;
	}
}

// Address: 0x0010C610
// Status: matching
// Waits until every player has a character, then moves the badges in use to the front; makes the
// plates, the icons and the digits; then follows the number (the player's flags or painted tags).
void CPlayerBadges::Exec0Default() {
	int found = 0;
	int multiple = 0;
	switch (this->phase) {
	case PHASE_FOLLOWS:
			for (int i = 0; i < 4; i++) {
				PlayerBadge * badge = &this->badges[i];
				if (badge->type != eBADGE_NONE) {
					if (this->versusMode == eVERSUSGAME_FLAG || this->versusMode == eVERSUSGAME_STORYFLAGS) {
						badge->number = PlayerFlagCount(badge->player);
					} else if (this->versusMode == eVERSUSGAME_GRAFFITIWARS) {
						badge->number = g_lpTagManager.countTagsByPlayer(badge->player, 0);
					}
					badge->number = clamp(badge->number, 0, 99);
				}
			}
		break;
	case PHASE_MAKES:
			for (int i = 0; i < 4; i++) {
				PlayerBadge * badge = &this->badges[i];
				switch (badge->type) {
				case eBADGE_PLAYER1:
					badge->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x81);
					badge->colour = 0xFFFA9C37;
					break;
				case eBADGE_PLAYER2:
					badge->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x82);
					badge->colour = 0xFFB4D400;
					break;
				case eBADGE_PLAYER3:
					badge->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x83);
					badge->colour = 0xFF007DB8;
					break;
				case eBADGE_PLAYER4:
					badge->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x84);
					badge->colour = 0xFF00AB4A;
					break;
				case eBADGE_COMPUTER1:
				case eBADGE_RIVAL:
					badge->sprite = (CModel *)FileGet(eFILETYPE_SPRNORM, 0, eSPRNORMDATA_MODEL, 0x85);
					badge->colour = 0xFFFF6400;
					break;
				}
				if (badge->kind == PlayerBadge::TEAM_FIRST) {
					badge->colour = 0xFFDCB400;
				} else if (badge->kind == PlayerBadge::TEAM_SECOND) {
					badge->colour = 0xFF009696;
				}
				badge->platePosition.x = g_badgePlateOffsets[i + this->layout * 4].x;
				badge->platePosition.y = g_badgePlateOffsets[i + this->layout * 4].y;
				badge->platePosition.z = g_badgePlateOffsets[i + this->layout * 4].z;
				badge->iconPosition.x = g_badgeIconOffsets[i + this->layout * 4].x;
				badge->iconPosition.y = g_badgeIconOffsets[i + this->layout * 4].y;
				badge->iconPosition.z = g_badgeIconOffsets[i + this->layout * 4].z;
				badge->icon = (CModel *)FileGet(eFILETYPE_CHARICON, g_charIconIds[badge->portrait], 0, 0);
				if (badge->sprite != NULL) {
					SET_MODEL_FLAG(badge->sprite, eMODELFLAG_LIT, TRUE);
					SET_MODEL_FLAG(badge->sprite, eMODELFLAG_CULLED, FALSE);
				}
				if (badge->icon != NULL) {
					SET_MODEL_FLAG(badge->icon, eMODELFLAG_LIT, TRUE);
					SET_MODEL_FLAG(badge->icon, eMODELFLAG_CULLED, FALSE);
				}
				for (int v = 0; v < 4; v++) {
					badge->digits[0][v].colour = 0xFFFFFFFF;
					badge->digits[0][v].specular = 0xFFFFFF;
					badge->digits[1][v].colour = 0xFFFFFFFF;
					badge->digits[1][v].specular = 0xFFFFFF;
				}
			}
			this->phase = PHASE_FOLLOWS;
		break;
	case PHASE_COUNTS:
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
					this->badges[i].portrait = g_charPortraitIds[player->charID];
					this->badges[i].player = player->controllerIndex;
					found++;
				}
			}
		}
		if (found == this->players && found != 0 && this->players != 0) {
			this->phase = PHASE_MAKES;
			if (this->teamSetup != eVERSUSTEAMS_PRACTICE1) {
				if (this->players > 1) {
					this->layout = this->players - 2;
				}
			} else {
				this->layout = 3;
			}
			if (multiple == 0) {
				if (this->versusMode == eVERSUSGAME_STORYFLAGS) {
					this->badges[0].type = eBADGE_PLAYER1;
					this->badges[1].type = eBADGE_RIVAL;
					this->badges[2].type = eBADGE_RIVAL;
					this->badges[3].type = eBADGE_RIVAL;
				}
				this->badges[0].kind = PlayerBadge::TEAM_FIRST;
				this->badges[1].kind = PlayerBadge::TEAM_SECOND;
				this->badges[2].kind = PlayerBadge::TEAM_SECOND;
				this->badges[3].kind = PlayerBadge::TEAM_SECOND;
				this->layout = 3;
			}
			for (int i = 0; i < 4; i++) {
				if (this->badges[i].type != eBADGE_NONE) {
					for (int n = 0; n < i; n++) {
						if (this->badges[n].type == eBADGE_NONE) {
							this->badges[n].type = this->badges[i].type;
							this->badges[n].kind = this->badges[i].kind;
							this->badges[n].portrait = this->badges[i].portrait;
							this->badges[n].player = this->badges[i].player;
							this->badges[i].type = eBADGE_NONE;
							this->badges[i].kind = PlayerBadge::TEAM_NONE;
							this->badges[i].player = 0;
							this->badges[i].portrait = -1;
							break;
						}
					}
				}
			}
		}
		break;
	}
}

// A place of the 3D plates as one of the screen's quads
#define TO_PIXELS(units) ((units) * 10.0f)

// Address: 0x0010CA60
// Status: matching
// Draws the plate in the colour of the badge, the icon of the character and the two digits of the number.
void CPlayerBadges::DrawListDefault(unsigned phase) {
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
		g_pMGameGLInterface->SetDepthBias(-22.0f);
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
		for (int i = 0; i < 4; i++) {
			PlayerBadge * badge = &this->badges[i];
			if (badge->sprite != NULL && badge->icon != NULL && badge->type != eBADGE_NONE) {
				DWORD material;
				PushMatrix();
				g_pMGameGLInterface->GetMaterialPart(badge->sprite->meshes->parts->texture, eMATERIALPART_DIFFUSE, &material);
				g_pMGameGLInterface->SetMaterialPart(badge->sprite->meshes->parts->texture, eMATERIALPART_DIFFUSE, badge->colour);
				Translate(badge->platePosition.x, badge->platePosition.y, badge->platePosition.z + 0.5f);
				badge->sprite->Draw(NULL, 0.0f);
				g_pMGameGLInterface->SetMaterialPart(badge->sprite->meshes->parts->texture, eMATERIALPART_DIFFUSE, material);
				PopMatrix();
				PushMatrix();
				TranslateNegativeCoord(&badge->icon->meshes->placement.position.x);
				Translate(badge->iconPosition.x, badge->iconPosition.y, badge->iconPosition.z);
				TranslateCoord(&badge->icon->meshes->placement.position.x);
				Scale(0.3f, 0.3f, 0.3f);
				TranslateNegativeCoord(&badge->icon->meshes->placement.position.x);
				badge->icon->Draw(NULL, 0.0f);
				PopMatrix();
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
						float x = TO_PIXELS(badge->platePosition.x);
						float y = -TO_PIXELS(badge->platePosition.y);
						badge->digits[0][0].x = x + 16.0f;
						badge->digits[0][0].y = y - 4.0f;
						badge->digits[0][1].x = badge->digits[0][0].x + 16.0f;
						badge->digits[0][1].y = badge->digits[0][0].y;
						badge->digits[0][2].x = badge->digits[0][0].x;
						badge->digits[0][2].y = badge->digits[0][0].y + 19.0f;
						badge->digits[0][3].x = badge->digits[0][1].x;
						badge->digits[0][3].y = badge->digits[0][2].y;
						badge->digits[0][0].u = g_hudDigitGlyphs[badge->number / 10].u0;
						badge->digits[0][0].v = g_hudDigitGlyphs[badge->number / 10].v0;
						badge->digits[0][1].u = g_hudDigitGlyphs[badge->number / 10].u1;
						badge->digits[0][1].v = g_hudDigitGlyphs[badge->number / 10].v0;
						badge->digits[0][2].u = g_hudDigitGlyphs[badge->number / 10].u0;
						badge->digits[0][2].v = g_hudDigitGlyphs[badge->number / 10].v1;
						badge->digits[0][3].u = g_hudDigitGlyphs[badge->number / 10].u1;
						badge->digits[0][3].v = g_hudDigitGlyphs[badge->number / 10].v1;
						this->quad->WriteQuad(badge->digits[0], FALSE);
						x = TO_PIXELS(badge->platePosition.x);
						y = -TO_PIXELS(badge->platePosition.y);
						badge->digits[1][0].x = x + 32.0f;
						badge->digits[1][0].y = y - 4.0f;
						badge->digits[1][1].x = badge->digits[1][0].x + 16.0f;
						badge->digits[1][1].y = badge->digits[1][0].y;
						badge->digits[1][2].x = badge->digits[1][0].x;
						badge->digits[1][2].y = badge->digits[1][0].y + 19.0f;
						badge->digits[1][3].x = badge->digits[1][1].x;
						badge->digits[1][3].y = badge->digits[1][2].y;
						int digit = this->LastDigit(badge->number);
						badge->digits[1][0].u = g_hudDigitGlyphs[digit].u0;
						badge->digits[1][0].v = g_hudDigitGlyphs[digit].v0;
						badge->digits[1][1].u = g_hudDigitGlyphs[digit].u1;
						badge->digits[1][1].v = g_hudDigitGlyphs[digit].v0;
						badge->digits[1][2].u = g_hudDigitGlyphs[digit].u0;
						badge->digits[1][2].v = g_hudDigitGlyphs[digit].v1;
						badge->digits[1][3].u = g_hudDigitGlyphs[digit].u1;
						badge->digits[1][3].v = g_hudDigitGlyphs[digit].v1;
						this->quad->WriteQuad(badge->digits[1], FALSE);
					}
					this->quad->SetDepth(1.4f, 0.0f);
					UINT state = this->quad->EndBatch();
					this->quad->DrawQuads(state);
				}
			}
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

// Address: 0x0010CF50
// Status: matching
// CPlayerBadges::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x001D2160
const D3DVECTOR g_badgePlateOffsets[16] = { { 25.74f, -41.72f, 0.17f }, { 38.74f, -41.72f, 0.17f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 18.46f, -23.72f, 0.17f }, { 31.46f, -23.72f, 0.17f }, { 44.46f, -23.72f, 0.17f }, { 0.0f, 0.0f, 0.0f }, { 12.74f, -23.72f, 0.17f }, { 25.74f, -23.72f, 0.17f }, { 38.74f, -23.72f, 0.17f }, { 51.74f, -23.72f, 0.17f }, { 12.74f, -41.72f, 0.17f }, { 25.74f, -41.72f, 0.17f }, { 38.74f, -41.72f, 0.17f }, { 51.74f, -41.72f, 0.17f } };

// Address: 0x001D2220
const D3DVECTOR g_badgeIconOffsets[16] = { { 24.46f, -41.98f, 0.27f }, { 37.46f, -41.98f, 0.27f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 17.18f, -23.98f, 0.27f }, { 30.18f, -23.98f, 0.27f }, { 43.18f, -23.98f, 0.27f }, { 0.0f, 0.0f, 0.0f }, { 11.46f, -23.98f, 0.27f }, { 24.46f, -23.98f, 0.27f }, { 37.46f, -23.98f, 0.27f }, { 50.46f, -23.98f, 0.27f }, { 11.46f, -41.98f, 0.27f }, { 24.46f, -41.98f, 0.27f }, { 37.46f, -41.98f, 0.27f }, { 50.46f, -41.98f, 0.27f } };
