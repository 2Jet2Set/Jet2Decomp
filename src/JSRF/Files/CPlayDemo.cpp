/* JSRF Decompilation: JSRF/Files/CPlayDemo.cpp
CPlayDemo, which plays the demos of the title screen and the ending, with its camera CDemoCamera, and
CUncoveredPauseMenu.
*/

#include "../Menu/CUncoveredPauseMenu.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Stage/CStageRegions.hpp"
#include "Files.hpp"
#include "../Core/KeyframeAnimation.hpp"
#include "../Mission/CMission.hpp"
#include "../Sound/CTrtADXStreamManagerXbox.hpp"

// Address: 0x0007AB40
// Status: matching
// Opens (30 frames), fades the strings in, reads the input and pulses the highlight, fades from one selection
// to the next, fades out and closes.
void CUncoveredPauseMenu::Exec0UncoveredPause() {
	switch (this->state) {
	case STATE_NEW:
		this->selection = 1;
	case STATE_OPENS:
		this->frame += 1.0f;
		if (!(this->frame < 30.0f)) {
			this->frame = 29.0f;
			this->state = STATE_FADES_IN;
			this->alpha = 0;
		}
		break;
	case STATE_FADES_IN:
		this->alpha -= (UINT)((UINT)(0xFF - this->alpha) * -0.5f);
		if (this->alpha >= 0xFA) {
			this->state = STATE_READS_INPUT;
		}
		break;
	case STATE_READS_INPUT:
		if (!this->ShowReconnectMessage()) {
			if (this->mode == 0) {
				this->ReadInput();
			} else {
				this->ReadAllControllers();
			}
			this->angle += DegreesToAngle(90.0f) / 20;
			this->highlight[this->selection] = 0x3F - (int)((Cos(this->angle) + 1.0f) * -96.0f);
			this->highlight[this->selection] = ClampUnsigned(this->highlight[this->selection], 0, 0xFF);
		}
		break;
	case STATE_MOVES_SELECTION:
		this->fade += 0.1f;
		this->alpha = LerpColour(0xFF, 0, this->fade);
		this->alphaNext = LerpColour(0, 0xFF, this->fade);
		if (this->fade >= 1.0f) {
			this->state = STATE_READS_INPUT;
			this->selection = this->selectionNext;
			this->selectionNext = 0;
			this->fade = 0.0f;
			this->alphaNext = 0;
			this->alpha = 0xFF;
		}
		break;
	case STATE_FADES_OUT:
		this->alpha -= (UINT)(this->alpha * 0.5f);
		if (this->alpha < 10) {
			this->alpha = 0;
			this->state = STATE_CLOSES;
		}
		break;
	case STATE_CLOSES:
		this->frame -= 1.0f;
		if (this->frame <= 0.0f) {
			this->frame = 0.0f;
			this->state = STATE_ENDS;
		}
		break;
	case STATE_WAITS_FOR_MESSAGE:
		if (IsMessageBoxAbsent()) {
			this->state = STATE_READS_INPUT;
		}
		break;
	case STATE_ENDS:
		this->SetDelete(this);
		this->SetDeleteChild(this->m_lpChild);
		break;
	}
}

// Address: 0x0007AE10
// Status: matching
CPlayDemo::CPlayDemo(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DWORD unused) : CActBase(lpParent, ActID, ActFlag) {
	if (g_lpActMan->GetGlobal(eGLOBAL_ISENDING)) {
		this->file = (LoadedDemo *)FileGet(eFILETYPE_ENDING, 0, eENDINGDATA_DEMO, 0);
		this->faded = TRUE;
	} else {
		this->file = (LoadedDemo *)FileGet(eFILETYPE_TITLE, 0, eTITLEDATA_DEMO, 0);
		this->faded = FALSE;
		g_lpActMan->SetGlobal(eGLOBAL_CHARID_P1, this->file->charIds[0] - 1);
		g_lpActMan->SetGlobal(eGLOBAL_CHARID_P2, this->file->charIds[1] - 1);
		g_lpActMan->SetGlobal(eGLOBAL_CHARID_P3, this->file->charIds[2] - 1);
		g_lpActMan->SetGlobal(eGLOBAL_CHARID_P4, this->file->charIds[3] - 1);
	}
	g_lpActMan->SetGlobal(eGLOBAL_CHAPTER, this->file->bytes[1]);
	g_lpActMan->SetGlobal(eGLOBAL_MISSIONDIGITS34, this->file->missionCode & 0xFF);
	MissionCreate(g_lpActMan->GetGlobal(eGLOBAL_CHAPTER), g_lpActMan->GetGlobal(eGLOBAL_MISSIONDIGITS34), FALSE);
	this->index = 0;
	this->timer = 0;
	this->first = TRUE;
	this->loading = TRUE;
	this->waiting = TRUE;
}

// Address: 0x0007B830
// Status: matching
// CPlayDemo::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0007B850
// Status: matching
CDemoCamera::CDemoCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, DemoCamEntry * entries, DWORD entryCount) : CDrawBase(lpParent, ActID, ActFlag) {
	this->entries = entries;
	this->entry = 0;
	this->entryFrame = 0;
	this->keyTime = 0;
	this->ready = FALSE;
	this->entryCount = entryCount;
}

// Address: 0x0007B8B0
// Status: matching
// CDemoCamera::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0007B8D0
// Status: matching
// Waits for the mission to load and the music to start, then runs the entries of the demo file. Each gives
// the four players their recordings, sets up the mission and puts a camera over it for its frames; the first
// also makes the title, or the pictures of the ending. The screen fades to black in the last second.
void CPlayDemo::Exec0Default() {
	UINT i;
	CActBase * act;
	if (this->waiting) {
		if (this->loading) {
			if (IsMissionLoaded()) {
				this->loading = FALSE;
				if (g_lpActMan->GetGlobal(eGLOBAL_ISENDING)) {
					setMusic(eSONG_ENDING_S, 0);
				} else {
					setMusic(eSONG_TITLE, 0);
				}
			}
		} else if (GetMusicState() == eSTREAMSTATE_PLAYS) {
			this->waiting = FALSE;
		}
		return;
	}
	if (this->timer > 0) {
		if (--this->timer == 0) {
			act = g_lpActMan->GetAction(eACTID_MISSION);
			if (act != NULL) {
				act->SetDelete(act);
				act->SetDeleteChild(act->m_lpChild);
			}
			act = g_lpActMan->GetAction(eACTID_DEMOCAMERA);
			if (act != NULL) {
				act->SetDelete(act);
				act->SetDeleteChild(act->m_lpChild);
			}
		} else if (this->index == this->file->count && this->timer <= 60 && !this->faded) {
			SetFadeEndColour(0xFF000000, 1/60.f);
			this->faded = TRUE;
		}
		return;
	}
	if (this->index < this->file->count) {
		g_lpActMan->SetGlobal(eGLOBAL_KEYRECORDSSET, 1);
		for (i = 0; i < 4; i++) {
			g_lpActMan->SetGlobal((eGLOBAL)(eGLOBAL_KEYRECORD_BASE + i), (DWORD)this->file->entries[this->index].players[i]);
		}
		this->timer = this->file->entries[this->index].frames;
		if (this->first) {
			setupMssnFromBin(FALSE);
		} else {
			MissionCreate(g_lpActMan->GetGlobal(eGLOBAL_CHAPTER), g_lpActMan->GetGlobal(eGLOBAL_MISSIONDIGITS34), FALSE);
			setupMssnFromBin(TRUE);
		}
		new CDemoCamera(this, eACTID_DEMOCAMERA, eACTFLAG_CAMERA, this->file->entries[this->index].cameras, this->file->entries[this->index].cameraCount);
		if (this->first) {
			if (g_lpActMan->GetGlobal(eGLOBAL_ISENDING)) {
				new CEndingPicturesParent(this, eACTID_ENDINGPICTURESPARENT, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST));
			} else if (g_lpActMan->GetGlobal(eGLOBAL_DEMOWITHOUTTITLE) == 0) {
				new CTitleScreenHost(this, eACTID_TITLESCREENHOST, (eACTFLAG)(eACTFLAG_CAMERA | eACTFLAG_NODRAWLIST | eACTFLAG_DRAWLAST));
			}
			this->first = FALSE;
		}
		this->index++;
		return;
	}
	act = g_lpActMan->GetAction(eACTID_PLAYERSLOTS);
	if (act != NULL) {
		act->SetDelete(act);
		act->SetDeleteChild(act->m_lpChild);
	}
	this->SetDelete(this);
	this->SetDeleteChild(this->m_lpChild);
}

// Address: 0x0007AF70
// Status: matching
CPlayDemo::~CPlayDemo() {
}

// Address: 0x0007AF80
// Status: matching
CDemoCamera::~CDemoCamera() {
}

// Address: 0x0007AF90
// Status: matching
// Puts the camera at the current entry of the path: its own eye and target, or what the animation in keys
// gives. Modes 0 to 3 name a player. The camera looks 12 units above the middle of the players it looks at.
#define ENTRY (this->entries[this->entry])
#define PLAYER_ID(manager, slot) (((CPlayerSlots *)(manager))->stateIDs[slot])
#define PLAYER_POS(act) (&((CPlayer *)(act))->position.x)
void CDemoCamera::Exec0Default() {
	DemoCameraPose camera;
	D3DVECTOR sum;
	UINT counted;
	UINT mask;
	BOOL average;
	BOOL averaged;
	BOOL followed;
	BOOL followedOk;

	this->ready = FALSE;
	this->SaveLastCamera();
	camera = ENTRY.pose;
	counted = 0;
	mask = 0;
	average = FALSE;
	averaged = FALSE;
	followed = FALSE;
	followedOk = FALSE;
	PushIdentityMatrix();

	if (ENTRY.mode < 4) {
		followed = TRUE;
		CActBase * manager = g_lpActMan->GetAction(eACTID_PLAYERSLOTS);
		if (manager) {
			CActBase * player = g_lpActMan->GetAction(PLAYER_ID(manager, ENTRY.mode));
			if (player) {
				CActBase * target = g_lpActMan->GetAction(((CPlayerInput *)player)->childActID);
				if (target) {
					if (ENTRY.flags & eDEMOCAMFLAG_ATPLAYER) TranslateCoord(PLAYER_POS(target));
					if (ENTRY.flags & eDEMOCAMFLAG_SHADOWS) g_lpActMan->EnableDemoShadows();
					if (ENTRY.flags & 8) {
						__asm nop   // the original has only a nop here
					}
					if (ENTRY.flags & eDEMOCAMFLAG_TURNS) RotateY(((CPlayer *)target)->angles[1]);
					followedOk = TRUE;
				}
			}
		}
	}

	if (ENTRY.keys) {
		if (ENTRY.flags & eDEMOCAMFLAG_REPEATS) {
			float length = (float)ENTRY.keys->frames;
			if (length <= this->keyTime) this->keyTime -= length;
		} else {
			float last = (float)(ENTRY.keys->frames - 1);
			if (last <= this->keyTime) this->keyTime = last;
		}
		CameraBlock in;
		in.position.x = ENTRY.pose.eye.x;
		in.position.y = ENTRY.pose.eye.y;
		in.position.z = ENTRY.pose.eye.z;
		in.target.x = ENTRY.pose.target.x - ENTRY.pose.eye.x;
		in.target.y = ENTRY.pose.target.y - ENTRY.pose.eye.y;
		in.target.z = ENTRY.pose.target.z - ENTRY.pose.eye.z;
		in.roll = ENTRY.pose.roll;
		in.fov = ENTRY.pose.fov;
		CameraBlock out;
		SampleCameraAnim(&in, ENTRY.keys, this->keyTime, &out);
		camera.eye.x    = out.position.x;
		camera.eye.y    = out.position.y;
		camera.eye.z    = out.position.z;
		camera.target.x = out.target.x;
		camera.target.y = out.target.y;
		camera.target.z = out.target.z;
		camera.fov = out.fov;
		camera.roll = out.roll;
		this->keyTime += 0.5f;
	} else {
		TransformVertex(&camera.eye.x, &ENTRY.pose.eye.x);
		TransformVertex(&camera.target.x, &ENTRY.pose.target.x);
	}

	if (ENTRY.flags & (eDEMOCAMFLAG_LOOKSATP1 | eDEMOCAMFLAG_LOOKSATP2 | eDEMOCAMFLAG_LOOKSATP3 | eDEMOCAMFLAG_LOOKSATP4)) {
		average = TRUE;
		mask = 0;
		sum.x = 0;
		sum.y = 0;
		sum.z = 0;
		counted = 0;
		CActBase * manager = g_lpActMan->GetAction(eACTID_PLAYERSLOTS);
		if (manager) {
			if (ENTRY.flags & eDEMOCAMFLAG_LOOKSATP1) {
				CActBase * player = g_lpActMan->GetAction(PLAYER_ID(manager, 0));
				if (player) {
					CActBase * target = g_lpActMan->GetAction(((CPlayerInput *)player)->childActID);
					if (target) {
						sum.x = PLAYER_POS(target)[0];
						sum.y = PLAYER_POS(target)[1];
						sum.z = PLAYER_POS(target)[2];
						counted = 1;
						mask = eDEMOCAMFLAG_LOOKSATP1;
					}
				}
			}
			if (ENTRY.flags & eDEMOCAMFLAG_LOOKSATP2) {
				CActBase * player = g_lpActMan->GetAction(PLAYER_ID(manager, 1));
				if (player) {
					CActBase * target = g_lpActMan->GetAction(((CPlayerInput *)player)->childActID);
					if (target) {
						counted++;
						mask |= eDEMOCAMFLAG_LOOKSATP2;
						sum.x += PLAYER_POS(target)[0];
						sum.y += PLAYER_POS(target)[1];
						sum.z += PLAYER_POS(target)[2];
					}
				}
			}
			if (ENTRY.flags & eDEMOCAMFLAG_LOOKSATP3) {
				CActBase * player = g_lpActMan->GetAction(PLAYER_ID(manager, 2));
				if (player) {
					CActBase * target = g_lpActMan->GetAction(((CPlayerInput *)player)->childActID);
					if (target) {
						counted++;
						mask |= eDEMOCAMFLAG_LOOKSATP3;
						sum.x += PLAYER_POS(target)[0];
						sum.y += PLAYER_POS(target)[1];
						sum.z += PLAYER_POS(target)[2];
					}
				}
			}
			if (ENTRY.flags & eDEMOCAMFLAG_LOOKSATP4) {
				CActBase * player = g_lpActMan->GetAction(PLAYER_ID(manager, 3));
				if (player) {
					CActBase * target = g_lpActMan->GetAction(((CPlayerInput *)player)->childActID);
					if (target) {
						counted++;
						mask |= eDEMOCAMFLAG_LOOKSATP4;
						sum.x += PLAYER_POS(target)[0];
						sum.y += PLAYER_POS(target)[1];
						sum.z += PLAYER_POS(target)[2];
					}
				}
			}
			if (mask == (ENTRY.flags & (eDEMOCAMFLAG_LOOKSATP1 | eDEMOCAMFLAG_LOOKSATP2 | eDEMOCAMFLAG_LOOKSATP3 | eDEMOCAMFLAG_LOOKSATP4))) averaged = TRUE;
			if (counted > 0) {
				float scale = 1.0f / (float)counted;
				camera.target.x = sum.x * scale;
				camera.target.y = sum.y * scale;
				camera.target.z = sum.z * scale;
				camera.target.y += 12.0f;
			}
		}
	}
	PopMatrix();

	this->ready = TRUE;
	if (average && !averaged) this->ready = FALSE;
	if (followed && !followedOk) this->ready = FALSE;
	this->pose = camera;

	this->entryFrame++;
	while (this->entryFrame > ENTRY.frames) {
		if (this->entry < this->entryCount - 1) {
			this->entry++;
			this->keyTime = 0;
		} else {
			this->entry = this->entryCount - 1;
			break;
		}
	}

	this->cameraPosition.x = this->pose.eye.x;
	this->cameraPosition.y = this->pose.eye.y;
	this->cameraPosition.z = this->pose.eye.z;
	this->cameraTarget.x = this->pose.target.x;
	this->cameraTarget.y = this->pose.target.y;
	this->cameraTarget.z = this->pose.target.z;
	this->cameraFov = this->pose.fov;
	this->cameraRoll = this->pose.roll;
}
#undef ENTRY
#undef PLAYER_ID
#undef PLAYER_POS

// Address: 0x0007B750
// Status: matching
// Draws the scene from this camera, unless it has no place this frame.
void CDemoCamera::DrawListDefault(unsigned phase) {
	D3DRECT viewport = { 0, 0, 640, 480 };
	this->getParentAction();
	if (phase == eDRAWPHASE_CAMERA && this->ready) {
		if (g_texIndex != -1) {
			g_texIndex = -1;
			g_pMGameGLInterface->setRenderTargetFromArray(-1);
		}
		g_pMGameGLInterface->setViewport(&viewport);
		g_pMGameGLInterface->SetProjection(this->pose.fov, 1.0f, 5000.0f);
		LookAt(&this->pose.eye.x, &this->pose.target.x, this->pose.roll);
		g_stageRegions.UpdateVisibleRegions(&this->cameraPosition);
		g_lightStack.LoadLightSettings(&this->cameraPosition);
		g_lightStack.ApplyPartLights(FALSE);
		g_lpActMan->DrawChildren();
	}
}

