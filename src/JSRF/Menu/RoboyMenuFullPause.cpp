/* JSRF Decompilation: JSRF/Menu/RoboyMenuFullPause.cpp
Object 0x00074D60-0x000776EF: CRoboyMenuFull, the full
garage menu, and the global resetHighScores.

The code at
0x000776F0-0x0007820D belongs to CPauseScreen (0x000776F0 is slot 1 of
its vtable 0x001CCD18, the helpers after it work on its fields and are called
by its constructor), so it is in PauseScreen.cpp. See that file.
*/

#include <string.h>
#include "RoboyMenuFull.hpp"
#include "../Event/CFadeManager.hpp"
#include "../Input/PadHost.hpp"

// Address: 0x00075D00
// Status: matching
// The page through a pointer gives [edx+eax+0xC] for the parent's address, base and index as in the original.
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

