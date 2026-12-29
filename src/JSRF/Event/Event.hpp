/* JSRF Decompilation: JSRF/Event/Event.hpp
The action that plays a cut scene; a mission makes it, and it makes the camera and the CEventPlayer.
*/

#ifndef EVENT_HPP
#define EVENT_HPP

#include "Action.hpp"

struct Event : CActBase {
	DWORD unused_0x44;
	int   eventId;     // 0x48, negative: the camera alone
	DWORD unused_0x4C[6];

	Event(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int eventId);
	virtual ~Event();
};

void * AllocVirtual(DWORD size);
void virtualFree(void * ptr);

#endif
