/* JSRF Decompilation: MUSASHI/InputInterfaces.hpp
The interfaces of the input wrapper's manager (CMGameInput8) and of its device objects (CInputDevice): their
virtual members without the destructor slot each class adds. The game makes the manager with CreateInputManager, opens a
device for each connected pad and reads its state through the tracker's description. */

#ifndef INPUTINTERFACES_HPP
#define INPUTINTERFACES_HPP

#include <xtl.h>

struct IDirectInputDevice8;
struct IDirectInputEffect;
struct DIEFFECT;
struct DIPROPHEADER;
struct ForceEffectDescription;
struct DeviceDescription;
struct CDeviceObject;
struct DIDEVCAPS;
struct DIDATAFORMAT;
struct ControllerSetup;
struct CController;
struct ControllerRequest;

// What GetTrackerInfo hands out: the type of the device, the size of the state and of the
// second buffer, and the arrays of the tracker.
struct TrackerInfo {
	DWORD devType;
	DWORD dataSize;
	DWORD countersSize;
	BYTE * state;
	int * held;
	int * doublePress;
	DWORD idleFrames;
};

struct __declspec(novtable) IInputDevice {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall Initialize(DWORD manager, DWORD window, IDirectInputDevice8 * device) = 0;
	virtual HRESULT __stdcall AddEffect(IUnknown * object) = 0;
	virtual HRESULT __stdcall GetEffect(int index, IUnknown * * out) = 0;
	virtual HRESULT __stdcall RemoveEffect(IUnknown * object) = 0;
	virtual HRESULT __stdcall CreateEffectFromDesc(ForceEffectDescription * desc, IDirectInputEffect * * out) = 0;
	virtual HRESULT __stdcall CreateDeviceEffect(const GUID * rguid, const DIEFFECT * effect, IDirectInputEffect * * out, IUnknown * outer) = 0;
	virtual HRESULT __stdcall CopyDeviceInfo(DeviceDescription * out) = 0;
	virtual HRESULT __stdcall ReadDeviceState() = 0;
	virtual HRESULT __stdcall SetAxisRange(int axis, int min, int max) = 0;
	virtual HRESULT __stdcall ReacquireDevice() = 0;
	virtual HRESULT __stdcall NotImplemented(DWORD unused) = 0;
	virtual HRESULT __stdcall GetTrackerInfo(TrackerInfo * info) = 0;               // slot 14: the state
	virtual HRESULT __stdcall FindObject(UINT id, DWORD how, IUnknown * * out) = 0;
	virtual HRESULT __stdcall RemoveObject(CDeviceObject * object) = 0;
	virtual HRESULT __stdcall AddObject(CDeviceObject * object) = 0;
	virtual HRESULT __stdcall ApplyCooperativeLevel(DWORD hwnd, DWORD flags) = 0;
	virtual HRESULT __stdcall OpenControlPanel() = 0;
	virtual HRESULT __stdcall WriteProperty(const GUID * rguidProp, const DIPROPHEADER * header) = 0;   // slot 20: sets a property
	virtual HRESULT __stdcall ReadProperty(const GUID * rguidProp, DIPROPHEADER * header) = 0;
	virtual HRESULT __stdcall GetObjectValue(int object, DWORD * value, DWORD * range) = 0;
	virtual HRESULT __stdcall GetDeviceCaps(DWORD * devType, DIDEVCAPS * caps) = 0;
	virtual HRESULT __stdcall GetDataFormat(DIDATAFORMAT * format) = 0;
	virtual HRESULT __stdcall SetDoublePressTime(DWORD doublePressTime) = 0;
	virtual HRESULT __stdcall GetDoublePressTime(DWORD * doublePressTime) = 0;
	virtual HRESULT __stdcall GetGranularity(DWORD * out) = 0;
};
extern const IID IID_IInputDevice;
extern const IID g_rumbleProperty;     // the property that sets the gain of the force feedback

struct __declspec(novtable) IInputManager {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall Initialize(DWORD instance, DWORD window, DWORD unused) = 0;
	virtual HRESULT __stdcall SetEnumInterval(UINT interval) = 0;
	virtual HRESULT __stdcall PollDevices(UINT * deviceCount, UINT * controllerCount) = 0; // slot 5
	virtual HRESULT __stdcall FindDevice(void * key, UINT kindAndIndex, IInputDevice * * out) = 0;   // slot 6: a device
	virtual HRESULT __stdcall RemoveDevice(IUnknown * device) = 0;
	virtual HRESULT __stdcall CreateController(void * entry, DWORD * out) = 0;
	virtual HRESULT __stdcall AddController(CController * controller) = 0;
	virtual HRESULT __stdcall GetController(UINT index, CController * * out) = 0;
	virtual HRESULT __stdcall RemoveController(IUnknown * object) = 0;
	virtual HRESULT __stdcall ShowControlPanel() = 0;
	virtual HRESULT __stdcall CountDevicesOfType(UINT type, UINT * count) = 0;
	virtual HRESULT __stdcall SetDevicesDoublePressTime(DWORD doublePressTime) = 0;
	virtual HRESULT __stdcall CreateControllers(ControllerSetup * setup) = 0;
	virtual HRESULT __stdcall Shutdown() = 0;
	virtual HRESULT __stdcall GetControllerStates(DWORD index, ControllerRequest * request) = 0;
};
extern const IID IID_IInputManager;

// The entry point of the wrapper (DirectInput8Create shaped): makes the manager and initializes it.
HRESULT __stdcall CreateInputManager(DWORD instance, DWORD window, DWORD unused, IInputManager * * out, IUnknown * outer);   // 0x0015FCC0

#endif
