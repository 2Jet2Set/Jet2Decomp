/* JSRF Decompilation: MUSASHI/CWindowedStream.cpp
The stream that shows a part of a file, CWindowedStream (CWindowedStream.hpp). The destructor stands ahead of the
constructor.
*/

#include "fold_CWindowedStream.h"
#include "CWindowedStream.hpp"

// Address: 0x00176D30
// Status: matching
// The window is the whole file at first. A stream that is open already counts as opened.
HRESULT __stdcall CWindowedStream::Open(const char * path) {
	if (this->inner != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	this->inner = new CAsyncFile(NULL);
	if (this->inner == NULL) {
		return E_OUTOFMEMORY;
	}
	HRESULT hr = this->inner->Open(path);
	if (hr >= 0 || hr == CO_E_ALREADYINITIALIZED) {
		ULONGLONG length;
		hr = this->inner->GetLength(&length);
		if (hr >= 0) {
			this->start = 0;
			this->end = (DWORD)length;
		}
	}
	if (hr < 0) {
		if (this->inner != NULL) {
			this->inner->Release();
			this->inner = NULL;
		}
	}
	return hr;
}

// Address: 0x00176E30
// Status: matching
// The place counts from the start of the window, from where the file is, or from the end of the window.
HRESULT __stdcall CWindowedStream::Seek(int offset, DWORD origin) {
	HRESULT hr;
	if (this->inner != NULL) {
		hr = S_OK;
		if (origin == FILE_BEGIN) {
			offset += this->start;
		} else if (origin == FILE_CURRENT) {
			ULONGLONG position;
			hr = this->inner->GetPosition(&position);
			if (hr >= 0) {
				offset += (int)position;
			}
		} else if (origin == FILE_END) {
			offset += this->end;
		} else {
			hr = E_INVALIDARG;
		}
		if (hr >= 0) {
			if (offset < (int)this->start) {
				offset = this->start;
			} else if (offset >= (int)this->end) {
				offset = this->end;
			}
			hr = this->inner->Seek(offset, 0);
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00176EC0
// Status: matching
// An original defect: outside of the window the result is a place in the file, not one in the window.
HRESULT __stdcall CWindowedStream::GetPosition(ULONGLONG * position) {
	HRESULT hr;
	if (this->inner != NULL) {
		if (position != NULL) {
			ULONGLONG current;
			hr = this->inner->GetPosition(&current);
			if (hr >= 0) {
				if (current < this->start) {
					*position = this->start;
				} else if (current >= this->end) {
					*position = this->end;
				} else {
					*position = current - this->start;
				}
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00176F70
// Status: matching
// S_FALSE when nothing of the window is left to read.
HRESULT __stdcall CWindowedStream::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	HRESULT hr;
	if (this->inner != NULL) {
		ULONGLONG position;
		hr = this->inner->GetPosition(&position);
		if (hr >= 0) {
			if (position < this->start) {
				this->inner->Seek(this->start, 0);
				position = this->start;
			} else if (position > this->end) {
				this->inner->Seek(this->end, 0);
				position = this->end;
			}
			if (buffer != NULL && size != 0) {
				if ((ULONGLONG)size + position >= this->end) {
					size = this->end - (DWORD)position;
				}
				if (size != 0) {
					hr = this->inner->Read(buffer, size, done, flags);
				} else {
					if (done != NULL) {
						*done = 0;
					}
					hr = S_FALSE;
				}
			} else {
				hr = E_INVALIDARG;
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00177080
// Status: matching
HRESULT __stdcall CWindowedStream::SetWindow(WindowParams * params) {
	if (this->inner != NULL) {
		if (params != NULL && params->size == sizeof(WindowParams)) {
			if (params->flags & STREAM_PARAM_WINDOW_START) {
				this->start = params->windowStart;
			}
			if (params->flags & STREAM_PARAM_WINDOW_END) {
				this->end = params->windowEnd;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001770D0
// Status: matching
HRESULT __stdcall CWindowedStream::GetWindow(WindowParams * params) {
	if (this->inner != NULL) {
		if (params != NULL && params->size == sizeof(WindowParams)) {
			if (params->flags & STREAM_PARAM_WINDOW_START) {
				params->windowStart = this->start;
			}
			if (params->flags & STREAM_PARAM_WINDOW_END) {
				params->windowEnd = this->end;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00177120
// Status: matching
// A window that ended with the file still does.
HRESULT __stdcall CWindowedStream::SetLength(ULONGLONG * length) {
	HRESULT hr;
	if (this->inner != NULL) {
		if (length != NULL) {
			ULONGLONG size;
			hr = this->inner->GetLength(&size);
			if (hr >= 0) {
				hr = this->inner->SetLength(length);
				if (hr >= 0 && this->end == size) {
					this->end = (DWORD)*length;
				}
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00177190
// Status: matching
HRESULT __stdcall CWindowedStream::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CWindowedStream)) {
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

// Address: 0x00177280
// Status: matching
CWindowedStream::CWindowedStream(IUnknown * outer) : outer(outer), refCnt(1), inner(NULL), start(0), end(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_streamObjectCount);
}

// Address: 0x00177220
// Status: matching
CWindowedStream::~CWindowedStream() {
	if (this->inner != NULL) {
		this->inner->Release();
		this->inner = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_streamObjectCount);
}
