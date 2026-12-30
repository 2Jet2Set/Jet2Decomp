// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/CPositionNotifier.cpp
Tells when a sound has come to a point of its data, CPositionNotifier (CStreamSound.hpp).
*/

#include "stdafx.h"
#include "CStreamSound.hpp"



// Address: 0x00172820
// Status: matching
// Sets the sound object to watch, once.
HRESULT __stdcall CPositionNotifier::SetWatchedObject(ISoundObject * object) {
	if (this->object != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	if (object != NULL) {
		this->object = object;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00172850
// Status: matching
HRESULT __stdcall CPositionNotifier::ClearLastPosition() {
	this->last = 0;
	return S_OK;
}

// Address: 0x00172870
// Status: matching
// Finds the points the sound has passed since the last check (the end, the end of the loop, both a thirtieth of a second
// early, the caller's time) and sets the event or calls back with them. An original defect: the caller's time is
// milliseconds times 1000 divided by the bytes per second.
HRESULT __stdcall CPositionNotifier::CheckPoints() {
	WAVEFORMATEX * format;
	DWORD rate;
	HRESULT hr;
	unsigned __int64 position;
	if (this->object != NULL) {
		if (this->description.flags != 0) {
			SoundParameters params;
			memset(&params, 0, sizeof(params));
			params.size = sizeof(params);
			params.flags = SOUND_PARAM_LOOP_END | SOUND_PARAM_END_POSITION | SOUND_PARAM_IN_BYTES;
			this->object->FillParams(&params);
			this->object->GetFormat(&format);
			hr = this->object->GetPlayPosition((LONGLONG *)&position, SOUND_IN_BYTES);
			if (hr >= 0) {
				DWORD margin = format->nAvgBytesPerSec / (format->nBlockAlign * 30) * format->nBlockAlign;
				rate = format->nAvgBytesPerSec;
				DWORD fired = 0;
				DWORD end = params.endPosition;
				if ((this->description.flags & SOUND_NOTIFY_END) != 0 && this->last < end && (position < this->last ||
						position >= end)) {
					fired = SOUND_NOTIFY_END;
				}
				DWORD loop = params.loopEnd;
				if ((this->description.flags & SOUND_NOTIFY_LOOP_END) != 0 && this->last < loop && (position < this->last ||
						position >= loop)) {
					fired |= SOUND_NOTIFY_LOOP_END;
				}
				if ((this->description.flags & SOUND_NOTIFY_BEFORE_END) != 0) {
					unsigned __int64 point = end - margin;
					if (this->last < point && (position < this->last || position >= point)) {
						fired |= SOUND_NOTIFY_BEFORE_END;
					}
				}
				if ((this->description.flags & SOUND_NOTIFY_BEFORE_LOOP_END) != 0) {
					DWORD point = loop - margin;
					if (this->last < point && (position < this->last || position >= point)) {
						fired |= SOUND_NOTIFY_BEFORE_LOOP_END;
					}
				}
				if ((this->description.flags & SOUND_NOTIFY_TIME) != 0) {
					DWORD point;
					if ((this->description.flags & SOUND_NOTIFY_IN_BYTES) == 0) {
						point = (DWORD)((LONGLONG)(this->description.time * 1000) / (LONGLONG)rate);
					} else {
						point = this->description.time;
					}
					if (this->last < point && (position < this->last || position >= point)) {
						fired |= SOUND_NOTIFY_TIME;
					}
				}
				if (fired != 0) {
					if ((this->description.flags & SOUND_NOTIFY_EVENT) != 0 && this->description.event != NULL) {
						SetEvent(this->description.event);
					}
					if ((this->description.flags & SOUND_NOTIFY_CALLBACK) != 0 && this->description.callback != NULL) {
						this->description.callback(this->object, fired, this->description.context);
					}
				}
				this->last = position;
			}
		} else {
			hr = S_OK;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00172AD0
// Status: matching
// NULL clears it.
HRESULT __stdcall CPositionNotifier::SetDescription(const NotifyDescription * description) {
	if (description == NULL) {
		memset(&this->description, 0, sizeof(this->description));
		return S_OK;
	}
	if (description->size == sizeof(NotifyDescription)) {
		this->description = *description;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00172B20
// Status: matching
HRESULT __stdcall CPositionNotifier::GetDescription(NotifyDescription * description) {
	if (description != NULL && description->size == sizeof(NotifyDescription)) {
		*description = this->description;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00172B50
// Status: matching
HRESULT __stdcall CPositionNotifier::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CPositionNotifier)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->owner != NULL) {
		hr = this->owner->QueryInterface(riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00172BE0
// Status: matching
CPositionNotifier::CPositionNotifier(IUnknown * owner)
 : owner(owner), refCnt(1), object(NULL) {
	if (owner != NULL) {
		owner->AddRef();
	}
	memset(&this->description, 0, sizeof(this->description));
	this->last = 0;
	_InterlockedIncrement(&g_libraryObjectCount);
}

// Address: 0x00172C30
// Status: matching
CPositionNotifier::~CPositionNotifier() {
	if (owner != NULL) {
		owner->Release();
		owner = NULL;
	}
	_InterlockedDecrement(&g_libraryObjectCount);
}



