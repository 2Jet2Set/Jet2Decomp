/* JSRF Decompilation: JSRF/Actor/CPeopleList.cpp
CPeopleList, the action that runs and draws the people of a stage.
*/

#include "CPeopleList.hpp"
#include "../Files/SaveData.hpp" // g_scratchPad

// Address: 0x000C3860
// Status: matching
// The list ends at kind 0xFF or one above the models.
CPeopleList::CPeopleList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PeoplePathRecord * table)
	: CActBase(lpParent, ActID, Flags) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | eACTFLAG_SORTED2);
	PeopleElement * last;
	g_lpActMan->GetAction(eACTID_PLAYER_MIN);   // the result is not used
	this->first = NULL;
	PeoplePathRecord * record = table;
	if (record->kind == 0xFF) {
		return;
	}
	BYTE next;
	do {
		if (record->kind >= ePEOPLE_COUNT) {
			break;
		}
		if (record->variant < 0x28) {
			PeopleElement * element;
			if (record->kind == ePEOPLE_PIGEON || record->kind == ePEOPLE_CROW) {
				element = new CPeopleBird(record);
			} else {
				element = new CPeopleWalker(record);
			}
			if (this->first != NULL) {
				last->next = element;
			} else {
				this->first = element;
			}
			last = element;
		}
		next = record[1].kind;
		record++;
	} while (next != 0xFF);
}

// Address: 0x000C3970
// Status: matching
CPeopleList::~CPeopleList() {
	PeopleElement * element = this->first;
	while (element != NULL) {
		PeopleElement * victim = element;
		element = element->next;
		delete victim;
	}
}

inline void CPeopleList::Exec0FreezeCam() {
	this->Exec0Default();
}

// Address: 0x000C39E0
// Status: matching
void CPeopleList::Exec0Default() {
	for (PeopleElement * element = this->first; element != NULL; element = element->next) {
		if (element->cameraDistance < 400.0f) {
			element->Update();
		}
	}
}

// Address: 0x000C3A20
// Status: matching
// Those that are seen and stand in their place
void CPeopleList::Exec1Default() {
	for (PeopleElement * element = this->first; element != NULL; element = element->next) {
		if (element->cameraDistance <= 400.0f && (element->flags & CPeople::FLAG_HIDDEN) == 0 && (element->flags & CPeople::FLAG_SEEN) != 0) {
			element->TryFlee();
		}
	}
}

// Address: 0x000C3A60
// Status: matching
// pad is not used. The frame shows that the function names an aligned global (docs/compiler.md, "Frames with EBP");
// the scratch pad is the one that others take a pointer to, but which it was is not certain.
// All of them, then the shadows, then the outlines of those within 50
void CPeopleList::DrawListDefault(unsigned phase) {
	BYTE * pad = g_scratchPad;
	if (phase == eDRAWPHASE_DEPTH2) {
		this->m_fZ = 20.0f;
		return;
	}
	PeopleElement * element;
	for (element = this->first; element != NULL; element = element->next) {
		PushMatrix();
		element->Draw();
		PopMatrix();
	}
	element = this->first;
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_DESTCOLOR, D3DBLEND_ZERO);
	for (; element != NULL; element = element->next) {
		if ((element->flags & CPeople::FLAG_HIDDEN) == 0 && element->visibility == CPeople::VISIBILITY_SHOWN) {
			PushMatrix();
			element->DrawShadow();
			PopMatrix();
		}
	}
	g_pMGameGLInterface->SetBlendFunc(D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA);
	for (element = this->first; element != NULL; element = element->next) {
		if ((element->flags & CPeople::FLAG_HIDDEN) == 0 && element->visibility == CPeople::VISIBILITY_SHOWN && element->cameraDistance <= 50.0f) {
			PushMatrix();
			element->DrawOutline();
			PopMatrix();
		}
	}
}

inline void CPeopleList::Exec1FreezeCam() {
	this->Exec1Default();
}

inline void CPeopleList::DrawListFreezeCam(unsigned phase) {
	this->DrawListDefault(phase);
}

inline void CPeopleList::DrawListUncoveredPause(unsigned phase) {
	this->DrawListDefault(phase);
}

// Address: 0x000C3B40
// Status: matching
// CPeopleList::`scalar_deleting_destructor', generated with the vtable.
