/* JSRF Decompilation: JSRF/Hud/CBallMarker.hpp
CBallMarker, an animated sprite over the ball while it is in play. CMissionOverlay makes it.
*/
#ifndef CBALLMARKER_HPP
#define CBALLMARKER_HPP

#include "../Event/Action.hpp"
#include "../Mission/CModel.hpp"


struct CBallMarker : CActBase {
	CModel * sprite;        // 0x44
	Motion * animation;   // 0x48
	float            frame;       // 0x4C
	D3DVECTOR        position;    // 0x50, from g_CarriedBall

	CBallMarker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CBallMarker();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
};

#endif
