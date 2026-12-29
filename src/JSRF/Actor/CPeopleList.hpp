/* JSRF Decompilation: JSRF/Actor/CPeopleList.hpp
Declarations for the action CPeopleList (vtable 0x001CDD60, 0x4C bytes),
which holds the list of the elements that CreatePeopleList makes from a table of
20-byte records and runs, draws and frees them. The constructor (0x000C3860)
and destructor (0x000C3970) are in CPeopleList.cpp with the methods; the
range assigned for this file started at 0x000C39E0.
*/

#ifndef CPEOPLELIST_HPP
#define CPEOPLELIST_HPP

#include "../Event/Action.hpp"
#include "CPeople.hpp" // CPeople, CPeopleBird, CPeopleWalker
#include <xtl.h>
#include "../../MUSASHI/MMatrix.hpp"

// A record of the table that the constructor reads (0x14 bytes)
struct PeopleRecordHead {
	BYTE kind;        // 0x00, 0xFF ends the table
	BYTE variant;    // 0x01, records from 0x28 on are skipped
	BYTE pad_0x02[0x12];
};

// The elements of the list of CPeopleList are objects of the classes with the
// vtables 0x1CDC60, 0x1CDCB0 and 0x1CDCF8 (CPeople); they share the base
// class CPeople
typedef CPeople PeopleElement;

struct CPeopleList : CActBase {
	PeopleElement * first;               // 0x44
	DWORD             unused_0x48;

	CPeopleList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, BYTE * table);
	virtual ~CPeopleList();
	virtual void Exec0Default();
	virtual void Exec1Default();
	virtual void DrawListDefault(unsigned phase);
	virtual void Exec0FreezeCam();
	virtual void Exec1FreezeCam();
	virtual void DrawListFreezeCam(unsigned phase);
	virtual void DrawListUncoveredPause(unsigned phase);
};

#endif
