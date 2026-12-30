/* JSRF Decompilation: MUSASHI/InputInterfaces.hpp
The interfaces of the input library's manager (CMGameInput8) and of its devices (CInputDevice). The game makes the
manager with CreateInputManager, opens a device for each connected pad and reads its state from the tracker's data. */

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

// What an input is, as FindObject and GetObjectValue take it: the code of a key, or one of these and an index.
enum {
	INPUT_JOY_BUTTON = 0x101,            // 32: down or not
	INPUT_JOY_AXIS = 0x121,              // 6
	INPUT_JOY_SLIDER = 0x127,            // 2
	INPUT_JOY_POV = 0x129,               // 4: the angle of a hat
	INPUT_JOY_ANALOG_BUTTON = 0x12D,     // 32: how hard a button is pressed
	INPUT_JOY_AXIS_DIRECTION = 0x14D,    // 2 for each axis: the way below and above the centre
	INPUT_JOY_POV_DIRECTION = 0x159,     // 4 for each hat: up, right, down, left
	INPUT_JOY_SLIDER_DIRECTION = 0x169,  // 2 for each slider
	INPUT_MOUSE_BUTTON = 0x201,          // 4
	INPUT_MOUSE_AXIS = 0x205,            // 3
	INPUT_MOUSE_ANALOG_BUTTON = 0x208,   // 4
};

// What the id is that FindObject looks for
enum {
	FIND_OBJECT_BY_INDEX = 0,
	FIND_OBJECT_BY_TYPE = 1,     // DIDFT_*, the instance with it
	FIND_OBJECT_BY_USAGE = 2,
	FIND_OBJECT_BY_INPUT = 3,    // INPUT_*
};

// What the key is that FindDevice looks for, in the second byte of kindAndIndex; else it is DIDEVTYPE_* or DI8DEVTYPE_*
enum {
	FIND_DEVICE_BY_NAME = 1,
	FIND_DEVICE_BY_PRODUCT = 2,
};

enum { DEFAULT_DOUBLE_PRESS_TIME = 20 };   // frames

// The tracker's data of a device: its state and, for each input, the frames held and since the press.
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
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall Initialize(DWORD manager, DWORD window, IDirectInputDevice8 * device) = 0;
	virtual HRESULT __stdcall AddEffect(IUnknown * object) = 0;
	virtual HRESULT __stdcall GetEffect(int index, IUnknown * * out) = 0;
	virtual HRESULT __stdcall RemoveEffect(IUnknown * object) = 0;
	virtual HRESULT __stdcall CreateEffectFromDesc(ForceEffectDescription * desc, IDirectInputEffect * * out) = 0;
	virtual HRESULT __stdcall CreateDeviceEffect(REFGUID rguid, const DIEFFECT * effect, IDirectInputEffect * * out,
			IUnknown * outer) = 0;
	virtual HRESULT __stdcall CopyDeviceInfo(DeviceDescription * out) = 0;
	virtual HRESULT __stdcall ReadDeviceState() = 0;
	virtual HRESULT __stdcall SetAxisRange(int axis, int min, int max) = 0;
	virtual HRESULT __stdcall ReacquireDevice() = 0;
	virtual HRESULT __stdcall NotImplemented(DWORD unused) = 0;
	virtual HRESULT __stdcall GetTrackerInfo(TrackerInfo * info) = 0;
	virtual HRESULT __stdcall FindObject(UINT id, DWORD how, IUnknown * * out) = 0;
	virtual HRESULT __stdcall RemoveObject(CDeviceObject * object) = 0;
	virtual HRESULT __stdcall AddObject(CDeviceObject * object) = 0;
	virtual HRESULT __stdcall ApplyCooperativeLevel(DWORD hwnd, DWORD flags) = 0;
	virtual HRESULT __stdcall OpenControlPanel() = 0;
	virtual HRESULT __stdcall WriteProperty(REFGUID rguidProp, const DIPROPHEADER * header) = 0;
	virtual HRESULT __stdcall ReadProperty(REFGUID rguidProp, DIPROPHEADER * header) = 0;
	virtual HRESULT __stdcall GetObjectValue(int object, DWORD * value, DWORD * range) = 0;
	virtual HRESULT __stdcall GetDeviceCaps(DWORD * devType, DIDEVCAPS * caps) = 0;
	virtual HRESULT __stdcall GetDataFormat(DIDATAFORMAT * format) = 0;
	virtual HRESULT __stdcall SetDoublePressTime(DWORD doublePressTime) = 0;
	virtual HRESULT __stdcall GetDoublePressTime(DWORD * doublePressTime) = 0;
	virtual HRESULT __stdcall GetGranularity(DWORD * out) = 0;
};
extern const IID IID_IInputDevice;
extern const IID g_rumbleProperty;     // the property of a gamepad that sets its motors: left lMin, right lMax, of 10000

struct __declspec(novtable) IInputManager {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG   __stdcall AddRef() = 0;
	virtual ULONG   __stdcall Release() = 0;
	virtual HRESULT __stdcall Initialize(DWORD instance, DWORD window, DWORD unused) = 0;
	virtual HRESULT __stdcall SetEnumInterval(UINT interval) = 0;
	virtual HRESULT __stdcall PollDevices(UINT * deviceCount, UINT * controllerCount) = 0;
	virtual HRESULT __stdcall FindDevice(void * key, UINT kindAndIndex, IInputDevice * * out) = 0;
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

// Makes the manager and initializes it.
HRESULT __stdcall CreateInputManager(DWORD instance, DWORD window, DWORD unused, IInputManager * * out, IUnknown * outer);

#endif
