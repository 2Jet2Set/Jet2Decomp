/* JSRF Decompilation: MUSASHI/AsyncFile.cpp
The file that is read with overlapped reads, CAsyncFile (AsyncFile.hpp), and three functions of CMFile2.
*/

#include "fold_AsyncFile.h"
#include <string.h>
#include "AsyncFile.hpp"

ULONG __stdcall CAsyncFile::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			delete this;
		}
		return 0;
	}
	return this->refCnt;
}

ULONG __stdcall CAsyncFile::AddRef() {
	return _InterlockedIncrement((long *)&this->refCnt);
}

HRESULT __stdcall CAsyncFile::GetPosition(ULONGLONG * position) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (position != NULL) {
			*position = this->position.value;
		}
		if (this->position.value < this->size.value) {
			return 0;
		}
		return 1;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00178C40
// Status: matching
// Opens the file and takes its size. When it can't be opened its name is left in g_failedFileName and the result is that
// array's address with the top bit set.
HRESULT __stdcall CAsyncFile::Open(const char * path) {
	HRESULT hr;
	if (this->file != INVALID_HANDLE_VALUE) {
		hr = CO_E_ALREADYINITIALIZED;
	} else if (path != NULL) {
		hr = MakeEventGroup(NULL, TRUE, FALSE, NULL, &this->event, NULL);
		if (hr >= 0) {
			this->file = CreateFile(path, 0x80000000, 1, NULL, 3, 0x40000080, NULL);
			if (this->file != INVALID_HANDLE_VALUE) {
				DWORD high;
				DWORD low = GetFileSize(this->file, &high);
				if (low != (DWORD)-1) {
					this->size.low = low;
					this->size.high = high;
					this->buffer = (BYTE *)HeapAlloc(GetProcessHeap(), 0, this->blockSize);
					if (this->buffer != NULL) {
						hr = S_OK;
					} else {
						hr = E_OUTOFMEMORY;
					}
					if (hr >= 0) {
						strncpy(this->path, path, sizeof(this->path));
					}
				} else {
					hr = HRESULT_FROM_WIN32(GetLastError());
				}
				if (hr < 0) {
					CloseHandle(this->file);
					this->file = INVALID_HANDLE_VALUE;
				}
			} else {
				lstrcpyA(g_failedFileName, path);
				hr = (HRESULT)((DWORD)g_failedFileName | 0x80000000);
			}
			if (hr < 0 && this->event != NULL) {
				this->event->Release();
				this->event = NULL;
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// Address: 0x00178D80
// Status: matching
HRESULT __stdcall CMFile2::Seek(int offset, DWORD origin) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (origin == 0) {
			this->position.value = (LONGLONG)offset;
			return 0;
		}
		if (origin == 1) {
			this->position.value += (LONGLONG)offset;
			return 0;
		}
		if (origin == 2) {
			this->position.value = this->size.value + (LONGLONG)offset;
			return 0;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00178E00
// Status: matching
HRESULT __stdcall CMFile2::GetLength(ULONGLONG * length) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (length != NULL) {
			*length = this->size.value;
			return 0;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00178E40
// Status: matching
// Called when an overlapped read is done; hEvent is the file.
void __stdcall ReadCompleted(DWORD error, DWORD bytes, OVERLAPPED * overlapped) {
	CAsyncFile * self = (CAsyncFile *)overlapped->hEvent;
	self->transferred = bytes;
	self->event->SetEventTree(0);
}

// Address: 0x00178E70
// Status: matching
// Reads and waits until the read is done. A read at the end of the file is no error, but its result is never set.
HRESULT __stdcall CAsyncFile::ReadOverlapped(ULONGLONG * start, void * buffer, DWORD count, DWORD * done) {
	HRESULT hr;
	memset(&this->overlapped, 0, sizeof(this->overlapped));
	this->overlapped.Offset = ((Offset64 *)start)->low;
	this->overlapped.OffsetHigh = ((Offset64 *)start)->high;
	this->overlapped.hEvent = this;
	this->transferred = 0;
	this->event->ResetEventTree(0);
	if (ReadFileEx(this->file, buffer, count, &this->overlapped, ReadCompleted)) {
		hr = this->event->Wait((DWORD)-1, 0);
	} else if (GetLastError() != 0x26) {
		hr = HRESULT_FROM_WIN32(GetLastError());
	}
	if (done != NULL) {
		*done = this->transferred;
	}
	return hr;
}

// Address: 0x00178F40
// Status: matching
// As CMFile2::Read, with overlapped reads.
HRESULT __stdcall CAsyncFile::Read(void * buffer, DWORD count, DWORD * done, DWORD flags) {
	DWORD total = 0;
	HRESULT hr;
	if (this->file != INVALID_HANDLE_VALUE) {
		if (buffer != NULL && count != 0) {
			if (flags & 2) {
				DWORD whole = count / 0x800 * 0x800;
				DWORD rest = count % 0x800;
				DWORD got1 = 0;
				DWORD got2 = 0;
				hr = S_OK;
				if (whole != 0) {
					hr = this->ReadOverlapped(&this->position.value, buffer, whole, &got1);
					if (hr >= 0) {
						total = got1;
					}
				}
				if (hr >= 0) {
					if (rest != 0) {
						ULONGLONG start = this->position.value + got1;
						hr = this->ReadOverlapped(&start, (BYTE *)buffer + got1, rest, &got2);
						if (hr >= 0) {
							total += got2;
						}
					}
					if (hr >= 0) {
						hr = (total != count);
					}
				}
				this->position.value += total;
			} else {
				ULONGLONG start = this->position.value;
				ULONGLONG end = (this->position.value + count < this->size.value) ? this->position.value + count : this->size.value;
				hr = E_FAIL;
				if (start < end) {
					while (start + total < end) {
						ULONGLONG cur = start + total;
						if (this->blockStart.value == this->blockEnd.value || cur < this->blockStart.value || !(cur < this->blockEnd.value)) {
							this->blockStart.value = cur / this->blockSize * this->blockSize;
							DWORD got;
							hr = this->ReadOverlapped(&this->blockStart.value, this->buffer, this->blockSize, &got);
							if (hr >= 0) {
								this->blockEnd.value = this->blockStart.value + got;
							} else {
								this->blockStart.value = 0;
								this->blockEnd.value = 0;
							}
							if (hr < 0) {
								goto finish;
							}
						}
						DWORD offset = (DWORD)cur - this->blockStart.low;
						DWORD n = count - total;
						DWORD available = this->blockSize - offset;
						if (!(n < available)) {
							n = available;
						}
						memcpy((BYTE *)buffer + total, this->buffer + offset, n);
						total += n;
					}
					this->position.value += total;
					hr = (total != count);
				}
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
finish:
	if (done != NULL) {
		*done = total;
	}
	return hr;
}

HRESULT __stdcall CAsyncFile::Seek(int offset, DWORD origin) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (origin == 0) {
			this->position.value = (LONGLONG)offset;
			return 0;
		}
		if (origin == 1) {
			this->position.value += (LONGLONG)offset;
			return 0;
		}
		if (origin == 2) {
			this->position.value = this->size.value + (LONGLONG)offset;
			return 0;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001791C0
// Status: matching
HRESULT __stdcall CAsyncFile::GetName(char * name, DWORD size) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (name != NULL && size != 0) {
			strncpy(name, this->path, size);
			name[size - 1] = 0;
			return 0;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CAsyncFile::GetLength(ULONGLONG * length) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (length != NULL) {
			*length = this->size.value;
			return 0;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CAsyncFile::SetLength(ULONGLONG * length) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (length != NULL) {
			this->size.value = *length;
			return 0;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00179210
// Status: matching
HRESULT __stdcall CMFile2::SetLength(ULONGLONG * length) {
	if (this->file != INVALID_HANDLE_VALUE) {
		if (length != NULL) {
			this->size.value = *length;
			return 0;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001792C0
// Status: matching
CAsyncFile::CAsyncFile(IUnknown * outer) : outer(outer), refCnt(1), file(INVALID_HANDLE_VALUE), buffer(NULL), blockSize(0x1000), event(NULL) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	this->position.value = 0;
	this->size.value = 0;
	this->blockStart.value = 0;
	this->blockEnd.value = 0;
	_InterlockedIncrement(&g_streamObjectCount);
}

// Address: 0x00179250
// Status: matching
CAsyncFile::~CAsyncFile() {
	if (this->event != NULL) {
		this->event->Release();
		this->event = NULL;
	}
	if (this->buffer != NULL) {
		HeapFree(GetProcessHeap(), 0, this->buffer);
		this->buffer = NULL;
	}
	if (this->file != INVALID_HANDLE_VALUE) {
		CloseHandle(this->file);
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_streamObjectCount);
}

// Address: 0x00179330
// Status: matching

// Address: 0x0022EC08
char g_failedFileName[260] = { 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0x78, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
