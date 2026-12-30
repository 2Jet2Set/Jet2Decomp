/* JSRF Decompilation: MUSASHI/CDirectInput8.hpp
DirectInput over XInput, which the Xbox has in its place: the pads of the four ports are its devices (CGamepad).
*/

#ifndef CDIRECTINPUT8_HPP
#define CDIRECTINPUT8_HPP

#include "CGamepad.hpp"

extern BOOL g_initDevicesDone;

struct CDirectInput8 : public IDirectInput8 {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * out);
	virtual ULONG   __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall CreateDevice(REFGUID rguid, IDirectInputDevice8 * * out, IUnknown * outer);
	virtual HRESULT __stdcall EnumDevices(DWORD type, LPDIENUMDEVICESCALLBACK callback, void * ref, DWORD flags);
	virtual HRESULT __stdcall GetDeviceStatus(REFGUID rguidInstance) { return E_NOTIMPL; }
	virtual HRESULT __stdcall RunControlPanel(DWORD hwndOwner, DWORD flags) { return E_NOTIMPL; }
	virtual HRESULT __stdcall Initialize(DWORD instance, DWORD version);
	virtual HRESULT __stdcall FindDevice(REFGUID rguidClass, const char * name, GUID * instance) { return E_NOTIMPL; }
	virtual HRESULT __stdcall EnumDevicesBySemantics(const char * userName, DIACTIONFORMAT * format, void * callback,
			void * ref, DWORD flags);
	virtual HRESULT __stdcall ConfigureDevices(void * callback, DICONFIGUREDEVICESPARAMS * params, DWORD flags,
			void * ref) { return E_NOTIMPL; }
	virtual ~CDirectInput8();

	CDirectInput8(IUnknown * outer);

	IUnknown * outer;                 // 0x04 the outer object
	ULONG refCnt;                     // 0x08
	DWORD version;                    // 0x0C set by Initialize, 0 before
	DWORD instance;                      // 0x10
	DWORD unused_0x14;                   // 0x14
	CGamepad * gamepads[4];      // 0x18 by port
};

#endif
