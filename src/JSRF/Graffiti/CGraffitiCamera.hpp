/* JSRF Decompilation: JSRF/Graffiti/CGraffitiCamera.hpp
CGraffitiCamera, the camera and the lights of the graffiti menu's scene.
*/
#ifndef CGRAFFITICAMERA_HPP
#define CGRAFFITICAMERA_HPP

#include "../Event/Action.hpp"

struct CGraffitiCamera : CDrawBase {
	DWORD     unused_0x98[21];
	D3DVECTOR eye;                // 0xEC
	D3DVECTOR target;             // 0xF8
	D3DVECTOR farEye;
	D3DVECTOR farTarget;
	DWORD     unused_0x11C[7];

	CGraffitiCamera(CActBase * lpParent, eACTID ActID, eACTFLAG ActFlag);
	virtual ~CGraffitiCamera();
	virtual void DrawListDefault(unsigned phase);

	void SetFarViewCamera();
};

#endif
