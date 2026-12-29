/* JSRF Decompilation: JSRF/Menu/CVersusCamera.hpp
CVersusCamera, which sets the viewport and the camera of the versus menu and draws its
children.
*/

#ifndef CVERSUSCAMERA_HPP
#define CVERSUSCAMERA_HPP

#include "../Event/Action.hpp"
#include "../../MUSASHI/MMatrix.hpp"
#include <xtl.h>

extern D3DRECT g_menuViewport;

struct CVersusCamera : CDrawBase {
	D3DVECTOR from;   // 0x98, where the camera is
	D3DVECTOR to;     // 0xA4, the point it looks at

	CVersusCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CVersusCamera();
	virtual void DrawListDefault(unsigned drawPass);
	void ResetView();
};

#endif
