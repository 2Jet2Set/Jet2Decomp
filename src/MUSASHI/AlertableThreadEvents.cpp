// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/AlertableThreadEvents.cpp
The object after CAlertableThread: the order the compiler emits CAlertableThread in ends there. It has the class's last
function.
*/

#include "stdafx.h"
#include "CAlertableThread.hpp"

// Address: 0x0017BE70
// Status: matching
// Lets go of an event, NULL of all the caller's. An original defect: a single one leaves its place empty, and the next
// wait asks the event there for its handle.
HRESULT __stdcall CAlertableThread::RemoveEvent(CEventGroup * event) {
	HRESULT hr;
	if (this->thread != NULL) {
	if (event != NULL) {
		for (std::vector<void *>::iterator p = this->events.begin(); p != this->events.end(); ++p) {
			if (*p == event) {
				if (*p != NULL) {
					((CEventGroup *)*p)->Release();
					*p = NULL;
				}
				((CEventGroup *)this->events[THREAD_EVENT_UPDATE])->SetEventTree(0);
				break;
			}
		}
	} else {
		std::vector<void *> * list = &this->events;
		if (list->size() > THREAD_EVENT_USER) {
		for (std::vector<void *>::iterator p = this->events.begin() + THREAD_EVENT_USER; p != this->events.end(); ++p) {
			if (*p != NULL) {
				((CEventGroup *)*p)->Release();
				*p = NULL;
			}
		}
		list->resize(THREAD_EVENT_USER, NULL);
		((CEventGroup *)this->events[THREAD_EVENT_UPDATE])->SetEventTree(0);
		}
	}
	hr = S_OK;
	} else {
	hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}
