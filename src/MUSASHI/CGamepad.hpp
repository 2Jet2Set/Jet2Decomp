/* JSRF Decompilation: MUSASHI/CGamepad.hpp
Declarations for CGamepad.cpp (MUSASHI, 0x00166CA0-0x00167E6B): the controller object of
the input wrapper. It implements a DirectInput8 device (IDirectInputDevice8's slots, as in dinput.h)
on top of the Xbox's XInput: one CGamepad per gamepad port, created by the manager of
CDirectInput8.cpp.

The object (0x480 bytes) keeps the DirectInput descriptions of the device (capabilities,
instance, data format), the XInput handle with its capabilities, the current and the previous
state as DIJOYSTATE (the right stick in the two sliders) and, per axis, the range, deadzone and the object it belongs to.
*/

#ifndef CGAMEPAD_HPP
#define CGAMEPAD_HPP

#include <stdio.h>
#include "ClassFactory.hpp"

// The id of a device that the manager makes for its Initialize (0x10 bytes).
struct GamepadId {
	void * manager;
	WORD  index;       // the port plus one
	WORD  unused;
	DWORD pad_0x08[2];
};

// The range and deadzone of one axis (8 entries, one per axis of the data format).
struct AxisInfo {
	const DIDEVICEOBJECTINSTANCE * object;   // 0x00
	LONG min;                                    // 0x04 range
	LONG max;                                    // 0x08
	DWORD deadzone;                              // 0x0C in hundredths of a percent
};

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

extern UINT g_directInputCount;

// The gamepad: IDirectInputDevice8's slots as virtual functions in slot order, so the compiler
// emits the vtable 0x001E3828 as data with its relocations. Slots that share a body in the
// original (identical code folded by the linker) are separate functions here, defined in
// CGamepad.cpp as the same code (each named for its slot): the slots 0x1C and 0x20 share the body
// 0x00167C90, the other not-implemented slots are 0x00167CB0/0x00167CC0 of this object or the
// stubs 0x001504B0 (one argument) and 0x001526D0 (three arguments) of other objects. AddRef is
// the shared library body 0x00177FE0. The scalar deleting destructor 0x00167E20 is generated
// with the vtable and holds the inline destructor.
struct CGamepad {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * out);                 // 0x00 0x00167CD0
	virtual ULONG   __stdcall AddRef();                                                       // 0x04 0x00177FE0
	virtual ULONG   __stdcall Release();                                                      // 0x08 0x00166CA0
	virtual HRESULT __stdcall GetCapabilities(DIDEVCAPS * caps);                              // 0x0C
	virtual HRESULT __stdcall EnumObjects(LPDIENUMDEVICEOBJECTSCALLBACK callback, void * ref, DWORD flags);   // 0x10
	virtual HRESULT __stdcall GetProperty(const GUID * rguidProp, DIPROPHEADER * header);          // 0x14
	virtual HRESULT __stdcall SetProperty(const GUID * rguidProp, const DIPROPHEADER * header);     // 0x18
	virtual HRESULT __stdcall Acquire();                                                 // 0x1C
	virtual HRESULT __stdcall Unacquire();                                                     // 0x20 Unacquire (0x00167C90)
	virtual HRESULT __stdcall GetDeviceState(DWORD size, void * data);                     // 0x24
	virtual HRESULT __stdcall GetDeviceData(DWORD size, DIDEVICEOBJECTDATA * data, DWORD * count, DWORD flags);               // 0x28 not implemented
	virtual HRESULT __stdcall SetDataFormat(const DIDATAFORMAT * format);                    // 0x2C
	virtual HRESULT __stdcall SetEventNotification(HANDLE event);                               // 0x30
	virtual HRESULT __stdcall SetCooperativeLevel(DWORD hwnd, DWORD flags);                                 // 0x34
	virtual HRESULT __stdcall GetObjectInfo(DIDEVICEOBJECTINSTANCE * instance, DWORD object, DWORD how);                        // 0x38
	virtual HRESULT __stdcall GetDeviceInfo(DIDEVICEINSTANCE * instance);                   // 0x3C
	virtual HRESULT __stdcall RunControlPanel(DWORD hwndOwner, DWORD flags);                                 // 0x40 not implemented
	virtual HRESULT __stdcall Initialize(DWORD hinst, DWORD version, const GUID * rguid);   // 0x44
	virtual HRESULT __stdcall CreateEffect(const GUID * rguid, const DIEFFECT * effect, IDirectInputEffect * * out, IUnknown * outer);                   // 0x48 (0x00167CC0)
	virtual HRESULT __stdcall EnumEffects(void * callback, void * ref, DWORD type);                            // 0x4C (0x001526D0)
	virtual HRESULT __stdcall GetEffectInfo(DIEFFECTINFO * info, const GUID * rguid);                                     // 0x50 (0x00167CB0)
	virtual HRESULT __stdcall GetForceFeedbackState(DWORD * state);                                              // 0x54 (0x001504B0)
	virtual HRESULT __stdcall SendForceFeedbackCommand(DWORD flags);                                              // 0x58 (0x001504B0)
	virtual HRESULT __stdcall EnumCreatedEffectObjects(void * callback, void * ref, DWORD flags);                            // 0x5C (0x001526D0)
	virtual HRESULT __stdcall Escape(DIEFFESCAPE * escape);                                              // 0x60 (0x001504B0)
	virtual HRESULT __stdcall Poll();                                                      // 0x64
	virtual HRESULT __stdcall SendDeviceData(DWORD size, const DIDEVICEOBJECTDATA * data, DWORD * count, DWORD flags);                   // 0x68 (0x00167CC0)
	virtual HRESULT __stdcall EnumEffectsInFile(const char * fileName, void * callback, void * ref, DWORD flags);                   // 0x6C (0x00167CC0)
	virtual HRESULT __stdcall WriteEffectToFile(const char * fileName, DWORD count, DIFILEEFFECT * effects, DWORD flags);                   // 0x70 (0x00167CC0)
	virtual HRESULT __stdcall BuildActionMap(DIACTIONFORMAT * format, const char * userName, DWORD flags);                            // 0x74 (0x001526D0)
	virtual HRESULT __stdcall SetActionMap(DIACTIONFORMAT * format, const char * userName, DWORD flags);                            // 0x78 (0x001526D0)
	virtual HRESULT __stdcall GetImageInfo(DIDEVICEIMAGEINFOHEADER * header);                                              // 0x7C (0x001504B0)
	// 0x80: the scalar deleting destructor 0x00167E20. The destructor closes the XInput device,
	// lets go of the outer object and counts the object down.
	virtual ~CGamepad();

	CGamepad(IUnknown * outer);                                                   // 0x00167D60
	HRESULT __stdcall OpenDevice();                                               // 0x00166CD0 opens the device (not a slot)

	IUnknown * outer;                     // 0x04
	ULONG refCnt;                         // 0x08
	DWORD unused_0x0C;                       // 0x0C zeroed by the constructor
	DWORD unused_0x10;                         // 0x10 zeroed by the constructor
	HANDLE handle;                        // 0x14 the XInput device (0 until the controller is opened)
	void * manager;                       // 0x18 the manager it belongs to (from the id passed to Initialize)
	UINT port;                            // 0x1C the gamepad port (index of the id minus one)
	UINT objectCount;                     // 0x20
	const DIDEVICEOBJECTINSTANCE * objects;   // 0x24 the table at 0x001E21D0
	HANDLE eventHandle;                   // 0x28
	HRESULT lastResult;                   // 0x2C
	DIDEVCAPS caps;                   // 0x30
	DIDEVICEINSTANCE instance;        // 0x5C
	DIDATAFORMAT dataFormat;          // 0x2A0
	XINPUT_CAPABILITIES capabilities; // 0x2B8
	BYTE pad_0x2D1[3];
	DIJOYSTATE state;               // 0x2D4
	DIJOYSTATE previousState;       // 0x324
	AxisInfo axes[8];                 // 0x374
	XINPUT_FEEDBACK feedback[2];      // 0x3F4 [0] what was sent last, [1] what the game asks for (its rumble is at 0x47C)
};

extern const IID IID_IDirectInputDevice8;     // the interface id of the controller
extern const DIDEVICEOBJECTINSTANCE g_gamepadObjects[17];   // the objects of the device
extern const IID g_rumbleProperty;     // the property that the force feedback gain is set with

#endif
