/* JSRF Decompilation: MUSASHI/CRiffChunk.cpp
One chunk of a RIFF file with the chunks in it.

Order. The constructor and the destructor stand first and wait for the list, so they come out behind its members.
EnumChunks is a const member and walks the children through const iterators, and MoveChild default-constructs its two
iterators: both put the functions of the list where the original has them.
*/

#include "CWave.hpp"

// Address: 0x00174310
// Status: matching
CRiffChunk::CRiffChunk(IUnknown * outer) : outer(outer), refCnt(1), stream(NULL), parent(NULL), position(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	memset(&this->info, 0, sizeof(this->info));
	_InterlockedIncrement(&g_riffObjectCount);
}

// Address: 0x001743B0
// Status: matching
CRiffChunk::~CRiffChunk() {
	this->RemoveChild(NULL);
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_riffObjectCount);
}

// Address: 0x00173B80
// Status: matching
ULONG __stdcall CRiffChunk::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			delete this;
		}
		return 0;
	}
	return this->refCnt;
}

// Address: 0x00173BB0
// Status: matching
// Reads the header of the chunk at the stream's position. A chunk whose codes are not four characters or that goes
// beyond the file is an error.
HRESULT __stdcall CRiffChunk::ReadChunkInfo(IFileStream * stream, ChunkInfo * info) {
	HRESULT hr;
	ULONGLONG position;
	ULONGLONG length;
	const BYTE * id;
	const BYTE * type;
	memset(info, 0, sizeof(*info));
	hr = stream->Read(info, 8, NULL, 0);
	if (hr == 0) {
		hr = stream->GetPosition(&position);
		if (hr >= 0) {
			hr = stream->GetLength(&length);
			if (hr >= 0) {
				info->dataOffset = (DWORD)position;
				if (info->id == FOURCC_RIFF || info->id == FOURCC_LIST) {
					hr = stream->Read(&info->type, 4, NULL, 0);
				}
				if (hr >= 0) {
					id = info->id != 0 ? (const BYTE *)&info->id : NULL;
					type = info->type != 0 ? (const BYTE *)&info->type : NULL;
					if (position + info->size > length || id == NULL
						|| ((info->id == FOURCC_RIFF || info->id == FOURCC_LIST) && type == NULL)
						|| info->size == 0
						|| id[0] == 0 || id[1] == 0 || id[2] == 0 || id[3] == 0
						|| (type != NULL && (type[0] == 0 || type[1] == 0 || type[2] == 0 || type[3] == 0))) {
						hr = HRESULT_FROM_WIN32(ERROR_BAD_FORMAT);
					}
				}
			}
		}
	} else if (hr == 1) {
		hr = HRESULT_FROM_WIN32(ERROR_BAD_FORMAT);
	}
	return hr;
}

// Address: 0x00174550
// Status: matching
// Reads chunks until length bytes of the stream are used up. An error takes all children away again.
HRESULT __stdcall CRiffChunk::ReadChildren(IFileStream * stream, DWORD length) {
	ULONGLONG start;
	ULONGLONG position;
	HRESULT hr = stream->GetPosition(&start);
	if (hr != 0) {
		return hr;
	}
	position = start;
	do {
		hr = stream->GetPosition(&position);
		if (hr != 0) {
			goto fail;
		}
		if (position < start + length) {
			CRiffChunk * child = new CRiffChunk(NULL);
			if (child == NULL) {
				hr = E_OUTOFMEMORY;
				goto fail;
			}
			hr = child->ReadChunk(stream, this);
			if (hr >= 0) {
				child->AddRef();
				this->children.push_back(child);
			}
			child->Release();
			if (hr != 0) {
				goto fail;
			}
		}
	} while (position < start + length);
	return hr;
fail:
	if (hr < 0) {
		this->RemoveChild(NULL);
	}
	return hr;
}

// Address: 0x001746E0
// Status: matching
// Takes the chunk at the stream's position: reads its children, or skips its data (an odd size has a byte of padding).
HRESULT __stdcall CRiffChunk::ReadChunk(IFileStream * stream, CRiffChunk * parent) {
	HRESULT hr;
	if (this->stream != NULL) {
		hr = CO_E_ALREADYINITIALIZED;
	} else if (stream != NULL) {
		hr = this->ReadChunkInfo(stream, &this->info);
		if (hr >= 0) {
			if (this->info.type) {
				hr = this->ReadChildren(stream, this->info.size - 4);
			} else {
				DWORD size = this->info.size + (this->info.size & 1);
				hr = stream->Seek(size, FILE_CURRENT);
			}
			if (hr >= 0) {
				this->parent = parent;
				this->stream = stream;
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// Address: 0x00173CF0
// Status: matching
// A position before the start is moved to the start.
HRESULT __stdcall CRiffChunk::Seek(int offset, DWORD origin) {
	ChunkInfo info;
	HRESULT hr = this->GetInfo(&info);
	if (hr < 0) {
		return hr;
	}
	if (origin == FILE_BEGIN) {
		this->position = offset;
		if (this->position < 0) {
			this->position = 0;
		}
		return S_OK;
	}
	if (origin == FILE_CURRENT) {
		this->position += offset;
		if (this->position < 0) {
			this->position = 0;
		}
		return S_OK;
	}
	if (origin == FILE_END) {
		this->position = offset + info.size;
		if (this->position < 0) {
			this->position = 0;
		}
		return S_OK;
	} else {
		return E_INVALIDARG;
	}
}

// Address: 0x00173D70
// Status: matching
// S_FALSE at the end of the data.
HRESULT __stdcall CRiffChunk::GetPosition(int * position) {
	ChunkInfo info;
	HRESULT hr = this->GetInfo(&info);
	if (hr < 0) {
		return hr;
	}
	if (position != NULL) {
		*position = this->position;
	}
	return this->position >= (int)info.size;
}

// Address: 0x00173DB0
// Status: matching
// Reads the data. With XMO_FILL a short read is filled with the stream's silence.
HRESULT __stdcall CRiffChunk::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	int count;
	ChunkInfo info;
	ExtStreamParams desc;
	DWORD read;
	HRESULT hr;
	HRESULT result = this->GetInfo(&info);
	if (result >= 0) {
		if (flags & XMO_REWIND) {
			this->position = 0;
			flags &= ~XMO_REWIND;
		}
		result = this->stream->Seek(this->position + info.dataOffset, FILE_BEGIN);
		if (result < 0) {
			return result;
		}
		count = size < info.size ? size : info.size;
		hr = this->stream->Read(buffer, count, &read, flags);
		if (hr < 0) {
			return hr;
		} else {
			this->position += read;
			if ((flags & XMO_FILL) && read < size) {
				IFileStream * stream = this->stream;
				DWORD missing = size - read;
				memset(&desc, 0, sizeof(desc));
				desc.size = sizeof desc;
				desc.flags = STREAM_PARAM_SILENCE;
				hr = stream->GetParams(&desc);
				if (hr >= 0) {
					memset(((BYTE *)buffer) + read, desc.silence, missing);
					read += missing;
				}
			}
			if (done != NULL) {
				*done = read;
			}
			return hr;
		}
	}
	return result;
}

// Address: 0x00173ED0
// Status: matching
// S_FALSE for a chunk without one.
HRESULT __stdcall CRiffChunk::GetParent(CRiffChunk * * out) {
	if (this->stream != NULL) {
		if (out != NULL) {
			if (this->parent != NULL) {
				this->parent->AddRef();
				*out = this->parent;
				return S_OK;
			}
			*out = NULL;
			return S_FALSE;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173F30
// Status: matching
HRESULT __stdcall CRiffChunk::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CRiffChunk)) {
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

// Address: 0x00173FC0
// Status: matching
// The header. A size of 0 is worked out from the children: each has a header of 8 bytes and is padded to an even size,
// and the form is 4 bytes more.
HRESULT __stdcall CRiffChunk::GetInfo(ChunkInfo * info) {
	ChunkInfo childInfo;
	if (this->stream != NULL) {
		if (this->info.size == 0) {
			for (ChunkIt it = this->children.begin(); it != this->children.end(); ++it) {
				CRiffChunk * child = *it;
				if (child->GetInfo(&childInfo) >= 0) {
					if (childInfo.size & 1) {
						this->info.size++;
					}
					this->info.size += childInfo.size + 8;
				}
			}
			if (this->children.size() != 0) {
				this->info.size += 4;
			}
		}
		if (info != NULL) {
			*info = this->info;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00174060
// Status: matching
// Calls back for the chunks of that code (0 all), this one first, until the callback returns 0; S_FALSE then. With
// RIFF_ALL_LEVELS it goes through the children's children too. const for the order of the list's functions (see the top).
HRESULT __stdcall CRiffChunk::EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) const {
	HRESULT hr;
	if (this->stream != NULL) {
		if (callback != NULL) {
			if (id == 0 || id == this->info.id) {
				hr = !callback((CRiffChunk *)this, param);
			} else {
				hr = 0;
			}
			if (hr == 0) {
				ChunkList::const_iterator it = this->children.begin();
				if (it != this->children.end()) {
					DWORD recurse = flags & RIFF_ALL_LEVELS;
					do {
						CRiffChunk * child = *it;
						if (recurse) {
							hr = child->EnumChunks(id, flags, callback, param);
						} else if (id == 0 || id == child->info.id) {
							hr = !callback(child, param);
						}
						if (hr != 0) {
							break;
						}
						++it;
					} while (it != this->children.end());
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

// Address: 0x00174120
// Status: matching
// The chunk of that code: this one, a child or, with RIFF_ALL_LEVELS, one below a child.
HRESULT __stdcall CRiffChunk::FindChunk(DWORD id, DWORD flags, CRiffChunk * * out) {
	HRESULT hr;
	if (this->stream != NULL) {
		if (id != 0 && out != NULL) {
			if (id == this->info.id) {
				this->AddRef();
				*out = this;
				hr = S_OK;
			} else {
				hr = DIERR_OBJECTNOTFOUND;
				ChunkIt it = this->children.begin();
				if (it != this->children.end()) {
					do {
						CRiffChunk * child = *it;
						if (flags & RIFF_ALL_LEVELS) {
							hr = child->FindChunk(id, flags, out);
						} else if (id == child->info.id) {
							child->AddRef();
							*out = child;
							hr = S_OK;
							break;
						}
						if (hr == 0) {
							break;
						}
						++it;
					} while (it != this->children.end());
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

// Address: 0x001741E0
// Status: matching
// Symbol: ?erase@?$list@PAUCRiffChunk@@V?$allocator@PAUCRiffChunk@@@std@@@std@@QAE?AViterator@12@V312@@Z

// Address: 0x00174220
// Status: matching
// Symbol: ?_Buynode@?$list@PAUCRiffChunk@@V?$allocator@PAUCRiffChunk@@@std@@@std@@IAEPAU_Node@?$_List_nod@PAUCRiffChunk@@V?$allocator@PAUCRiffChunk@@@std@@@2@XZ

// Address: 0x00174760
// Status: matching
// Moves the child b behind the child a, to the front when a is this chunk, to the end when it is NULL. An original defect:
// behind another child it gets a reference too many.
HRESULT __stdcall CRiffChunk::MoveChild(CRiffChunk * a, CRiffChunk * b) {
	HRESULT hr;
	if (this->info.id != FOURCC_RIFF && this->info.id != FOURCC_LIST) {
		hr = E_FAIL;
	} else {
		if (b != NULL) {
			if (a == this) {
				for (ChunkIt it = this->children.begin(); it != this->children.end(); ++it) {
					if (*it == b) {
						this->children.erase(it);
						break;
					}
				}
				this->children.push_front(b);
				hr = S_OK;
				this->info.size = 0;
			} else if (a == NULL) {
				for (ChunkIt it = this->children.begin(); it != this->children.end(); ++it) {
					if (*it == b) {
						this->children.erase(it);
						break;
					}
				}
				this->children.push_back(b);
				hr = S_OK;
				this->info.size = 0;
			} else if (a != b) {
				ChunkIt nodeA;
				ChunkIt nodeB;
				hr = DIERR_OBJECTNOTFOUND;
				for (ChunkIt it = this->children.begin(); it != this->children.end(); ++it) {
					if (*it == a) {
						nodeA = it;
					} else if (*it == b) {
						nodeB = it;
					}
					if (nodeA._Mynode() != NULL && nodeB._Mynode() != NULL) {
						hr = S_OK;
						b->AddRef();
						this->children.erase(nodeB);
						this->children.insert(++nodeA, b);
						this->info.size = 0;
						break;
					}
				}
			} else {
				hr = S_OK;
			}
		} else {
			hr = E_INVALIDARG;
		}
	}
	return hr;
}

// Address: 0x00174240
// Status: matching
// Lets go of a child, NULL of all of them. An original defect: for one child the result is always DIERR_OBJECTNOTFOUND.
HRESULT __stdcall CRiffChunk::RemoveChild(CRiffChunk * child) {
	HRESULT hr;
	if (child != NULL) {
		hr = DIERR_OBJECTNOTFOUND;
		for (ChunkIt it = this->children.begin(); it != this->children.end(); ++it) {
			if (*it == child) {
				child->Release();
				this->children.erase(it);
				this->info.size = 0;
				break;
			}
		}
	} else {
		for (ChunkIt it = this->children.begin(); it != this->children.end(); ++it) {
			CRiffChunk * item = *it;
			if (item != NULL) {
				item->Release();
				*it = NULL;
			}
		}
		this->children.clear();
		this->info.size = 0;
		hr = S_OK;
	}
	return hr;
}

// Address: 0x00174440
// Status: matching

// Address: 0x00174460
// Status: matching
// Symbol: ?_Incsize@?$list@PAUCRiffChunk@@V?$allocator@PAUCRiffChunk@@@std@@@std@@IAEXI@Z

// Address: 0x00174510
// Status: matching
// Symbol: ?insert@?$list@PAUCRiffChunk@@V?$allocator@PAUCRiffChunk@@@std@@@std@@QAE?AViterator@12@V312@ABQAUCRiffChunk@@@Z
