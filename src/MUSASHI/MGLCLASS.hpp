/* What MUSASHI's graphics are started with (CMGameGL). */
#ifndef MGLCLASS_HPP
#define MGLCLASS_HPP

#include <xtl.h>

struct MGLCLASS {
	DWORD size;
	DWORD window;
	UINT width;
	UINT height;
	DWORD colorBits;
	DWORD backBufferCount;
	DWORD multiSampleType;
	DWORD depthEnabled;
	DWORD stencilBuffer;
	DWORD vsync;
	UINT textureSlots;
	DWORD materialCount;
	void * m_MMath;
	void * m_MMatrix;
};

#endif
