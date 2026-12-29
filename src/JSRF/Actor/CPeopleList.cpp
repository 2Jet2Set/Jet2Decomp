/* JSRF Decompilation: JSRF/Actor/CPeopleList.cpp
Object 0x000C3860-0x000C3B5F: the action CPeopleList (vtable 0x001CDD60).
*/

#include "CPeopleList.hpp"
#include "../Files/SaveData.hpp" // g_scratchPad

// Address: 0x000C3860
// Status: matching
// Makes an element for each 20-byte record of the table (until a record that
// starts with 0xFF, or a kind above 0x30) and links them in order. Records
// with a second byte of 0x28 or more are skipped. Kinds 0x21 and 0x22 are the
// bigger class. The result of the first GetAction is not used. The pointer to
// the previous element is read before it is set for the first record
// (the original has this defect).
CPeopleList::CPeopleList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, BYTE * table)
	: CActBase(lpParent, ActID, Flags) {
	this->m_ActFlag = (eACTFLAG)(this->m_ActFlag | 0x100);
	PeopleElement * last;
	g_lpActMan->GetAction(eACTID_PLAYER_MIN);
	this->first = NULL;
	PeopleRecordHead * record = (PeopleRecordHead *)table;
	if (record->kind == 0xFF) {
		return;
	}
	BYTE next;
	do {
		if (record->kind >= 0x31) {
			break;
		}
		if (record->variant < 0x28) {
			PeopleElement * element;
			if (record->kind == 0x21 || record->kind == 0x22) {
				element = new CPeopleBird((BYTE *)record);
			} else {
				element = new CPeopleWalker((BYTE *)record);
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
// Frees the elements.
CPeopleList::~CPeopleList() {
	PeopleElement * element = this->first;
	while (element != NULL) {
		PeopleElement * victim = element;
		element = element->next;
		delete victim;
	}
}

// Slot 10: folded into the identical body at 0x000AECC0.
inline void CPeopleList::Exec0FreezeCam() {
	this->Exec0Default();
}

// Address: 0x000C39E0
// Status: matching
// Runs the elements that are nearer than 400.
void CPeopleList::Exec0Default() {
	for (PeopleElement * element = this->first; element != NULL; element = element->next) {
		if (element->cameraDistance < 400.0f) {
			element->Update();
		}
	}
}

// Address: 0x000C3A20
// Status: matching
// Runs the second phase of the elements that are not further than 400 and
// are active (bit 0 set, bit 1 clear).
void CPeopleList::Exec1Default() {
	for (PeopleElement * element = this->first; element != NULL; element = element->next) {
		if (element->cameraDistance <= 400.0f && (element->flags & 2) == 0 && (element->flags & 1) != 0) {
			element->TryFlee();
		}
	}
}

// Address: 0x000C3A60
// Status: matching
// Quality: stand-in (the unused pointer stands for the dead reference to an aligned global that the frame shows; which global it named is not known)
// The frame pointer is that of a function that refers to an aligned global (docs/compiler.md, "Frames with EBP"),
// here a pointer to the scratch pad, as the effects take it for their vertices, that nothing uses.
// The draw phase 7 only sets the depth. Otherwise every element is drawn,
// then the shadows of those of visibility 2 with one blend setting, then the outlines of those
// not further than 50 with another.
void CPeopleList::DrawListDefault(unsigned phase) {
	ScratchPad * pad = &g_scratchPad;
	if (phase == 7) {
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
	g_pMGameGLInterface->SetBlendFunc(0x306, 0);
	for (; element != NULL; element = element->next) {
		if ((element->flags & 2) == 0 && element->visibility == 2) {
			PushMatrix();
			element->DrawShadow();
			PopMatrix();
		}
	}
	g_pMGameGLInterface->SetBlendFunc(0x302, 0x303);
	for (element = this->first; element != NULL; element = element->next) {
		if ((element->flags & 2) == 0 && element->visibility == 2 && element->cameraDistance <= 50.0f) {
			PushMatrix();
			element->DrawOutline();
			PopMatrix();
		}
	}
}

// Slots 11, 12 and 15: bodies that the linker folded into other objects.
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
