// CompileFlags: /Ogityb2 /GF /GX /Gy
/* JSRF Decompilation: MUSASHI/DeviceObject.cpp
An object of a device of the input library, CDeviceObject (CDeviceObject.hpp).
*/

#include "fold_DeviceObject.h"
#include "DeviceObject.hpp"

ULONG __stdcall CDeviceObject::AddRef() {
	return _InterlockedIncrement((long *)&refCnt);
}

ULONG __stdcall CDeviceObject::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		delete this;
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00165350
// Status: matching
HRESULT __stdcall CDeviceObject::SetDescription(const DIDEVICEOBJECTINSTANCE * description) {
	if (description != NULL) {
		this->instance = *description;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00165380
// Status: matching
// The value and the frames it has been held, each only when asked for.
HRESULT __stdcall CDeviceObject::GetState(DWORD * first, DWORD * second) {
	if (first != NULL) {
		*first = this->state;
	}
	if (second != NULL) {
		*second = this->held;
	}
	return S_OK;
}

// Address: 0x001653B0
// Status: matching
// The name, cut to size - 1 characters.
HRESULT __stdcall CDeviceObject::CopyName(char * name, UINT size) {
	if (name != NULL && size != 0) {
		if (size > 1) {
			strncpy(name, this->instance.tszName, size - 1);
		}
		name[size - 1] = '\0';
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00165400
// Status: matching
HRESULT __stdcall CDeviceObject::SetState(DWORD first, DWORD second) {
	this->state = first;
	this->held = second;
	return S_OK;
}

// Address: 0x00165420
// Status: matching
HRESULT __stdcall CDeviceObject::GetDescription(DIDEVICEOBJECTINSTANCE * description) {
	if (description != NULL && description->dwSize == sizeof(DIDEVICEOBJECTINSTANCE)) {
		*description = this->instance;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00165450
// Status: matching
HRESULT __stdcall CDeviceObject::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CDeviceObject)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->owner != NULL) {
		hr = this->owner->QueryInterface(riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x001654E0
// Status: matching
CDeviceObject::CDeviceObject(IUnknown * owner)
 : owner(owner), refCnt(1), state(0), held(0) {
	if (owner != NULL) {
		owner->AddRef();
	}
	memset(&this->instance, 0, sizeof(this->instance));
	_InterlockedIncrement(&g_inputObjectCount);
}

// Address: 0x00165530
// Status: matching
CDeviceObject::~CDeviceObject() {
	if (owner != NULL) {
		owner->Release();
		owner = NULL;
	}
	_InterlockedDecrement(&g_inputObjectCount);
}
