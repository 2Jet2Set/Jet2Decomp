/* JSRF Decompilation: MUSASHI/InputManager.cpp
The object after Curves: the manager of the input wrapper, CMGameInput8, up to
0x00161C60. Its two lists are vectors of different types, so _Xlen and _Insert_n are instantiated
twice; the code folds and each second exception table stays in the image, ahead of the first.
*/

#include "Curves.hpp"
#include "CEventGroup.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

// The device whose vertical blank callback setVBlankCallback sets
#include <xtl.h>

extern UINT g_vblankCount;

// The factory's constructor, defined where the factory is made (InputManagerFactory.cpp has why).
inline CMGameInput8Factory::CMGameInput8Factory() : outer(0), refCnt(1) {
}

// Address: 0x0015FAF0
// Status: matching
// Makes the manager (the 0x4C bytes of CMGameInput8, constructed at 0x001616F0) and stores
// it in *out; E_OUTOFMEMORY and *out = NULL when that fails.
HRESULT __stdcall NewInputManager(IUnknown * outer, CMGameInput8 * * out) {
	if (out != NULL) {
		CMGameInput8 * manager = new CMGameInput8(outer);
		if (manager != NULL) {
			*out = manager;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x0015FB90
// Status: matching
// Slot 4 of the class factory (IClassFactory::LockServer).
HRESULT __stdcall CMGameInput8Factory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_inputManagerLockCount);
	} else {
		_InterlockedDecrement(&g_inputManagerLockCount);
	}
	return S_OK;
}

// Address: 0x0015FBC0
// Status: matching
// DllGetClassObject: the class factory of the manager.
HRESULT __stdcall GetInputManagerClassObject(const IID * clsid, const IID * riid, void * * ppv) {
	if (SameIID(clsid, &CLSID_MGameInput8)) {
		CMGameInput8Factory * factory = new CMGameInput8Factory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, ppv);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x0015FC40
// Status: matching
// CoCreateInstance for the manager: gets the class factory, makes the object and asks it for
// the interface (the context is not used).
HRESULT __stdcall CreateInputManagerInstance(const IID * clsid, IUnknown * outer, DWORD context, const IID * riid, void * * ppv) {
	IClassFactory * factory;
	HRESULT hr = GetInputManagerClassObject(clsid, &IID_IClassFactory, (void * *)&factory);
	if (hr >= 0) {
		IUnknown * object;
		hr = factory->CreateInstance(outer, *riid, (void * *)&object);
		if (hr >= 0) {
			hr = object->QueryInterface(*riid, ppv);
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

// Address: 0x0015FCC0
// Status: matching
// The entry point of the wrapper (DirectInput8Create shaped): makes the manager and
// initializes it; the manager is released again when that fails.
HRESULT __stdcall CreateInputManager(DWORD instance, DWORD window, DWORD unused, IInputManager * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateInputManagerInstance(&CLSID_MGameInput8, outer, 1, &IID_IInputManager, (void * *)out);
		if (hr >= 0) {
			hr = (*out)->Initialize(instance, window, unused);
			if (hr >= 0) {
				hr = (*out)->PollDevices(NULL, NULL);
			}
			if (hr < 0) {
				if (*out != NULL) {
					(*out)->Release();
					*out = NULL;
				}
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// The locks of the server (LockServer).

// Address: 0x00265178
LONG g_inputManagerLockCount = 0;
