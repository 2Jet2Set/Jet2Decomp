/* JSRF Decompilation: MUSASHI/CMGameInput8.hpp
The manager of the input library: it enumerates the devices of DirectInput, makes a CInputDevice for each and a
CController for each set of controllers it is asked for. */

#ifndef CMGAMEINPUT8_HPP
#define CMGAMEINPUT8_HPP

#include "DirectInputWrapper.hpp"
#include "InputInterfaces.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

struct CController;
struct TrackerInfo;

struct CMGameInput8 : IInputManager {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef();
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Initialize(DWORD instance, DWORD window, DWORD unused);
	virtual HRESULT __stdcall SetEnumInterval(UINT interval);
	virtual HRESULT __stdcall PollDevices(UINT * deviceCount, UINT * controllerCount);
	virtual HRESULT __stdcall FindDevice(void * key, UINT kindAndIndex, IInputDevice * * out);
	virtual HRESULT __stdcall RemoveDevice(IUnknown * device);
	virtual HRESULT __stdcall CreateController(void * entry, DWORD * out);
	virtual HRESULT __stdcall AddController(CController * controller);
	virtual HRESULT __stdcall GetController(UINT index, CController * * out);
	virtual HRESULT __stdcall RemoveController(IUnknown * object);
	virtual HRESULT __stdcall ShowControlPanel();
	virtual HRESULT __stdcall CountDevicesOfType(UINT type, UINT * count);
	virtual HRESULT __stdcall SetDevicesDoublePressTime(DWORD doublePressTime);
	virtual HRESULT __stdcall CreateControllers(ControllerSetup * setup);
	virtual HRESULT __stdcall Shutdown();
	virtual HRESULT __stdcall GetControllerStates(DWORD index, ControllerRequest * request);
	virtual ~CMGameInput8();

	CMGameInput8(IUnknown * owner);
	HRESULT __stdcall EnumerateDevices();
	HRESULT __stdcall RefreshDevices();
	HRESULT __stdcall FindDeviceByName(char * name, BYTE index, IInputDevice * * out);
	HRESULT __stdcall FindDeviceByProductId(REFGUID guid, BYTE index, IInputDevice * * out);
	HRESULT __stdcall FindDeviceByType(UINT type, BYTE index, IInputDevice * * out);

	IUnknown *            owner;      // 0x04 the outer object
	ULONG                 refCnt;     // 0x08
	DWORD                 instance;   // 0x0C
	DWORD                 window;     // 0x10
	UINT                  enumInterval;   // 0x14 the frames between two enumerations, 0 never again
	UINT                  framesSinceEnum;   // 0x18
	DWORD                 unused_0x1C;
	DWORD                 unused_0x20;
	IDirectInput8 *       directInput;   // 0x24
	std::vector<DevicePtr> devices;    // 0x28
	std::vector<CController *> controllers;   // 0x38
	ControllerSetup * setup;   // 0x48 what CreateControllers was given
};

extern const IID CLSID_MGameInput8;

#endif
