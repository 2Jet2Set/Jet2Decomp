/* JSRF Decompilation: MUSASHI/InputDeviceClasses.hpp
The tracker of a device: it keeps the last state and counts for how many frames each key, button and axis has been held. */

#ifndef INPUTDEVICECLASSES_HPP
#define INPUTDEVICECLASSES_HPP

#include "DirectInputWrapper.hpp"

#pragma intrinsic(_InterlockedIncrement)

struct CInputDevice;

#include "InputInterfaces.hpp"

struct __declspec(novtable) IInputTracker {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	virtual HRESULT __stdcall AttachDevice(CInputDevice * device) = 0;
	virtual HRESULT __stdcall GetTrackerInfo(TrackerInfo * info) = 0;
	virtual HRESULT __stdcall UpdateState(const void * state) = 0;
	virtual HRESULT __stdcall SetDoublePressTime(DWORD doublePressTime) = 0;
	virtual HRESULT __stdcall GetDoublePressTime(DWORD * doublePressTime) = 0;
};

struct CInputTracker : public IInputTracker {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall AttachDevice(CInputDevice * device);
	virtual HRESULT __stdcall GetTrackerInfo(TrackerInfo * info);
	virtual HRESULT __stdcall UpdateState(const void * state);
	virtual HRESULT __stdcall SetDoublePressTime(DWORD doublePressTime);
	virtual HRESULT __stdcall GetDoublePressTime(DWORD * doublePressTime);
	virtual ~CInputTracker();

	CInputTracker(IUnknown * owner);

	HRESULT __stdcall TrackJoystick();
	HRESULT __stdcall TrackKeyboard();
	HRESULT __stdcall TrackMouse();

	IUnknown * owner;                      // 0x04
	ULONG refCnt;                          // 0x08
	CInputDevice * device;                 // 0x0C
	DWORD devType;                         // 0x10
	DeviceState state;                 // 0x14
	int held[256];                         // 0x114 in frames
	int doublePress[256];                  // 0x514 frames since the press, 0 long after it, negative for a double press
	DWORD dataSize;                        // 0x914 of the state
	DWORD countersSize;                       // 0x918 of held and of doublePress
	DIDEVCAPS caps;                    // 0x91C
	DWORD idleFrames;                      // 0x948 since anything changed
	int doublePressTime;                   // 0x94C in frames
};

#endif
