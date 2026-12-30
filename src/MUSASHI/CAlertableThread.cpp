// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/CAlertableThread.cpp
The thread with an alertable wait, CAlertableThread (CAlertableThread.hpp).
*/

#include "stdafx.h"
#include "fold_CAlertableThread.h"
#include "CAlertableThread.hpp"

static inline void SafeRelease(CEventGroup * * pointer) {
	if (*pointer != NULL) {
		(*pointer)->Release();
		*pointer = NULL;
	}
}

// Address: 0x0017B6A0
// Status: matching
ULONG __stdcall CAlertableThread::Release() {
	if (_InterlockedDecrement((long *)&refCnt) == 0) {
		delete this;
		return 0;
	}
	return refCnt;
}

// Address: 0x0017B6D0
// Status: matching
HRESULT __stdcall CAlertableThread::GetWaitAll(ThreadParameters * parameters) {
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

// Address: 0x0017B710
// Status: matching
HRESULT __stdcall CAlertableThread::Resume() {
	if (this->thread != NULL) {
		this->doneEvent->ResetEventTree(0);
		ResumeThread(this->thread);
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017B740
// Status: matching
HRESULT __stdcall CAlertableThread::SetPriority(int priority) {
	if (this->thread != NULL) {
		return SetThreadPriority(this->thread, priority) ? S_OK : E_FAIL;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017B770
// Status: matching
// index counts the caller's events.
HRESULT __stdcall CAlertableThread::SetEventState(DWORD index, BOOL set, DWORD a) {
	HRESULT hr;
	if (this->thread != NULL) {
		CEventGroup * event;
		hr = this->GetEvent(index, &event);
		if (hr == 0) {
			if (set) {
				hr = ((CEventGroup *)event)->SetEventTree(a);
			} else {
				hr = ((CEventGroup *)event)->ResetEventTree(a);
			}
			if (event != NULL) {
				((CEventGroup *)event)->Release();
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0017B7D0
// Status: matching
HRESULT __stdcall CAlertableThread::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CAlertableThread)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x0017B840
// Status: matching
// index counts the caller's events; S_FALSE for an empty place.
HRESULT __stdcall CAlertableThread::GetEvent(DWORD index, CEventGroup * * out) {
	if (this->thread != NULL) {
		index += THREAD_EVENT_USER;
		if (out != NULL) {
			if (index < this->events.size()) {
				CEventGroup * event = (CEventGroup *)this->events[index];
				if (event != NULL) {
					((CEventGroup *)event)->AddRef();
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

// Address: 0x0017B8C0
// Status: matching
// Tells the thread whether to wait for all events at once.
HRESULT __stdcall CAlertableThread::SetWaitAll(ThreadParameters * parameters) {
	if (this->thread != NULL) {
		if (parameters != NULL && parameters->size == sizeof(ThreadParameters)) {
			if (parameters->flags & THREAD_PARAM_WAIT_ALL) {
				this->waitAll = parameters->waitAll;
				((CEventGroup *)this->events[THREAD_EVENT_UPDATE])->SetEventTree(0);
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0017B910
// Status: matching
CAlertableThread::~CAlertableThread() {
	if (this->thread != NULL) {
		((CEventGroup *)this->events[THREAD_EVENT_STOP])->SetEventTree(0);
		ResumeThread(this->thread);
		WaitForSingleObject(this->thread, INFINITE);
		CloseHandle(this->thread);
	}
	for (std::vector<void *>::iterator p = this->events.begin(); p != this->events.end(); ++p) {
		if (*p != NULL) {
			((CEventGroup *)*p)->Release();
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

// Address: 0x0017BA00
// Status: matching

// Address: 0x0017BA20
// Status: matching
CAlertableThread::CAlertableThread(IUnknown * outer)
 : outer(outer), refCnt(1), thread(NULL), threadId(0), waitAll(FALSE), callback(NULL), param(NULL), doneEvent(NULL) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	InitializeCriticalSection(&this->criticalSection);
	_InterlockedIncrement(&g_threadObjectCount);
}

// Address: 0x0017BAB0
// Status: matching
// Waits for the events; signaled is the one that was set. S_FALSE when a completion routine ran.
HRESULT __stdcall WaitForAlertableEvents(CAlertableThread * self, DWORD * signaled) {
	HRESULT hr;
	if (self->events.size() != 0) {
		std::vector<void *>::iterator source = self->events.begin();
		std::vector<void *> handles;
		EnterCriticalSection(&self->criticalSection);
		handles.resize(self->events.size(), NULL);
		std::vector<void *>::iterator begin = handles.begin();
		std::vector<void *>::iterator end = handles.end();
		std::vector<void *>::iterator dest = begin;
		for (; dest != end; ++dest, ++source) {
			HANDLE handle;
			((CEventGroup *)*source)->GetEvent(&handle);
			*dest = handle;
		}
		LeaveCriticalSection(&self->criticalSection);
		DWORD result = WaitForMultipleObjectsEx(handles.size(), &handles[0], self->waitAll, INFINITE, TRUE);
		if (result <= handles.size()) {
			if (signaled != NULL) {
				*signaled = result;
			}
			hr = S_OK;
		} else {
			hr = result == WAIT_IO_COMPLETION ? S_FALSE : E_FAIL;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0017BC00
// Status: matching
// The thread: calls back for each of the caller's events that is set, until the callback returns 0 or the first event
// ends it. The second one makes it wait anew, with the events there are now.
DWORD __stdcall AlertableEventThreadProc(void * param) {
	CAlertableThread * self = (CAlertableThread *)param;
	BOOL again = TRUE;
	DWORD signaled;
	do {
		HRESULT hr = WaitForAlertableEvents(self, &signaled);
		if (hr == 0) {
			if (signaled == THREAD_EVENT_STOP) {
				break;
			}
			if (signaled == THREAD_EVENT_UPDATE) {
				again = TRUE;
				continue;
			}
			if (signaled < (DWORD)-1) {
				signaled -= THREAD_EVENT_USER;
			}
			self->doneEvent->ResetEventTree(0);
			again = self->callback(self, signaled, self->param);
			if (!again) {
				break;
			}
			self->doneEvent->SetEventTree(0);
		} else if (hr < 0) {
			break;
		}
	} while (again);
	return 0;
}

// Address: 0x0017BC70
// Status: matching
HRESULT __stdcall CAlertableThread::StartThread(void * extra, AlertCallback callback, void * param, DWORD flags) {
	HRESULT hr;
	if (this->thread != NULL) {
		hr = CO_E_ALREADYINITIALIZED;
	} else {
		if (callback != NULL) {
			void * stop;
			void * update;
			hr = MakeEventGroup(NULL, TRUE, TRUE, NULL, &this->doneEvent, NULL);
			if (hr >= 0) {
				hr = MakeEventGroup(NULL, TRUE, FALSE, NULL, (CEventGroup * *)&stop, NULL);
				if (hr >= 0) {
					hr = MakeEventGroup(NULL, FALSE, FALSE, NULL, (CEventGroup * *)&update, NULL);
					if (hr >= 0) {
						((CEventGroup *)stop)->AddRef();
						this->events.push_back(stop);
						((CEventGroup *)update)->AddRef();
						this->events.push_back(update);
						if (extra != NULL) {
							((CEventGroup *)extra)->AddRef();
							this->events.push_back(extra);
						}
						this->callback = callback;
						this->param = param;
						this->thread = CreateThread(NULL, 0, AlertableEventThreadProc, this, flags, &this->threadId);
						if (this->thread != NULL) {
							hr = S_OK;
						} else {
							hr = HRESULT_FROM_WIN32(GetLastError());
						}
						SafeRelease((CEventGroup * *)&update);
					}
					if (hr < 0) {
						for (std::vector<void *>::iterator p = this->events.begin(); p != this->events.end(); ++p) {
							if (*p != NULL) {
								((CEventGroup *)*p)->Release();
								*p = NULL;
							}
						}
						this->events.clear();
					}
					SafeRelease((CEventGroup * *)&stop);
				}
				if (hr < 0) {
					SafeRelease(&this->doneEvent);
				}
			}
		} else {
			hr = E_INVALIDARG;
		}
	}
	return hr;
}

// Address: 0x0017BE20
// Status: matching
HRESULT __stdcall CAlertableThread::AddEvent(void * event) {
	if (this->thread != NULL) {
		if (event != NULL) {
			((CEventGroup *)event)->AddRef();
			this->events.push_back(event);
			((CEventGroup *)this->events[THREAD_EVENT_UPDATE])->SetEventTree(0);
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}
