/* JSRF Decompilation: MUSASHI/CDeviceObject.hpp
A button or an axis of an input device: its description and its state. CInputDevice makes one for each object that its lower
device enumerates. */

#ifndef CDEVICEOBJECT_HPP
#define CDEVICEOBJECT_HPP

#include "DirectInputWrapper.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

struct __declspec(novtable) IDeviceObject {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) = 0;
	virtual ULONG __stdcall AddRef() = 0;
	virtual ULONG __stdcall Release() = 0;
	virtual HRESULT __stdcall SetDescription(const DIDEVICEOBJECTINSTANCE * description) = 0;
	virtual HRESULT __stdcall GetState(DWORD * first, DWORD * second) = 0;
	virtual HRESULT __stdcall CopyName(char * name, UINT size) = 0;
	virtual HRESULT __stdcall SetState(DWORD first, DWORD second) = 0;
	virtual HRESULT __stdcall GetDescription(DIDEVICEOBJECTINSTANCE * description) = 0;
};

struct CDeviceObject : public IDeviceObject {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef();
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall SetDescription(const DIDEVICEOBJECTINSTANCE * description);
	virtual HRESULT __stdcall GetState(DWORD * first, DWORD * second);
	virtual HRESULT __stdcall CopyName(char * name, UINT size);
	virtual HRESULT __stdcall SetState(DWORD first, DWORD second);
	virtual HRESULT __stdcall GetDescription(DIDEVICEOBJECTINSTANCE * description);
	virtual ~CDeviceObject();

	CDeviceObject(IUnknown * owner);

	IUnknown * owner;                      // 0x04 the device
	ULONG refCnt;                          // 0x08
	DWORD state;                           // 0x0C the first word of GetState and SetState
	DWORD held;                            // 0x10
	DIDEVICEOBJECTINSTANCE instance;       // 0x14
};

#endif
