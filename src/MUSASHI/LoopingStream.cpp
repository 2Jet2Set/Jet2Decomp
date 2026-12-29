/* JSRF Decompilation: MUSASHI/LoopingStream.cpp
A file's stream that loops, CLoopingStream (LoopingStream.hpp).
*/

#include "fold_LoopingStream.h"
#include "LoopingStream.hpp"

// Address: 0x001772C0
// Status: matching
HRESULT __stdcall CLoopingStream::Open(const char * path) {
	HRESULT hr;
	if (this->inner != NULL) {
		hr = CO_E_ALREADYINITIALIZED;
	} else {
		this->inner = new CWindowedStream(NULL);
		if (this->inner == NULL) {
			hr = E_OUTOFMEMORY;
		} else {
			hr = this->inner->Open(path);
			BOOL opened = hr >= 0 || hr == CO_E_ALREADYINITIALIZED;
			if (opened) {
				hr = S_OK;
			} else if (this->inner != NULL) {
				this->inner->Release();
				this->inner = NULL;
			}
		}
	}
	return hr;
}

// Address: 0x001773A0
// Status: matching
HRESULT __stdcall CLoopingStream::Seek(int offset, DWORD origin) {
	if (this->inner != NULL) {
		return this->inner->Seek(offset, origin);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001773C0
// Status: matching
HRESULT __stdcall CLoopingStream::GetPosition(ULONGLONG * position) {
	if (this->inner != NULL) {
		return this->inner->GetPosition(position);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001773E0
// Status: matching
HRESULT __stdcall CLoopingStream::GetLength(ULONGLONG * length) {
	if (this->inner != NULL) {
		return this->inner->GetLength(length);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00177400
// Status: matching
HRESULT __stdcall CLoopingStream::GetName(char * name, DWORD size) {
	if (this->inner != NULL) {
		return this->inner->GetName(name, size);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00177420
// Status: matching
// Takes WindowParams, which are for the window alone, or StreamParams.
HRESULT __stdcall CLoopingStream::SetParams(StreamParams * params) {
	if (this->inner != NULL) {
		if (params != NULL) {
			if (params->size == sizeof(WindowParams)) {
				return this->inner->SetWindow(params);
			}
			if (params->size == sizeof(StreamParams)) {
				if (params->flags & STREAM_PARAM_LOOP_COUNT) {
					this->loopCount = params->loopCount;
				}
				if (params->flags & STREAM_PARAM_LOOP_START) {
					this->loopStart = params->loopStart;
				}
				if (params->flags & STREAM_PARAM_LOOP_END) {
					this->loopEnd = params->loopEnd;
				}
				if (params->flags & STREAM_PARAM_LOOP_INDEX) {
					this->loopIndex = params->loopIndex;
				}
				if (params->flags & STREAM_PARAM_SILENCE) {
					this->silence = params->silence;
				}
				if (params->flags & STREAM_PARAM_BLOCK_ALIGN) {
					this->blockAlign = params->blockAlign;
				}
				WindowParams window;
				window.size = sizeof(WindowParams);
				window.flags = params->flags;
				window.windowStart = params->windowStart;
				window.windowEnd = params->windowEnd;
				return this->inner->SetWindow(&window);
			}
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001774F0
// Status: matching
// As SetParams. A loop end of 0 is given as the end of the window.
HRESULT __stdcall CLoopingStream::GetParams(StreamParams * params) {
	HRESULT hr;
	if (this->inner != NULL) {
		if (params != NULL && (params->size == sizeof(WindowParams) || params->size == sizeof(StreamParams))) {
			WindowParams window;
			memset(&window, 0, sizeof(window));
			window.size = sizeof(WindowParams);
			window.flags = 3;
			hr = this->inner->GetWindow(&window);
			if (hr >= 0) {
				if (params->flags & STREAM_PARAM_WINDOW_START) {
					params->windowStart = window.windowStart;
				}
				if (params->flags & STREAM_PARAM_WINDOW_END) {
					params->windowEnd = window.windowEnd;
				}
				if (params->flags & STREAM_PARAM_LOOP_COUNT) {
					params->loopCount = this->loopCount;
				}
				if (params->flags & STREAM_PARAM_LOOP_START) {
					params->loopStart = this->loopStart;
				}
				if (params->flags & STREAM_PARAM_LOOP_END) {
					DWORD loopEnd = this->loopEnd;
					if (loopEnd == 0) {
						loopEnd = window.windowEnd;
					}
					params->loopEnd = loopEnd;
				}
				if (params->flags & STREAM_PARAM_LOOP_INDEX) {
					params->loopIndex = this->loopIndex;
				}
				if (params->flags & STREAM_PARAM_SILENCE) {
					params->silence = this->silence;
				}
				if (params->flags & STREAM_PARAM_BLOCK_ALIGN) {
					params->blockAlign = this->blockAlign;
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

// Address: 0x001775E0
// Status: matching
HRESULT __stdcall CLoopingStream::SetLength(ULONGLONG * length) {
	if (this->inner != NULL) {
		return this->inner->SetLength(length);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00177600
// Status: matching
HRESULT __stdcall CLoopingStream::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CLoopingStream)) {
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

// Address: 0x00177690
// Status: matching
// Reads from the window, overwrites what lies in one of the ranges with the range's byte, and with XMO_FILL fills what
// is missing with silence.
HRESULT __stdcall CLoopingStream::ReadWithoutLoop(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	HRESULT hr;
	if (this->inner != NULL) {
		WindowParams window;
		memset(&window, 0, sizeof(window));
		window.size = sizeof(WindowParams);
		window.flags = 2;
		hr = this->inner->GetWindow(&window);
		if (hr >= 0) {
			ULONGLONG position;
			hr = this->inner->GetPosition(&position);
			if (hr >= 0) {
				DWORD got = 0;
				hr = this->inner->Read(buffer, size, &got, flags);
				if (hr >= 0) {
					ULONGLONG readEnd = position + size;
					for (FillRangeList::iterator it = this->ranges.begin(); it != this->ranges.end(); ++it) {
						ULONGLONG end = it->end.QuadPart != 0 ? it->end.QuadPart : window.windowEnd;
						if (position < end && readEnd >= it->start.QuadPart) {
							ULONGLONG from = position < it->start.QuadPart ? it->start.QuadPart : position;
							ULONGLONG to = readEnd > end ? end : readEnd;
							if (from < to) {
								memset((BYTE *)buffer + ((DWORD)from - (DWORD)position), it->value, (DWORD)to - (DWORD)from);
							}
						}
					}
				}
				if ((flags & XMO_FILL) && got < size) {
					DWORD rest = size - got;
					memset((BYTE *)buffer + got, this->silence, rest);
					got += rest;
				}
				if (done != NULL) {
					*done = got;
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00177870
// Status: matching
// Reads, and with XMO_LOOP goes back to loopStart at the end of the loop until loopCount is reached. XMO_REWIND starts
// from 0, XMO_ONE_LOOP fills the rest with silence after one loop. Every read is padded with silence to blockAlign; a pad
// that does not fit is an error. A read that is not one of whole sectors can't be direct.
HRESULT __stdcall CLoopingStream::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	HRESULT hr;
	if (this->inner != NULL) {
		hr = S_OK;
		if (flags & XMO_REWIND) {
			hr = this->Seek(0, FILE_BEGIN);
		}
		if (hr >= 0) {
			if (flags & XMO_LOOP) {
				WindowParams window;
				memset(&window, 0, sizeof(window));
				window.size = sizeof(WindowParams);
				window.flags = 2;
				hr = this->inner->GetWindow(&window);
				if (hr >= 0) {
					BOOL more = TRUE;
					DWORD offset = 0;
					do {
						ULONGLONG position;
						hr = this->inner->GetPosition(&position);
						if (hr >= 0) {
							DWORD readFlags = flags;
							DWORD got = 0;
							BOOL again = FALSE;
							DWORD chunk = 0;
							if (this->loopCount == (DWORD)-1 || this->loopIndex < this->loopCount) {
								DWORD loopEnd = this->loopEnd != 0 ? this->loopEnd : window.windowEnd;
								ULONGLONG readEnd = (ULONGLONG)size - offset + position;
								if (readEnd >= loopEnd) {
									if (loopEnd >= position) {
										chunk = loopEnd - (DWORD)position;
									}
									again = TRUE;
								} else {
									chunk = size - offset;
								}
							} else {
								chunk = size - offset;
								more = FALSE;
							}
							if ((chunk & (DVD_SECTOR_SIZE - 1)) != 0 || (offset & 0x1F) != 0) {
								readFlags = flags & ~XMO_DIRECT;
							}
							if (chunk != 0) {
								hr = this->ReadWithoutLoop((BYTE *)buffer + offset, chunk, &got, readFlags);
							} else {
								hr = S_OK;
							}
							if (hr >= 0) {
								offset += got;
								if (this->blockAlign != 0 && offset < size) {
									DWORD rest = offset % this->blockAlign;
									if (rest != 0) {
										DWORD pad = this->blockAlign - rest;
										if (offset + pad <= size) {
											memset((BYTE *)buffer + offset, this->silence, pad);
											offset += pad;
										} else {
											hr = HRESULT_FROM_WIN32(ERROR_MAPPED_ALIGNMENT);
										}
									}
								}
								if (hr >= 0 && again) {
									this->loopIndex++;
									hr = this->inner->Seek(this->loopStart, FILE_BEGIN);
									if (flags & XMO_ONE_LOOP) {
										if (offset < size) {
											DWORD left = size - offset;
											memset((BYTE *)buffer + offset, this->silence, left);
											offset += left;
										}
										break;
									}
								}
							}
						}
					} while (more && hr >= 0 && offset < size);
					if (done != NULL) {
						*done = offset;
					}
				}
			} else {
				hr = this->ReadWithoutLoop(buffer, size, done, flags);
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00177B10
// Status: matching
// Symbol: ??1?$list@UFillRange@@V?$allocator@UFillRange@@@std@@@std@@QAE@XZ

// Address: 0x00177B50
// Status: matching
// Symbol: ?_Buynode@?$list@UFillRange@@V?$allocator@UFillRange@@@std@@@std@@IAEPAU_Node@?$_List_nod@UFillRange@@V?$allocator@UFillRange@@@std@@@2@PAU342@0ABUFillRange@@@Z

// Address: 0x00177C40
// Status: matching
CLoopingStream::CLoopingStream(IUnknown * outer)
 : outer(outer), refCnt(1), inner(NULL), loopCount(-1), loopStart(0), loopEnd(0), loopIndex(0), blockAlign(0), silence(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_streamObjectCount);
}

// Address: 0x00177B80
// Status: matching
CLoopingStream::~CLoopingStream() {
	this->ranges.clear();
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

// Address: 0x00177CE0
// Status: matching

// Address: 0x00177D00
// Status: matching
// Symbol: ?_Incsize@?$list@UFillRange@@V?$allocator@UFillRange@@@std@@@std@@IAEXI@Z

// Address: 0x00177DB0
// Status: matching
// A range that ends at 0 goes to the end of the stream.
HRESULT __stdcall CLoopingStream::AddRange(FillRange * range) {
	if (this->inner != NULL) {
		if (range != NULL) {
			FillRange copy = *range;
			if (copy.end.QuadPart == 0) {
				this->inner->GetLength(&copy.end.QuadPart);
			}
			this->ranges.push_back(copy);
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00177E40
// Status: matching
// Quality: stand-in (the node's start is saved in a union local only to keep a register live)
// Takes the range out of the ranges that are read as another byte, NULL all of them (and fails). An original defect: a
// range inside a stored one leaves nothing of it, its two ends are taken for each other.
HRESULT __stdcall CLoopingStream::RemoveRange(FillRange * range) {
	if (this->inner != NULL) {
		if (range != NULL) {
			FillRangeList::iterator it = this->ranges.begin();
			while (it != this->ranges.end()) {
				if (range->start.QuadPart <= it->start.QuadPart && range->end.QuadPart >= it->end.QuadPart) {
					it = this->ranges.erase(it);
				} else if (range->start.QuadPart > it->start.QuadPart && range->end.QuadPart < it->end.QuadPart) {
					FillRange rest;
					StreamPos start;
					start.QuadPart = it->start.QuadPart;
					rest.start.QuadPart = it->end.QuadPart;
					rest.end.QuadPart = range->end.QuadPart;
					it->end = start;
					it = this->ranges.insert(it, rest);
				} else {
					if (it->start.QuadPart > range->start.QuadPart) {
						if (it->start.QuadPart < range->end.QuadPart) {
							it->start = range->end;
						}
					}
					if (it->end.QuadPart > range->start.QuadPart && it->end.QuadPart < range->end.QuadPart) {
						it->end = range->start;
					}
					++it;
				}
			}
			return S_OK;
		}
		this->ranges.clear();
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}
