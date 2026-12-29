/* JSRF Decompilation: JSRF/Mission/MissionWindowInterface.cpp
The functions that reach a CMissionWindow by its action id; for an id outside the range they do nothing.
*/

#include "MissionWindowInterface.hpp"
#include "CTalkEvent.hpp"   // PlayerCamera
#include "../Hud/MessageWindowCalls.hpp"   // SetOverlayObjects, ShowOverlay
#include "../Stage/CPointRegistry.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Hud/CSpriteChild.hpp"

// Address: 0x00106B90
// Status: matching
void __cdecl SetWindowPartFlags(UINT ActID, UINT mask, int on) {
	CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX && window != NULL) {
		window->SetPartFlags(mask, on);
	}
}

// Address: 0x00106BD0
// Status: matching
void __cdecl SetWindowParts(UINT ActID, UINT mask, int make) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->SetParts(mask, make);
		}
	}
}

// Address: 0x00106C10
// Status: matching
// Shows the sign of an exit, or takes it away: a marker with the exit's name, or the caption of the disc
// for an entry that has none.
void __cdecl SetWindowExitName(UINT ActID, UINT entry, D3DVECTOR * point, int on) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (on != 0) {
			if (entry < 0x17) {
				if (window == NULL) {
					return;
				}
				window->SetMarkerPart(CMissionWindow::MARKER_EXIT, entry, point, on);
			} else {
				SetWindowParts(ActID, eWINDOWPART_DISC, on);
			}
			if (window != NULL) {
				window->windowFlags |= CMissionWindow::WINDOW_EXIT_SHOWN;
				window->SetCaptionFlags(CMissionWindow::PART_WRONGWAY, CCaption::DRAW_FADES_OUT, TRUE);
			}
		} else {
			if (window != NULL) {
				window->SetMarkerPart(CMissionWindow::MARKER_EXIT, entry, point, 0);
				window->windowFlags &= ~CMissionWindow::WINDOW_EXIT_SHOWN;
				window->SetCaptionFlags(CMissionWindow::PART_WRONGWAY, CCaption::DRAW_FADES_OUT, FALSE);
				window->SetCaptionFlags(CMissionWindow::PART_WRONGWAY, CCaption::DRAW_FADES_IN, TRUE);
			}
			SetWindowParts(ActID, eWINDOWPART_DISC, 0);
		}
	}
}

// Address: 0x00106D00
// Status: matching
void __cdecl SetWindowFlagMarker(UINT ActID, D3DVECTOR * point, int on) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->SetMarkerPart(CMissionWindow::MARKER_FLAG, 0, point, on);
		}
	}
}

// Address: 0x00106D40
// Status: matching
void __cdecl MakeWindowCounter(UINT ActID, int part, int count, int total, int unused) {
	CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX && window != NULL) {
		window->MakeCounter(part, count, total, unused);
	}
}

// Address: 0x00106D90
// Status: matching
// Passes the figures of the mission (the block that CMission::FillMissionStats fills) to the window:
// the tags if the window shows eWINDOWPART_TAGSDONE, the objects if eWINDOWPART_OBJECTSBEATEN.
void __cdecl SetWindowMissionFigures(UINT ActID, UINT mode) {
	MissionStats block;
	CMission * mission = (CMission *)g_lpActMan->GetAction(eACTID_MISSION);
	if (mission != NULL) {
		mission->FillMissionStats(&block);
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX && window != NULL) {
			switch (mode) {
			case eWINDOWFIGURES_TAGS:
				if (window->partFlags & eWINDOWPART_TAGSDONE) {
					window->MakeCounter(eWINDOWCOUNTER_NUMBERPAIR, block.finishedTags, block.totalTags, 0);
				}
				break;
			case eWINDOWFIGURES_OBJECTS:
				if (window->partFlags & eWINDOWPART_OBJECTSBEATEN) {
					window->MakeCounter(eWINDOWCOUNTER_NUMBERPAIR, block.extraDefeated + block.objectsDefeated, block.objectsTotal, 0);
				}
				break;
			}
		}
	}
}

// Address: 0x00106E50
// Status: matching
// Stores the values of a popup, which has words of its own for them, and makes it.
void __cdecl ShowWindowPopup(UINT ActID, UINT type, int first, int second, int third) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			switch (type) {
			case eWINDOWPOPUP_TRICKNAME:
				window->trick = first;
				window->trickKind = second;
				break;
			case eWINDOWPOPUP_TRICKCOUNTER:
				window->comboCount = first;
				break;
			case eWINDOWPOPUP_COMBOSCORE:
				window->trickScore = first;
				window->multiplier = second;
				window->comboScore = third;
				break;
			case eWINDOWPOPUP_SOULNUMBER:
				window->numberValue = first;
				break;
			}
			window->MakePopupPart(type);
		}
	}
}

// Address: 0x00106F10
// Status: matching
void __cdecl ShowWindowClearScreen(UINT ActID, UINT clearType) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->ShowClearScreen(clearType);
		}
	}
}

// Address: 0x00106F40
// Status: matching
void __cdecl ShowWindowMenu(UINT ActID, int kind) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->ShowMenu(kind);
		}
	}
}

// Address: 0x00106F70
// Status: matching
int __cdecl IsWindowClearScreenGone(UINT ActID) {
	int result = 0;
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			result = window->IsClearScreenGone();
		}
		return result;
	}
	return 0;
}

// Address: 0x00106FB0
// Status: matching
int __cdecl WindowMenuSelection(UINT windowID) {
	int result = 0;
	if (windowID >= eACTID_MISSIONWINDOW_MIN && windowID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)windowID);
		if (window != NULL) {
			result = window->MenuClosedEntry();
		}
		return result;
	}
	return 0;
}

// Address: 0x00106FF0
// Status: matching
// Points the window of the player playerId (0x4C-0x4F) at the point key of g_pointRegistry:
// operation (eWINDOWSPRITE) picks the call.
void __cdecl UpdatePlayerWindowSprite(UINT playerId, UINT key, UINT operation) {
	if (playerId >= 0x4C && playerId <= 0x4F) {
		CActBase * player = g_lpActMan->GetAction((eACTID)playerId);
		if (player != NULL) {
			CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction(((PlayerCamera *)player)->windowID);
			if (window != NULL) {
				struct RegisteredPoint * point = g_pointRegistry.FindPoint(key);
				if (point != NULL) {
					switch (operation) {
					case eWINDOWSPRITE_ADD:
						window->AddSprite(key, (D3DVECTOR *)point, CMissionWindow::SPRITE_POINT);
						break;
					case eWINDOWSPRITE_FAST:
						window->SetSpriteSpeed(key, TRUE, CMissionWindow::SPRITE_POINT);
						break;
					case eWINDOWSPRITE_SLOW:
						window->SetSpriteSpeed(key, FALSE, CMissionWindow::SPRITE_POINT);
						break;
					case eWINDOWSPRITE_REMOVE:
						window->RemoveSprites(key, CMissionWindow::SPRITE_POINT);
						break;
					}
				}
			}
		}
	}
}

// Address: 0x001070A0
// Status: matching
// The same four calls as UpdatePlayerWindowSprite, with a point given by the caller and sprites that stay there.
void __cdecl UpdateWindowSprite(UINT ActID, UINT key, D3DVECTOR * point, UINT operation) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			switch (operation) {
			case eWINDOWSPRITE_ADD:
				window->AddSprite(key, point, CMissionWindow::SPRITE_MARK);
				break;
			case eWINDOWSPRITE_FAST:
				window->SetSpriteSpeed(key, TRUE, CMissionWindow::SPRITE_MARK);
				break;
			case eWINDOWSPRITE_SLOW:
				window->SetSpriteSpeed(key, FALSE, CMissionWindow::SPRITE_MARK);
				break;
			case eWINDOWSPRITE_REMOVE:
				window->RemoveSprites(key, CMissionWindow::SPRITE_MARK);
				break;
			}
		}
	}
}

// Address: 0x00107130
// Status: matching
void __cdecl StartWindowCanAnimation(UINT ActID) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->StartCanAnimation();
		}
	}
}

// Address: 0x00107160
// Status: matching
void __cdecl AddWindowCans(UINT ActID, int count) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->AddCans(count);
		}
	}
}

// Address: 0x00107190
// Status: matching
// A static member of PlayerCamera (PlayerHelpers calls it as such: it shows the
// can count); it does not use the camera.
void PlayerCamera::SetWindowSprayCans(eACTID overlay, int cans) {
	if ((UINT)overlay >= eACTID_MISSIONWINDOW_MIN && (UINT)overlay <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction(overlay);
		if (window != NULL) {
			window->SetSprayCans(cans);
		}
	}
}

// Address: 0x001071C0
// Status: matching
void __cdecl MakeWindowThrowOrFall(UINT ActID, int type, int modelKind, float throwAngle) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->MakeThrowOrFall(type, modelKind, throwAngle);
		}
	}
}

// Address: 0x00107200
// Status: matching
void __cdecl SetWindowItemRoulette(UINT ActID, int stop) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->SetItemRoulette(stop);
		}
	}
}

// Address: 0x00107230
// Status: matching
// Without a window (id out of range, or no action) the answer is 1.
BOOL __cdecl IsWindowItemRouletteDone(UINT ActID) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			return window->IsItemRouletteDone();
		}
	}
	return TRUE;
}

// Address: 0x00107260
// Status: matching
// Shows a countdown in the window of a player: args[0] is the player (0-3), args[1] the mode (0-2).
void ShowPlayerCountdown(CmdArg * args) {
	CActBase * player = g_lpActMan->GetAction((eACTID)(args[0].i + eACTID_PLAYERINPUT_MIN));
	if (player != NULL) {
		CActBase * camera = g_lpActMan->GetAction(((CPlayerInput *)player)->cameraActID);
		if (camera != NULL && (UINT)args[1].i <= 2) {
			MakeWindowCounter(((PlayerCamera *)camera)->windowID, eWINDOWCOUNTER_COUNTDOWN, args[1].i, 0, -1);
		}
	}
}

// Address: 0x001072B0
// Status: matching
// Shows or hides the caption of the disc in the window of a player (args[0]); only for args[1] 0.
void __cdecl SetPlayerDisc(CmdArg * args, int flag) {
	CActBase * player = g_lpActMan->GetAction((eACTID)(args[0].i + eACTID_PLAYERINPUT_MIN));
	if (player != NULL) {
		CActBase * camera = g_lpActMan->GetAction(((CPlayerInput *)player)->cameraActID);
		if (camera != NULL && args[1].i == 0) {
			if (flag != 0) {
				SetWindowParts(((PlayerCamera *)camera)->windowID, eWINDOWPART_DISC, 1);
				return;
			}
			SetWindowParts(((PlayerCamera *)camera)->windowID, eWINDOWPART_DISC, 0);
		}
	}
}

// Address: 0x00107320
// Status: matching
void ScriptShowOverlay(CmdArg * lpArg) {
	ShowOverlay((eOVERLAY)lpArg->i, 0, 0, -1);
}

// Address: 0x00107340
// Status: matching
// A script command that turns an element of the screen on or off, by args[0].
void __cdecl SetScreenElement(CmdArg * args, int flag) {
	switch (args[0].i) {
	case 0:
		if (flag != 0) {
			OpenBars((float)(UINT)args[1].i);
			return;
		}
		CloseBars((float)(UINT)args[1].i);
		return;
	case 1:
		if (flag != 0) {
			SetFadeEndColour(0xFF000000, (1.0f / 60.0f));
			return;
		}
		SetFadeEndColour(0, (1.0f / 60.0f));
		return;
	case 2:
		SetOverlayObjects(eOVERLAYOBJECT_BADGES4, 0, flag);
		return;
	case 3:
		SetOverlayObjects(eOVERLAYOBJECT_BADGES3, 0, flag);
		return;
	case 4:
		SetOverlayObjects(eOVERLAYOBJECT_LAPMARKERS2, 0, flag);
		return;
	case 5:
		SetOverlayObjects(eOVERLAYOBJECT_RACEMARKERS2, 0, flag);
		return;
	case 6:
		SetOverlayObjects(eOVERLAYOBJECT_BADGES2, 0, flag);
		return;
	case 7:
		SetOverlayObjects(eOVERLAYOBJECT_BADGES1, 0, flag);
		return;
	case 8:
		SetOverlayObjects(eOVERLAYOBJECT_LAPMARKERS1, 0, flag);
		return;
	case 9:
		SetOverlayObjects(eOVERLAYOBJECT_RACEMARKERS1, 0, flag);
		return;
	case 10:
		SetOverlayObjects(eOVERLAYOBJECT_BALLMARKER, 0, flag);
		return;
	}
}
