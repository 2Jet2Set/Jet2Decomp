/* JSRF Decompilation: MUSASHI/MemStreamFactory.cpp
0x00174960-0x00174C1F: the class factory of the memory stream (vtable 0x001E3E80), the function that makes it and the
entry points.

Order. The creators are static and stand ahead of the class, CreateInstance and LockServer are inline below it: in the
class body they would come out ahead of its scalar deleting destructor (docs/layout.md, "The front end's list").
*/

#include "fold_MemStreamFactory.h"
#include "unwind_MemStreamFactory.h"
#include "CWave.hpp"

// The names the factory's class goes by; no code reads them.
// Address: 0x0022EBF0
const char * g_memStreamProgIds[3] = { "MemStream", "MUSASHI.MemStream", "MUSASHI.MemStream.1" };

// Address: 0x001E3E1C
const IID IID_IMemoryBuffer = { 0x58821142, 0x627c, 0x11d2, { 0xbd, 0x4e, 0x0, 0x0, 0xc0, 0x2d, 0xb0, 0xf3 } };

// Address: 0x001E3E2C
const IID IID_IMemoryStream = { 0x58821141, 0x627c, 0x11d2, { 0xbd, 0x4e, 0x0, 0x0, 0xc0, 0x2d, 0xb0, 0xf3 } };

// Address: 0x001E3E3C
extern const IID CLSID_MemStream = { 0x58821140, 0x627c, 0x11d2, { 0xbd, 0x4e, 0x0, 0x0, 0xc0, 0x2d, 0xb0, 0xf3 } };

// Address: 0x002651AC
LONG g_memStreamLockCount = 0;

// Address: 0x001749F0
// Status: matching
// Makes a memory stream for the outer object.
static HRESULT __stdcall CreateMemStream(IUnknown * outer, IUnknown * * out) {
	if (out != NULL) {
		CMemStream * object = new CMemStream(outer);
		if (object != NULL) {
			*out = (IUnknown *)object;
			return S_OK;
		}
		*out = NULL;
		return E_OUTOFMEMORY;
	}
	return E_INVALIDARG;
}

// The class factory of the memory streams.
class CMemStreamFactory : public IClassFactory {
public:
	CMemStreamFactory() : outer(NULL), refCnt(1) {}

	// Address: 0x00174960
	// Status: matching
	virtual ~CMemStreamFactory() {}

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

// Address: 0x00174980
// Status: matching
// IUnknown and IID_IMemoryStream give the memory stream.
inline HRESULT __stdcall CMemStreamFactory::CreateInstance(IUnknown * outer, REFIID riid, void * * out) {
	if (!IsSameIID(riid, IID_IUnknown) && !IsSameIID(riid, IID_IMemoryStream)) {
		*out = NULL;
		return E_NOINTERFACE;
	}
	return CreateMemStream(outer, (IUnknown * *)out);
}

// The names the factory's class goes by; no code reads them. Their strings lie ahead of the factory's vtable.

// Address: 0x00174A90
// Status: matching
inline HRESULT __stdcall CMemStreamFactory::LockServer(BOOL lock) {
	if (lock) {
		_InterlockedIncrement(&g_memStreamLockCount);
	} else {
		_InterlockedDecrement(&g_memStreamLockCount);
	}
	return S_OK;
}

// Address: 0x00174AC0
// Status: matching
// DllGetClassObject: the class factory of the memory stream.
HRESULT __stdcall GetMemStreamClassObject(REFCLSID clsid, REFIID riid, void * * ppv) {
	if (IsSameIID(clsid, CLSID_MemStream)) {
		CMemStreamFactory * factory = new CMemStreamFactory;
		if (factory != NULL) {
			HRESULT hr = factory->QueryInterface(riid, ppv);
			factory->Release();
			return hr;
		}
		return E_OUTOFMEMORY;
	}
	return CLASS_E_CLASSNOTAVAILABLE;
}

// Address: 0x00174B40
// Status: matching
// CoCreateInstance for the memory stream: gets the class factory, makes the object and asks it for
// the interface (the context is not used).
HRESULT __stdcall CreateMemStreamInstance(REFCLSID clsid, IUnknown * outer, DWORD context, REFIID riid, void * * ppv) {
	IClassFactory * factory;
	HRESULT hr = GetMemStreamClassObject(clsid, IID_IClassFactory, (void * *)&factory);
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

// Address: 0x00174BC0
// Status: matching
// The entry point: makes a memory stream and gives it the buffer.
HRESULT __stdcall CreateMemStreamFromBuffer(void * buffer, DWORD length, IMemoryStream * * out, IUnknown * outer) {
	HRESULT hr = CreateMemStreamInstance(CLSID_MemStream, outer, 1, IID_IMemoryStream, (void * *)out);
	if (hr >= 0) {
		HRESULT result = ((CMemStream *)*out)->InitStream(buffer, length);
		if (result < 0) {
			if (*out != NULL) {
				(*out)->Release();
				*out = NULL;
			}
		}
		return result;
	}
	return hr;
}
