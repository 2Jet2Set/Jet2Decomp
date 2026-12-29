/* JSRF Decompilation: MUSASHI/ThreadFactory.cpp
0x0017A610-0x0017A9AF: the class factory of the threads (vtable 0x001E4190), the functions that make its two classes
and the entry points.

Order. The creators are static and stand ahead of the class, CreateInstance and LockServer are inline below it: in the
class body they would come out ahead of its scalar deleting destructor (docs/layout.md, "The front end's list").
*/

#include "fold_ThreadFactory.h"
#include "CMFile2.hpp"
#include "Thread.hpp"
#include "CAlertableThread.hpp"
#include "CEventGroup.hpp"

extern const IID CLSID_MThread;

// The names the factory's class goes by; no code reads them.
// Address: 0x0022ED18
const char * g_threadProgIds[3] = { "MThread", "MUSASHI.MThread", "MUSASHI.MThread.1" };

// Address: 0x002651D0
LONG g_threadLockCount = 0;

// Address: 0x0017A6D0
// Status: matching
// Makes a thread for the outer object.
static HRESULT __stdcall CreateThreadObject(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CMThread * object = new CMThread(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x0017A770
// Status: matching
// Makes an alertable thread for the outer object.
static HRESULT __stdcall CreateAlertableThreadObject(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CAlertableThread * object = new CAlertableThread(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// The class factory of the threads.
class CMThreadFactory : public IClassFactory {
public:
	CMThreadFactory() : outer(NULL), refCnt(1) {}

	// Address: 0x0017A610
	// Status: matching
	virtual ~CMThreadFactory() {}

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

// Address: 0x0017A630
// Status: matching
// IUnknown and IID_CMThread give a thread, IID_CAlertableThread an alertable one.
inline HRESULT __stdcall CMThreadFactory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CMThread)) {
		return CreateThreadObject(outer, (IUnknown * *)out);
	}
	if (IsSameIID(riid, IID_CAlertableThread)) {
		return CreateAlertableThreadObject(outer, (IUnknown * *)out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// Address: 0x0017A810
// Status: matching
inline HRESULT __stdcall CMThreadFactory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_threadLockCount);
	} else {
		_InterlockedDecrement(&g_threadLockCount);
	}
	return S_OK;
}

// Address: 0x0017A840
// Status: matching
// DllGetClassObject: the class factory for its class id.
HRESULT __stdcall GetThreadClassObject(REFCLSID clsid, REFIID riid, void * * out) {
	if (IsSameIID(clsid, CLSID_MThread)) {
		CMThreadFactory * factory = new CMThreadFactory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, out);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x0017A8C0
// Status: matching
// CoCreateInstance for the class: gets the factory, creates the object and asks it for the
// interface (the context is not used).
HRESULT __stdcall CreateThreadInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * out) {
	IClassFactory * factory;
	HRESULT hr = GetThreadClassObject(clsid, IID_IClassFactory, (void * *)&factory);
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

// Address: 0x0017A940
// Status: matching
// The entry point that makes an alertable thread and starts it; the thread is released again when that fails.
extern "C" HRESULT __stdcall StartAlertableThread(CEventGroup * extra, AlertCallback callback, void * param, DWORD flags, CAlertableThread * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateThreadInstance(CLSID_MThread, outer, 1, IID_CAlertableThread, (void * *)out);
		if (hr >= 0) {
			hr = (*out)->StartThread(extra, callback, param, flags);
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
