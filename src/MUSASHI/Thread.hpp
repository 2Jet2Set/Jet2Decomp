/* JSRF Decompilation: MUSASHI/Thread.hpp
A thread that waits for events and calls back with the one that was set.
*/

#ifndef THREAD_HPP
#define THREAD_HPP

#include "CMFile2.hpp"

extern const IID IID_CMThread;
extern LONG g_threadObjectCount;          // the threads alive

struct CMThread;
struct CMEvent;
typedef BOOL (__stdcall * EventCallback)(CMThread * self, DWORD index, DWORD param);

// The events of a thread
enum {
	THREAD_EVENT_STOP,
	THREAD_EVENT_UPDATE,
	THREAD_EVENT_USER        // the first of the caller's
};

// What SetWaitAll and GetWaitAll take
#define THREAD_PARAM_WAIT_ALL 1

struct ThreadParameters {
	DWORD size;
	DWORD flags;         // THREAD_PARAM_*
	DWORD waitAll;
};

struct CMThread {
	virtual HRESULT __stdcall QueryInterface(REFIID riid, void * * ppvObject);
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }
	virtual ULONG __stdcall Release() {
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall StartThread(CMEvent * extra, EventCallback callback, DWORD param, DWORD flags);
	virtual HRESULT __stdcall AddEvent(CMEvent * event);
	virtual HRESULT __stdcall GetEvent(DWORD index, void * * out);
	virtual HRESULT __stdcall RemoveEvent(CMEvent * event);
	virtual HRESULT __stdcall SetWaitAll(const ThreadParameters * parameters);
	virtual HRESULT __stdcall GetWaitAll(ThreadParameters * parameters);
	virtual HRESULT __stdcall Wait(DWORD milliseconds);
	virtual HRESULT __stdcall Resume();
	virtual HRESULT __stdcall Suspend();
	virtual ~CMThread();

	CMThread(IUnknown * outer);

	IUnknown * outer;      // 0x04
	ULONG refCnt;          // 0x08
	HANDLE thread;         // 0x0C
	DWORD threadId;
	DWORD waitAll;        // the thread waits for all events at once
	EventCallback callback;   // 0x18
	DWORD callbackParam;
	CRITICAL_SECTION criticalSection;   // 0x20
	CMEvent * doneEvent;  // 0x3C not set while the callback runs
	std::vector<CMEvent *> events;  // 0x40 THREAD_EVENT_*
};

HRESULT __stdcall WaitForEvents(CMThread * self, DWORD * signaled);
DWORD __stdcall EventThreadProc(void * param);

#endif
