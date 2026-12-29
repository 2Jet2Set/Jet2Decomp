/* JSRF Decompilation: MUSASHI/RiffReader.cpp
A RIFF file, its chunks and the wave in it: CMRIFFFile, CRiffChunk, CWave (CWave.hpp).

Order. QueryInterface of the first two classes is inline and comes out with the scalar deleting destructor. CRiffChunk's
constructor and destructor stand first and wait for the list, so they come out behind its members. EnumChunks is a const
member and walks the children through const iterators, and MoveChild default-constructs its two iterators: both put the
functions of the list where the original has them. The members of CMRIFFFile and CWave that fold into another class's
stand where the fold needs them (docs/layout.md, "The fold").
*/

#include "CWave.hpp"

HRESULT __stdcall BuildChunkTree(CMRIFFFile * reader);

// Address: 0x001730E0
// Status: matching
// Opens the file and reads its chunks.
HRESULT __stdcall CMRIFFFile::Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) {
	HRESULT hr;
	if (this->stream != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	hr = OpenStream(module, directory, name, size, flags, &this->stream, NULL);
	if (hr < 0) {
		return hr;
	} else {
		hr = this->stream->GetName(this->name, sizeof(this->name));
		if (hr >= 0) {
			hr = BuildChunkTree(this);
		}
		if (hr < 0 && this->stream != NULL) {
			this->stream->Release();
			this->stream = NULL;
			return hr;
		}
		return hr;
	}
}

// Address: 0x00173160
// Status: matching
HRESULT __stdcall CMRIFFFile::EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) {
	if (this->chunks != NULL) {
		return this->chunks->EnumChunks(id, flags, callback, param);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173180
// Status: matching
HRESULT __stdcall CMRIFFFile::FindChunk(DWORD id, DWORD flags, CRiffChunk * * out) {
	if (this->chunks != NULL) {
		return this->chunks->FindChunk(id, flags, out);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001731A0
// Status: matching
HRESULT __stdcall CMRIFFFile::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	if (this->stream != NULL) {
		return this->stream->Read(buffer, size, done, flags);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001731C0
// Status: matching
HRESULT __stdcall CMRIFFFile::GetName(char * name, DWORD size) {
	if (this->stream != NULL) {
		if (name != NULL && size != 0) {
			strncpy(name, this->name, size);
			name[size - 1] = 0;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173210
// Status: matching
HRESULT __stdcall CMRIFFFile::SetParams(ExtStreamParams * desc) {
	if (this->stream != NULL) {
		return this->stream->SetParams(desc);
	}
	return CO_E_NOTINITIALIZED;
}

ULONG __stdcall CMRIFFFile::AddRef() {
	return _InterlockedIncrement((long *)&this->refCnt);
}

// Address: 0x00173230
// Status: matching
HRESULT __stdcall CMRIFFFile::GetParams(ExtStreamParams * desc) {
	if (this->stream != NULL) {
		return this->stream->GetParams(desc);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173250
// Status: matching
HRESULT __stdcall CMRIFFFile::AddRange(SilentRange * range) {
	if (this->stream != NULL) {
		return this->stream->AddRange(range);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173270
// Status: matching
HRESULT __stdcall CMRIFFFile::RemoveRange(SilentRange * range) {
	if (this->stream != NULL) {
		return this->stream->RemoveRange(range);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173290
// Status: matching
HRESULT __stdcall CMRIFFFile::GetStatus(DWORD * status) {
	if (this->stream != NULL) {
		return this->stream->GetStatus(status);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001732B0
// Status: matching
HRESULT __stdcall CMRIFFFile::Poll(DWORD timeout) {
	if (this->stream != NULL) {
		return this->stream->Poll(timeout);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001732D0
// Status: matching
HRESULT __stdcall CMRIFFFile::Finish() {
	if (this->stream != NULL) {
		return this->stream->Finish();
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001732F0
// Status: matching
HRESULT __stdcall CMRIFFFile::SetRunning(DWORD start) {
	if (this->stream != NULL) {
		return this->stream->SetRunning(start);
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CMRIFFFile::Seek(int offset, DWORD origin) {
	if (this->stream != NULL) {
		return this->stream->Seek(offset, origin);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173370
// Status: matching
inline HRESULT __stdcall CMRIFFFile::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CMRIFFFile) || IsSameIID(riid, IID_IFileStream)) {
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

// Address: 0x00173310
// Status: matching
CMRIFFFile::~CMRIFFFile() {
	if (this->chunks != NULL) {
		this->chunks->Release();
		this->chunks = NULL;
	}
	if (this->stream != NULL) {
		this->stream->Release();
		this->stream = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_riffObjectCount);
}

// Address: 0x00173420
// Status: matching

ULONG __stdcall CWave::AddRef() {
	return _InterlockedIncrement((long *)&this->refCnt);
}

HRESULT __stdcall CWave::Seek(int offset, DWORD origin) {
	if (this->reader != NULL) {
		return this->reader->Seek(offset, origin);
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CWave::GetPosition(ULONGLONG * position) {
	if (this->reader != NULL) {
		return this->reader->GetPosition(position);
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CWave::GetLength(ULONGLONG * length) {
	if (this->reader != NULL) {
		return this->reader->GetLength(length);
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CWave::GetName(char * name, DWORD size) {
	if (this->reader != NULL) {
		return this->reader->GetName(name, size);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173440
// Status: matching
CMRIFFFile::CMRIFFFile(IUnknown * outer) : outer(outer), refCnt(1), stream(NULL), chunks(NULL) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_riffObjectCount);
}


// Address: 0x00173480
// Status: matching
ULONG __stdcall CWave::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		if (this != NULL) {
			delete this;
		}
		return 0;
	}
	return this->refCnt;
}

// The chunk of a sampler ('smpl') with its first loop
struct SamplerChunk {
	DWORD manufacturer;
	DWORD product;
	DWORD samplePeriod;
	DWORD midiUnityNote;
	DWORD midiPitchFraction;
	DWORD smpteFormat;
	DWORD smpteOffset;
	DWORD sampleLoops;
	DWORD samplerData;
	DWORD loopIdentifier;
	DWORD loopType;
	DWORD loopStart;
	DWORD loopEnd;
	DWORD loopFraction;
	DWORD loopPlayCount;
};

// Address: 0x001734B0
// Status: matching
// Quality: stand-in (a union local where the loop points and the ranges are block locals: those share their place only
// with the allocation in an inline function)
// Opens the file and finds its format and its data. The loop of a sampler's chunk becomes the stream's loop, in whole
// blocks; what lies before and behind the data is read as silence, and reads are padded to whole sectors.
HRESULT __stdcall CWave::Open(DWORD module, const char * directory, const char * name, DWORD size, DWORD flags) {
	HRESULT hr;
	CRiffChunk * riff;
	CRiffChunk * fmt;
	CRiffChunk * data;
	CRiffChunk * smpl;
	ChunkInfo info;
	WAVEFORMATEX * format;
	union {
		ExtStreamParams loop;
		SilentRange range;
	};
	if (this->reader != NULL) {
		return CO_E_ALREADYINITIALIZED;
	}
	this->reader = new CMRIFFFile(NULL);
	if (this->reader == NULL) {
		return E_OUTOFMEMORY;
	}
	hr = this->reader->Open(module, directory, name, size, flags);
	if (hr >= 0) {
		hr = this->reader->FindChunk(FOURCC_RIFF, 0, &riff);
		if (hr >= 0) {
			hr = riff->GetInfo(&info);
			if (hr >= 0) {
				if (info.type == FOURCC_WAVE) {
					hr = riff->FindChunk(FOURCC_fmt, 0, &fmt);
					if (hr >= 0) {
						hr = fmt->GetInfo(&info);
						if (hr >= 0) {
							format = (WAVEFORMATEX *)HeapAlloc(GetProcessHeap(), 0, info.size > sizeof(WAVEFORMATEX) ? info.size : sizeof(WAVEFORMATEX));
							if (format == NULL) {
								hr = E_OUTOFMEMORY;
							} else {
								memset(format, 0, info.size > sizeof(WAVEFORMATEX) ? info.size : sizeof(WAVEFORMATEX));
								hr = fmt->Read(format, info.size, NULL, 0);
								if (hr >= 0) {
									hr = riff->FindChunk(FOURCC_data, 0, &data);
									if (hr >= 0) {
										hr = data->GetInfo(&info);
										if (hr >= 0) {
											this->dataOffset = info.dataOffset;
											this->format = format;
											this->dataLength = info.size;
											this->silence = format->wFormatTag != WAVE_FORMAT_PCM ? 8 : (format->wBitsPerSample == 8 ? 0x80 : 0);
											if (riff->FindChunk(FOURCC_smpl, RIFF_ALL_LEVELS, &smpl) >= 0) {
												if (smpl->GetInfo(&info) >= 0 && info.size == sizeof(SamplerChunk)) {
													SamplerChunk sampler;
													if (smpl->Read(&sampler, sizeof(sampler), NULL, 0) >= 0) {
														DWORD bits = this->format->wBitsPerSample * this->format->nChannels;
														DWORD start = sampler.loopStart * bits >> 3;
														start = start / this->format->nBlockAlign * this->format->nBlockAlign;
														DWORD end = sampler.loopEnd * bits >> 3;
														end = end / this->format->nBlockAlign * this->format->nBlockAlign;
														memset(&loop, 0, sizeof(loop));
														loop.loopStart = this->dataOffset + start;
														loop.loopEnd = this->dataOffset + end;
														loop.size = sizeof(loop);
														loop.flags = STREAM_PARAM_LOOP_START | STREAM_PARAM_LOOP_END;
														this->reader->SetParams(&loop);
													}
												}
												if (smpl != NULL) {
													smpl->Release();
													smpl = NULL;
												}
											}
											this->reader->Seek(0, FILE_BEGIN);
											range.start.QuadPart = 0;
											range.end.QuadPart = this->dataOffset;
											range.fill = this->silence;
											this->reader->AddRange(&range);
											range.start.QuadPart = this->dataOffset + this->dataLength;
											range.end.QuadPart = 0;
											range.fill = this->silence;
											this->reader->AddRange(&range);
											ExtStreamParams region;
											memset(&region, 0, sizeof(region));
											region.silence = this->silence;
											region.size = sizeof(region);
											region.flags = STREAM_PARAM_SILENCE | STREAM_PARAM_BLOCK_ALIGN;
											region.blockAlign = DVD_SECTOR_SIZE;
											this->reader->SetParams(&region);
										}
										if (data != NULL) {
											data->Release();
											data = NULL;
										}
									}
								}
								if (hr < 0) {
									HeapFree(GetProcessHeap(), 0, format);
									this->format = NULL;
								}
							}
						}
						if (fmt != NULL) {
							fmt->Release();
							fmt = NULL;
						}
					}
				} else {
					hr = E_FAIL;
				}
			}
			if (riff != NULL) {
				riff->Release();
				riff = NULL;
			}
		}
		if (hr >= 0) {
			return hr;
		}
	}
	if (this->reader != NULL) {
		this->reader->Release();
		this->reader = NULL;
	}
	return hr;
}

// Address: 0x001738D0
// Status: matching
HRESULT __stdcall CWave::GetFormat(WAVEFORMATEX * * format, DWORD * dataOffset, DWORD * dataLength) {
	if (this->reader != NULL) {
		if (format != NULL) {
			*format = this->format;
		}
		if (dataOffset != NULL) {
			*dataOffset = this->dataOffset;
		}
		if (dataLength != NULL) {
			*dataLength = this->dataLength;
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173910
// Status: matching
HRESULT __stdcall CWave::EnumChunks(DWORD id, DWORD flags, ChunkCallback callback, DWORD param) {
	if (this->reader != NULL) {
		return this->reader->EnumChunks(id, flags, callback, param);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173930
// Status: matching
HRESULT __stdcall CWave::FindChunk(DWORD id, DWORD flags, CRiffChunk * * out) {
	if (this->reader != NULL) {
		return this->reader->FindChunk(id, flags, out);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173950
// Status: matching
// Without done the caller can't see a short read, so the rest is filled. A packed format stops at the end of the loop.
HRESULT __stdcall CWave::Read(void * buffer, DWORD size, DWORD * done, DWORD flags) {
	if (this->reader != NULL) {
		if (buffer != NULL && size != 0) {
			if (done == NULL) {
				flags |= XMO_FILL;
			}
			if (this->format->wFormatTag != WAVE_FORMAT_PCM && (flags & XMO_LOOP)) {
				flags |= XMO_ONE_LOOP;
			}
			return this->reader->Read(buffer, size, done, flags);
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001739C0
// Status: matching
HRESULT __stdcall CWave::NotImplemented(DWORD a) {
	if (this->reader != NULL) {
		return this->reader->NotImplemented(a);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00173A40
// Status: matching
inline HRESULT __stdcall CWave::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CWave) || IsSameIID(riid, IID_CMRIFFFile) || IsSameIID(riid, IID_IFileStream)) {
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

// Address: 0x001739E0
// Status: matching
CWave::~CWave() {
	if (this->reader != NULL) {
		this->reader->Release();
		this->reader = NULL;
	}
	if (this->format != NULL) {
		HeapFree(GetProcessHeap(), 0, this->format);
		this->format = NULL;
	}
	if (this->outer != NULL) {
		this->outer->Release();
		this->outer = NULL;
	}
	_InterlockedDecrement(&g_riffObjectCount);
}

// Address: 0x00173B10
// Status: matching

// Address: 0x00173B30
// Status: matching
CWave::CWave(IUnknown * outer) : outer(outer), refCnt(1), reader(NULL), format(NULL), dataLength(0), dataOffset(0), silence(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_riffObjectCount);
}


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
			flags &= ~8;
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

HRESULT __stdcall CWave::SetRunning(DWORD start) {
	if (this->reader != NULL) {
		return this->reader->SetRunning(start);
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

HRESULT __stdcall CWave::Finish() {
	if (this->reader != NULL) {
		return this->reader->Finish();
	}
	return CO_E_NOTINITIALIZED;
}

HRESULT __stdcall CWave::Poll(DWORD timeout) {
	if (this->reader != NULL) {
		return this->reader->Poll(timeout);
	}
	return CO_E_NOTINITIALIZED;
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
// Calls back for the chunks of that code (0 all), this one first, until the callback returns 0; S_FALSE then. Bit 0 of
// flags asks for the children's children too. const for the order of the list's functions (see the top).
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
// The chunk of that code: this one, a child or, with bit 0 of flags, one below a child.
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

// Address: 0x002651A4
LONG g_riffObjectCount = 0;

// LockServer counts in g_riffLockCount; nothing uses this one.
// Address: 0x002651A8
LONG g_riffServerLocks = 0;
