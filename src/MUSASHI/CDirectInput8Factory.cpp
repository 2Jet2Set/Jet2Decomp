/* JSRF Decompilation: MUSASHI/CDirectInput8Factory.cpp
0x001664D0-0x001667CF: the class factory of the DirectInput wrapper (vtable 0x001E20A0), the function that makes it and
the entry points.

Order. The creators are static and stand ahead of the class, CreateInstance and LockServer are inline below it: in the
class body they would come out ahead of its scalar deleting destructor (docs/layout.md, "The front end's list").
*/

#include "fold_CDirectInput8Factory.h"
#include "ClassFactory.hpp"
#include "CDirectInput8.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

// The names the factory's class goes by; no code reads them.
// Address: 0x0022EA98
const char * g_directInputProgIds[3] = { "DirectInput8", "MUSASHI.DirectInput8", "MUSASHI.DirectInput8.1" };

// Address: 0x00265184
LONG g_directInputLockCount = 0;

// Address: 0x00166590
// Status: matching
// Makes the wrapper for the outer object.
static HRESULT __stdcall NewDirectInput8(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CDirectInput8 * object = new CDirectInput8(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// The class factory of the DirectInput wrapper.
class CDirectInput8Factory : public IClassFactory {
public:
	CDirectInput8Factory() : outer(NULL), refCnt(1) {}

	// Address: 0x00166500
	// Status: matching
	virtual ~CDirectInput8Factory() {}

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

	// Address: 0x001664D0
	// Status: matching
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

// Address: 0x00166520
// Status: matching
// IUnknown and IID_IDirectInput8 give the wrapper.
inline HRESULT __stdcall CDirectInput8Factory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IDirectInput8)) {
		return NewDirectInput8(outer, (IUnknown * *)out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// Address: 0x00166630
// Status: matching
inline HRESULT __stdcall CDirectInput8Factory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_directInputLockCount);
	} else {
		_InterlockedDecrement(&g_directInputLockCount);
	}
	return S_OK;
}

// Address: 0x00166660
// Status: matching
// Hands out the class factory of the input wrapper for its class id (DllGetClassObject).
HRESULT __stdcall GetDirectInputClassObject(REFCLSID clsid, REFIID riid, void * * out) {
	if (IsSameIID(clsid, CLSID_DirectInput8)) {
		CDirectInput8Factory * factory = new CDirectInput8Factory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, out);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x001666E0
// Status: matching
// CoCreateInstance for the input wrapper: gets the factory, creates the object and asks it for
// the interface.
HRESULT __stdcall CreateDirectInputInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * out) {
	IClassFactory * factory;
	HRESULT hr = GetDirectInputClassObject(clsid, IID_IClassFactory, (void * *)&factory);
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

// Address: 0x00166760
// Status: matching
// Makes the wrapper for riid and initializes it with instance and version (slot 7); the result is handed out with a
// reference of its own.
HRESULT __stdcall DirectInput8Create(DWORD instance, DWORD version, REFIID riid, void * * out, IUnknown * outer) {
	HRESULT hr;
	if (out) {
		IUnknown * object;
		hr = CreateDirectInputInstance(CLSID_DirectInput8, outer, 1, riid, (void * *)&object);
		if (hr >= 0) {
			hr = ((IDirectInput8 *)object)->Initialize(instance, version);
			if (hr >= 0) {
				object->AddRef();
				*out = object;
			}
			if (object != NULL) {
				object->Release();
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}
