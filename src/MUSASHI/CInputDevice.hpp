/* JSRF Decompilation: MUSASHI/CInputDevice.hpp
A device of the input library over a device of DirectInput: its description, its last state, the tracker that counts
how long each input has been held, and its effects and objects. The manager (CMGameInput8) makes one for each device
it finds. */

#ifndef CINPUTDEVICE_HPP
#define CINPUTDEVICE_HPP

#include "DirectInputWrapper.hpp"
#include "InputInterfaces.hpp"

#pragma intrinsic(_InterlockedIncrement)

struct CInputTracker;
struct TrackerInfo;

struct CInputDevice : IInputDevice {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG   __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG   __stdcall Release();
	virtual HRESULT __stdcall Initialize(DWORD manager, DWORD window, IDirectInputDevice8 * device);
	virtual HRESULT __stdcall AddEffect(IUnknown * object);
	virtual HRESULT __stdcall GetEffect(int index, IUnknown * * out);
	virtual HRESULT __stdcall RemoveEffect(IUnknown * object);
	virtual HRESULT __stdcall CreateEffectFromDesc(ForceEffectDescription * desc, IDirectInputEffect * * out);
	virtual HRESULT __stdcall CreateDeviceEffect(REFGUID rguid, const DIEFFECT * effect, IDirectInputEffect * * out, IUnknown * outer);
	virtual HRESULT __stdcall CopyDeviceInfo(DeviceDescription * out);
	virtual HRESULT __stdcall ReadDeviceState();
	virtual HRESULT __stdcall SetAxisRange(int axis, int min, int max);
	virtual HRESULT __stdcall ReacquireDevice();
	virtual HRESULT __stdcall NotImplemented(DWORD unused) { return E_NOTIMPL; }
	virtual HRESULT __stdcall GetTrackerInfo(TrackerInfo * info);
	virtual HRESULT __stdcall FindObject(UINT id, DWORD how, IUnknown * * out);
	virtual HRESULT __stdcall RemoveObject(CDeviceObject * object);
	virtual HRESULT __stdcall AddObject(CDeviceObject * object);
	virtual HRESULT __stdcall ApplyCooperativeLevel(DWORD hwnd, DWORD flags);
	virtual HRESULT __stdcall OpenControlPanel();
	virtual HRESULT __stdcall WriteProperty(REFGUID rguidProp, const DIPROPHEADER * header);
	virtual HRESULT __stdcall ReadProperty(REFGUID rguidProp, DIPROPHEADER * header);
	virtual HRESULT __stdcall GetObjectValue(int object, DWORD * value, DWORD * range);
	virtual HRESULT __stdcall GetDeviceCaps(DWORD * devType, DIDEVCAPS * caps);
	virtual HRESULT __stdcall GetDataFormat(DIDATAFORMAT * format);
	virtual HRESULT __stdcall SetDoublePressTime(DWORD doublePressTime);
	virtual HRESULT __stdcall GetDoublePressTime(DWORD * doublePressTime);
	virtual HRESULT __stdcall GetGranularity(DWORD * out);
	// The scalar deleting destructor, written out
	virtual CInputDevice * Destroy(BYTE flags);

	IUnknown *            owner;       // 0x04 the outer object
	ULONG                 refCnt;      // 0x008
	DWORD                 manager;     // 0x0C set by Initialize, 0 before
	DWORD                 window;      // 0x10
	StateMapping          stateMapping;      // 0x14 where the tracker counts what the state has
	CInputTracker *        tracker;     // 0x20
	DeviceDescription        info;        // 0x024
	DeviceState       state;       // 0x2B0 as last read
	IDirectInputDevice8 * native;      // 0x3B0 the device of DirectInput
	std::vector<IUnknown *>              unused_0x3B4;          // 0x3B4 only cleared, by the destructor
	DWORD                 cooperativeFlags;   // 0x3C4
	std::vector<IUnknown *>              effects;   // 0x3C8
	std::vector<CDeviceObject *>       objects;   // 0x3D8

	CInputDevice(IUnknown * owner);
	~CInputDevice();

	HRESULT __stdcall GetCooperativeFlags(DWORD devType, DWORD * out);
	HRESULT __stdcall GetAxisOffset(DIDEVCAPS * caps, UINT index, DWORD * out);
	HRESULT __stdcall CreateRampForce(DWORD duration, DWORD directionX, DWORD start, DWORD end, IDirectInputEffect * * out);
	HRESULT __stdcall CreateConstantForce(DWORD duration, DWORD directionX, DWORD force, IDirectInputEffect * * out);
	HRESULT __stdcall CreateSpringEffect(DWORD duration, DWORD axisOffset, DWORD offset, DWORD coefficient, IDirectInputEffect * * out);
	HRESULT __stdcall CreatePeriodicEffect(REFGUID guid, DWORD duration, DWORD angle, DWORD magnitude, DWORD offset, DWORD phase, DWORD period, IDirectInputEffect * * out);
	HRESULT __stdcall CreateSawtoothEffect(DWORD duration, DWORD direction, DWORD magnitude, DWORD offset, BOOL downward, DWORD period, IDirectInputEffect * * out);
	HRESULT __stdcall CreateTriangleEffect(DWORD duration, DWORD direction, DWORD magnitude, DWORD offset, DWORD phase, DWORD period, IDirectInputEffect * * out);
	HRESULT __stdcall GetKeyValue(int object, DWORD * value, DWORD * range);
	HRESULT __stdcall GetMouseValue(int object, DWORD * value, DWORD * range);
	HRESULT __stdcall GetJoystickValue(int object, DWORD * value, DWORD * range);
	HRESULT __stdcall PassStateToObjects();
};

#endif
