/* JSRF Decompilation: JSRF/Mission/TalkTriggers.cpp
The object after StageBin: the order the compiler emits StageBin in ends there. The registry of the mission's talk
characters and triggers (CTalkRegistry), and TalkCharLive, made by newTalkCharLive for a talk character: one player
state per entry of the character, and a marker point in CPointRegistry.

~TalkCharLive is defined ahead of the class's other functions; VC7 emits the first
vtable-storing function of a class last (docs/layout.md).
*/

#include <string.h>
#include "RacePathManager.hpp"
#include "TalkCharLive.hpp"
#include "CMission.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include "../Stage/CStageRegions.hpp"
#include "../Player/PlayerHelpers.hpp"

inline BOOL IsRegionVisible(CStageRegions * regions, int id) {
	if (id >= 0 && (regions->visible[id >> 5] & (1 << (id & 0x1F)))) {
		return TRUE;
	}
	return FALSE;
}

// Address: 0x0006C360
// Status: matching
// Lists the sorted objects (type 1) of the visible regions by depth (radix
// sort on the float bits) and returns the nearest depth.
float StageBin::ListSorted() {
	UINT i = 0;
	this->drawList = NULL;
	this->drawTail = &this->drawList;
	this->drawCount = 0;
	float nearest = 10000.0f;
	for (; i < this->fileVisuals->count; i++) {
		if (IsRegionVisible(&g_stageRegions, i)) {
			for (UINT k = 0; k < this->fileVisuals->groups[i].count; k++) {
				StageObject * object = &this->fileVisuals->groups[i].objects[k];
				if (object->type == 1 && this->models[object->model].model != NULL) {
					PushMatrix();
					MultiMatrix(&object->matrix);
					D3DVECTOR centre;
					TransformVertex(&centre, &this->models[object->model].model->meshes->sphere.centre);
					this->draws[this->drawCount].object = object;
					this->draws[this->drawCount].depth = centre.z;
					float back = centre.z + this->models[object->model].model->meshes->sphere.radius;
					if (centre.z >= 0.0f) {
						this->draws[this->drawCount].key = *(DWORD *)&back | 0x80000000;
					} else {
						this->draws[this->drawCount].key = -*(int *)&back;
					}
					this->draws[this->drawCount].next = NULL;
					nearest = fmin(nearest, centre.z);
					*this->drawTail = &this->draws[this->drawCount];
					this->drawTail = &this->draws[this->drawCount].next;
					this->drawCount++;
					PopMatrix();
				}
			}
		}
	}
	RadixPass(0);
	RadixPass(8);
	RadixPass(16);
	RadixPass(24);
	return nearest;
}

// Address: 0x0006C540
// Status: matching
// Adds a copy of a talk character to the list; returns its id.
int CTalkRegistry::AddTalkCharacter(TalkCharacter * talkChar, int talkCharIndex, int talkEvent) {
	TalkCharacterNode * character = new TalkCharacterNode;
	memset(character, 0, sizeof(TalkCharacterNode));
	character->character = *talkChar;
	character->entries = new TalkEntry[talkChar->entryCount];
	character->entryCount = talkChar->entryCount;
	memcpy(character->entries, talkChar->entries, talkChar->entryCount * sizeof(TalkEntry));
	character->index = talkCharIndex;
	character->event = talkEvent;
	*this->charactersTail = character;
	character->prevNext = this->charactersTail;
	this->charactersTail = &character->next;
	character->next = NULL;
	character->id = this->count;
	this->count++;
	return character->id;
}

// Address: 0x0006C610
// Status: matching
inline TalkCharacterNode * CTalkRegistry::FindTalkCharacter(int id) {
	for (TalkCharacterNode * character = this->characters; character != NULL; character = character->next) {
		if (character->id == id) {
			return character;
		}
	}
	return NULL;
}

// Address: 0x0006C640
// Status: matching
void CTalkRegistry::AddTalkTrigger(TalkTrigger * trigger, int talkPressed, int talking, int canStart, int characterId) {
	*this->triggersTail = trigger;
	this->triggersTail = &trigger->next;
	trigger->character = 0;
	trigger->canTalk = FALSE;
	trigger->entered = FALSE;
	trigger->noEvent = FALSE;
	trigger->characterId = characterId;
	trigger->talkPressed = talkPressed;
	trigger->talking = talking;
	trigger->canStart = canStart;
	trigger->next = NULL;
}

// Address: 0x0006C680
// Status: matching
BOOL CTalkRegistry::IsTriggerEntered(int trigger, int talkCharIndex) {
	for (TalkCharacterNode * character = this->characters; character != NULL; character = character->next) {
		if (character->enteredTrigger > 0 && character->enteredTrigger == trigger + 1 && character->index == talkCharIndex) {
			return TRUE;
		}
	}
	return FALSE;
}

// Address: 0x0006C6D0
// Status: matching
void CTalkRegistry::ClearTriggers() {
	this->triggers = NULL;
	this->triggersTail = &this->triggers;
}

// Address: 0x0006C6E0
// Status: matching
// Tests every trigger against every talk character's regions.
void CTalkRegistry::TestTriggers() {
	for (TalkCharacterNode * character = this->characters; character != NULL; character = character->next) {
		character->enteredTrigger = 0;
		BOOL hit = FALSE;
		for (TalkTrigger * trigger = this->triggers; trigger != NULL; trigger = trigger->next) {
			if (trigger->talking) {
				if (trigger->characterId == character->id) {
					if (character->character.boundsOnly) {
						if (IsInVolume(&trigger->position, &character->character.bounds)) {
							hit = TRUE;
						}
					} else if (IsInVolume(&trigger->position, &character->character.bounds2)) {
						hit = TRUE;
					} else if (IsInVolume(&trigger->position, &character->character.bounds) && !trigger->talkPressed) {
						hit = TRUE;
					}
					if (hit) {
						trigger->character = character->id;
						trigger->characterIndex = character->index;
						break;
					}
				}
			} else {
				if (trigger->canStart) {
					if (character->character.boundsOnly) {
						if (IsInVolume(&trigger->position, &character->character.bounds)) {
							hit = TRUE;
						}
					} else if (IsInVolume(&trigger->position, &character->character.bounds2)) {
						hit = TRUE;
					} else if (IsInVolume(&trigger->position, &character->character.bounds)) {
						if (trigger->talkPressed) {
							hit = TRUE;
						}
						trigger->canTalk = TRUE;
					}
				}
				if (hit) {
					trigger->entered = TRUE;
					trigger->character = character->id;
					trigger->characterIndex = character->index;
					if (character->character.event == -1) {
						trigger->noEvent = TRUE;
					} else {
						character->enteredTrigger = trigger->index + 1;
					}
					break;
				}
			}
		}
	}
}

// Address: 0x0006CE00
// Status: matching
// Removes the character from g_talkRegistry and the marker point, and
// deletes the player states it made.
TalkCharLive::~TalkCharLive() {
	g_talkRegistry.RemoveTalkCharacter(this->id);
	g_pointRegistry.RemovePoint(this->marker);
	for (UINT i = 0; i < this->count; i++) {
		CActBase * action = g_lpActMan->GetAction(this->actIds[i]);
		if (action != NULL) {
			action->SetDelete(action);
			action->SetDeleteChild(action->m_lpChild);
		}
	}
	delete[] this->actIds;
	delete[] this->records;
}

// Address: 0x0006C840
// Status: matching
// Copies the talk character into g_talkRegistry; for every entry with an id,
// takes a free player state slot (ids 0x10-0x2B whose per-player global is
// unset) and gives it the entry's character id, placement and record; then
// adds the marker point 15 above the character (disabled).
TalkCharLive::TalkCharLive(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, TalkCharacter * talkChar, UINT talkCharIndex, UINT talkEvent) :
	CActBase(lpParent, ActID, ActFlag) {
	this->id = g_talkRegistry.AddTalkCharacter(talkChar, talkCharIndex, talkEvent);
	this->count = talkChar->entryCount;
	this->actIds = new eACTID[this->count];
	this->records = new TalkCharRecord[this->count];
	for (UINT i = 0; i < this->count; i++) {
		if (talkChar->entries[i].id != -1) {
			this->records[i].state = ePLAYERINPUT_TALKWAIT;
			this->records[i].startFlags = 0;
			this->records[i].speedAtStart = 0;
			PushIdentityMatrix();
			LoadMatrix(&talkChar->entries[i].matrix);
			TransformVertex(&this->records[i].position, NULL);
			MatrixAngles(this->records[i].startAngles);
			PopMatrix();
			this->records[i].movementState = MOVESTATE_TALKWAIT;
			this->records[i].recordOffset = 0;
			this->records[i].inputRecord = 0;
			this->records[i].path = 0;
			for (UINT j = 4; j < 32; j++) {
				if (g_lpActMan->ActionIDAvail((eACTID)(j + eACTID_PLAYERINPUT_MIN)) &&
				    g_lpActMan->GetGlobal((eGLOBAL)(j + eGLOBAL_PLAYERSTART_BASE)) == 0) {
					this->actIds[i] = (eACTID)(j + eACTID_PLAYERINPUT_MIN);
					g_lpActMan->SetGlobal((eGLOBAL)(j + eGLOBAL_CHARID_BASE), talkChar->entries[i].id);
					g_lpActMan->SetGlobal((eGLOBAL)(j + eGLOBAL_PLAYERSTART_BASE), (DWORD)&this->records[i]);
					g_lpActMan->SetGlobal((eGLOBAL)(j + eGLOBAL_CONTROLLER_BASE), 0xFFFFFFFF);
					g_lpActMan->SetGlobal((eGLOBAL)(j + eGLOBAL_ENDPOS), 0);
					g_lpActMan->SetGlobal((eGLOBAL)(j + eGLOBAL_DIALOGUEANIMATION_BASE), (talkChar->entries[i].talkAnimations & 0xFFFF) + 6);
					g_lpActMan->SetGlobal((eGLOBAL)(j + 205), 1);
					break;
				}
			}
		} else {
			this->actIds[i] = eACTID_NOTINDEXED;
		}
	}
	this->marker = g_pointRegistry.AddPoint(ePOINTTYPE_TALKCHARACTER, TRUE, -1, -1);
	PushIdentityMatrix();
	LoadMatrix(&talkChar->matrix);
	TranslateY(15.0f);
	D3DVECTOR position;
	TransformVertex(&position, NULL);
	g_pointRegistry.SetPointPosition(this->marker, &position);
	PopMatrix();
	g_pointRegistry.SetPointEnabled(this->marker, FALSE);
	this->talking = FALSE;
}

// Address: 0x0006CAF0
// Status: matching
void TalkCharLive::Exec0Default() {
	if (this->talking) {
		g_pointRegistry.SetPointEnabled(this->marker, TRUE);
	} else {
		g_pointRegistry.SetPointEnabled(this->marker, FALSE);
	}
}

// Address: 0x0006CB20
// Status: matching
// Hands target and the high word + 1 of each entry to the player states
// (TurnTowards with 9), if the character is still in g_talkRegistry.
void TalkCharLive::StartTalk(D3DVECTOR * target) {
	TalkCharacterNode * character = g_talkRegistry.FindTalkCharacter(this->id);
	if (character != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction(this->actIds[i]);
			if (state != NULL) {
				state->TurnTowards(target, ePLAYERINPUT_TALKTURN, (character->entries[i].talkAnimations >> 16) + 1);
			}
		}
	}
}

// Address: 0x0006CBA0
// Status: matching
// Sets state 8 with the low word + 6 of each entry in the player states, if
// the character is still in g_talkRegistry.
void TalkCharLive::StopTalk() {
	TalkCharacterNode * character = g_talkRegistry.FindTalkCharacter(this->id);
	if (character != NULL) {
		for (UINT i = 0; i < this->count; i++) {
			CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction(this->actIds[i]);
			if (state != NULL) {
				state->SetDialogueState(ePLAYERINPUT_TALKWAIT, (character->entries[i].talkAnimations & 0xFFFF) + 6);
			}
		}
	}
}

// Address: 0x0006CC20
// Status: matching
// Stores talking, then does what StartTalk (talking set) or
// StopTalk (clear) does.
void TalkCharLive::SetTalking(D3DVECTOR * target, BOOL talking) {
	this->talking = talking;
	TalkCharacterNode * character = g_talkRegistry.FindTalkCharacter(this->id);
	if (character != NULL) {
		if (talking) {
			for (UINT i = 0; i < this->count; i++) {
				CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction(this->actIds[i]);
				if (state != NULL) {
					state->TurnTowards(target, ePLAYERINPUT_TALKTURN, (character->entries[i].talkAnimations >> 16) + 1);
				}
			}
		} else {
			for (UINT i = 0; i < this->count; i++) {
				CPlayerInput * state = (CPlayerInput *)g_lpActMan->GetAction(this->actIds[i]);
				if (state != NULL) {
					state->SetDialogueState(ePLAYERINPUT_TALKWAIT, (character->entries[i].talkAnimations & 0xFFFF) + 6);
				}
			}
		}
	}
}

// Address: 0x0006CD00
// Status: matching
// Makes a TalkCharLive under the mission with a free action id in
// 0x1DB7-0x1DD7; returns the id (negative if none).
int newTalkCharLive(CMission * mssn, TalkCharacter * talkChar, UINT talkCharIndex, UINT talkEvent) {
	int id = g_lpActMan->GetFreeActionID(eACTID_TALKCHAR_MIN, eACTID_TALKCHAR_MAX);
	if (id >= 0) {
		new TalkCharLive(mssn, (eACTID)id, eACTFLAG_NONE, talkChar, talkCharIndex, talkEvent);
	}
	return id;
}

// Address: 0x0006CD80
// Status: matching
// Removes the character with an id from the list and frees it.
void CTalkRegistry::RemoveTalkCharacter(int id) {
	for (TalkCharacterNode * character = this->characters; character != NULL; character = character->next) {
		if (character->id == id) {
			if (character->entries != NULL) {
				delete[] character->entries;
			}
			*character->prevNext = character->next;
			if (character->next != NULL) {
				character->next->prevNext = character->prevNext;
			} else {
				this->charactersTail = character->prevNext;
			}
			delete character;
			return;
		}
	}
}

// Address: 0x0006CEC0
// Status: matching
// TalkCharLive::`scalar_deleting_destructor', generated with the vtable.

// Nothing reads them
// Address: 0x0020C6E8
DWORD g_keyIds[26] = {
	0, 1, 2, 3, 4, 5, 6, 7,
	8, 9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf,
	0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
	0x105, 0x105
};

// Address: 0x0018AF20
// Status: matching
// Symbol: _$E1
// Address: 0x0018CAD0
// Status: matching
// Symbol: _$E2
// Address: 0x0020C750
CTalkRegistry g_talkRegistry;
