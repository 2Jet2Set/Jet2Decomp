/* JSRF Decompilation: MUSASHI/InputManagerFactory.cpp
The class factory of the input library's manager and the library's entry point.

CreateInstance and LockServer are inline below the class: in its body they would come out ahead of its scalar deleting
destructor (docs/layout.md, "The front end's list").
*/

#include "fold_InputManagerFactory.h"
#include "CMGameInput8.hpp"
#include "ClassFactory.hpp"

// Address: 0x0015FA30
// Status: matching
// Symbol: ?IsSameIID@@YA_NABU_GUID@@0@Z

// No code reads these.
// Address: 0x0022EA10
const char * g_inputManagerProgIds[3] = { "MGameInput8", "MUSASHI.MGameInput8", "MUSASHI.MGameInput8.1" };

// Address: 0x00265178
LONG g_inputManagerLockCount = 0;

// Address: 0x0015FAF0
// Status: matching
// Makes the manager for the outer object.
static HRESULT __stdcall NewInputManager(IUnknown * outer, CMGameInput8 * * out) {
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

class CMGameInput8Factory : public IClassFactory {
public:
	CMGameInput8Factory() : outer(NULL), refCnt(1) {}

	// Address: 0x0015FA60
	// Status: matching
	virtual ~CMGameInput8Factory() {}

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

// Address: 0x0015FA80
// Status: matching
inline HRESULT __stdcall CMGameInput8Factory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IInputManager)) {
		hr = NewInputManager(outer, (CMGameInput8 * *)out);
	} else {
		*out = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x0015FB90
// Status: matching
inline HRESULT __stdcall CMGameInput8Factory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_inputManagerLockCount);
	} else {
		_InterlockedDecrement(&g_inputManagerLockCount);
	}
	return S_OK;
}

// Address: 0x0015FBC0
// Status: matching
// The library's DllGetClassObject.
HRESULT __stdcall GetInputManagerClassObject(REFCLSID clsid, REFIID riid, void * * ppv) {
	if (IsSameIID(clsid, CLSID_MGameInput8)) {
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
// The library's CoCreateInstance; the context is not used.
HRESULT __stdcall CreateInputManagerInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * ppv) {
	IClassFactory * factory;
	HRESULT hr = GetInputManagerClassObject(clsid, IID_IClassFactory, (void * *)&factory);
	if (hr >= 0) {
		IUnknown * object;
		hr = factory->CreateInstance(outer, riid, (void * *)&object);
		if (hr >= 0) {
			hr = object->QueryInterface(riid, ppv);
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
// Makes the manager, initializes it and looks for devices. A manager that fails is let go again.
HRESULT __stdcall CreateInputManager(DWORD instance, DWORD window, DWORD unused, IInputManager * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateInputManagerInstance(CLSID_MGameInput8, outer, CLSCTX_INPROC_SERVER, IID_IInputManager, (void * *)out);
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
