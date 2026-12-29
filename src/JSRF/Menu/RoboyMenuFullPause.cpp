/* JSRF Decompilation: JSRF/Menu/RoboyMenuFullPause.cpp
CRoboyMenuFull: its states while it covers the game.
*/

#include <string.h>
#include "RoboyMenuFull.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00075D00
// Status: matching
void CRoboyMenuFull::Exec0CoveredPause() {
	switch (this->state) {
	case 3:
		if (this->page != 12) {
			if (!g_inputs[g_activeController].connected) {
				showReconnectNMessage(g_activeController);
				this->state = 5;
				return;
			}
			this->PollController();
			return;
		}
		if (g_lpActMan->GetAction(eACTID_SAVEMENU) == NULL) {
			// through a pointer: with this->page at each use the address is computed differently
			int * page = &this->page;
			*page = this->pages[*page].parent;
			this->SetPageChild(*page, TRUE);
		}
		break;
	case 5:
		if (IsMessageBoxAbsent()) {
			this->state = 3;
			return;
		}
		break;
	case 7:
		if (IsFadeOver()) {
			SetFadeEndColour(0, 1/12.f);
			this->SetDelete(this);
			this->SetDeleteChild(this->m_lpChild);
			return;
		}
		break;
	}
}

