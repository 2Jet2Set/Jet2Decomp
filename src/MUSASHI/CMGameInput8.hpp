/* JSRF Decompilation: MUSASHI/CMGameInput8.hpp
The manager of the input wrapper (vtable 0x001E1900, 0x4C bytes, CMGameInput8 and the objects in front of it): it
enumerates the devices through IDirectInput8, makes a device object (CInputDevice) for each and a controller object
(CController) for each description it is given. The virtual functions are in slot order. Slots 5, 9 and 15 are
defined in the device's object; AddRef is the shared library body 0x00177FE0, here inline; the virtual destructor
(0x00160C30) gives the scalar deleting destructor 0x00160EA0 in slot 18. Below it are its class factory and the entry
points that hand it out. */

#ifndef CMGAMEINPUT8_HPP
#define CMGAMEINPUT8_HPP

#include "DirectInputWrapper.hpp"
#include "InputInterfaces.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

struct CController;
struct TrackerInfo;

struct CMGameInput8 : IInputManager {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);                // 0x00160080 slot 0
	virtual ULONG   __stdcall AddRef();           // 0x00177FE0 slot 1
	virtual ULONG   __stdcall Release();                                                            // 0x0015FD40 slot 2
	virtual HRESULT __stdcall Initialize(DWORD instance, DWORD window, DWORD unused);            // slot 3
	virtual HRESULT __stdcall SetEnumInterval(UINT interval);                                          // slot 4
	virtual HRESULT __stdcall PollDevices(UINT * deviceCount, UINT * controllerCount);             // slot 5
	virtual HRESULT __stdcall FindDevice(void * key, UINT kindAndIndex, IInputDevice * * out);    // slot 6
	virtual HRESULT __stdcall RemoveDevice(IUnknown * device);                                      // slot 7
	virtual HRESULT __stdcall CreateController(void * entry, DWORD * out);                              // slot 8
	virtual HRESULT __stdcall AddController(CController * controller);                               // slot 9
	virtual HRESULT __stdcall GetController(UINT index, CController * * out);                      // slot 10
	virtual HRESULT __stdcall RemoveController(IUnknown * object);                                      // slot 11
	virtual HRESULT __stdcall ShowControlPanel();                                                       // slot 12
	virtual HRESULT __stdcall CountDevicesOfType(UINT type, UINT * count);                                // slot 13
	virtual HRESULT __stdcall SetDevicesDoublePressTime(DWORD doublePressTime);                                    // slot 14
	virtual HRESULT __stdcall CreateControllers(ControllerSetup * setup);                            // slot 15
	virtual HRESULT __stdcall Shutdown();                                                       // slot 16
	virtual HRESULT __stdcall GetControllerStates(DWORD index, ControllerRequest * request);       // slot 17
	virtual ~CMGameInput8();                                                                  // slot 18

	CMGameInput8(IUnknown * owner);                                                           // 0x001616F0
	HRESULT __stdcall EnumerateDevices();
	HRESULT __stdcall RefreshDevices();
	HRESULT __stdcall FindDeviceByName(char * name, BYTE index, IInputDevice * * out);                  // 0x00160200
	HRESULT __stdcall FindDeviceByProductId(const IID * guid, BYTE index, IInputDevice * * out);             // 0x00160270
	HRESULT __stdcall FindDeviceByType(UINT type, BYTE index, IInputDevice * * out);                    // 0x00160310

	IUnknown *            owner;      // 0x04 the argument of the constructor, AddRef'ed
	ULONG                 refCnt;     // 0x08
	DWORD                 instance;   // 0x0C the instance given to Initialize
	DWORD                 window;     // 0x10 the owner window given to Initialize (parent of the control panel)
	UINT                  enumInterval;   // 0x14 device re-enumeration interval, 0 = never
	UINT                  framesSinceEnum;   // 0x18 frames since the last enumeration
	DWORD                 unused_0x1C;
	DWORD                 unused_0x20;
	IDirectInput8 *       directInput;   // 0x24 the interface that enumerates the devices
	std::vector<DevicePtr> devices;    // 0x28
	std::vector<CController *> controllers;   // 0x38
	ControllerSetup * setup;   // 0x48
};

// ---- the class factory (vtable 0x001E185C) ----

extern const IID IID_IInputManager;     // the interface id of the manager
extern const IID CLSID_MGameInput8;       // the class id of the manager
extern LONG g_inputManagerLockCount;     // locks of the server (LockServer)

// The class has virtual functions in slot order, so the compiler emits the vtable 0x001E185C as
// data with its relocations. QueryInterface (0x00179350) and AddRef (0x00177FE0) are shared
// library bodies (QueryInterface is only declared);
// Release is the one body of every class factory (0x001664D0, claimed in CDirectInput8Factory.cpp),
// defined here inline as the same code. The scalar deleting destructor 0x0015FA60 is generated
// with the vtable (the destructor has nothing to do).
struct CMGameInput8Factory {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);           // 0x00179350, not defined here
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall CreateInstance(IUnknown * outer, const IID * riid, void * * ppv);  // 0x0015FA80 slot 3
	virtual HRESULT __stdcall LockServer(BOOL lock);                                         // 0x0015FB90 slot 4
	virtual ~CMGameInput8Factory();                                                        // slot 5: 0x0015FA60

	CMGameInput8Factory();

	DWORD outer;          // 0x04, as in the other class factories
	ULONG refCnt;       // 0x08
};

HRESULT __stdcall NewInputManager(IUnknown * outer, CMGameInput8 * * out);                   // 0x0015FAF0
HRESULT __stdcall GetInputManagerClassObject(const IID * clsid, const IID * riid, void * * ppv);      // 0x0015FBC0
HRESULT __stdcall CreateInputManagerInstance(const IID * clsid, IUnknown * outer, DWORD context, const IID * riid, void * * ppv); // 0x0015FC40

#endif
