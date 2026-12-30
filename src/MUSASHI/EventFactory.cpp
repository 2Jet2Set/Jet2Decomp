/* JSRF Decompilation: MUSASHI/EventFactory.cpp
The class factory of the events and the library's entry points for them.

CreateInstance and LockServer are inline below the class: in its body they would come out ahead of its scalar deleting
destructor (docs/layout.md, "The front end's list").
*/

#include "fold_EventFactory.h"
#include "CMFile2.hpp"
#include "Event.hpp"
#include "CEventGroup.hpp"

extern const IID CLSID_MEvent;

// No code reads these.
// Address: 0x0022ED0C
const char * g_eventProgIds[3] = { "MEvent", "MUSASHI.MEvent", "MUSASHI.MEvent.1" };

// Address: 0x002651C4
LONG g_eventLockCount = 0;

// Address: 0x001794A0
// Status: matching
static HRESULT __stdcall CreateEventObject(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CMEvent * object = new CMEvent(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// Address: 0x00179540
// Status: matching
static HRESULT __stdcall CreateEventGroup(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CEventGroup * object = new CEventGroup(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

class CMEventFactory : public IClassFactory {
public:
	CMEventFactory() : outer(NULL), refCnt(1) {}

	// Address: 0x001793E0
	// Status: matching
	virtual ~CMEventFactory() {}

	// Address: 0x00179350
	// Status: matching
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

// Address: 0x00179400
// Status: matching
inline HRESULT __stdcall CMEventFactory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CMEvent)) {
		return CreateEventObject(outer, (IUnknown * *)out);
	}
	if (IsSameIID(riid, IID_CEventGroup)) {
		return CreateEventGroup(outer, (IUnknown * *)out);
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// Address: 0x001795E0
// Status: matching
inline HRESULT __stdcall CMEventFactory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_eventLockCount);
	} else {
		_InterlockedDecrement(&g_eventLockCount);
	}
	return S_OK;
}

// Address: 0x00179610
// Status: matching
// The library's DllGetClassObject for the events.
HRESULT __stdcall GetEventClassObject(REFCLSID clsid, REFIID riid, void * * out) {
	if (IsSameIID(clsid, CLSID_MEvent)) {
		CMEventFactory * factory = new CMEventFactory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, out);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x00179690
// Status: matching
// CoCreateInstance for the events; the context is not used.
HRESULT __stdcall CreateEventInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * out) {
	IClassFactory * factory;
	HRESULT hr = GetEventClassObject(clsid, IID_IClassFactory, (void * *)&factory);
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

// Address: 0x00179710
// Status: matching
extern "C" HRESULT __stdcall MakeEvent(BOOL manualReset, BOOL initialState, CMEvent * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateEventInstance(CLSID_MEvent, outer, CLSCTX_INPROC_SERVER, IID_CMEvent, (void * *)out);
		if (hr >= 0) {
			hr = (*out)->attachNewEvent(manualReset, initialState);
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

// Address: 0x00179770
// Status: matching
extern "C" HRESULT __stdcall MakeEventGroup(void * attributes, BOOL manualReset, BOOL initialState, const char * eventName,
		CEventGroup * * out, IUnknown * outer) {
	HRESULT hr;
	if (out != NULL) {
		hr = CreateEventInstance(CLSID_MEvent, outer, CLSCTX_INPROC_SERVER, IID_CEventGroup, (void * *)out);
		if (hr >= 0) {
			hr = (*out)->MakeEvent(attributes, manualReset, initialState, eventName);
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
