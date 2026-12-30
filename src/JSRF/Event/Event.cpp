/* JSRF Decompilation: JSRF/Event/Event.cpp
Event, the action that plays a cut scene, and four short functions for files and memory that the readers and
the save code call.
*/

#include "CEventCamera.hpp"

// Address: 0x00024240
// Status: matching
Event::Event(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag, int eventId) :
	CActBase(lpParent, ActID, ActFlag) {
	memset(&this->unused_0x44, 0, sizeof(Event) - sizeof(CActBase));
	g_lpActMan->setEventNextFrame(TRUE);
	new CEventCamera(this, eACTID_EVENTCAMERA, eACTFLAG_CAMERA, eventId);
	this->eventId = eventId;
	if (eventId >= 0) {
		g_ownsEventFile = 0;
		new CEventPlayer(this, eACTID_EVENTPLAYER, (eACTFLAG)(eACTFLAG_SORTED2 | eACTFLAG_SORTED3 | eACTFLAG_SHADOW1), this->eventId);
	}
}

// Address: 0x00024330
// Status: matching
Event::~Event() {
}

// Address: 0x000243D0
// Status: matching
// Event::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x00024340
// Status: matching
// Reads from a file and returns the number of bytes read.
// Quality: stand-in (extern inline: MUSASHI's header has the same two functions inline and the link keeps the copies
// of this object, which calls neither; what makes it hold them is open)
extern inline DWORD ReadFromFile(HANDLE hFile, void * lpBuffer, DWORD nNumberOfBytesToRead) {
	DWORD read = 0;
	ReadFile(hFile, lpBuffer, nNumberOfBytesToRead, &read, NULL);
	return read;
}

// Address: 0x00024370
// Status: matching
// Quality: stand-in (extern inline, as ReadFromFile)
extern inline void FlushAndCloseFile(HANDLE hFile) {
	FlushFileBuffers(hFile);
	CloseHandle(hFile);
}

// Address: 0x00024390
// Status: matching
void * AllocVirtual(DWORD size) {
	return VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
}

// Address: 0x000243B0
// Status: matching
void virtualFree(void * ptr) {
	VirtualFree(ptr, 0, MEM_RELEASE);
}
