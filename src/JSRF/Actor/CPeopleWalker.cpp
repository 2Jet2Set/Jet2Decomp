/* JSRF Decompilation: JSRF/Actor/CPeopleWalker.cpp
Object 0x000C23D0-0x000C241F: the effect class CPeopleWalker (vtable 0x001CDCB0), which derives from CPeople
(CPeople) and adds nothing to it. The object is the constructor and what the compiler writes with the vtable.
The base destructor is defined in another object, so the destructor the compiler writes here is a jump to it; in the
base's own object it would have been expanded.
*/

#include "CPeople.hpp"

// Address: 0x000C23D0
// Status: matching
CPeopleWalker::CPeopleWalker(PeoplePathRecord * record)
	: CPeople(record) {
}

// Address: 0x000C23F0
// Status: matching
// CPeopleWalker::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x000C2410
// Status: matching
// The implicit destructor of CPeopleWalker, a jump to the base destructor
// 0x000C2470, generated with the vtable.
