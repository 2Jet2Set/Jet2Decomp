/* JSRF Decompilation: MUSASHI/FileStream.cpp
The stream of the sound library, CFileStream (FileStream.hpp).
*/

#include "fold_FileStream.h"
#include <string.h>
#include "FileStream.hpp"
#include "CWave.hpp"

// Address: 0x00177FE0
// Symbol: ?AddRef@CFileStream@@UAGKXZ
// Status: matching
// The body that every class of the library folds into
ULONG __stdcall CFileStream::AddRef() {
	return _InterlockedIncrement((long *)&this->refCnt);
}

// Address: 0x00178000
// Status: matching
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
HRESULT __stdcall CFileStream::GetLength(ULONGLONG * length) {
	if (this->memStream != NULL) {
		return this->memStream->GetLength(length);
	}
	if (this->fileStream != NULL) {
		return this->fileStream->GetLength(length);
	}
	return CO_E_NOTINITIALIZED;
}

// Its own result keeps a missing event apart from the test of the caller.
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
// S_OK when the request is done or there is no thread, E_PENDING while it runs, S_FALSE when there is none.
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
// Reads the next chunk of the request, and signals its end when all is read or nothing more comes.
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
			hr = this->memStream->ReadData(this->requestBuffer + this->requestPosition, chunk, &got,
					this->requestFlags & ~XMO_STREAM);
		} else if (this->fileStream != NULL) {
			hr = this->fileStream->Read(this->requestBuffer + this->requestPosition, chunk, &got,
					this->requestFlags & ~XMO_STREAM);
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
			hr = this->memStream->ReadData(this->requestBuffer, this->requestSize, this->requestDone,
					this->requestFlags & ~XMO_STREAM);
		} else if (this->fileStream != NULL) {
			hr = this->fileStream->Read(this->requestBuffer, this->requestSize, this->requestDone,
					this->requestFlags & ~XMO_STREAM);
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
BOOL __stdcall ReadStep(CAlertableThread * thread, DWORD index, void * param) {
	((CFileStream *)param)->ReadNextChunk();
	return TRUE;
}

// Address: 0x001782A0
// Status: matching
// With XMO_STREAM the request is left to the thread and the result is E_PENDING; XMO_SUSPENDED leaves the thread asleep. An
// original defect: XMO_REWIND takes the stream for a file, and a buffer in memory crashes.
HRESULT __stdcall CFileStream::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	HRESULT hr;
	if (this->fileStream != NULL || this->memStream != NULL) {
		if (flags & XMO_STREAM) {
			hr = S_OK;
			if (this->readThread == NULL) {
				hr = StartAlertableThread(this->busyEvent, ReadStep, this, 0, &this->readThread, NULL);
			}
			if (hr >= 0) {
				if (this->busyEvent != NULL && this->busyEvent->Wait(0, NULL) >= 0) {
					if (this->readThread != NULL) {
						this->readThread->Suspend();
					}
					if (flags & XMO_REWIND) {
						this->fileStream->Seek(0, FILE_BEGIN);
						flags &= ~XMO_REWIND;
					}
					this->requestBuffer = (BYTE *)buffer;
					this->requestSize = size;
					this->requestDone = done;
					this->requestFlags = flags;
					if (done != NULL) {
						*done = size;
					}
					this->requestPosition = 0;
					if (this->busyEvent != NULL) {
						this->busyEvent->SetEventTree(0);
					}
					if (!(flags & XMO_SUSPENDED)) {
						this->readThread->Resume();
					}
					hr = E_PENDING;
				} else {
					hr = HRESULT_BUSY;
				}
			}
		} else if (this->memStream != NULL) {
			hr = this->memStream->ReadData(buffer, size, done, flags);
		} else if (this->fileStream != NULL) {
			hr = this->fileStream->Read(buffer, size, done, flags);
		} else {
			hr = E_FAIL;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x001783D0
// Status: matching
// A buffer in memory has an empty name.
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
// The extended form has the chunk size and the period on top of what the inner stream takes.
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
			if (params->flags & STREAM_PARAM_CHUNK_SIZE) {
				this->chunkSize = desc->chunkSize;
			}
			if (params->flags & STREAM_PARAM_PERIOD) {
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
// The caller's parameters may be of any of the three forms; the inner stream is asked for its own.
HRESULT __stdcall CFileStream::GetParams(ExtStreamParams * desc) {
	HRESULT result;
	if (this->fileStream == NULL && this->memStream == NULL) {
		result = CO_E_NOTINITIALIZED;
	} else {
		StreamParams * params = desc;
		if (params == NULL || (params->size != sizeof(WindowParams) && params->size != sizeof(StreamParams) &&
				params->size != sizeof(ExtStreamParams))) {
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
				if (params->flags & STREAM_PARAM_CHUNK_SIZE) {
					desc->chunkSize = this->chunkSize;
				}
				if (params->flags & STREAM_PARAM_PERIOD) {
					desc->period = this->period;
				}
			}
		}
	}
	return result;
}

// Address: 0x00178610
// Status: matching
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
// Ends the request, by reading what is left here when the thread was left asleep.
HRESULT __stdcall CFileStream::Finish() {
	HRESULT hr;
	if (this->finishEvent != NULL) {
		if ((this->requestFlags & XMO_SUSPENDED) != 0) {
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
HRESULT __stdcall CFileStream::GetStatus(DWORD * status) {
	HRESULT hr;
	if (this->fileStream == NULL && this->memStream == NULL) {
		return CO_E_NOTINITIALIZED;
	}
	if (status != NULL) {
		*status = 0;
		hr = this->Poll(0);
		if (hr == E_PENDING) {
			*status |= STREAM_STATUS_PENDING;
		} else if (hr < 0) {
			return hr;
		}
		ULONGLONG length;
		ULONGLONG position;
		hr = this->GetLength(&length);
		if (hr >= 0) {
			hr = this->GetPosition(&position);
			if (hr >= 0 && position >= length) {
				*status |= STREAM_STATUS_END;
			}
		}
		return hr;
	}
	return E_INVALIDARG;
}

// Address: 0x001787A0
// Status: matching
HRESULT __stdcall CFileStream::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IFileStream)) {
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

// Address: 0x00178830
// Status: matching
// Opens what Open described, makes the events and, when asked to, the thread. When one fails all go.
HRESULT __stdcall CFileStream::CreateInner() {
	HRESULT hr;
	if (this->desc.mode & STREAM_OPEN_MEMORY) {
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
					if (this->desc.mode & STREAM_OPEN_THREAD) {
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
// Without a STREAM_OPEN_* in flags the arguments tell what is opened: with a size name is a buffer, otherwise a path in
// directory. An original defect: a path with a drive or a backslash in front isn't copied when a directory comes with it,
// and the stream opens an empty name.
HRESULT __stdcall CFileStream::Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) {
	HRESULT hr;
	if (this->fileStream == NULL && this->memStream == NULL) {
		if ((flags & (STREAM_OPEN_RESOURCE | STREAM_OPEN_MEMORY | STREAM_OPEN_FILE)) == 0) {
			if (module == 0 || directory == NULL) {
				if (name != NULL) {
					if (size != 0) {
						flags = STREAM_OPEN_MEMORY;
					} else if (*name != 0) {
						flags = STREAM_OPEN_FILE;
					}
				}
			} else if (name != NULL) {
				flags = STREAM_OPEN_RESOURCE;
			}
		}
		hr = S_OK;
		if (!(flags & STREAM_OPEN_RESOURCE)) {
			if (flags & STREAM_OPEN_MEMORY) {
				this->desc.size = sizeof(OpenDesc);
				this->desc.mode = STREAM_OPEN_MEMORY;
				this->desc.buffer = (void *)name;
				this->desc.length = size;
			} else if (flags & STREAM_OPEN_FILE) {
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
// Opens the stream again, or closes it when no request runs.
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
CFileStream::CFileStream(IUnknown * outer) : outer(outer), refCnt(1), memStream(NULL), fileStream(NULL), readThread(NULL),
		doneEvent(NULL), busyEvent(NULL), finishEvent(NULL), requestBuffer(NULL), requestSize(0), requestDone(NULL),
		requestFlags(0), requestPosition(0), chunkSize(0x800), period(100) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	memset(&this->desc, 0, sizeof(this->desc));
	_InterlockedIncrement(&g_streamObjectCount);
}

// Address: 0x00178BF0
// Status: matching
CFileStream::~CFileStream() {
	this->ReleaseInnerObjects();
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_streamObjectCount);
}
