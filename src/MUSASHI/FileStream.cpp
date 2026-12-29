// CompileFlags: /Ogityb2 /GF /GX /Gy
/* JSRF Decompilation: MUSASHI/FileStream.cpp
MUSASHI, from 0x00178000: the stream object CFileStream of the sound library (19 slot vtable
0x001E4020); see FileStream.hpp.

Original defects. Slot 3 with a path that is already absolute (a leading backslash or a drive
letter) copies nothing into the path buffer, so the stream then opens an empty name. A rewind
(flag 8) on an asynchronous read calls the file stream (+0x10) without a check, which is null for
a memory stream.
*/

#include "fold_FileStream.h"
#include <string.h>
#include "FileStream.hpp"
#include "CWave.hpp"

// Address: 0x00177FE0
// Symbol: ?AddRef@CFileStream@@UAGKXZ
// Status: matching
// Slot 1. Every class of the library has this body; the image keeps this copy.
ULONG __stdcall CFileStream::AddRef() {
	return _InterlockedIncrement((long *)&this->refCnt);
}

// Address: 0x00178000
// Status: matching
// Releases the inner objects (the thread, the events, the file stream and the
// memory stream) and clears the pointers.
void CFileStream::ReleaseInnerObjects() {
	if (this->readThread != NULL) {
		this->readThread->Release();
		this->readThread = NULL;
	}
	if (this->finishEvent != NULL) {
		this->finishEvent->Release();
		this->finishEvent = NULL;
	}
	if (this->doneEvent != NULL) {
		this->doneEvent->Release();
		this->doneEvent = NULL;
	}
	if (this->busyEvent != NULL) {
		this->busyEvent->Release();
		this->busyEvent = NULL;
	}
	if (this->fileStream != NULL) {
		this->fileStream->Release();
		this->fileStream = NULL;
	}
	if (this->memStream != NULL) {
		this->memStream->Release();
		this->memStream = NULL;
	}
}

// Address: 0x00178070
// Status: matching
// Slot 5, seek: the memory stream's seek (slot 6) or the file stream's.
HRESULT __stdcall CFileStream::Seek(int offset, DWORD origin) {
	if (this->memStream != NULL) {
		return this->memStream->Seek(offset, origin);
	}
	if (this->fileStream != NULL) {
		return this->fileStream->Seek(offset, origin);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001780A0
// Status: matching
// Slot 6, the position.
HRESULT __stdcall CFileStream::GetPosition(ULONGLONG * position) {
	if (this->memStream != NULL) {
		return this->memStream->GetPosition(position);
	}
	if (this->fileStream != NULL) {
		return this->fileStream->GetPosition(position);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001780D0
// Status: matching
// Slot 7, the length.
HRESULT __stdcall CFileStream::GetLength(ULONGLONG * length) {
	if (this->memStream != NULL) {
		return this->memStream->GetLength(length);
	}
	if (this->fileStream != NULL) {
		return this->fileStream->GetLength(length);
	}
	return CO_E_NOTINITIALIZED;
}

// The wait on one of the sync objects. Expanded at each use; its own result variable is why a missing object is
// not threaded past the test that follows (two copies stand ahead of it).
static inline HRESULT waitSync(CEventGroup * sync, DWORD timeout) {
	HRESULT hr;
	if (sync != NULL) {
		hr = sync->Wait(timeout, NULL);
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00178100
// Status: matching
// Slot 15, poll: waits for the event of the asynchronous request (timeout in the argument);
// when that times out (1) and the other event is not set either, the request is still pending.
HRESULT __stdcall CFileStream::Poll(DWORD timeout) {
	HRESULT hr;
	if (this->fileStream == NULL && this->memStream == NULL) {
		hr = CO_E_NOTINITIALIZED;
	} else if (this->readThread != NULL) {
		hr = waitSync(this->doneEvent, timeout);
		if (hr == 1) {
			HRESULT other = waitSync(this->busyEvent, 0);
			if (other == 0) {
				hr = E_PENDING;
			} else if (other < 0) {
				hr = other;
			}
		}
	} else {
		hr = S_OK;
	}
	return hr;
}

// Address: 0x00178180
// Status: matching
// Reads the next part of an asynchronous request: a chunk of at most +0x38 bytes (the rest of the
// request when the chunk size is 0), signals the events when the request is complete or failed.
HRESULT __stdcall CFileStream::ReadNextChunk() {
	HRESULT hr;
	DWORD chunk;
	if (this->chunkSize != 0) {
		DWORD rest = this->requestSize - this->requestPosition;
		chunk = this->chunkSize;
		if (rest < chunk) {
			chunk = rest;
		}
		DWORD got = 0;
		if (this->memStream != NULL) {
			hr = this->memStream->ReadData(this->requestBuffer + this->requestPosition, chunk, &got, this->requestFlags & ~XMO_STREAM);
		} else if (this->fileStream != NULL) {
			hr = this->fileStream->Read(this->requestBuffer + this->requestPosition, chunk, &got, this->requestFlags & ~XMO_STREAM);
		} else {
			hr = E_FAIL;
		}
		if (hr >= 0) {
			this->requestPosition += got;
			if (got != 0 && this->requestPosition < this->requestSize) {
				return hr;
			}
		}
		if (this->requestDone != NULL) {
			*this->requestDone = this->requestPosition;
		}
	} else {
		if (this->memStream != NULL) {
			hr = this->memStream->ReadData(this->requestBuffer, this->requestSize, this->requestDone, this->requestFlags & ~XMO_STREAM);
		} else if (this->fileStream != NULL) {
			hr = this->fileStream->Read(this->requestBuffer, this->requestSize, this->requestDone, this->requestFlags & ~XMO_STREAM);
		} else {
			hr = E_FAIL;
		}
	}
	if (this->busyEvent != NULL) {
		this->busyEvent->ResetEventTree(0);
	}
	if (this->doneEvent != NULL) {
		this->doneEvent->SetEventTree(0);
	}
	return hr;
}

// Address: 0x00178280
// Status: matching
// The callback of the thread: one step of the asynchronous read.
BOOL __stdcall ReadStep(CAlertableThread * thread, DWORD index, void * param) {
	((CFileStream *)param)->ReadNextChunk();
	return TRUE;
}

// Quality: stand-in (a static __forceinline helper; plain inline does not give the bytes)
static __forceinline HRESULT readInner(CFileStream * self, void * buffer, DWORD size, DWORD * done, DWORD flags) {
	if (flags & XMO_STREAM) {
		HRESULT hr;
		if (self->readThread == NULL) {
			hr = StartAlertableThread(self->busyEvent, ReadStep, self, 0, &self->readThread, NULL);
			if (hr < 0) {
				return hr;
			}
		}
		if (self->busyEvent != NULL && self->busyEvent->Wait(0, NULL) >= 0) {
			if (self->readThread != NULL) {
				self->readThread->Suspend();
			}
			if (flags & XMO_REWIND) {
				self->fileStream->Seek(0, 0);
				flags &= ~XMO_REWIND;
			}
			self->requestBuffer = (BYTE *)buffer;
			self->requestSize = size;
			self->requestDone = done;
			self->requestFlags = flags;
			if (done != NULL) {
				*done = size;
			}
			self->requestPosition = 0;
			if (self->busyEvent != NULL) {
				self->busyEvent->SetEventTree(0);
			}
			if (!(flags & 0x80)) {
				self->readThread->Resume();
			}
			return E_PENDING;
		}
		return HRESULT_BUSY;
	}
	if (self->memStream != NULL) {
		return self->memStream->ReadData(buffer, size, done, flags);
	}
	if (self->fileStream != NULL) {
		return self->fileStream->Read(buffer, size, done, flags);
	}
	return E_FAIL;
}
// Address: 0x001782A0
// Status: matching
// Everything after the first test is an inlined helper: it gives the late pushes of ebx and edi with direct returns, which
// one function body does not.
// Slot 4, read. With the flag 0x20 the request is only recorded and the thread is resumed (the
// result is E_PENDING; the poll slot reports the end); without it the inner stream reads at once.
HRESULT __stdcall CFileStream::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	if (this->fileStream == NULL && this->memStream == NULL) {
		return CO_E_NOTINITIALIZED;
	}
	return readInner(this, buffer, size, done, flags);
}

// Address: 0x001783D0
// Status: matching
// Slot 8, the name: a memory stream has none (an empty string); the file stream gives its path.
HRESULT __stdcall CFileStream::GetName(char * name, DWORD size) {
	if (this->memStream != NULL) {
		if (name != NULL && size != 0) {
			*name = 0;
			return 1;
		}
		return E_INVALIDARG;
	}
	if (this->fileStream != NULL) {
		return this->fileStream->GetName(name, size);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00178420
// Status: matching
// The 0x30 byte path ends in one return through `hr` and stores copy.size before silence:
// with a return in each branch the compiler hoists the load of the memory stream pointer above
// the copy.
// Slot 10, set parameters: a 0x28 byte description goes straight to the inner stream; a 0x30 byte
// one (the sound library's extended form) keeps its two extra members (+0x28: the chunk size,
// +0x2C: the period) and passes the 0x28 byte part on.
HRESULT __stdcall CFileStream::SetParams(ExtStreamParams * desc) {
	if (this->fileStream == NULL && this->memStream == NULL) {
		return CO_E_NOTINITIALIZED;
	}
	if (desc != NULL) {
		StreamParams * params = desc;
		if (params->size == sizeof(StreamParams)) {
			if (this->memStream != NULL) {
				return this->memStream->SetStreamParams(params);
			}
			return this->fileStream->SetParams(desc);
		}
		if (params->size == sizeof(ExtStreamParams)) {
			StreamParams copy;
			if (params->flags & 0x100) {
				this->chunkSize = desc->chunkSize;
			}
			if (params->flags & 0x200) {
				this->period = desc->period;
			}
			copy.flags = params->flags;
			copy.windowStart = params->windowStart;
			copy.windowEnd = params->windowEnd;
			copy.loopCount = params->loopCount;
			copy.loopStart = params->loopStart;
			copy.loopEnd = params->loopEnd;
			copy.loopIndex = params->loopIndex;
			copy.size = sizeof(StreamParams);
			copy.silence = params->silence;
			copy.blockAlign = params->blockAlign;
			IMemoryStream * stream = this->memStream;
			HRESULT hr;
			if (stream != NULL) {
				hr = stream->SetStreamParams(&copy);
			} else {
				hr = this->fileStream->SetParams(&copy);
			}
			return hr;
		}
	}
	return E_INVALIDARG;
}

// Address: 0x00178520
// Status: matching
// Single exit through `result` with the call as a conditional expression: written with early
// returns, the scheduler orders the copy back of the members differently.
// Slot 11, get parameters: asks the inner stream for the 0x28 byte form and hands the members
// back (the chunk size and the period too when asked for with the flags 0x100 and 0x200).
HRESULT __stdcall CFileStream::GetParams(ExtStreamParams * desc) {
	HRESULT result;
	if (this->fileStream == NULL && this->memStream == NULL) {
		result = CO_E_NOTINITIALIZED;
	} else {
		StreamParams * params = desc;
		if (params == NULL || (params->size != sizeof(WindowParams) && params->size != sizeof(StreamParams) && params->size != sizeof(ExtStreamParams))) {
			result = E_INVALIDARG;
		} else {
			StreamParams local;
			memset(&local, 0, sizeof(local));
			local.flags = params->flags;
			local.size = sizeof(StreamParams);
			result = this->memStream != NULL ? this->memStream->GetStreamParams(&local)
				: this->fileStream->GetParams(&local);
			if (result >= 0) {
				params->windowStart = local.windowStart;
				params->windowEnd = local.windowEnd;
				params->loopCount = local.loopCount;
				params->loopStart = local.loopStart;
				params->loopEnd = local.loopEnd;
				params->loopIndex = local.loopIndex;
				params->silence = local.silence;
				params->blockAlign = local.blockAlign;
				if (params->flags & 0x100) {
					desc->chunkSize = this->chunkSize;
				}
				if (params->flags & 0x200) {
					desc->period = this->period;
				}
			}
		}
	}
	return result;
}

// Address: 0x00178610
// Status: matching
// Slot 12.
HRESULT __stdcall CFileStream::AddRange(SilentRange * range) {
	if (this->memStream != NULL) {
		return this->memStream->AddRange(range);
	}
	if (this->fileStream != NULL) {
		return this->fileStream->AddRange((FillRange *)range);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00178640
// Status: matching
// Slot 13.
HRESULT __stdcall CFileStream::RemoveRange(SilentRange * range) {
	if (this->memStream != NULL) {
		return this->memStream->RemoveRange(range);
	}
	if (this->fileStream != NULL) {
		return this->fileStream->RemoveRange((FillRange *)range);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00178670
// Status: matching
// Slot 9: handed to both inner streams (the result is the file stream's).
HRESULT __stdcall CFileStream::SetLength(ULONGLONG * length) {
	if (this->memStream != NULL) {
		this->memStream->SetLength(length);
	}
	if (this->fileStream != NULL) {
		return this->fileStream->SetLength(length);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001786B0
// Status: matching
// Slot 16, finish: waits for the end of the asynchronous request (and completes it by hand when
// it is still pending).
HRESULT __stdcall CFileStream::Finish() {
	HRESULT hr;
	if (this->finishEvent != NULL) {
		if ((this->requestFlags & 0x80) != 0) {
			hr = this->Poll(0);
			if (hr == E_PENDING) {
				this->ReadNextChunk();
				return this->Poll(0);
			}
		} else {
			this->finishEvent->SetEventTree(0);
			return this->Poll(0);
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00178700
// Status: matching
// Slot 14, status: bit 1 when the position has reached the length, bit 2 when a request is
// still pending.
HRESULT __stdcall CFileStream::GetStatus(DWORD * status) {
	HRESULT hr;
	if (this->fileStream == NULL && this->memStream == NULL) {
		return CO_E_NOTINITIALIZED;
	}
	if (status != NULL) {
		*status = 0;
		hr = this->Poll(0);
		if (hr == E_PENDING) {
			*status |= 2;
		} else if (hr < 0) {
			return hr;
		}
		ULONGLONG length;
		ULONGLONG position;
		hr = this->GetLength(&length);
		if (hr >= 0) {
			hr = this->GetPosition(&position);
			if (hr >= 0 && position >= length) {
				*status |= 1;
			}
		}
		return hr;
	}
	return E_INVALIDARG;
}

// Address: 0x001787A0
// Status: matching
// QueryInterface: IUnknown and the interface 0x001E3F44 give the object; everything else goes to
// the outer object.
HRESULT __stdcall CFileStream::QueryInterface(const IID * riid, void * * ppvObject) {
	HRESULT hr;
	if (SameIID(riid, &IID_IUnknown) || SameIID(riid, &IID_IFileStream)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->outer != NULL) {
		hr = this->outer->QueryInterface(*riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00178830
// Status: matching
// One result, set in every arm, failures included: they thread past `if (hr >= 0)` to the release, and the block move
// then brings the test and the work up behind the memory branch, so the file branch lies behind the return.
// Start: makes the inner stream (a memory stream over the buffer, or a file stream opened on the
// path) and the sync objects, and starts the thread when the mode asks for it (bit 3). On a failure
// everything made so far is released again.
HRESULT __stdcall CFileStream::CreateInner() {
	HRESULT hr;
	if (this->desc.mode & 2) {
		if (this->fileStream != NULL || this->memStream != NULL) {
			hr = CO_E_ALREADYINITIALIZED;
		} else {
			hr = CreateMemStreamFromBuffer(this->desc.buffer, this->desc.length, &this->memStream, NULL);
		}
	} else {
		if (this->fileStream != NULL || this->memStream != NULL) {
			hr = CO_E_ALREADYINITIALIZED;
		} else {
			this->fileStream = new CLoopingStream(NULL);
			if (this->fileStream == NULL) {
				hr = E_OUTOFMEMORY;
			} else {
				hr = this->fileStream->Open(this->desc.path);
				if (hr < 0) {
					if (this->fileStream != NULL) {
						this->fileStream->Release();
						this->fileStream = NULL;
					}
				}
			}
		}
	}
	if (hr >= 0) {
		hr = MakeEventGroup(NULL, FALSE, FALSE, NULL, &this->doneEvent, NULL);
		if (hr >= 0) {
			hr = MakeEventGroup(NULL, TRUE, FALSE, NULL, &this->busyEvent, NULL);
			if (hr >= 0) {
				hr = MakeEventGroup(NULL, FALSE, FALSE, NULL, &this->finishEvent, NULL);
				if (hr >= 0) {
					if (this->desc.mode & 8) {
						hr = StartAlertableThread(this->busyEvent, ReadStep, this, 0, &this->readThread, NULL);
					}
					if (hr >= 0) {
						return hr;
					}
					if (this->finishEvent != NULL) {
						this->finishEvent->Release();
						this->finishEvent = NULL;
					}
				}
				if (this->busyEvent != NULL) {
					this->busyEvent->Release();
					this->busyEvent = NULL;
				}
				if (hr >= 0) {
					return hr;
				}
			}
			if (this->doneEvent != NULL) {
				this->doneEvent->Release();
				this->doneEvent = NULL;
			}
			if (hr >= 0) {
				return hr;
			}
		}
	}
	if (this->memStream != NULL) {
		this->memStream->Release();
		this->memStream = NULL;
	}
	if (this->fileStream != NULL) {
		this->fileStream->Release();
		this->fileStream = NULL;
	}
	return hr;
}

// Address: 0x00178A00
// Status: matching
// Slot 3, open. The mode (bit 1 memory, bit 4 file) is the flags argument, or it is guessed from
// the arguments when the low three bits are clear: a buffer and its size give a memory stream, a
// name a file stream (the directory is put in front of a relative name).
HRESULT __stdcall CFileStream::Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) {
	HRESULT hr;
	if (this->fileStream == NULL && this->memStream == NULL) {
		if ((flags & 7) == 0) {
			if (module == 0 || directory == NULL) {
				if (name != NULL) {
					if (size != 0) {
						flags = 2;
					} else if (*name != 0) {
						flags = 4;
					}
				}
			} else if (name != NULL) {
				flags = 1;
			}
		}
		hr = S_OK;
		if (!(flags & 1)) {
			if (flags & 2) {
				this->desc.size = sizeof(OpenDesc);
				this->desc.mode = 2;
				this->desc.buffer = (void *)name;
				this->desc.length = size;
			} else if (flags & 4) {
				this->desc.mode = flags;
				this->desc.size = sizeof(OpenDesc);
				int length;
				if (directory != NULL && (length = lstrlenA(directory)) != 0) {
					int nameLength = lstrlenA(name);
					if ((nameLength <= 1 || *name != '\\') && (nameLength <= 2 || name[1] != ':')) {
						lstrcpyA(this->desc.path, directory);
						if (this->desc.path[length - 1] != '\\') {
							this->desc.path[length] = '\\';
							length++;
						}
						lstrcpyA(this->desc.path + length, name);
					}
				} else {
					lstrcpyA(this->desc.path, name);
				}
			} else {
				hr = E_INVALIDARG;
			}
		} else {
			hr = E_INVALIDARG;
		}
		if (hr >= 0) hr = this->CreateInner();
	} else {
		hr = CO_E_ALREADYINITIALIZED;
	}
	return hr;
}

// Address: 0x00178B30
// Status: matching
// One result variable shared by both branches (a single return) gives the original register assignment.
// Slot 17: starts (the argument is not 0) or stops (waits for the request and releases the inner
// objects).
HRESULT __stdcall CFileStream::SetRunning(DWORD start) {
	HRESULT hr;
	if (start != 0) {
		hr = this->CreateInner();
	} else {
		hr = this->Poll(0);
		if (hr >= 0) {
			this->ReleaseInnerObjects();
		}
	}
	return hr;
}

// Address: 0x00178B70
// Status: matching
CFileStream::CFileStream(IUnknown * outer) : outer(outer), refCnt(1), memStream(NULL), fileStream(NULL), readThread(NULL), doneEvent(NULL), busyEvent(NULL), finishEvent(NULL), requestBuffer(NULL), requestSize(0), requestDone(NULL), requestFlags(0), requestPosition(0), chunkSize(0x800), period(100) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	memset(&this->desc, 0, sizeof(this->desc));
	_InterlockedIncrement(&g_streamObjectCount);
}

// Address: 0x00178BF0
// Status: matching
// The scalar deleting destructor, with this destructor expanded in it: the object is compiled
// with /Ob2, as /O2 gives, and the destructor's own copy, which nothing calls, is left out by the
// linker. It waits for the destructor behind the constructor and so comes out last.
CFileStream::~CFileStream() {
	this->ReleaseInnerObjects();
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_streamObjectCount);
}
