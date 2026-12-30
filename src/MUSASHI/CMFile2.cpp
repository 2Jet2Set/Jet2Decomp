/* JSRF Decompilation: MUSASHI/CMFile2.cpp
A file read through a buffer of one block, CMFile2 (CMFile2.hpp). Three of its functions are in AsyncFile.cpp.
*/

#include "fold_CMFile2.h"
#include "CMFile2.hpp"

// Address: 0x001766A0
// Status: matching
ULONG __stdcall CMFile2::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			delete this;
		}
		return 0;
	}
	return this->refCnt;
}

// Address: 0x001766D0
// Status: matching
HRESULT __stdcall CMFile2::Open(const char * path) {
	HRESULT hr;
	if (this->file != INVALID_HANDLE_VALUE) {
		hr = CO_E_ALREADYINITIALIZED;
	} else if (path != NULL) {
		this->file = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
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
			hr = HRESULT_FROM_WIN32(GetLastError());
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// Address: 0x00176800
// Status: matching
// S_FALSE when the position is at the end.
HRESULT __stdcall CMFile2::GetPosition(ULONGLONG * position) {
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

// Address: 0x00176850
// Status: matching
// Reads from the block in the buffer and fetches the next one when the position leaves it. With XMO_DIRECT the bytes go
// straight to the caller, the whole sectors of a DVD first. A read stops at the end of the file, S_FALSE then; one that
// starts there fails with E_FAIL.
HRESULT __stdcall CMFile2::Read(void * buffer, DWORD count, DWORD * done, DWORD flags) {
	DWORD total = 0;
	HRESULT hr;
	if (this->file != INVALID_HANDLE_VALUE) {
		if (buffer != NULL && count != 0) {
			if (flags & XMO_DIRECT) {
				long high = this->position.high;
				if (SetFilePointer(this->file, this->position.low, &high, FILE_BEGIN) == INVALID_SET_FILE_POINTER) {
					hr = HRESULT_FROM_WIN32(GetLastError());
				} else {
					DWORD whole = count / DVD_SECTOR_SIZE * DVD_SECTOR_SIZE;
					DWORD rest = count % DVD_SECTOR_SIZE;
					DWORD got1 = 0;
					DWORD got2 = 0;
					hr = S_OK;
					if (whole != 0) {
						if (ReadFile(this->file, buffer, whole, &got1, NULL)) {
							total = got1;
						} else {
							hr = HRESULT_FROM_WIN32(GetLastError());
						}
					}
					if (hr >= 0) {
						if (rest != 0) {
							if (ReadFile(this->file, (BYTE *)buffer + got1, rest, &got2, NULL)) {
								total += got2;
							} else {
								hr = HRESULT_FROM_WIN32(GetLastError());
							}
						}
						if (hr >= 0) {
							hr = (total != count);
						}
					}
					this->position.value += total;
				}
			} else {
				ULONGLONG start = this->position.value;
				ULONGLONG end = (this->position.value + count < this->size.value) ? this->position.value + count
						: this->size.value;
				hr = E_FAIL;
				if (start < end) {
					while (start + total < end) {
						ULONGLONG cur = start + total;
						if (this->blockStart.value == this->blockEnd.value || cur < this->blockStart.value ||
								!(cur < this->blockEnd.value)) {
							this->blockStart.value = cur / this->blockSize * this->blockSize;
							long high = this->blockStart.high;
							DWORD got;
							hr = S_OK;
							if (SetFilePointer(this->file, this->blockStart.low, &high, FILE_BEGIN) ==
									INVALID_SET_FILE_POINTER) {
								hr = HRESULT_FROM_WIN32(GetLastError());
							} else if (ReadFile(this->file, this->buffer, this->blockSize, &got, NULL)) {
								this->blockEnd.value = this->blockStart.value + got;
							} else {
								this->blockStart.value = 0;
								this->blockEnd.value = 0;
								hr = HRESULT_FROM_WIN32(GetLastError());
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

HRESULT __stdcall CMFile2::GetName(char * name, DWORD size) {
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

// Address: 0x00176CA0
// Status: matching
CMFile2::CMFile2(IUnknown * outer) : outer(outer), refCnt(1), file(INVALID_HANDLE_VALUE), buffer(NULL), blockSize(0x1000) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	this->position.value = 0;
	this->size.value = 0;
	this->blockStart.value = 0;
	this->blockEnd.value = 0;
	_InterlockedIncrement(&g_streamObjectCount);
}

// Address: 0x00176BB0
// Status: matching
CMFile2::~CMFile2() {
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

// Address: 0x00176C10
// Status: matching
HRESULT __stdcall CMFile2::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IBufferedFile)) {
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

// Address: 0x00176D10
// Status: matching

// Address: 0x002651BC
LONG g_streamObjectCount = 0;

// LockServer counts in g_streamLockCount; nothing uses this one.
// Address: 0x002651C0
LONG g_streamServerLocks = 0;

// Address: 0x001E3F34
extern const IID IID_CWindowedStream = { 0x588211f4, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F44
extern const IID IID_IFileStream = { 0x588211f3, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F54
extern const IID IID_CLoopingStream = { 0x588211f2, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F64
extern const IID IID_IBufferedFile = { 0x588211f1, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };

// Address: 0x001E3F74
extern const IID CLSID_MFile2 = { 0x588211f0, 0xf18c, 0x11d2, { 0x8d, 0x16, 0x0, 0x10, 0x5a, 0x6b, 0x71, 0x66 } };
