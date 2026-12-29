/* JSRF Decompilation: MUSASHI/CEventGroup.cpp
The event with others below it, CEventGroup (CEventGroup.hpp).

Constructor and destructor stand first: the destructor waits for RemoveChild, which it calls, and the scalar deleting
destructor for the destructor.
*/

#include "fold_CEventGroup.h"
#include "CEventGroup.hpp"


// Address: 0x0017A2A0
// Status: matching
CEventGroup::CEventGroup(IUnknown * outer) : outer(outer), refCnt(1), event(NULL) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_eventObjectCount);
}

// Address: 0x00179E50
// Status: matching
CEventGroup::~CEventGroup() {
	this->CEventGroup::RemoveChild(NULL);
	if (this->event != NULL) {
		CloseHandle(this->event);
		this->event = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_eventObjectCount);
}

// Address: 0x00179F80
// Status: matching

// Address: 0x00179A20
// Status: matching
HRESULT __stdcall CEventGroup::GetEvent(HANDLE * out) {
	if (this->event != NULL) {
		if (out != NULL) {
			*out = this->event;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00179A50
// Status: matching
HRESULT __stdcall CEventGroup::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CEventGroup)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->outer != NULL) {
		hr = this->outer->QueryInterface(riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00179AE0
// Status: matching
// Symbol: ?compare@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEHIIPBDI@Z

// Address: 0x00179B60
// Status: matching
// Symbol: ?fill@std@@YAXV?$_Ptrit@PAUCEventGroup@@HPAPAU1@AAPAU1@PAPAU1@AAPAU1@@1@0ABQAUCEventGroup@@@Z

// Address: 0x00179B80
// Status: matching
// Sets the event, with recurse 1 the ones below it too.
HRESULT __stdcall CEventGroup::SetEventTree(DWORD recurse) {
	if (this->event != NULL) {
		SetEvent(this->event);
		if (recurse == 1) {
			for (std::vector<CEventGroup *>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
				if (*it != NULL) {
					(*it)->SetEventTree(1);
				}
			}
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00179BD0
// Status: matching
// Resets the event, with recurse 1 the ones below it too.
HRESULT __stdcall CEventGroup::ResetEventTree(DWORD recurse) {
	if (this->event != NULL) {
		ResetEvent(this->event);
		if (recurse == 1) {
			for (std::vector<CEventGroup *>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
				if (*it != NULL) {
					(*it)->ResetEventTree(1);
				}
			}
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00179C20
// Status: matching
// An original defect: a buffer of the name's length passes, with no place for the final 0.
HRESULT __stdcall CEventGroup::GetName(char * buffer, UINT size) {
	if (buffer != NULL && size != 0) {
		if (size >= this->name.size()) {
			lstrcpyA(buffer, this->name.c_str());
			return S_OK;
		}
		return TYPE_E_BUFFERTOOSMALL;
	}
	return E_INVALIDARG;
}

// Address: 0x00179C70
// Status: matching
// The index-th child, or the index-th one of that name. An original defect: a missing out is written to.
HRESULT __stdcall CEventGroup::GetChild(const char * name, UINT index, CEventGroup * * out) {
	HRESULT hr;
	if (this->event != NULL) {
		if (index < this->children.size() && out != NULL) {
			if (name != NULL) {
				*out = NULL;
				UINT found = 0;
				hr = E_FAIL;
				for (std::vector<CEventGroup *>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
					CEventGroup * child = *it;
					if (child != NULL) {
						if (child->name.compare(name) == 0) {
							if (found == index) {
								child->AddRef();
								*out = child;
								hr = S_OK;
								break;
							}
							++found;
						}
					}
				}
			} else {
				CEventGroup * child = this->children[index];
				if (child != NULL) {
					child->AddRef();
					*out = child;
					hr = S_OK;
				} else {
					*out = NULL;
					hr = E_FAIL;
				}
			}
		} else {
			*out = NULL;
			hr = E_FAIL;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00179D80
// Status: matching
// Symbol: ?_Ufill@?$vector@PAXV?$allocator@PAX@std@@@std@@IAEPAPAXPAPAXIABQAX@Z

// Address: 0x00179DB0
// Status: matching
// Lets go of a child, NULL of all of them. Its place stays, empty.
HRESULT __stdcall CEventGroup::RemoveChild(CEventGroup * child) {
	HRESULT hr;
	if (child != NULL) {
		hr = E_FAIL;
		std::vector<CEventGroup *>::iterator it = this->children.begin();
		std::vector<CEventGroup *>::iterator end = this->children.end();
		for (; it != end; ++it) {
			if (*it == child) {
				if (*it != NULL) {
					(*it)->Release();
					*it = NULL;
				}
				hr = S_OK;
				break;
			}
		}
	} else {
		for (std::vector<CEventGroup *>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
			if (*it != NULL) {
				(*it)->Release();
				*it = NULL;
			}
		}
		this->children.clear();
		hr = S_OK;
	}
	return hr;
}

// Address: 0x00179F00
// Status: matching
// Symbol: ?_Xlen@?$vector@PAXV?$allocator@PAX@std@@@std@@IBEXXZ

// Address: 0x00179FA0
// Status: matching
// Makes the event, once. An original defect: the result is S_OK when that fails too.
HRESULT __stdcall CEventGroup::MakeEvent(void * attributes, BOOL manualReset, BOOL initialState, const char * eventName) {
	if (this->event == NULL) {
		if (eventName != NULL) {
			this->name = eventName;
		}
		this->event = CreateEventA(attributes, manualReset, initialState, eventName);
		if (this->event == NULL) {
			HRESULT hr = HRESULT_FROM_WIN32(GetLastError());
		}
	}
	return S_OK;
}

// Address: 0x0017A000
// Status: matching
// Symbol: ?_Insert_n@?$vector@PAXV?$allocator@PAX@std@@@std@@IAEXV?$_Ptrit@PAXHPAPAXAAPAXPAPAXAAPAX@2@IABQAX@Z
// Without the try block of the other instances for pointers: _Ufill was compiled before it here and is known not to throw.

// Address: 0x0017A330
// Status: matching
// Symbol: ?push_back@?$vector@PAXV?$allocator@PAX@std@@@std@@QAEXABQAX@Z

// Address: 0x0017A3A0
// Status: matching
void CEventGroup::CollectHandles(std::vector<void *> * handles) {
	handles->push_back(this->event);
	for (std::vector<CEventGroup *>::iterator it = this->children.begin(); it != this->children.end(); ++it) {
		if (*it != NULL) {
			(*it)->CollectHandles(handles);
		}
	}
}

// Address: 0x0017A3E0
// Status: matching
// Waits for the event or, with children, for any event of the tree; which is the one that was set. S_FALSE when the time
// is up or a completion routine ran. A wait that fails sets the event.
HRESULT __stdcall CEventGroup::Wait(DWORD milliseconds, DWORD * which) {
	HRESULT hr;
	if (this->event != NULL) {
		if (this->children.size() != 0) {
			std::vector<void *> handles;
			this->CollectHandles(&handles);
			DWORD r = WaitForMultipleObjectsEx(handles.size(), &handles[0], FALSE, milliseconds, TRUE);
			if (r <= handles.size()) {
				if (which != NULL) {
					*which = r;
				}
				hr = S_OK;
			} else if (r == WAIT_IO_COMPLETION) {
				hr = S_FALSE;
			} else if (r == WAIT_TIMEOUT) {
				hr = S_FALSE;
			} else if (r == WAIT_ABANDONED_0) {
				hr = S_FALSE;
			} else {
				hr = HRESULT_FROM_WIN32(GetLastError());
			}
		} else {
			DWORD r = WaitForSingleObjectEx(this->event, milliseconds, TRUE);
			if (r == WAIT_OBJECT_0) {
				if (which != NULL) {
					*which = 0;
				}
				hr = S_OK;
			} else if (r == WAIT_IO_COMPLETION) {
				hr = S_FALSE;
			} else if (r == WAIT_TIMEOUT) {
				hr = S_FALSE;
			} else if (r == WAIT_ABANDONED_0) {
				hr = S_FALSE;
			} else {
				hr = HRESULT_FROM_WIN32(GetLastError());
			}
		}
		if (hr < 0) {
			SetEvent(this->event);
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0017A5C0
// Status: matching
HRESULT __stdcall CEventGroup::AddChild(CEventGroup * child) {
	if (this->event != NULL) {
		if (child != NULL && child != this) {
			child->AddRef();
			this->children.push_back(child);
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}
