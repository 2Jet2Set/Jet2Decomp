/* JSRF Decompilation: JSRF/Mission/CMissionWindow.cpp
CMissionWindow, the window of a player; the methods that make and close its parts are in
MissionWindowParts.cpp.
*/

#include "CMissionWindow.hpp"
#include "CTalkEvent.hpp"   // PlayerCamera
#include "../Menu/CClearScreen.hpp"   // CClearScreen, CMissionOverlay
#include "../Menu/CMissionEndMenu.hpp"   // CMissionEndMenu
#include "../Hud/CTargetMarker.hpp"   // CTargetMarker, CPlayerBubble
#include "../Menu/CItemPicture.hpp"   // CItemPicture
#include "../Hud/CDirectionArrow.hpp"   // CDirectionArrow
#include "../Hud/TrickName.hpp"   // CTrickName
#include "../Hud/TrickCounter.hpp"   // CTrickCounter
#include "../Hud/SoulNumber.hpp"   // CSoulNumber
#include "../Stage/CFlyingModel.hpp"   // CFlyingModel
#include "../Hud/CNumberPair.hpp"   // CNumberPair
#include "../Hud/CTagStaminaGauge.hpp"   // CTagStaminaGauge
#include "../Hud/CStaminaGauge.hpp"   // CStaminaGauge
#include "../Hud/CRacePlace.hpp"   // CRacePlace
#include "../Hud/CLapCounter.hpp"   // CLapCounter
#include "../Hud/CScoreCounter.hpp"   // CScoreCounter
#include "../Hud/SpeedGauge.hpp"   // CSpeedGauge
#include "../Hud/CCanCounter.hpp"   // CCanCounter
#include "Countdown.hpp"   // CCountdown
#include "MissionWindowInterface.hpp"   // SetWindowFlagMarker


#include "../Hud/CComboScore.hpp"
#include "../Stage/CPointRegistry.hpp"
#include "../Effect/LightStack.hpp"
#include "../SharedTables.hpp"

// Deletes the part with the id in the slot, when the id is set and the part still exists (the id
// stays).
// Quality: stand-in (forced inline; plain inline does not give the bytes)
__forceinline void SetDeletePart(eACTID * slot) {
	if (*slot != eACTID_NOTINDEXED) {
		if (g_lpActMan->GetAction(*slot) != NULL) {
			CActBase * part = g_lpActMan->GetAction(*slot);
			if (part != NULL) {
				part->SetDelete(part);
				part->SetDeleteChild(part->m_lpChild);
			}
		}
	}
}

// Deletes the part and forgets the id.
inline void DeletePart(eACTID * slot) {
	if (*slot != eACTID_NOTINDEXED) {
		SetDeletePart(slot);
		*slot = eACTID_NOTINDEXED;
	}
}
inline void ClosePart(CMissionWindow * window, int index, int how) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(window->parts[index]);
	if (part != NULL) {
		part->SetState(how);
		switch (how) {
		case CCaption::STATE_FADE_OUT:
		case CCaption::STATE_DELETE:
			window->parts[index] = eACTID_NOTINDEXED;
			break;
		}
	}
}
inline void SetPartMask(CMissionWindow * window, UINT index, UINT mask, BOOL on) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(window->parts[index]);
	if (part != NULL) {
		part->SetFlagBits(mask, on);
	}
}

// Address: 0x001074B0
// Status: matching
// Finds the controller of the player that the camera belongs to; the window has no parts yet.
CMissionWindow::CMissionWindow(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, eACTID cameraId) :
    CActBase(lpParent, ActID, ActFlag) {
    this->cameraId = cameraId;
    this->m_dwZSort = 0x15;
    this->partFlags = 0;
    this->playerBubbleFlags = 0;
    this->unused_0x16B4 = 0;
    this->windowFlags = 0;
    this->menuEntry = 0;
    this->lastClearType = -1;
    this->shownKind = -1;
    this->exitName = -1;
    this->modelCount = 0;
    this->unused_0x16F8 = 0;
    this->unused_0x16FC = 0;
    // written with memset it compiles differently
    for (int i = 0; i < 24; i++) this->parts[i] = eACTID_NOTINDEXED;
    for (int i = 0; i < 16; i++) {
        this->sprites[i].id = eACTID_NOTINDEXED;
        this->sprites[i].key = -1;
    }
    this->controller = g_activeController;
    CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
    if (mission != NULL && ((CMission *)mission)->bin->multipleControllers == 1) {
        CActBase * players = g_lpActMan->GetAction(eACTID_PLAYERSLOTS);
        if (players != NULL) {
            for (int i = 0; i < 32; i++) {
                if (((CPlayerSlots *)players)->arr[i].cameraActID == this->cameraId) {
                    this->controller = ((CPlayerSlots *)players)->arr[i].controller;
                    break;
                }
            }
        }
    }
    this->pad = -1;
    CActBase * camera = g_lpActMan->GetAction(this->cameraId);
    if (camera != NULL && camera->m_lpParent != NULL) {
        this->pad = ((CPlayer *)camera->m_lpParent)->controllerIndex;
    }
}

// Address: 0x00107620
// Status: matching
CMissionWindow::~CMissionWindow() {
    this->SetDelete(this);
    this->SetDeleteChild(this->m_lpChild);
}

// Address: 0x00107680
// Status: matching
// Drains the models queued by AddModel, drawing layer zero.
void CMissionWindow::DrawListDefault(unsigned phase) {
    g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
    LightSettings light = *g_lightStack.currentPart;
    light.lightDirection1.x = 0.0f;
    light.lightDirection1.y = 0.0f;
    light.lightDirection1.z = 1.0f;
    light.fogEnable = FALSE;
    light.lightColour = 0xFFFFFF;
    light.ambient = 0;
    g_lightStack.SetBasePart(&light);
    g_lightStack.SetPart(&light);
    g_lightStack.ApplyPartLights(FALSE);
    for (UINT i = 0; i < this->modelCount; i++) {
        if (this->models[i].layer == 0) {
            g_pMGameGLInterface->SetProjection(0x2AAA, 1.0f, 4000.0f);
            g_pMGameGLInterface->SetDepthBias(this->models[i].depthBias);
            PushIdentityMatrix();
            LoadMatrix(this->models[i].matrix.m);
            this->models[i].model->Draw(0, 0);
            PopMatrix();
            g_pMGameGLInterface->SetProjection(0x222, 1.0f, 4000.0f);
        }
    }
    this->modelCount = 0;
    g_pMGameGLInterface->SetDepthBias(0.0f);
}

// Address: 0x001077C0
// Status: matching
// Forgets the part at the index (the id is cleared, the part is not deleted).
void CMissionWindow::ForgetPart(int index) {
	this->parts[index] = eACTID_NOTINDEXED;
}

// Address: 0x001077D0
// Status: matching
// Makes the popup of the kind (eWINDOWPOPUP) if its bit of partFlags is set. The number of souls is a child of
// the overlay. An old name of a trick or number of souls is deleted first.
void CMissionWindow::MakePopupPart(UINT kind) {
	switch (kind) {
	// the cases stand in the original's order; in another the code moves
	case eWINDOWPOPUP_TRICKCOUNTER:
		if ((this->partFlags & eWINDOWPART_TRICKCOUNTER) != 0 && g_lpActMan->GetAction(this->parts[PART_TRICKCOUNTER]) == NULL) {
			this->parts[PART_TRICKCOUNTER] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART21_MIN, eACTID_MISSIONWINDOWPART21_MAX);
			new CTrickCounter(this, this->parts[PART_TRICKCOUNTER], eACTFLAG_SORTED2, eWINDOWPOPUP_TRICKCOUNTER, this->m_ActID);
		}
		break;
	case eWINDOWPOPUP_SOULNUMBER:
		if ((this->partFlags & eWINDOWPART_SOULNUMBER) != 0) {
			if (g_lpActMan->GetAction(this->parts[PART_SOULNUMBER]) != NULL) {
				CActBase * part = g_lpActMan->GetAction(this->parts[PART_SOULNUMBER]);
				if (part != NULL) {
					part->SetDelete(part);
					part->SetDeleteChild(part->m_lpChild);
				}
			}
			this->parts[PART_SOULNUMBER] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART23_MIN, eACTID_MISSIONWINDOWPART23_MAX);
			new CSoulNumber(g_lpActMan->GetAction(eACTID_MISSIONOVERLAY), this->parts[PART_SOULNUMBER], eACTFLAG_SORTED2, eWINDOWPOPUP_SOULNUMBER, this->m_ActID);
		}
		break;
	case eWINDOWPOPUP_TRICKNAME:
		if ((this->partFlags & eWINDOWPART_TRICKNAME) != 0) {
			if (g_lpActMan->GetAction(this->parts[PART_TRICKNAME]) != NULL) {
				CActBase * part = g_lpActMan->GetAction(this->parts[PART_TRICKNAME]);
				if (part != NULL) {
					part->SetDelete(part);
					part->SetDeleteChild(part->m_lpChild);
				}
			}
			this->parts[PART_TRICKNAME] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART20_MIN, eACTID_MISSIONWINDOWPART20_MAX);
			new CTrickName(this, this->parts[PART_TRICKNAME], eACTFLAG_SORTED2, eWINDOWPOPUP_TRICKNAME);
		}
		break;
	case eWINDOWPOPUP_COMBOSCORE:
		if ((this->partFlags & eWINDOWPART_COMBOSCORE) != 0 && g_lpActMan->GetAction(this->parts[PART_COMBOSCORE]) == NULL) {
			this->parts[PART_COMBOSCORE] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART22_MIN, eACTID_MISSIONWINDOWPART22_MAX);
			new CComboScore(this, this->parts[PART_COMBOSCORE], eACTFLAG_SORTED2, eWINDOWPOPUP_COMBOSCORE, this->m_ActID);
		}
		break;
	}
}

// Address: 0x00107AB0
// Status: matching
// The viewport of the player camera of the window, 0 without a camera.
int CMissionWindow::GetViewportIndex() {
	int cursor = 0;
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL) {
		cursor = camera->GetViewportIndex();
	}
	return cursor;
}

// Address: 0x00107AE0
// Status: matching
// Passes on to the camera of the player.
void CMissionWindow::SetCameraScreenViewport() {
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL) {
		camera->SetScreenViewport();
	}
}

// Address: 0x00107B00
// Status: matching
// Passes the viewport on to the camera of the player.
void CMissionWindow::SetCameraViewport(D3DRECT * viewport) {
	PlayerCamera * camera = (PlayerCamera *)g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL) {
		camera->SetViewportRect(viewport);
	}
}

// Address: 0x00107B20
// Status: matching
// 1 when the clear screen is gone and bit 31 of the flags is set.
int CMissionWindow::IsClearScreenGone() {
	if (g_lpActMan->GetAction(this->parts[PART_CLEARSCREEN]) == NULL && (this->windowFlags & WINDOW_CLEAR_SCREEN_GONE) != 0) {
		return 1;
	}
	return 0;
}

// Address: 0x00107B50
// Status: matching
// The entry that the menu of the window was left with, when the menu is gone and one of the
// bits 0x50000000 is set; otherwise -1.
int CMissionWindow::MenuClosedEntry() {
	if (g_lpActMan->GetAction(this->parts[PART_ENDMENU]) == NULL && (this->windowFlags & (WINDOW_MENU_GONE | WINDOW_MENU_CLOSED)) != 0) {
		return this->menuEntry;
	}
	return -1;
}

inline void CMissionWindow::Exec0UncoveredPause() {
	Exec0Default();
}

// Address: 0x00107B90
// Status: matching
// The menu and the clear screen close themselves; the window forgets their ids.
void CMissionWindow::CloseClearAndMenu() {
	CActBase * part;
	if (this->parts[PART_CLEARSCREEN] != eACTID_NOTINDEXED) {
		part = g_lpActMan->GetAction(this->parts[PART_CLEARSCREEN]);
		if (part != NULL) {
			((CClearScreen *)part)->Close();
		}
		this->parts[PART_CLEARSCREEN] = eACTID_NOTINDEXED;
	}
	if (this->parts[PART_ENDMENU] != eACTID_NOTINDEXED) {
		part = g_lpActMan->GetAction(this->parts[PART_ENDMENU]);
		if (part != NULL) {
			((CMissionEndMenu *)part)->CloseFromOwner();
		}
		this->windowFlags |= WINDOW_MENU_CLOSED;
		this->parts[PART_ENDMENU] = eACTID_NOTINDEXED;
	}
}

// Address: 0x00107C00
// Status: matching
// Makes a marker of the kind (SPRITE_MARK stays where the point was and is always shown) that follows the point, or the
// player's camera target if point is NULL. Does nothing if the key has one of that kind or no place is free.
void CMissionWindow::AddSprite(UINT key, D3DVECTOR * point, int kind) {
	int free = -1;
	BOOL found = FALSE;
	DWORD markerFlags = 0;
	for (int i = 15; i >= 0; i--) {
		if (this->sprites[i].kind == kind && this->sprites[i].key == key) {
			if (this->sprites[i].id != eACTID_NOTINDEXED) {
				found = TRUE;
				break;
			}
			free = i;
		} else if (this->sprites[i].id == eACTID_NOTINDEXED) {
			free = i;
		}
	}
	switch (kind) {
	case SPRITE_MARK:
		markerFlags = CTargetMarker::FLAG_STAYS | CTargetMarker::FLAG_ALWAYS_SHOWN;
		break;
	}
	if (!found && free != -1) {
		this->sprites[free].kind = kind;
		this->sprites[free].id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWSPRITE_MIN, eACTID_MISSIONWINDOWSPRITE_MAX);
		new CTargetMarker(this, this->sprites[free].id, eACTFLAG_SORTED2, this->m_ActID, point, markerFlags);
		this->sprites[free].key = key;
	}
}

// Address: 0x00107D10
// Status: matching
// Deletes the sprites with the given key and kind.
void CMissionWindow::RemoveSprites(UINT key, int kind) {
	for (int i = 0; i < 16; i++) {
		if (this->sprites[i].kind == kind && this->sprites[i].key == key && this->sprites[i].id != eACTID_NOTINDEXED) {
			CActBase * sprite = g_lpActMan->GetAction(this->sprites[i].id);
			if (sprite != NULL) {
				((CTargetMarker *)sprite)->EndSprite();
			}
			this->sprites[i].kind = -1;
			this->sprites[i].id = eACTID_NOTINDEXED;
			this->sprites[i].key = -1;
		}
	}
}

// Address: 0x00107D70
// Status: matching
// Sets the speed of the animation of the sprites with the given key and kind.
void CMissionWindow::SetSpriteSpeed(UINT key, BOOL fast, int kind) {
	for (int i = 0; i < 16; i++) {
		if (this->sprites[i].kind == kind && this->sprites[i].key == key && this->sprites[i].id != eACTID_NOTINDEXED) {
			CActBase * sprite = g_lpActMan->GetAction(this->sprites[i].id);
			if (sprite != NULL) {
				((CTargetMarker *)sprite)->SetPace(fast);
			}
		}
	}
}

// Address: 0x00107DD0
// Status: matching
// 1 while the sprite of the point with the id is on (g_pointRegistry knows the point); the sprite
// of a point that is gone is forgotten.
int CMissionWindow::IsSpriteOn(UINT id) {
	for (int i = 0; i < 16; i++) {
		if (this->sprites[i].kind == SPRITE_POINT && this->sprites[i].id == id) {
			if (g_pointRegistry.FindPoint(this->sprites[i].key) == 0) {
				this->sprites[i].id = eACTID_NOTINDEXED;
				this->sprites[i].key = -1;
				return 0;
			}
			return 1;
		}
	}
	return 0;
}

// Address: 0x00107E40
// Status: matching
void CMissionWindow::StartCanAnimation() {
	CCanCounter * part = (CCanCounter *)g_lpActMan->GetAction(this->parts[PART_CANS]);
	if (part != NULL) {
		part->PlayCanAnimation();
	}
}

// Address: 0x00107E60
// Status: matching
void CMissionWindow::StartCanPowerUp(int count) {
	CCanCounter * part = (CCanCounter *)g_lpActMan->GetAction(this->parts[PART_CANS]);
	if (part != NULL) {
		part->AddCans(count);
	}
}

// Address: 0x00107E80
// Status: matching
// Makes the model that flies through the window: 0 the thrown can, 1 the can that falls, a child of the
// mission. modelKind (1-4) is its model.
void CMissionWindow::MakeThrowOrFall(int kind, int modelKind, float throwAngle) {
	switch (kind) {
	case 0:
		new CFlyingModel(this, eACTID_NOTINDEXED, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), this->m_ActID, 0, modelKind, throwAngle);
		break;
	case 1:
		new CFlyingModel(g_lpActMan->GetAction(eACTID_MISSION), eACTID_NOTINDEXED, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_NOPORTALCOPY), this->m_ActID, 1, modelKind, throwAngle);
		break;
	}
}

// Address: 0x00107F40
// Status: matching
// Adds a model that the next draw shows with the matrix and the depth bias, at most 0x40 a
// frame. The colour is not read.
void CMissionWindow::AddModel(CModel * model, float * matrix, int layer, float depthBias, DWORD colour) {
	if (this->modelCount < 0x40) {
		this->models[this->modelCount].model = model;
		this->models[this->modelCount].matrix = *(Matrix4 *)matrix;
		this->models[this->modelCount].layer = layer;
		this->models[this->modelCount].depthBias = depthBias;
		this->models[this->modelCount].colour = colour;
		this->modelCount++;
	}
}

// Address: 0x00107FC0
// Status: matching
void CMissionWindow::SetItemRoulette(int stop) {
	CItemPicture * part = (CItemPicture *)g_lpActMan->GetAction(this->parts[PART_ITEM]);
	if (part != NULL) {
		part->SetRoulette(stop);
	}
}

// Address: 0x00107FE0
// Status: matching
BOOL CMissionWindow::IsItemRouletteDone() {
	CItemPicture * part = (CItemPicture *)g_lpActMan->GetAction(this->parts[PART_ITEM]);
	if (part != NULL) {
		return part->IsRouletteIdle();
	}
	return TRUE;
}

// Address: 0x00108000
// Status: matching
// Puts the caption at the index in the state; one that fades out or is deleted is forgotten.
void CMissionWindow::CloseHudPart(int index, int state) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(this->parts[index]);
	if (part != NULL) {
		part->SetState(state);
		switch ((UINT)state) {
		case CCaption::STATE_FADE_OUT:
		case CCaption::STATE_DELETE:
			this->parts[index] = eACTID_NOTINDEXED;
			break;
		}
	}
}

// Address: 0x00108050
// Status: matching
void CMissionWindow::SetHudPartMask(UINT partIndex, UINT maskBits, BOOL enabled) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(this->parts[partIndex]);
	if (part != NULL) {
		part->SetFlagBits(maskBits, enabled);
	}
}




// Address: 0x00108080
// Status: matching
// Makes (enabled) or takes away the CDirectionArrow of a kind (MARKER_): at the exit named entry
// (the same one is not made again), or at the flag.
void CMissionWindow::SetMarkerPart(int kind, UINT entry, D3DVECTOR * point, int enabled) {
	if (enabled != 0) {
		switch (kind) {
		case MARKER_EXIT:
			if (this->parts[PART_EXITMARKER] != eACTID_NOTINDEXED) {
				if (this->exitName == entry) {
					return;
				}
				// a defect: this sets the state of a CCaption, which the arrow does not read, so the old
				// arrow stays
				ClosePart(this, PART_EXITMARKER, CCaption::STATE_FADE_OUT);
			}
			this->parts[PART_EXITMARKER] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CDirectionArrow(this, this->parts[PART_EXITMARKER], eACTFLAG_SORTED2, this->m_ActID, CDirectionArrow::MODE_EXIT, entry + 15, point);
			this->exitName = entry;
			break;
		case MARKER_FLAG:
			if (this->parts[PART_FLAGMARKER] != eACTID_NOTINDEXED) {
				CActBase * part = g_lpActMan->GetAction(this->parts[PART_FLAGMARKER]);
				if (part != NULL) {
					((CDirectionArrow *)part)->StartFadeOut();
				}
			}
			this->parts[PART_FLAGMARKER] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CDirectionArrow(this, this->parts[PART_FLAGMARKER], eACTFLAG_SORTED2, this->m_ActID, CDirectionArrow::MODE_FLAG, entry, point);
			break;
		}
	} else {
		switch (kind) {
		case MARKER_EXIT:
			if (this->parts[PART_EXITMARKER] != eACTID_NOTINDEXED) {
				CActBase * part = g_lpActMan->GetAction(this->parts[PART_EXITMARKER]);
				if (part != NULL) {
					((CDirectionArrow *)part)->StartFadeOut();
				}
				this->parts[PART_EXITMARKER] = eACTID_NOTINDEXED;
			}
			break;
		case MARKER_FLAG:
			if (this->parts[PART_FLAGMARKER] != eACTID_NOTINDEXED) {
				CActBase * part = g_lpActMan->GetAction(this->parts[PART_FLAGMARKER]);
				if (part != NULL) {
					((CDirectionArrow *)part)->StartFadeOut();
				}
				this->parts[PART_FLAGMARKER] = eACTID_NOTINDEXED;
			}
			break;
		}
	}
}

// Address: 0x00108280
// Status: matching
// Makes the counter of the kind (eWINDOWCOUNTER) and deletes the old one. For the countdown count is its mode;
// the caption of the final lap is made only with eWINDOWPART_LAPS.
void CMissionWindow::MakeCounter(int kind, int count, int total, int unused) {
	switch (kind) {
	case eWINDOWCOUNTER_COUNTDOWN:
		SetDeletePart(&this->parts[17]);
		this->parts[PART_COUNTDOWN] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART17_MIN, eACTID_MISSIONWINDOWPART17_MAX);
		new CCountdown(this, this->parts[PART_COUNTDOWN], eACTFLAG_SORTED2, count, CCountdown::FLAG_TELLS_WINDOW);
		break;
	case eWINDOWCOUNTER_NUMBERPAIR:
		SetDeletePart(&this->parts[12]);
		this->parts[PART_NUMBERPAIR] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART12_MIN, eACTID_MISSIONWINDOWPART12_MAX);
		new CNumberPair(this, this->parts[PART_NUMBERPAIR], eACTFLAG_SORTED2, this->m_ActID, count, total);
		break;
	case eWINDOWCOUNTER_FINALLAP:
		if ((this->partFlags & eWINDOWPART_LAPS) != 0) {
			SetDeletePart(&this->parts[16]);
			this->parts[PART_FINALLAP] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART16_MIN, eACTID_MISSIONWINDOWPART16_MAX);
			new CCaption(this, this->parts[PART_FINALLAP], eACTFLAG_SORTED2, eCAPTION_FINALLAP, NULL, eCAPTIONFLAG_INVIEWPORT | eCAPTIONFLAG_OFWINDOW | eCAPTIONFLAG_ISWINDOWPART, 0x78);
		}
		break;
	}
}

// Address: 0x001084E0
// Status: matching
// Reads a word of the player's data (ePLAYERWORD); -1 for the others. The two speeds are the bits of a float; the
// counts, scores and the number of a popup are the window's own.
int CMissionWindow::GetPlayerWord(int selector) {
	CActBase * camera = g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL) {
		CPlayer * player = (CPlayer *)camera->m_lpParent;
		if (player != NULL) {
			switch (selector) {
			case ePLAYERWORD_STAMINAMAX:
				return player->staminaMax;
			case ePLAYERWORD_STAMINA:
				return player->stamina;
			case ePLAYERWORD_SPEEDMAX: {
				float v = player->maxSkateSpeed;
				return *(int *)&v;
			}
			case ePLAYERWORD_SPEED: {
				float v = player->speedForwards;
				return *(int *)&v;
			}
			case ePLAYERWORD_CANSMAX:
				return player->cansMax;
			case ePLAYERWORD_CANS:
				return player->cans;
			case ePLAYERWORD_SCORE:
				return player->score;
			case ePLAYERWORD_FINISHTIME:
				return player->finishTime;
			case ePLAYERWORD_RANK:
				return player->rank;
			case ePLAYERWORD_LAP:
				return player->lap + 1;
			case ePLAYERWORD_TRICKCOUNT:
				return this->comboCount;
			case ePLAYERWORD_SOULNUMBER:
				return this->numberValue;
			case ePLAYERWORD_ITEM:
				if (player->heldItem == ITEM_NONE && player->cans >= 10) {
					return 0;
				}
				return player->heldItem;
			case ePLAYERWORD_TRICKSCORE:
				return this->trickScore;
			case ePLAYERWORD_MULTIPLIER:
				return this->multiplier;
			case ePLAYERWORD_COMBOSCORE:
				return this->comboScore;
			case ePLAYERWORD_PORTRAIT:
				return g_charPortraitIds[player->charID];
			}
		}
	}
	return -1;
}

// Address: 0x00108640
// Status: matching
// The counterpart of GetPlayerWord, up to the item.
void CMissionWindow::SetPlayerWord(UINT field, int val) {
	CActBase * camera = g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL) {
		CPlayer * player = (CPlayer *)camera->m_lpParent;
		if (player != NULL) {
			switch (field) {
			case ePLAYERWORD_STAMINAMAX:
				player->staminaMax = val;
				return;
			case ePLAYERWORD_STAMINA:
				player->stamina = val;
				return;
			case ePLAYERWORD_SPEEDMAX:
				*(int *)&player->maxSkateSpeed = val;
				return;
			case ePLAYERWORD_SPEED:
				*(int *)&player->speedForwards = val;
				return;
			case ePLAYERWORD_CANSMAX:
				player->cansMax = val;
				return;
			case ePLAYERWORD_CANS:
				player->cans = val;
				return;
			case ePLAYERWORD_SCORE:
				player->score = val;
				return;
			case ePLAYERWORD_FINISHTIME:
				player->finishTime = val;
				return;
			case ePLAYERWORD_RANK:
				player->rank = val;
				return;
			case ePLAYERWORD_LAP:
				player->lap = val - 1;
				return;
			case ePLAYERWORD_TRICKCOUNT:
				player->windowCounter = val;
				return;
			case ePLAYERWORD_SOULNUMBER:
				player->windowNumber = val;
				return;
			case ePLAYERWORD_ITEM:
				player->heldItem = val;
				return;
			}
		}
	}
}

// Address: 0x00108760
// Status: matching
// Makes the window of a player's camera, which is also its parent, and returns the id of the window.
eACTID MakeWindow(CActBase * parent) {
	eACTID id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOW_MIN, eACTID_MISSIONWINDOW_MAX);
	new CMissionWindow(parent, id, eACTFLAG_NONE, parent->m_ActID);
	return id;
}

// Address: 0x001087D0
// Status: matching
// Writes the decimal digits of value to out[0..digits - 1]. The places in front of the first digit get fill;
// digits that do not fit are lost.
void WriteDigits(UINT value, UINT digits, int * out, int fill) {
	UINT rest = value;
	for (UINT i = 0; i < digits; i++) {
		out[i] = fill;
	}
	if (rest == 0) {
		out[digits - 1] = 0;
		return;
	}
	UINT left = digits;
	int * digit = &out[digits - 1];
	do {
		*digit = rest % 10;
		rest /= 10;
		left--;
		digit--;
		if (left <= 0) {
			return;
		}
	} while (rest != 0);
}

// Address: 0x00108820
// Status: matching
// Symbol: ??_GCMissionWindow@@UAEPAXI@Z
// CMissionWindow::`scalar_deleting_destructor', generated with the vtable.
