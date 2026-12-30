/* JSRF Decompilation: MUSASHI/CGammaRamp.hpp
The gamma ramp of the device. The game makes it from the saved contrast and brightness.
*/

#ifndef CGAMMARAMP_HPP
#define CGAMMARAMP_HPP

#include <xtl.h>

enum Channel {
	CHANNEL_R   = 1,
	CHANNEL_G   = 2,
	CHANNEL_B   = 3,
	CHANNEL_ALL = 4
};

// A channel that the caller is changing
struct RampCopy {
	BYTE * channel;
	BYTE   entries[256];
};

extern const IID IID_CGammaRamp;

struct CGammaRamp {
	D3DGAMMARAMP       currentRamp;         // 0x004
	D3DGAMMARAMP       originalRamp;        // 0x304
	RampCopy *         lockedChannel;       // 0x604
	ULONG              refCnt;              // 0x608

	CGammaRamp();
	~CGammaRamp();

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual void    __stdcall commitGammaRamp();
	virtual void    __stdcall ResetRamp();
	virtual HRESULT __stdcall setGammaRampChannel(float contrast, float luminance, Channel channel);
	virtual HRESULT __stdcall LockChannel(BYTE * * out, UINT channel);
	virtual void    __stdcall UnlockChannel();
	HRESULT ReadGammaRamps();
};

extern CGammaRamp * g_gammaRamp;

#endif
