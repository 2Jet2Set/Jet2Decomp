/* JSRF Decompilation: JSRF/Event/SetActionDelete.cpp
SetActionDelete. It is the head of RibbonTrail.cpp: its only caller, the ball, deletes its ribbon with it, and in
ActMan.cpp it would come out ahead of the last functions wherever it stood.
*/


// Layout: stand-in (the head of RibbonTrail.cpp in a file of its own, for the place of its copy in the linker's sort)
#include <stddef.h>
#include "Action.hpp"


// Deletes the action with this id and all below it.
// Address: 0x00013FC0
// Status: matching
void SetActionDelete(eACTID ActID) {
	CActBase * lpAct = g_lpActMan->GetAction(ActID);
	if (lpAct != NULL) {
		lpAct->SetDelete(lpAct);
		lpAct->SetDeleteChild(lpAct->m_lpChild);
	}
}
