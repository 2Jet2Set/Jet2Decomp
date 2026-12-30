/* JSRF Decompilation: MUSASHI/CPixelShader.hpp
A pixel shader of the device.
*/

#ifndef CPIXELSHADER_HPP
#define CPIXELSHADER_HPP

#include <xtl.h>

struct CPixelShader {
	DWORD                    handle;     // 0x04
	ULONG                    refCount;   // 0x08

	CPixelShader() : handle(0), refCount(0) {}
	~CPixelShader() {}

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall SelectPixelShader();
	virtual void    __stdcall DeselectPixelShader();
	virtual HRESULT __stdcall SetPixelShaderConstant(DWORD reg, void * data, DWORD count);
	HRESULT CreatePixelShader(DWORD * out, DWORD * data);
	HRESULT LoadPixelShader(DWORD * data, int mode);
};

#endif
