/* JSRF Decompilation: JSRF/Menu/CTitleScreenHost.cpp
CTitleScreenHost, the action that makes and draws the title screen.
*/

#include "CTitleScreen.hpp"

// Address: 0x0007E030
// Status: matching
CTitleScreenHost::CTitleScreenHost(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag) :
	CDrawBase(lpParent, ActID, ActFlag) {
	new CTitleScreen(this, eACTID_TITLESCREEN, eACTFLAG_BLENDED2);
}

// Address: 0x0007E010
// Status: matching
CTitleScreenHost::~CTitleScreenHost() {
}

// Address: 0x0007E020
// Status: matching
void CTitleScreenHost::DrawListDefault(unsigned) {
	g_lpActMan->DrawChildren();
}

// Address: 0x0007E0C0
// Status: matching
// CTitleScreenHost::`scalar_deleting_destructor', generated with the vtable.

inline void CTitleScreenHost::DrawListFreezeCam(unsigned) {
}
