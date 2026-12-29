/* JSRF Decompilation: JSRF/Mission/CMissionWindow.cpp
Object 0x001074B0-0x001098FF: the class CMissionWindow (vtable 0x001D2020, 0x1708 bytes), the
window of the mission manager (the actions 0x115E-0x1162).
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
		if ((UINT)how >= 6 && (UINT)how <= 7) {
			window->parts[index] = eACTID_NOTINDEXED;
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
// Selects the controller for the camera and leaves all window parts absent.
// The parts loop is intentional: memset emits the same fill with its pointer
// setup and count load reversed. Sprite IDs and lookup keys are reset; their
// kind and other fields retain the original uninitialized contents.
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
    for (int i = 0; i < 24; i++) this->parts[i] = eACTID_NOTINDEXED;
    for (int i = 0; i < 16; i++) {
        this->sprites[i].id = eACTID_NOTINDEXED;
        this->sprites[i].key = -1;
    }
    this->controller = g_activeController;
    CActBase * mission = g_lpActMan->GetAction(eACTID_MISSION);
    // The mission-bin word at 0x1C selects independent controller slots.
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
// Makes the part of the given kind when its flag is set in the word at 0x16AC: 0 the CTrickName (the old
// one is deleted first), 1 the counter CTrickCounter, 2 the CComboScore, 3 the CSoulNumber, which is
// made as a child of the manager 0x1163 (the old one is deleted first). The cases are laid out
// in the order 1, 3, 0, 2.
void CMissionWindow::MakePopupPart(UINT kind) {
	switch (kind) {
	case 1:
		if ((this->partFlags & 0x20000000) != 0 && g_lpActMan->GetAction(this->parts[21]) == NULL) {
			this->parts[21] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART21_MIN, eACTID_MISSIONWINDOWPART21_MAX);
			new CTrickCounter(this, this->parts[21], (eACTFLAG)0x100, 1, this->m_ActID);
		}
		break;
	case 3:
		if ((this->partFlags & 0x100000) != 0) {
			if (g_lpActMan->GetAction(this->parts[23]) != NULL) {
				CActBase * part = g_lpActMan->GetAction(this->parts[23]);
				if (part != NULL) {
					part->SetDelete(part);
					part->SetDeleteChild(part->m_lpChild);
				}
			}
			this->parts[23] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART23_MIN, eACTID_MISSIONWINDOWPART23_MAX);
			new CSoulNumber(g_lpActMan->GetAction(eACTID_MISSIONOVERLAY), this->parts[23], (eACTFLAG)0x100, 3, this->m_ActID);
		}
		break;
	case 0:
		if ((this->partFlags & 0x10000000) != 0) {
			if (g_lpActMan->GetAction(this->parts[20]) != NULL) {
				CActBase * part = g_lpActMan->GetAction(this->parts[20]);
				if (part != NULL) {
					part->SetDelete(part);
					part->SetDeleteChild(part->m_lpChild);
				}
			}
			this->parts[20] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART20_MIN, eACTID_MISSIONWINDOWPART20_MAX);
			new CTrickName(this, this->parts[20], (eACTFLAG)0x100, 0);
		}
		break;
	case 2:
		if ((this->partFlags & 0x100) != 0 && g_lpActMan->GetAction(this->parts[22]) == NULL) {
			this->parts[22] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART22_MIN, eACTID_MISSIONWINDOWPART22_MAX);
			new CComboScore(this, this->parts[22], (eACTFLAG)0x100, 2, this->m_ActID);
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
	if (g_lpActMan->GetAction(this->parts[18]) == NULL && (this->windowFlags & 0x80000000) != 0) {
		return 1;
	}
	return 0;
}

// Address: 0x00107B50
// Status: matching
// The entry that the menu of the window was left with, when the menu is gone and one of the
// bits 0x50000000 is set; otherwise -1.
int CMissionWindow::MenuClosedEntry() {
	if (g_lpActMan->GetAction(this->parts[19]) == NULL && (this->windowFlags & 0x50000000) != 0) {
		return this->menuEntry;
	}
	return -1;
}

inline void CMissionWindow::Exec0UncoveredPause() {
	Exec0Default();
}

// Address: 0x00107B90
// Status: matching
// Closes the clear screen and the menu (their ids are forgotten, the objects close themselves).
void CMissionWindow::CloseClearAndMenu() {
	CActBase * part;
	if (this->parts[18] != eACTID_NOTINDEXED) {
		part = g_lpActMan->GetAction(this->parts[18]);
		if (part != NULL) {
			((CClearScreen *)part)->Close();
		}
		this->parts[18] = eACTID_NOTINDEXED;
	}
	if (this->parts[19] != eACTID_NOTINDEXED) {
		part = g_lpActMan->GetAction(this->parts[19]);
		if (part != NULL) {
			((CMissionEndMenu *)part)->CloseFromOwner();
		}
		this->windowFlags |= 0x10000000;
		this->parts[19] = eACTID_NOTINDEXED;
	}
}

// Address: 0x00107C00
// Status: matching
// Makes a sprite (a CTargetMarker) of the given kind for the given key that follows the point
// (a D3DVECTOR, or 0 for the camera target of the player), unless the list has one for that
// kind and key already. The list is searched from the end for that sprite and for a free place; the
// last free place found (the lowest) is taken. The marker of the kind 1 stays where the point was and is always shown.
void CMissionWindow::AddSprite(UINT key, D3DVECTOR * point, BOOL kind) {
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
	case 1:
		markerFlags = 0xC0000000;
		break;
	}
	if (!found && free != -1) {
		this->sprites[free].kind = kind;
		this->sprites[free].id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWSPRITE_MIN, eACTID_MISSIONWINDOWSPRITE_MAX);
		new CTargetMarker(this, this->sprites[free].id, (eACTFLAG)0x100, this->m_ActID, point, markerFlags);
		this->sprites[free].key = key;
	}
}

// Address: 0x00107D10
// Status: matching
// Deletes the sprites with the given key and kind.
void CMissionWindow::RemoveSprites(UINT key, BOOL kind) {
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
void CMissionWindow::SetSpriteSpeed(UINT key, BOOL fast, BOOL kind) {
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
		if (this->sprites[i].kind == 0 && this->sprites[i].id == id) {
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
	CCanCounter * part = (CCanCounter *)g_lpActMan->GetAction(this->parts[4]);
	if (part != NULL) {
		part->PlayCanAnimation();
	}
}

// Address: 0x00107E60
// Status: matching
void CMissionWindow::StartCanPowerUp(int count) {
	CCanCounter * part = (CCanCounter *)g_lpActMan->GetAction(this->parts[4]);
	if (part != NULL) {
		part->AddCans(count);
	}
}

// Address: 0x00107E80
// Status: matching
// Makes the object CFlyingModel of the given kind: 0 a child of the window (the thrown can), 1 a
// child of the mission (the fall); modelKind (1-4) is its model and throwAngle the angle of the throw.
void CMissionWindow::MakeThrowOrFall(int kind, int modelKind, float throwAngle) {
	switch (kind) {
	case 0:
		new CFlyingModel(this, eACTID_NOTINDEXED, (eACTFLAG)0x200100, this->m_ActID, 0, modelKind, throwAngle);
		break;
	case 1:
		new CFlyingModel(g_lpActMan->GetAction(eACTID_MISSION), eACTID_NOTINDEXED, (eACTFLAG)0x200100, this->m_ActID, 1, modelKind, throwAngle);
		break;
	}
}

// Address: 0x00107F40
// Status: matching
// Adds a model for the draw slot (at most 0x40 per frame): it is drawn with the matrix and
// the depth bias, and the list is emptied afterwards. The colour is not read.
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
	CItemPicture * part = (CItemPicture *)g_lpActMan->GetAction(this->parts[3]);
	if (part != NULL) {
		part->SetRoulette(stop);
	}
}

// Address: 0x00107FE0
// Status: matching
BOOL CMissionWindow::IsItemRouletteDone() {
	CItemPicture * part = (CItemPicture *)g_lpActMan->GetAction(this->parts[3]);
	if (part != NULL) {
		return part->IsRouletteIdle();
	}
	return TRUE;
}

// Address: 0x00108000
// Status: matching
// Tells the CCaption with the given index to close (the way state says); after the
// states 6 and 7 it is gone and forgotten.
void CMissionWindow::CloseHudPart(int index, int state) {
	CCaption * part = (CCaption *)g_lpActMan->GetAction(this->parts[index]);
	if (part != NULL) {
		part->SetState(state);
		if ((UINT)state >= 6 && (UINT)state <= 7) {
			this->parts[index] = eACTID_NOTINDEXED;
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

extern ePLAYERCHARID g_charPortraitIds[24];

// The inline copy of CloseHudPart (the window, the index of the part, how it closes).


// The inline copy of SetHudPartMask (the window, the index of the part, the mask bits, on or off).


// Address: 0x00108080
// Status: matching
// Closing the old part 9 is the inline copy of CloseHudPart (ClosePart): written out directly,
// VC7 keeps parts[9] in eax from the test to the GetAction call; the original compares it in
// memory and reloads it.
// Makes (enabled != 0) or takes away the CDirectionArrow of the given kind (0 the part with the
// index 9, whose entry is kept in 0x16A8 so that the same entry is not made again; 1 the
// part with the index 15), at the given point (a D3DVECTOR, or 0). Closing the part 9 before it
// is made again goes through CCaption::SetState (the original mixes the two classes up).
void CMissionWindow::SetMarkerPart(int kind, UINT entry, D3DVECTOR * point, int enabled) {
	if (enabled != 0) {
		switch (kind) {
		case 0:
			if (this->parts[9] != eACTID_NOTINDEXED) {
				if (this->exitName == entry) {
					return;
				}
				ClosePart(this, 9, 6);
			}
			this->parts[9] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CDirectionArrow(this, this->parts[9], (eACTFLAG)0x100, this->m_ActID, 0, entry + 15, point);
			this->exitName = entry;
			break;
		case 1:
			if (this->parts[15] != eACTID_NOTINDEXED) {
				CActBase * part = g_lpActMan->GetAction(this->parts[15]);
				if (part != NULL) {
					((CDirectionArrow *)part)->StartFadeOut();
				}
			}
			this->parts[15] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONOVERLAYCHILD_MIN, eACTID_MISSIONOVERLAYCHILD_MAX);
			new CDirectionArrow(this, this->parts[15], (eACTFLAG)0x100, this->m_ActID, 1, entry, point);
			break;
		}
	} else {
		switch (kind) {
		case 0:
			if (this->parts[9] != eACTID_NOTINDEXED) {
				CActBase * part = g_lpActMan->GetAction(this->parts[9]);
				if (part != NULL) {
					((CDirectionArrow *)part)->StartFadeOut();
				}
				this->parts[9] = eACTID_NOTINDEXED;
			}
			break;
		case 1:
			if (this->parts[15] != eACTID_NOTINDEXED) {
				CActBase * part = g_lpActMan->GetAction(this->parts[15]);
				if (part != NULL) {
					((CDirectionArrow *)part)->StartFadeOut();
				}
				this->parts[15] = eACTID_NOTINDEXED;
			}
			break;
		}
	}
}

// Address: 0x00108280
// Status: matching
// Makes the counter part of the given kind (the old one is deleted first): 0 the CCountdown with count as its
// mode, 1 the CNumberPair with the values count and total (as its constructor takes them), 2 a
// CCaption of the type 0x2C, only while the flag 0x10000 of the word at 0x16AC is set.
void CMissionWindow::MakeCounter(int kind, int count, int total, int unused) {
	switch (kind) {
	case 0:
		SetDeletePart(&this->parts[17]);
		this->parts[17] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART17_MIN, eACTID_MISSIONWINDOWPART17_MAX);
		new CCountdown(this, this->parts[17], (eACTFLAG)0x100, count, 0x80000000);
		break;
	case 1:
		SetDeletePart(&this->parts[12]);
		this->parts[12] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART12_MIN, eACTID_MISSIONWINDOWPART12_MAX);
		new CNumberPair(this, this->parts[12], (eACTFLAG)0x100, this->m_ActID, count, total);
		break;
	case 2:
		if ((this->partFlags & 0x10000) != 0) {
			SetDeletePart(&this->parts[16]);
			this->parts[16] = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOWPART16_MIN, eACTID_MISSIONWINDOWPART16_MAX);
			new CCaption(this, this->parts[16], (eACTFLAG)0x100, 0x2C, NULL, 0x19000000, 0x78);
		}
		break;
	}
}

// Address: 0x001084E0
// Status: matching
// Reads a word of the data of the player (the parent of the camera) by number: the status of the
// HUD (0-9, 12), a word of the window (10, 11, 13-15) or the character (16). -1 for the others.
// Selectors 2 and 3 return float bits through eax, not an integer conversion.
// The number 9 is stored by SetPlayerWord as one less.
int CMissionWindow::GetPlayerWord(int selector) {
	CActBase * camera = g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL) {
		CPlayer * player = (CPlayer *)camera->m_lpParent;
		if (player != NULL) {
			switch (selector) {
			case 0:
				return player->staminaMax;
			case 1:
				return player->stamina;
			case 2: {
				float v = player->maxSkateSpeed;
				return *(int *)&v;
			}
			case 3: {
				float v = player->speedForwards;
				return *(int *)&v;
			}
			case 4:
				return player->cansMax;
			case 5:
				return player->cans;
			case 6:
				return player->score;
			case 7:
				return player->finishTime;
			case 8:
				return player->rank;
			case 9:
				return player->lap + 1;
			case 10:
				return this->comboCount;
			case 11:
				return this->numberValue;
			case 12:
				if (player->heldItem == -1 && player->cans >= 10) {
					return 0;
				}
				return player->heldItem;
			case 13:
				return this->trickScore;
			case 14:
				return this->multiplier;
			case 15:
				return this->comboScore;
			case 16:
				return g_charPortraitIds[player->charID];
			}
		}
	}
	return -1;
}

// Address: 0x00108640
// Status: matching
// Sets a word of the data of the player by number (the counterpart of GetPlayerWord for 0-12).
void CMissionWindow::SetPlayerWord(UINT field, int val) {
	CActBase * camera = g_lpActMan->GetAction(this->cameraId);
	if (camera != NULL) {
		CPlayer * player = (CPlayer *)camera->m_lpParent;
		if (player != NULL) {
			switch (field) {
			case 0:
				player->staminaMax = val;
				return;
			case 1:
				player->stamina = val;
				return;
			case 2:
				*(int *)&player->maxSkateSpeed = val;
				return;
			case 3:
				*(int *)&player->speedForwards = val;
				return;
			case 4:
				player->cansMax = val;
				return;
			case 5:
				player->cans = val;
				return;
			case 6:
				player->score = val;
				return;
			case 7:
				player->finishTime = val;
				return;
			case 8:
				player->rank = val;
				return;
			case 9:
				player->lap = val - 1;
				return;
			case 10:
				player->windowCounter = val;
				return;
			case 11:
				player->windowNumber = val;
				return;
			case 12:
				player->heldItem = val;
				return;
			}
		}
	}
}

// Address: 0x00108760
// Status: matching
// Makes a window (the ids 0x115E-0x1162) for the parent, which is also the camera object of the
// window (its id is stored at 0x16B8), and returns the id of the window.
eACTID MakeWindow(CActBase * parent) {
	eACTID id = (eACTID)g_lpActMan->GetFreeActionID(eACTID_MISSIONWINDOW_MIN, eACTID_MISSIONWINDOW_MAX);
	new CMissionWindow(parent, id, eACTFLAG_NONE, parent->m_ActID);
	return id;
}

// Address: 0x001087D0
// Status: matching
// The copy of value in a local keeps it in edx from entry (the original loads it first).
// Writes the decimal digits of value into out[0..digits-1], most significant first, the places in
// front of the first digit with fill (value 0 gives a single 0 in the last place; digits that do
// not fit are lost).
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
// Compiler-generated scalar deleting destructor.
