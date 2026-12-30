/* JSRF Decompilation: MUSASHI/CWave.cpp
A RIFF file that holds a wave: finds its format and its data and sets how its sound reads it. What a stream does goes to
the RIFF file.
*/

#include "CWave.hpp"

// Address: 0x00173B30
// Status: matching
CWave::CWave(IUnknown * outer) : outer(outer), refCnt(1), reader(NULL), format(NULL), dataLength(0), dataOffset(0),
		silence(0) {
	if (this->outer != NULL) {
		this->outer->AddRef();
	}
	_InterlockedIncrement(&g_riffObjectCount);
}

ULONG __stdcall CWave::AddRef() {
	return _InterlockedIncrement((long *)&this->refCnt);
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
							format = (WAVEFORMATEX *)HeapAlloc(GetProcessHeap(), 0, info.size > sizeof(WAVEFORMATEX)
									? info.size : sizeof(WAVEFORMATEX));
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
											this->silence = format->wFormatTag != WAVE_FORMAT_PCM ? 8
													: (format->wBitsPerSample == 8 ? 0x80 : 0);
											if (riff->FindChunk(FOURCC_smpl, RIFF_ALL_LEVELS, &smpl) >= 0) {
												if (smpl->GetInfo(&info) >= 0 && info.size == sizeof(SamplerChunk)) {
													SamplerChunk sampler;
													if (smpl->Read(&sampler, sizeof(sampler), NULL, 0) >= 0) {
														DWORD bits = this->format->wBitsPerSample * this->format->nChannels;
														DWORD start = sampler.loopStart * bits >> 3;
														start = start / this->format->nBlockAlign *
																this->format->nBlockAlign;
														DWORD end = sampler.loopEnd * bits >> 3;
														end = end / this->format->nBlockAlign * this->format->nBlockAlign;
														ExtStreamParams loop;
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
											{
												SilentRange range;
												range.start.QuadPart = 0;
												range.end.QuadPart = this->dataOffset;
												range.fill = this->silence;
												this->reader->AddRange(&range);
												range.start.QuadPart = this->dataOffset + this->dataLength;
												range.end.QuadPart = 0;
												range.fill = this->silence;
												this->reader->AddRange(&range);
											}
											{
												ExtStreamParams region;
												memset(&region, 0, sizeof(region));
												region.silence = this->silence;
												region.size = sizeof(region);
												region.flags = STREAM_PARAM_SILENCE | STREAM_PARAM_BLOCK_ALIGN;
												region.blockAlign = DVD_SECTOR_SIZE;
												this->reader->SetParams(&region);
											}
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

HRESULT __stdcall CWave::SetRunning(DWORD start) {
	if (this->reader != NULL) {
		return this->reader->SetRunning(start);
	}
	return CO_E_NOTINITIALIZED;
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
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_CWave) || IsSameIID(riid, IID_CMRIFFFile) ||
			IsSameIID(riid, IID_IFileStream)) {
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

// Address: 0x00173B10
// Status: matching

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
