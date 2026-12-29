/* JSRF Decompilation: MUSASHI/CMemStream.cpp
The memory stream, CMemStream (CMemStream.hpp).

AddRef and Release are overridden in a base of their own, as in the sound system (CMGameSound8.cpp): in the class the
adjustor thunks of the second interface would come out in that interface's order, QueryInterface first.
*/

#include "CMemStream.hpp"

// Address: 0x00174C20
// Status: matching
// Symbol: ?AddRef@CMemStreamBase@@UAGKXZ
ULONG __stdcall CMemStreamBase::AddRef() {
	return _InterlockedIncrement(&((CMemStream *)this)->refCnt);
}

// Address: 0x00174C40
// Status: matching
// Symbol: ?Release@CMemStreamBase@@UAGKXZ
ULONG __stdcall CMemStreamBase::Release() {
	if (_InterlockedDecrement(&((CMemStream *)this)->refCnt) == 0) {
		if (this != NULL) {
			delete (CMemStream *)this;
		}
		return 0;
	}
	return ((CMemStream *)this)->refCnt;
}

// Address: 0x00174C70
// Status: matching
HRESULT __stdcall CMemStream::GetBuffer(void * * data, DWORD * capacity) {
	if (this->state != 0) {
		if (data != NULL) {
			*data = this->data;
		}
		if (capacity != NULL) {
			*capacity = (DWORD)this->capacity;
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00174CB0
// Status: matching
// Takes the caller's buffer, of that size or of a size not told (0), or makes one of that size. With neither the stream is
// empty and grows.
HRESULT __stdcall CMemStream::InitStream(void * buffer, DWORD size) {
	HRESULT hr;
	if (this->state != 0) {
		hr = CO_E_ALREADYINITIALIZED;
	} else if (buffer != NULL && size != 0) {
		this->data = (BYTE *)buffer;
		this->state = STREAM_OPEN;
		this->capacity = size;
		this->length = this->capacity;
		hr = S_OK;
	} else if (buffer == NULL && size == 0) {
		this->flags = STREAM_GROWABLE;
		this->state = STREAM_OPEN;
		hr = S_OK;
	} else if (buffer == NULL) {
		this->data = (BYTE *)HeapAlloc(GetProcessHeap(), 0, size);
		if (this->data != NULL) {
			hr = S_OK;
		} else {
			hr = E_OUTOFMEMORY;
		}
		if (hr >= 0) {
			this->capacity = size;
			this->length = this->capacity;
			this->state = STREAM_OPEN | STREAM_OWNED;
		}
	} else {
		this->data = (BYTE *)buffer;
		this->state = STREAM_OPEN;
		this->capacity = (ULONGLONG)-1;
		this->length = (ULONGLONG)-1;
		hr = S_OK;
	}
	return hr;
}

// Address: 0x00174D70
// Status: matching
// Writes memory, one byte again and again (XMO_FILL, silence for a NULL source) or what another stream gives
// (XMO_STREAM; with both flags that stream's silence, and the position stays then). Beyond the end the stream grows or
// the rest is dropped.
HRESULT __stdcall CMemStream::WriteData(const void * source, DWORD size, DWORD * written, DWORD flags) {
	HRESULT hr;
	if (this->state != 0) {
		if (source == NULL && (flags & XMO_STREAM)) {
			hr = E_INVALIDARG;
		} else if (size == 0 || (source == NULL && !(flags & XMO_FILL))) {
			hr = E_INVALIDARG;
		} else {
			if (this->position + size > this->length) {
				if (this->flags & STREAM_GROWABLE) {
					ULONGLONG end = this->position + size;
					hr = this->EnsureLength(&end);
				} else {
					size = (DWORD)this->length - (DWORD)this->position;
					hr = S_OK;
				}
			} else {
				hr = S_OK;
			}
			if (hr >= 0) {
				if (flags & XMO_STREAM) {
					IMemoryStream * stream = (IMemoryStream *)source;
					if (flags & XMO_FILL) {
						StreamParams params;
						memset(&params, 0, sizeof(params));
						params.size = sizeof(params);
						params.flags = STREAM_PARAM_SILENCE;
						hr = stream->GetStreamParams(&params);
						if (hr >= 0) {
							memset(this->data + (DWORD)this->position, params.silence, size);
						}
					} else {
						flags = 0;
						hr = stream->ReadData(this->data + (DWORD)this->position, size, &flags, XMO_FILL);
						if (hr >= 0) {
							this->position += flags;
						}
					}
				} else {
					if (flags & XMO_FILL) {
						BYTE fill = source != NULL ? *(const BYTE *)source : this->silence;
						memset(this->data + (DWORD)this->position, fill, size);
					} else {
						memcpy(this->data + (DWORD)this->position, source, size);
					}
					this->position += size;
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00174F60
// Status: matching
// A position before the start is moved to the start.
HRESULT __stdcall CMemStream::Seek(LONG offset, DWORD origin) {
	if (this->state != 0) {
		if (origin == FILE_BEGIN) {
			this->position = offset;
			if ((LONGLONG)this->position < 0) {
				this->position = 0;
			}
			return S_OK;
		}
		if (origin == FILE_CURRENT) {
			this->position += offset;
			if ((LONGLONG)this->position < 0) {
				this->position = 0;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00174FE0
// Status: matching
// S_FALSE when the position is at the end of the buffer.
HRESULT __stdcall CMemStream::GetPosition(ULONGLONG * position) {
	if (this->state != 0) {
		if (position != NULL) {
			*position = this->position;
		}
		if ((LONGLONG)this->position < (LONGLONG)this->capacity) {
			return S_OK;
		}
		return S_FALSE;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00175030
// Status: matching
HRESULT __stdcall CMemStream::GetLength(ULONGLONG * length) {
	if (this->state != 0) {
		if (length != NULL) {
			*length = this->length;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00175070
// Status: matching
// A stream that can't grow keeps to its buffer.
HRESULT __stdcall CMemStream::SetLength(ULONGLONG * length) {
	if (this->state != 0) {
		if (*length > this->length) {
			if (*length > this->capacity) {
				if (this->flags & STREAM_GROWABLE) {
					BYTE * grown = (BYTE *)HeapAlloc(GetProcessHeap(), 0, (DWORD)*length);
					if (grown == NULL) {
						return E_OUTOFMEMORY;
					}
					memcpy(grown, this->data, (DWORD)this->length);
					if (this->data != NULL) {
						HeapFree(GetProcessHeap(), 0, this->data);
						this->data = NULL;
					}
					this->length = this->capacity = *length;
					this->data = grown;
					return S_OK;
				}
				return E_FAIL;
			}
			this->length = *length;
		} else if (*length < this->length) {
			this->length = *length;
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00175170
// Status: matching
HRESULT __stdcall CMemStream::EnsureLength(ULONGLONG * length) {
	if (this->state != 0) {
		if (*length > this->length) {
			return this->SetLength(length);
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001751B0
// Status: matching
// Gives back what a growable stream has beyond its data.
HRESULT __stdcall CMemStream::ShrinkToLength() {
	if (this->state != 0) {
		if (this->length < this->capacity && (this->flags & STREAM_GROWABLE)) {
			BYTE * copy = (BYTE *)HeapAlloc(GetProcessHeap(), 0, (DWORD)this->length);
			if (copy == NULL) {
				return E_OUTOFMEMORY;
			}
			memcpy(copy, this->data, (DWORD)this->length);
			if (this->data != NULL) {
				HeapFree(GetProcessHeap(), 0, this->data);
				this->data = NULL;
			}
			this->capacity = this->length;
			this->data = copy;
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00175250
// Status: matching
HRESULT __stdcall CMemStream::SetStreamParams(StreamParams * params) {
	HRESULT hr;
	if (this->state != 0) {
		if (params != NULL && params->size == sizeof(StreamParams)) {
			if (params->flags & STREAM_PARAM_WINDOW_START) {
				this->windowStart = params->windowStart;
			}
			if (params->flags & STREAM_PARAM_WINDOW_END) {
				this->windowEnd = params->windowEnd;
			}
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
			hr = S_OK;
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00175300
// Status: matching
// The end of the window or the loop, when it is 0, is given as the length.
HRESULT __stdcall CMemStream::GetStreamParams(StreamParams * params) {
	if (this->state != 0) {
		if (params != NULL && params->size == sizeof(StreamParams)) {
			DWORD flags = params->flags;
			if (flags & STREAM_PARAM_WINDOW_START) {
				params->windowStart = (DWORD)this->windowStart;
			}
			if (flags & STREAM_PARAM_WINDOW_END) {
				ULONGLONG value = this->windowEnd ? this->windowEnd : this->length;
				params->windowEnd = (DWORD)value;
			}
			if (flags & STREAM_PARAM_LOOP_COUNT) {
				params->loopCount = this->loopCount;
			}
			if (flags & STREAM_PARAM_LOOP_START) {
				params->loopStart = (DWORD)this->loopStart;
			}
			if (flags & STREAM_PARAM_LOOP_END) {
				ULONGLONG value = this->loopEnd ? this->loopEnd : this->length;
				params->loopEnd = (DWORD)value;
			}
			if (flags & STREAM_PARAM_LOOP_INDEX) {
				params->loopIndex = this->loopIndex;
			}
			if (flags & STREAM_PARAM_SILENCE) {
				params->silence = this->silence;
			}
			if (flags & STREAM_PARAM_BLOCK_ALIGN) {
				params->blockAlign = this->blockAlign;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001753D0
// Status: matching
// Symbol: ?QueryInterface@CMemStream@@UAGJABU_GUID@@PAPAX@Z
HRESULT __stdcall CMemStream::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_IMemoryStream)) {
		*ppvObject = (IMemoryStream *)this;
		((IMemoryStream *)this)->AddRef();
		hr = S_OK;
	} else if (IsSameIID(riid, IID_IMemoryBuffer)) {
		IMemoryBuffer * second = this;
		*ppvObject = second;
		second->AddRef();
		hr = S_OK;
	} else if (this->outer != NULL) {
		hr = this->outer->QueryInterface(riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x001754C0
// Status: matching
// Reads limit bytes into dest from *done on, with the ranges as their bytes, and pads to blockAlign with silence. done
// counts on.
HRESULT __stdcall CMemStream::ReadToMemory(void * dest, DWORD size, DWORD * done, DWORD limit) {
	if (limit > 0) {
		DWORD base = 0;
		if (done != NULL) {
			base = *done;
		}
		ULONGLONG end = this->windowEnd != 0 ? this->windowEnd : this->length;
		if (limit >= end - this->position) {
			limit = (DWORD)end - (DWORD)this->position;
		}
		memcpy((BYTE *)dest + base, this->data + (DWORD)this->position, limit);
		ULONGLONG start = this->position;
		ULONGLONG stop = limit + this->position;
		for (SilentRangeIt it = this->ranges.begin(); it != this->ranges.end(); ++it) {
			ULONGLONG streamEnd = this->windowEnd != 0 ? this->windowEnd : this->length;
			ULONGLONG rangeEnd = it->end.QuadPart != 0 ? it->end.QuadPart : streamEnd;
			if (start < rangeEnd && stop >= it->start.QuadPart) {
				ULONGLONG from = start < it->start.QuadPart ? it->start.QuadPart : start;
				ULONGLONG to = stop > rangeEnd ? rangeEnd : stop;
				if (from < to) {
					memset((BYTE *)dest + base + ((DWORD)from - (DWORD)start), it->fill, (DWORD)to - (DWORD)from);
				}
			}
		}
		this->position += limit;
		base += limit;
		if (this->blockAlign != 0 && base % this->blockAlign != 0) {
			DWORD pad = this->blockAlign - base % this->blockAlign;
			if (pad + base > size) {
				pad = size - base;
			}
			if (pad > 0) {
				memset((BYTE *)dest + base, this->silence, pad);
				base += pad;
			}
		}
		if (done != NULL) {
			*done = base;
		}
	}
	return S_OK;
}

// Address: 0x001756E0
// Status: matching
// ReadToMemory into another stream. The position's low part through the union: a cast of the whole adds in another order.
HRESULT __stdcall CMemStream::ReadToStream(IMemoryStream * dest, DWORD size, DWORD * done, DWORD limit) {
	if (limit > 0) {
		DWORD base = 0;
		if (done != NULL) {
			base = *done;
		}
		if (limit >= this->length - this->position) {
			limit = (DWORD)this->length - (DWORD)this->position;
		}
		ULARGE_INTEGER destStart;
		DWORD written = 0;
		dest->GetPosition(&destStart.QuadPart);
		dest->WriteData(this->data + (DWORD)this->position, limit, &written, 0);
		ULONGLONG start = this->position;
		ULONGLONG stop = limit + this->position;
		for (SilentRangeIt it = this->ranges.begin(); it != this->ranges.end(); ++it) {
			if (start < it->end.QuadPart && stop >= it->start.QuadPart) {
				ULONGLONG from = start < it->start.QuadPart ? it->start.QuadPart : start;
				ULONGLONG to = stop > it->end.QuadPart ? it->end.QuadPart : stop;
				if (from < to) {
					dest->Seek(destStart.LowPart + ((DWORD)from - (DWORD)start), FILE_BEGIN);
					dest->WriteData(&it->fill, (DWORD)to - (DWORD)from, NULL, XMO_FILL);
				}
			}
		}
		dest->Seek(destStart.LowPart + limit, FILE_BEGIN);
		this->position += limit;
		base += limit;
		if (this->blockAlign != 0 && base % this->blockAlign != 0) {
			DWORD pad = this->blockAlign - base % this->blockAlign;
			if (pad + base > size) {
				pad = size - base;
			}
			if (pad > 0) {
				dest->WriteData(&this->silence, pad, NULL, XMO_FILL);
				base += pad;
			}
		}
		if (done != NULL) {
			*done = base;
		}
	}
	return S_OK;
}

// Address: 0x00175900
// Status: matching
// Reads into memory or, with XMO_STREAM, into another stream. With XMO_LOOP it goes back to loopStart at the end of the
// loop until loopCount is reached. The count given back is always size.
HRESULT __stdcall CMemStream::ReadData(void * dest, DWORD size, DWORD * done, DWORD flags) {
	if (this->state != 0) {
		if (dest != NULL && size != 0) {
			DWORD got = 0;
			if (flags & XMO_REWIND) {
				this->Seek(0, FILE_BEGIN);
			}
			if (flags & XMO_LOOP) {
				BOOL again = TRUE;
				do {
					BOOL wrapped = FALSE;
					DWORD chunk;
					if (this->loopCount == (DWORD)-1 || this->loopIndex < this->loopCount) {
						ULONGLONG end = this->loopEnd != 0 ? this->loopEnd : this->length;
						if ((ULONGLONG)size - got + this->position >= end) {
							wrapped = TRUE;
							chunk = (DWORD)end - (DWORD)this->position;
						} else {
							chunk = size - got;
						}
					} else {
						chunk = size - got;
						again = FALSE;
					}
					if (flags & XMO_STREAM) {
						this->ReadToStream((IMemoryStream *)dest, size, &got, chunk);
					} else {
						this->ReadToMemory(dest, size, &got, chunk);
					}
					if (wrapped) {
						this->loopIndex++;
						this->position = this->loopStart;
					}
				} while (again && got < size);
			} else if (flags & XMO_STREAM) {
				this->ReadToStream((IMemoryStream *)dest, size, &got, size);
			} else {
				this->ReadToMemory(dest, size, &got, size);
			}
			if ((flags & XMO_FILL) && got < size) {
				DWORD missing = size - got;
				if (flags & XMO_STREAM) {
					((IMemoryStream *)dest)->WriteData(&this->silence, missing, NULL, XMO_FILL);
				} else {
					memset((BYTE *)dest + got, this->silence, missing);
				}
			}
			if (done != NULL) {
				*done = size;
			}
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00175AD0
// Status: matching
// Symbol: ?_Buynode@?$list@USilentRange@@V?$allocator@USilentRange@@@std@@@std@@IAEPAU_Node@?$_List_nod@USilentRange@@V?$allocator@USilentRange@@@std@@@2@XZ

// Address: 0x00175BC0
// Status: matching
CMemStream::CMemStream(IUnknown * outer)
 : outer(outer), refCnt(1), data(NULL), capacity(0), length(0), position(0), flags(0), state(0),
   loopCount((DWORD)-1), loopIndex(0), loopStart(0), loopEnd(0), windowStart(0), windowEnd(0), silence(0), blockAlign(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_memStreamCount);
}

// Address: 0x00175AF0
// Status: matching
CMemStream::~CMemStream() {
	if ((this->state & STREAM_OWNED) && this->data != NULL) {
		HeapFree(GetProcessHeap(), 0, this->data);
		this->data = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_memStreamCount);
}

// Address: 0x00175BA0
// Symbol: ?Release@CMemStreamBase@@W3AGKXZ
// Status: matching

// Address: 0x00175BB0
// Symbol: ?QueryInterface@CMemStream@@W3AGJABU_GUID@@PAPAX@Z
// Status: matching

// Address: 0x00175C90
// Status: matching

// Address: 0x00175CB0
// Status: matching
// Symbol: ?_Incsize@?$list@USilentRange@@V?$allocator@USilentRange@@@std@@@std@@IAEXI@Z

// Address: 0x00175D60
// Status: matching
HRESULT __stdcall CMemStream::AddRange(SilentRange * range) {
	if (this->state != 0) {
		if (range != NULL) {
			this->ranges.push_back(*range);
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// The end by value: it is read ahead of the two copies into rest and stored behind them.
static inline void splitRange(SilentRange * node, SilentRange * rest, const SilentRange * range, ULARGE_INTEGER end) {
	rest->start = node->end;
	rest->end = range->end;
	node->end = end;
}

// Address: 0x00175DC0
// Status: matching
// Quality: stand-in (the split of a node goes through a helper made for it that takes the node's start by value, only to order the loads and stores)
// Takes the range out of the ranges that are read as another byte, NULL all of them (and fails). An original defect: a
// range inside a stored one leaves nothing of it, its two ends are taken for each other.
HRESULT __stdcall CMemStream::RemoveRange(SilentRange * range) {
	if (this->state != 0) {
		if (range != NULL) {
			SilentRangeIt it = this->ranges.begin();
			while (it != this->ranges.end()) {
				if (range->start.QuadPart <= it->start.QuadPart && range->end.QuadPart >= it->end.QuadPart) {
					it = this->ranges.erase(it);
				} else if (range->start.QuadPart > it->start.QuadPart && range->end.QuadPart < it->end.QuadPart) {
					SilentRange copy;
					splitRange(&*it, &copy, range, it->start);
					it = this->ranges.insert(it, copy);
				} else {
					if (it->start.QuadPart > range->start.QuadPart && it->start.QuadPart < range->end.QuadPart) {
						it->start.QuadPart = range->end.QuadPart;
					}
					if (it->end.QuadPart > range->start.QuadPart && it->end.QuadPart < range->end.QuadPart) {
						it->end.QuadPart = range->start.QuadPart;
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

// Address: 0x00175F60
// Status: matching
HRESULT __stdcall CMemStream::Clone(IUnknown * * out) {
	HRESULT hr;
	if (this->state != 0) {
		if (out != NULL) {
			CMemStream * copy = new CMemStream(NULL);
			if (copy == NULL) {
				hr = E_OUTOFMEMORY;
			} else {
				copy->data = (BYTE *)HeapAlloc(GetProcessHeap(), 0, (DWORD)this->capacity);
				if (copy->data != NULL) {
					hr = S_OK;
				} else {
					hr = E_OUTOFMEMORY;
				}
				if (hr >= 0) {
					memcpy(copy->data, this->data, (DWORD)this->capacity);
					copy->capacity = this->capacity;
					copy->length = this->length;
					copy->position = this->position;
					copy->flags = this->flags;
					copy->state = STREAM_OPEN | STREAM_OWNED;
					copy->loopCount = this->loopCount;
					copy->loopIndex = this->loopIndex;
					copy->loopStart = this->loopStart;
					copy->loopEnd = this->loopEnd;
					copy->silence = this->silence;
					copy->blockAlign = this->blockAlign;
					for (SilentRangeIt it = this->ranges.begin(); it != this->ranges.end(); ++it) {
						copy->ranges.push_back(*it);
					}
					copy->AddRef();
					*out = (IUnknown *)copy;
				}
				copy->Release();
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x002651B0
LONG g_memStreamCount = 0;

// LockServer counts in g_memStreamLockCount; nothing uses this one.
// Address: 0x002651B4
LONG g_memStreamServerLocks = 0;
