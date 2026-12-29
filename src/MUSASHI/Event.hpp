/* JSRF Decompilation: MUSASHI/Event.hpp
An event of Windows as an object (MakeEvent makes one).
*/

#ifndef EVENT_HPP
#define EVENT_HPP

#include "ClassFactory.hpp"

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)


extern const IID IID_CMEvent;
extern LONG g_eventObjectCount;          // the events and event groups alive

struct CMEvent {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall attachNewEvent(BOOL manualReset, BOOL initialState);
	virtual HRESULT __stdcall GetEvent(HANDLE * out) {
		if (this->event != NULL) {
			if (out != NULL) {
				*out = this->event;
				return S_OK;
			}
			return E_INVALIDARG;
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall WaitForEvent(DWORD milliseconds);
	virtual HRESULT __stdcall SignalEvent();
	virtual HRESULT __stdcall ClearSignal();
	virtual ~CMEvent();

	CMEvent(IUnknown * outer);

	IUnknown * outer;      // 0x04
	ULONG refCnt;          // 0x08
	HANDLE event;          // 0x0C
};

// Makes an event; outer is the object that holds it, or NULL.
extern "C" HRESULT __stdcall MakeEvent(BOOL manualReset, BOOL initialState, CMEvent * * out, IUnknown * outer);

#endif
