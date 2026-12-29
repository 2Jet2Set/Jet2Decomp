/* JSRF Decompilation: MUSASHI/CAlertableThread.hpp
CMThread (Thread.hpp) with event groups and a wait in which completion routines can run.
*/

#ifndef CALERTABLETHREAD_HPP
#define CALERTABLETHREAD_HPP

#include "ClassFactory.hpp"
#include "Thread.hpp"
#include "CEventGroup.hpp"

extern const IID IID_CAlertableThread;

struct CAlertableThread;
typedef BOOL (__stdcall * AlertCallback)(CAlertableThread * self, DWORD index, void * param);

struct CAlertableThread {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release();
	virtual HRESULT __stdcall StartThread(void * extra, AlertCallback callback, void * param, DWORD flags);
	virtual HRESULT __stdcall AddEvent(void * event);
	virtual HRESULT __stdcall GetEvent(DWORD index, CEventGroup * * out);
	virtual HRESULT __stdcall RemoveEvent(CEventGroup * event);
	virtual HRESULT __stdcall SetWaitAll(ThreadParameters * parameters);
	virtual HRESULT __stdcall GetWaitAll(ThreadParameters * parameters);
	virtual HRESULT __stdcall Wait(DWORD milliseconds) {
		if (this->thread != NULL) {
			HANDLE event;
			this->doneEvent->GetEvent(&event);
			HANDLE handles[2];
			handles[0] = this->thread;
			handles[1] = event;
			DWORD result = WaitForMultipleObjects(2, handles, FALSE, milliseconds);
			if (result == 0) {
				CloseHandle(this->thread);
				this->thread = NULL;
				return E_FAIL;
			}
			if (result == 1) {
				return S_OK;
			}
			return result == WAIT_TIMEOUT ? S_FALSE : E_FAIL;
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall Resume();
	virtual HRESULT __stdcall Suspend() {
		if (this->thread != NULL) {
			SuspendThread(this->thread);
			return S_OK;
		}
		return CO_E_NOTINITIALIZED;
	}
	virtual HRESULT __stdcall SetPriority(int priority);
	virtual HRESULT __stdcall SetEventState(DWORD index, BOOL set, DWORD a);
	virtual ~CAlertableThread();

	CAlertableThread(IUnknown * outer);

	IUnknown * outer;                  // 0x04
	ULONG refCnt;                      // 0x08
	HANDLE thread;                     // 0x0C
	DWORD threadId;                    // 0x10
	BOOL waitAll;                      // 0x14 the thread waits for all events at once
	AlertCallback callback;        // 0x18
	void * param;                      // 0x1C
	CRITICAL_SECTION criticalSection;  // 0x20
	CEventGroup * doneEvent;          // 0x3C not set while the callback runs
	std::vector<void *> events;        // 0x40 CEventGroup *: the one that ends the thread, the one that wakes it, the caller's
};

HRESULT __stdcall WaitForAlertableEvents(CAlertableThread * self, DWORD * signaled);
DWORD __stdcall AlertableEventThreadProc(void * param);
extern "C" HRESULT __stdcall StartAlertableThread(CEventGroup * extra, AlertCallback callback, void * param, DWORD flags, CAlertableThread * * out, IUnknown * outer);

#endif
