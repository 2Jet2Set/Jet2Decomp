// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/SoundSystemFactory.cpp
The class factory of the sound system and the library's entry point for it.

CreateInstance and LockServer are inline below the class: in its body they would come out ahead of its scalar deleting
destructor (docs/layout.md, "The front end's list").
*/

#include "stdafx.h"
#include "fold_SoundSystemFactory.h"
#include "SoundSystemFactory.hpp"
#include "CStreamSound.hpp"
#include "CEventGroup.hpp"

// No code reads these.
// Address: 0x0022EBB8
const char * g_soundProgIds[3] = { "MGameSound8", "MUSASHI.MGameSound8", "MUSASHI.MGameSound8.1" };

// Address: 0x00265194
LONG g_soundLockCount = 0;

// Address: 0x00167F00
// Status: matching
static HRESULT __stdcall NewSoundSystem(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CMGameSound8 * system = new CMGameSound8(outer);
		if (system != NULL) {
			*out = (IUnknown *)system;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

class CMGameSound8Factory : public IClassFactory {
public:
	CMGameSound8Factory() : outer(NULL), refCnt(1) {}

	// Address: 0x00167E70
	// Status: matching
	virtual ~CMGameSound8Factory() {}

	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject) {
		HRESULT hr;
		if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IClassFactory)) {
			*ppvObject = this;
			AddRef();
			hr = S_OK;
		} else {
			if (outer != NULL) {
				hr = outer->QueryInterface(riid, ppvObject);
			} else {
				*ppvObject = NULL;
				hr = E_NOINTERFACE;
			}
		}
		return hr;
	}

	virtual ULONG __stdcall AddRef() {
		return _InterlockedIncrement((long *)&refCnt);
	}

	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}

	virtual HRESULT __stdcall CreateInstance(IUnknown * outer, REFIID riid, void * * out);
	virtual HRESULT __stdcall LockServer(BOOL lock);

private:
	IUnknown * outer;
	ULONG refCnt;
};

// Address: 0x00167E90
// Status: matching
inline HRESULT __stdcall CMGameSound8Factory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_ISoundSystem)) {
		return NewSoundSystem(outer, (IUnknown * *)out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// Address: 0x00167FA0
// Status: matching
inline HRESULT __stdcall CMGameSound8Factory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_soundLockCount);
	} else {
		_InterlockedDecrement(&g_soundLockCount);
	}
	return S_OK;
}

// Address: 0x00167FD0
// Status: matching
// The library's DllGetClassObject for the sound system.
HRESULT __stdcall GetSoundClassObject(REFCLSID clsid, REFIID riid, void * * out) {
	if (IsSameIID(clsid, CLSID_MGameSound8)) {
		CMGameSound8Factory * factory = new CMGameSound8Factory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, out);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x00168050
// Status: matching
// CoCreateInstance for the sound system; the context is not used.
HRESULT __stdcall CreateSoundInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * out) {
	IClassFactory * factory;
	HRESULT hr = GetSoundClassObject(clsid, IID_IClassFactory, (void * *)&factory);
	if (hr >= 0) {
		IUnknown * object;
		hr = factory->CreateInstance(outer, riid, (void * *)&object);
		if (hr >= 0) {
			hr = object->QueryInterface(riid, out);
			if (object != NULL) {
				object->Release();
				object = NULL;
			}
		}
		if (factory != NULL) {
			factory->Release();
		}
	}
	return hr;
}

// Address: 0x001680D0
// Status: matching
// Makes the sound system; window is the window DirectSound cooperates with.
HRESULT __stdcall CreateSoundSystem(DWORD window, IUnknown * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateSoundInstance(CLSID_MGameSound8, outer, CLSCTX_INPROC_SERVER, IID_ISoundSystem, (void * *)out);
		if (hr >= 0) {
			CMGameSound8 * system = (CMGameSound8 *)*out;
			hr = system->CreateDirectSound(window);
			if (hr < 0 && *out != NULL) {
				(*out)->Release();
				*out = NULL;
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}
