// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/Thread.cpp
The thread that calls back for its events, CMThread (Thread.hpp).
*/

#include "stdafx.h"
#include "Thread.hpp"
#include "SoundSystemFactory.hpp"
#include "Event.hpp"
#include "CEventGroup.hpp"


HRESULT __stdcall CMThread::GetWaitAll(ThreadParameters * parameters) {
	if (this->thread != NULL) {
		if (parameters != NULL && parameters->size == sizeof(ThreadParameters)) {
			if (parameters->flags & THREAD_PARAM_WAIT_ALL) {
				parameters->waitAll = this->waitAll;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017A9B0
// Status: matching
// Waits until the callback isn't running (S_OK); S_FALSE when the time is over, E_FAIL when the thread has ended.
HRESULT __stdcall CMThread::Wait(DWORD milliseconds) {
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

// Address: 0x0017AA50
// Status: matching
HRESULT __stdcall CMThread::Resume() {
	if (this->thread != NULL) {
		this->doneEvent->ClearSignal();
		ResumeThread(this->thread);
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017AA80
// Status: matching
HRESULT __stdcall CMThread::Suspend() {
	if (this->thread != NULL) {
		SuspendThread(this->thread);
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017AAA0
// Status: matching
HRESULT __stdcall CMThread::QueryInterface(REFIID riid, void * * out) {
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CMThread)) {
		*out = this;
		this->AddRef();
		return S_OK;
	}
	*out = NULL;
	return E_NOINTERFACE;
}

// An event of the user, with a reference; S_FALSE for a place that is empty.
HRESULT __stdcall CMThread::GetEvent(DWORD index, void * * out) {
	if (this->thread != NULL) {
		index += 2;
		if (out != NULL) {
			if (index < this->events.size()) {
				CMEvent * event = this->events[index];
				if (event != NULL) {
					event->AddRef();
					*out = event;
					return S_OK;
				}
				*out = NULL;
				return S_FALSE;
			}
			*out = NULL;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}


// Address: 0x0017AB10
// Status: matching
// Symbol: ?copy_backward@std@@YA?AV?$_Ptrit@PAUCMEvent@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@1@V21@00@Z

// Address: 0x0017AB40
// Status: matching
// Symbol: ?_Uninit_copy@std@@YAPAPAUCMEvent@@V?$_Ptrit@PAUCMEvent@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@1@0PAPAU2@AAV?$allocator@PAUCMEvent@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0017AB70
// Status: matching
// Wakes the thread up to wait with the new value.
HRESULT __stdcall CMThread::SetWaitAll(const ThreadParameters * parameters) {
	if (this->thread != NULL) {
		if (parameters != NULL && parameters->size == sizeof(ThreadParameters)) {
			if (parameters->flags & THREAD_PARAM_WAIT_ALL) {
				this->waitAll = parameters->waitAll;
				this->events[THREAD_EVENT_UPDATE]->SignalEvent();
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017ABC0
// Status: matching
// Symbol: ?_Uninit_fill_n@std@@YAXPAPAUCMEvent@@IABQAU2@AAV?$allocator@PAUCMEvent@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0017ABF0
// Status: matching
// Symbol: ?_Tidy@?$vector@PAUCMEvent@@V?$allocator@PAUCMEvent@@@std@@@std@@IAEXXZ

// Address: 0x0017AC20
// Status: matching
// Ends the thread and waits for it.
CMThread::~CMThread() {
	if (this->thread != NULL) {
		this->events[THREAD_EVENT_STOP]->SignalEvent();
		ResumeThread(this->thread);
		WaitForSingleObject(this->thread, INFINITE);
		CloseHandle(this->thread);
	}
	for (std::vector<CMEvent *>::iterator p = this->events.begin(); p != this->events.end(); ++p) {
		if (*p != NULL) {
			(*p)->Release();
			*p = NULL;
		}
	}
	this->events.clear();
	if (this->doneEvent != NULL) {
		this->doneEvent->Release();
		this->doneEvent = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_threadObjectCount);
}

// Address: 0x0017AD10
// Status: matching

// Address: 0x0017AD30
// Status: matching
// Symbol: ?_Xlen@?$vector@PAUCMEvent@@V?$allocator@PAUCMEvent@@@std@@@std@@IBEXXZ

// Address: 0x0017ADB0
// Status: matching
// Symbol: ?_Insert_n@?$vector@PAUCMEvent@@V?$allocator@PAUCMEvent@@@std@@@std@@IAEXV?$_Ptrit@PAUCMEvent@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@2@IABQAUCMEvent@@@Z

// Address: 0x0017B050
// Status: matching
// Symbol: ?resize@?$vector@PAUCMEvent@@V?$allocator@PAUCMEvent@@@std@@@std@@QAEXIPAUCMEvent@@@Z

// Address: 0x0017B0D0
// Status: matching
// Symbol: ?resize@?$vector@PAXV?$allocator@PAX@std@@@std@@QAEXIPAX@Z

// Address: 0x0017B150
// Status: matching
// An original defect: outer is never stored, so nothing asks it for a reference.
CMThread::CMThread(IUnknown * outer)
 : outer(NULL), refCnt(1), thread(NULL), threadId(0), waitAll(0), callback(0), callbackParam(0), doneEvent(NULL) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	InitializeCriticalSection(&this->criticalSection);
	_InterlockedIncrement(&g_threadObjectCount);
}

// Address: 0x0017B1E0
// Status: matching
// Symbol: ?push_back@?$vector@PAUCMEvent@@V?$allocator@PAUCMEvent@@@std@@@std@@QAEXABQAUCMEvent@@@Z

// Address: 0x0017B250
// Status: matching
// signaled is the index of the event that ended the wait.
HRESULT __stdcall WaitForEvents(CMThread * self, DWORD * signaled) {
	HRESULT hr;
	if (self->events.size() != 0) {
		std::vector<CMEvent *>::iterator source = self->events.begin();
		std::vector<void *> handles;
		EnterCriticalSection(&self->criticalSection);
		handles.resize(self->events.size());
		std::vector<void *>::iterator begin = handles.begin();
		std::vector<void *>::iterator end = handles.end();
		std::vector<void *>::iterator dest = begin;
		for (; dest != end; ++dest, ++source) {
			HANDLE handle;
			(*source)->GetEvent(&handle);
			*dest = handle;
		}
		LeaveCriticalSection(&self->criticalSection);
		DWORD result = WaitForMultipleObjects(handles.size(), &handles[0], self->waitAll, INFINITE);
		if (result <= handles.size()) {
			if (signaled != NULL) {
				*signaled = result;
			}
			hr = S_OK;
		} else {
			hr = E_FAIL;
		}
		return hr;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017B390
// Status: matching
// Ends on event 0, waits anew on event 1, and calls back for the others until the callback returns FALSE. The test is held
// in an int: inline, the compiler copies it to the bottom of the loop.
DWORD __stdcall EventThreadProc(void * param) {
	CMThread * self = (CMThread *)param;
	for (;;) {
		DWORD signaled;
		int done = WaitForEvents(self, &signaled) < 0 || signaled == 0;
		if (done) {
			return 0;
		}
		if (signaled != 1) {
			self->doneEvent->ClearSignal();
			if (!self->callback(self, signaled - 2, self->callbackParam)) {
				return 0;
			}
			self->doneEvent->SignalEvent();
		}
	}
	return 0;
}

// Address: 0x0017B3E0
// Status: matching
// The events are the one that ends the thread, the one that wakes it up and the first of the user. An original defect: the
// reference that comes with the first of them stays.
HRESULT __stdcall CMThread::StartThread(CMEvent * extra, EventCallback callback, DWORD param, DWORD flags) {
	HRESULT hr;
	if (this->thread != NULL) {
		hr = CO_E_ALREADYINITIALIZED;
	} else {
		if (callback != NULL) {
			CMEvent * stop;
			CMEvent * update;
			hr = MakeEvent(TRUE, TRUE, &this->doneEvent, NULL);
			if (hr >= 0) {
				hr = MakeEvent(TRUE, FALSE, &stop, NULL);
				if (hr >= 0) {
					hr = MakeEvent(FALSE, FALSE, &update, NULL);
					if (hr >= 0) {
						stop->AddRef();
						this->events.push_back(stop);
						update->AddRef();
						this->events.push_back(update);
						if (update != NULL) {
							update->Release();
							update = NULL;
						}
						if (extra != NULL) {
							extra->AddRef();
							this->events.push_back(extra);
						}
						this->callback = callback;
						this->callbackParam = param;
						this->thread = CreateThread(NULL, 0, EventThreadProc, this, flags, &this->threadId);
						if (this->thread != NULL) {
							hr = S_OK;
						} else {
							hr = HRESULT_FROM_WIN32(GetLastError());
						}
					}
					if (hr < 0) {
						for (std::vector<CMEvent *>::iterator p = this->events.begin(); p != this->events.end(); ++p) {
							if (*p != NULL) {
								(*p)->Release();
								*p = NULL;
							}
						}
						this->events.clear();
					}
				}
				if (hr < 0) {
					if (this->doneEvent != NULL) {
						this->doneEvent->Release();
						this->doneEvent = NULL;
					}
				}
			}
		} else {
			hr = E_INVALIDARG;
		}
	}
	return hr;
}

// Address: 0x0017B580
// Status: matching
// Wakes the thread up to wait for it too.
HRESULT __stdcall CMThread::AddEvent(CMEvent * event) {
	if (this->thread != NULL) {
		if (event != NULL) {
			event->AddRef();
			this->events.push_back(event);
			this->events[THREAD_EVENT_UPDATE]->SignalEvent();
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017B5D0
// Status: matching
// NULL takes out all events of the user. An original defect: the place of a single one stays, empty, and WaitForEvents
// doesn't expect that.
HRESULT __stdcall CMThread::RemoveEvent(CMEvent * event) {
	if (this->thread != NULL) {
		if (event != NULL) {
			for (std::vector<CMEvent *>::iterator p = this->events.begin(); p != this->events.end(); ++p) {
				if (*p == event) {
					if (*p != NULL) {
						(*p)->Release();
						*p = NULL;
					}
					this->events[THREAD_EVENT_UPDATE]->SignalEvent();
					break;
				}
			}
		} else {
			std::vector<CMEvent *> * list = &this->events;
			if (list->size() > 2) {
				for (std::vector<CMEvent *>::iterator p = this->events.begin() + 2; p != this->events.end(); ++p) {
					if (*p != NULL) {
						(*p)->Release();
						*p = NULL;
					}
				}
				list->resize(2);
				this->events[THREAD_EVENT_UPDATE]->SignalEvent();
			}
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001E41A8
extern const IID IID_CAlertableThread = { 0x588210a2, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E41B8
extern const IID IID_CMThread = { 0x588210a1, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E41C8
extern const IID CLSID_MThread = { 0x588210a0, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x002651D4
LONG g_threadObjectCount = 0;

// The server lock count beside the object count; the factory's LockServer counts in g_threadLockCount.
// Address: 0x002651D8
LONG g_threadServerLocks = 0;
