/* JSRF Decompilation: JSRF/Menu/CTitleScreenHost.hpp
CTitleScreenHost, the action that makes and draws the title screen.
*/
#ifndef CTITLESCREENHOST_HPP
#define CTITLESCREENHOST_HPP

#include "../Event/Action.hpp"

// The draw-tree action that makes the title screen (vtable 0x001CCF38)
struct CTitleScreenHost : CDrawBase {
	CTitleScreenHost(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CTitleScreenHost();
	virtual void DrawListDefault(unsigned);
	virtual void DrawListFreezeCam(unsigned); // inline, folded into 0x00011C80
};

#endif
