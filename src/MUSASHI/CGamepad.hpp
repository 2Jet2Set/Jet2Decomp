/* JSRF Decompilation: MUSASHI/CGamepad.hpp
A gamepad of the Xbox as a device of DirectInput: XInput reads it, and its state is a DIJOYSTATE with the right stick in the
two sliders. CDirectInput8 makes one for each port.
*/

#ifndef CGAMEPAD_HPP
#define CGAMEPAD_HPP

#include <stdio.h>
#include "ClassFactory.hpp"

// The id of a gamepad, in the place of the GUID that DirectInput gives a device
struct GamepadId {
	void * manager;
	WORD  index;       // of the port, from 1
	WORD  unused;
	DWORD unused_0x08[2];
};

struct AxisInfo {
	const DIDEVICEOBJECTINSTANCE * object;   // 0x00
	LONG min;                                    // 0x04 range
	LONG max;                                    // 0x08
	DWORD deadzone;                              // 0x0C in 1/10000
};

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern UINT g_directInputCount;

struct CGamepad : public IDirectInputDevice8 {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * out);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall GetCapabilities(DIDEVCAPS * caps);
	virtual HRESULT __stdcall EnumObjects(LPDIENUMDEVICEOBJECTSCALLBACK callback, void * ref, DWORD flags);
	virtual HRESULT __stdcall GetProperty(REFGUID rguidProp, DIPROPHEADER * header);
	virtual HRESULT __stdcall SetProperty(REFGUID rguidProp, const DIPROPHEADER * header);
	virtual HRESULT __stdcall Acquire();
	virtual HRESULT __stdcall Unacquire();
	virtual HRESULT __stdcall GetDeviceState(DWORD size, void * data);
	virtual HRESULT __stdcall GetDeviceData(DWORD size, DIDEVICEOBJECTDATA * data, DWORD * count, DWORD flags);
	virtual HRESULT __stdcall SetDataFormat(const DIDATAFORMAT * format);
	virtual HRESULT __stdcall SetEventNotification(HANDLE event);
	virtual HRESULT __stdcall SetCooperativeLevel(DWORD hwnd, DWORD flags);
	virtual HRESULT __stdcall GetObjectInfo(DIDEVICEOBJECTINSTANCE * instance, DWORD object, DWORD how);
	virtual HRESULT __stdcall GetDeviceInfo(DIDEVICEINSTANCE * instance);
	virtual HRESULT __stdcall RunControlPanel(DWORD hwndOwner, DWORD flags);
	virtual HRESULT __stdcall Initialize(DWORD hinst, DWORD version, REFGUID rguid);
	virtual HRESULT __stdcall CreateEffect(REFGUID rguid, const DIEFFECT * effect, IDirectInputEffect * * out,
			IUnknown * outer);
	virtual HRESULT __stdcall EnumEffects(void * callback, void * ref, DWORD type);
	virtual HRESULT __stdcall GetEffectInfo(DIEFFECTINFO * info, REFGUID rguid);
	virtual HRESULT __stdcall GetForceFeedbackState(DWORD * state);
	virtual HRESULT __stdcall SendForceFeedbackCommand(DWORD flags);
	virtual HRESULT __stdcall EnumCreatedEffectObjects(void * callback, void * ref, DWORD flags);
	virtual HRESULT __stdcall Escape(DIEFFESCAPE * escape);
	virtual HRESULT __stdcall Poll();
	virtual HRESULT __stdcall SendDeviceData(DWORD size, const DIDEVICEOBJECTDATA * data, DWORD * count, DWORD flags);
	virtual HRESULT __stdcall EnumEffectsInFile(const char * fileName, void * callback, void * ref, DWORD flags);
	virtual HRESULT __stdcall WriteEffectToFile(const char * fileName, DWORD count, DIFILEEFFECT * effects, DWORD flags);
	virtual HRESULT __stdcall BuildActionMap(DIACTIONFORMAT * format, const char * userName, DWORD flags);
	virtual HRESULT __stdcall SetActionMap(DIACTIONFORMAT * format, const char * userName, DWORD flags);
	virtual HRESULT __stdcall GetImageInfo(DIDEVICEIMAGEINFOHEADER * header);
	virtual ~CGamepad();

	CGamepad(IUnknown * outer);
	HRESULT __stdcall OpenDevice();

	IUnknown * outer;                     // 0x04
	ULONG refCnt;                         // 0x08
	DWORD unused_0x0C;
	DWORD unused_0x10;
	HANDLE handle;                        // 0x14 of XInput, NULL until it is open
	void * manager;                       // 0x18 from its id
	UINT port;                            // 0x1C
	UINT objectCount;                     // 0x20
	const DIDEVICEOBJECTINSTANCE * objects;   // 0x24
	HANDLE eventHandle;                   // 0x28
	HRESULT lastResult;                   // 0x2C
	DIDEVCAPS caps;                   // 0x30
	DIDEVICEINSTANCE instance;        // 0x5C
	DIDATAFORMAT dataFormat;          // 0x2A0
	XINPUT_CAPABILITIES capabilities; // 0x2B8
	DIJOYSTATE state;               // 0x2D4
	DIJOYSTATE previousState;       // 0x324
	AxisInfo axes[8];                 // 0x374
	XINPUT_FEEDBACK feedback[2];      // 0x3F4 what was sent last, and what the game asks for
};

extern const DIDEVICEOBJECTINSTANCE g_gamepadObjects[17];   // the axes, buttons and the pad of a gamepad

#endif
