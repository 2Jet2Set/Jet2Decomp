/* JSRF Decompilation: JSRF/Hud/CBallMarker.hpp
CBallMarker, an animated sprite over the ball while it is in play. CMissionOverlay makes it.
*/
#ifndef CBALLMARKER_HPP
#define CBALLMARKER_HPP

#include "../Event/Action.hpp"
#include "../Mission/CModel.hpp"


struct CBallMarker : CActBase {
	CModel * sprite;        // 0x44, FileGet(eFILETYPE_SPRNORM, 0, 1, 0x103)
	Motion * animation;   // 0x48, FileGet(eFILETYPE_SPRNORM, 0, 2, 0x30)
	float            frame;       // 0x4C
	D3DVECTOR        position;    // 0x50, set by g_CarriedBall

	CBallMarker(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CBallMarker();
	virtual void Exec0Default();
	virtual void DrawListDefault(unsigned phase);
};

#endif
