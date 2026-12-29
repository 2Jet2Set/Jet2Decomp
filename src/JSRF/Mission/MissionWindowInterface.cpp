/* JSRF Decompilation: JSRF/Mission/MissionWindowInterface.cpp
The functions that reach a CMissionWindow by its action id; for an id outside the range they do nothing.
*/

#include "MissionWindowInterface.hpp"
#include "CTalkEvent.hpp"   // PlayerCamera
#include "../Hud/MessageWindowCalls.hpp"   // SetOverlayObjects, ShowOverlay
#include "../Stage/CPointRegistry.hpp"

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
// Shows the sign of an exit, or takes it away: a marker with the exit's name, or the caption of part 7
// for an entry that has none.
void __cdecl SetWindowExitName(UINT ActID, UINT entry, D3DVECTOR * point, int on) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (on != 0) {
			if (entry < 0x17) {
				if (window == NULL) {
					return;
				}
				window->SetMarkerPart(0, entry, point, on);
			} else {
				SetWindowParts(ActID, eWINDOWPART_DISC, on);
			}
			if (window != NULL) {
				window->windowFlags |= CMissionWindow::WINDOW_EXIT_SHOWN;
				window->SetHudPartMask(8, CCaption::DRAW_FADES_OUT, TRUE);
			}
		} else {
			if (window != NULL) {
				window->SetMarkerPart(0, entry, point, 0);
				window->windowFlags &= ~CMissionWindow::WINDOW_EXIT_SHOWN;
				window->SetHudPartMask(8, CCaption::DRAW_FADES_OUT, FALSE);
				window->SetHudPartMask(8, CCaption::DRAW_FADES_IN, TRUE);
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
			window->SetMarkerPart(1, 0, point, on);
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
// mode 0 (when the window shows eWINDOWPART_TAGSDONE) the first two, mode 1
// (eWINDOWPART_OBJECTSBEATEN) the third and the sum of the fourth and the fifth.
void __cdecl SetWindowMissionFigures(UINT ActID, UINT mode) {
	MissionStats block;
	CMission * mission = (CMission *)g_lpActMan->GetAction(eACTID_MISSION);
	if (mission != NULL) {
		mission->FillMissionStats(&block);
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX && window != NULL) {
			switch (mode) {
			case 0:
				if (window->partFlags & eWINDOWPART_TAGSDONE) {
					window->MakeCounter(1, block.finishedTags, block.totalTags, 0);
				}
				break;
			case 1:
				if (window->partFlags & eWINDOWPART_OBJECTSBEATEN) {
					window->MakeCounter(1, block.extraDefeated + block.objectsDefeated, block.objectsTotal, 0);
				}
				break;
			}
		}
	}
}

// Address: 0x00106E50
// Status: matching
// Stores the values of a popup by kind (0-3, each with its own words at 0x16C4-0x16E0) and
// makes it.
void __cdecl ShowWindowPopup(UINT ActID, UINT type, int first, int second, int third) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			switch (type) {
			case 0:
				window->trick = first;
				window->trickKind = second;
				break;
			case 1:
				window->comboCount = first;
				break;
			case 2:
				window->trickScore = first;
				window->multiplier = second;
				window->comboScore = third;
				break;
			case 3:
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
// operation picks the call (0 with the point, 1 and 2 with a flag, 3 without).
void __cdecl UpdatePlayerWindowSprite(UINT playerId, UINT key, UINT operation) {
	if (playerId >= 0x4C && playerId <= 0x4F) {
		CActBase * player = g_lpActMan->GetAction((eACTID)playerId);
		if (player != NULL) {
			CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction(((PlayerCamera *)player)->windowID);
			if (window != NULL) {
				struct RegisteredPoint * point = g_pointRegistry.FindPoint(key);
				if (point != NULL) {
					switch (operation) {
					case 0:
						window->AddSprite(key, (D3DVECTOR *)point, 0);
						break;
					case 1:
						window->SetSpriteSpeed(key, TRUE, 0);
						break;
					case 2:
						window->SetSpriteSpeed(key, FALSE, 0);
						break;
					case 3:
						window->RemoveSprites(key, 0);
						break;
					}
				}
			}
		}
	}
}

// Address: 0x001070A0
// Status: matching
// The same four calls as UpdatePlayerWindowSprite, with a point given by the caller and sprites of the kind 1.
void __cdecl UpdateWindowSprite(UINT ActID, UINT key, D3DVECTOR * point, UINT operation) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			switch (operation) {
			case 0:
				window->AddSprite(key, point, 1);
				break;
			case 1:
				window->SetSpriteSpeed(key, TRUE, 1);
				break;
			case 2:
				window->SetSpriteSpeed(key, FALSE, 1);
				break;
			case 3:
				window->RemoveSprites(key, 1);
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
void __cdecl UseCanPowerUp(UINT ActID, int count) {
	if (ActID >= eACTID_MISSIONWINDOW_MIN && ActID <= eACTID_MISSIONWINDOW_MAX) {
		CMissionWindow * window = (CMissionWindow *)g_lpActMan->GetAction((eACTID)ActID);
		if (window != NULL) {
			window->StartCanPowerUp(count);
		}
	}
}

// Address: 0x00107190
// Status: matching
// A static member of PlayerCamera (PlayerHelpers calls it as such: it shows the
// can count); it does not use the camera.
void PlayerCamera::SetOverlaySprayCans(eACTID overlay, int cans) {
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

// Declared here: the headers of these redefine types of the others
void SetFadeEndColour(DWORD packed, float fSpeed);
void __cdecl CloseBars(float frames);
void __cdecl OpenBars(float frames);

// Address: 0x00107260
// Status: matching
// Shows a countdown in the window of a player: args[0] is the player (0-3), args[1] the mode (0-2).
void ShowPlayerCountdown(CmdArg * args) {
	CActBase * player = g_lpActMan->GetAction((eACTID)(args[0].i + eACTID_PLAYERINPUT_MIN));
	if (player != NULL) {
		CActBase * camera = g_lpActMan->GetAction(((CPlayerInput *)player)->cameraActID);
		if (camera != NULL && (UINT)args[1].i <= 2) {
			MakeWindowCounter(((PlayerCamera *)camera)->windowID, 0, args[1].i, 0, -1);
		}
	}
}

// Address: 0x001072B0
// Status: matching
// Shows or hides the caption of part 7 in the window of a player (args[0]); only for args[1] 0.
void __cdecl SetPlayerOverlay0(CmdArg * args, int flag) {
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
		SetOverlayObjects(0x4000000, 0, flag);
		return;
	case 3:
		SetOverlayObjects(0x2000000, 0, flag);
		return;
	case 4:
		SetOverlayObjects(0x1000000, 0, flag);
		return;
	case 5:
		SetOverlayObjects(0x800000, 0, flag);
		return;
	case 6:
		SetOverlayObjects(0x400000, 0, flag);
		return;
	case 7:
		SetOverlayObjects(0x200000, 0, flag);
		return;
	case 8:
		SetOverlayObjects(0x100000, 0, flag);
		return;
	case 9:
		SetOverlayObjects(0x80000, 0, flag);
		return;
	case 10:
		SetOverlayObjects(eOVERLAYOBJECT_BALLMARKER, 0, flag);
		return;
	}
}
