/* JSRF Decompilation: JSRF/Actor/CPeopleList.hpp
CPeopleList (vtable 0x001CDD60): makes the people of a stage from the records of its file, runs, draws and
frees them.
*/

#ifndef CPEOPLELIST_HPP
#define CPEOPLELIST_HPP

#include "../Event/Action.hpp"
#include "CPeople.hpp" // CPeople, CPeopleBird, CPeopleWalker
#include <xtl.h>
#include "../../MUSASHI/MMatrix.hpp"

// The elements of the list of CPeopleList are objects of the classes with the
// vtables 0x1CDC60, 0x1CDCB0 and 0x1CDCF8 (CPeople); they share the base
// class CPeople
typedef CPeople PeopleElement;

struct CPeopleList : CActBase {
	PeopleElement * first;               // 0x44
	DWORD             unused_0x48;

	CPeopleList(CActBase * lpParent, eACTID ActID, eACTFLAG Flags, PeoplePathRecord * table);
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
