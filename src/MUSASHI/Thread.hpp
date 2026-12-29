/* JSRF Decompilation: MUSASHI/Thread.hpp
Declarations for Thread.cpp (MUSASHI, 0x0017A9B0-0x0017B8AF): the thread object of the
sound library, vtable 0x001E41D8 (13 slots, 0x50 bytes), the first class made by the class
factory CMThreadFactory (ThreadFactory.hpp), with the Dinkumware helpers of its vector.

The object owns a thread (the handle at +0x0C), a critical section (+0x20), an event object
that it asks for the handle to wait on (+0x3C, class CMEvent) and a vector of event
objects (+0x40; element 0 is set to stop the thread, element 1 to signal it). Its slots are
__stdcall members.
*/

#ifndef THREAD_HPP
#define THREAD_HPP

#include "CMFile2.hpp"

extern const IID IID_CMThread;    // the interface id of the thread object (the first class of the factory)
extern LONG g_threadObjectCount;          // the number of thread objects alive

struct CMThread;
struct CMEvent;
typedef BOOL (__stdcall * EventCallback)(CMThread * self, DWORD index, DWORD param);

// The parameters of slots 7 and 8 (0x0C bytes); bit 0 of the flags says the value is valid.
struct ThreadParameters {
	DWORD size;          // 0x00 0x0C
	DWORD flags;         // 0x04
	DWORD value;         // 0x08
};

// The thread object. QueryInterface answers IUnknown and its own interface id (0x001E41B8).
struct CMThread {
	virtual HRESULT __stdcall QueryInterface(const IID * riid, void * * ppvObject);   // 0x0017AAA0
	virtual ULONG __stdcall AddRef() { return _InterlockedIncrement((long *)&refCnt); }   // shared body 0x00177FE0
	virtual ULONG __stdcall Release() {                                         // shared body 0x00165E90
		if (_InterlockedDecrement((long *)&refCnt) == 0) {
			delete this;
			return 0;
		}
		return refCnt;
	}
	virtual HRESULT __stdcall StartThread(CMEvent * extra, EventCallback callback, DWORD param, DWORD flags);  // slot 3: starts the thread
	virtual HRESULT __stdcall AddEvent(CMEvent * event);              // slot 4: adds an event
	virtual HRESULT __stdcall GetEvent(DWORD index, void * * out);          // slot 5: gets an event
	virtual HRESULT __stdcall RemoveEvent(CMEvent * event);              // slot 6: removes an event or all
	virtual HRESULT __stdcall SetWaitAll(const ThreadParameters * parameters); // slot 7
	virtual HRESULT __stdcall GetWaitAll(ThreadParameters * parameters);  // slot 8: reads the wait-for-all flag
	virtual HRESULT __stdcall Wait(DWORD milliseconds);                 // slot 9: waits for the thread or the event
	virtual HRESULT __stdcall Resume();                                   // slot 10: resumes the thread
	virtual HRESULT __stdcall Suspend();                                   // slot 11: suspends the thread
	virtual ~CMThread();                                                   // 0x0017AC20, scalar deleting destructor 0x0017AD10

	CMThread(IUnknown * outer);                                            // 0x0017B150

	IUnknown * outer;      // 0x04
	ULONG refCnt;          // 0x08
	HANDLE thread;         // 0x0C
	DWORD threadId;
	DWORD waitAll;        // set by slot 7
	EventCallback callback;   // 0x18 the callback of the thread
	DWORD callbackParam;
	CRITICAL_SECTION criticalSection;   // 0x20
	CMEvent * doneEvent;  // 0x3C the event object whose handle slot 9 waits on
	std::vector<CMEvent *> events;  // 0x40
};

HRESULT __stdcall WaitForEvents(CMThread * self, DWORD * signaled);  // the wait of the thread
DWORD __stdcall EventThreadProc(void * param);                             // the thread

#endif
