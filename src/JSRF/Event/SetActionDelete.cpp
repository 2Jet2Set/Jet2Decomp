/* JSRF Decompilation: JSRF/Event/SetActionDelete.cpp
SetActionDelete, in a file of its own because it stands behind the functions of ActMan.cpp.
*/


// Layout: stand-in (one function in a file of its own for its place in the order of ActMan's functions)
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
