// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/CStreamSound.cpp
The streamed sound, CStreamSound (CStreamSound.hpp).

CreateBuffer, CreateNotifiedBuffer, ApplyParams and FillRegion, which use the vector of blocks, stand ahead of
SetVolumeFraction, and InitFromDesc and AddBlock ahead of them.
*/

#include "stdafx.h"
#include "CStreamSound.hpp"

// Address: 0x0016FCE0
// Status: matching
// Symbol: ?Release@CStreamSound@@UAGKXZ
ULONG __stdcall CStreamSound::Release() {
	if (_InterlockedDecrement((long *)&this->refCnt) == 0) {
		delete this;
		return 0;
	}
	return this->refCnt;
}

// Address: 0x0016FD10
// Status: matching
// Does what the last update left to do.
HRESULT __stdcall CStreamSound::ApplyPendingSettings() {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		hr = S_OK;
		if (this->pendingParams.flags != 0) {
			hr = this->ApplyParams(&this->pendingParams);
		}
		if ((this->startFlags & SOUND_START_DEFERRED) != 0) {
			hr = this->StartPlaying(this->startFlags & ~SOUND_START_DEFERRED);
		}
		if ((this->stopFlags & SOUND_STOP_DEFERRED) != 0) {
			hr = this->StopPlayback(this->stopFlags & ~SOUND_STOP_DEFERRED);
		}
		if ((this->state & STREAM_STATE_PLAYING) != 0 && (this->queueFlags & SOUND_QUEUE_DEFERRED) != 0) {
			hr = this->StartQueueEntry(this->queueFlags & ~SOUND_QUEUE_DEFERRED);
			return hr;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016FD90
// Status: matching
// The state from outside, SOUND_STATE_*
HRESULT __stdcall CStreamSound::GetStateFlags(DWORD * flags) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (flags != NULL) {
			DWORD result = 0;
			if ((this->state & STREAM_STATE_PLAYING) != 0) {
				result = SOUND_STATE_PLAYING;
			}
			if ((this->state & STREAM_STATE_REPEATS) != 0) {
				result |= SOUND_STATE_REPEATS;
			}
			if ((this->pausedState & SOUND_STATE_PLAYING) != 0) {
				result |= SOUND_STATE_PAUSED;
			}
			*flags = result;
			hr = S_OK;
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016FDF0
// Status: matching
HRESULT __stdcall CStreamSound::GetBufferInfo(BufferInfo * info) {
	if (info != NULL && info->size == sizeof(BufferInfo)) {
		info->reserved1 = 0;
		info->bufferBytes = this->bufferDesc.dwBufferBytes;
		info->reserved2 = 0;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x0016FE20
// Status: matching
// The volume within minVolume and maxVolume, in 1/10000. An original defect: the result is never set when it works, and
// the callers test the sign of what is there.
HRESULT __stdcall CStreamSound::GetVolumeFraction(int * out) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		int fraction;
		int level = this->volume;
		int low = this->minVolume;
		if (level <= low) {
			fraction = 0;
		} else {
			int high = this->maxVolume;
			if (level >= high) {
				fraction = SOUND_VOLUME_FULL;
			} else {
				fraction = (level - low) * SOUND_VOLUME_FULL / (high - low);
			}
		}
		if (out != NULL) {
			*out = fraction;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016FE80
// Status: matching
// An original defect, as in GetVolumeFraction: the result is never set when it works.
HRESULT __stdcall CStreamSound::GetFrequency(DWORD * out) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (out != NULL) {
			*out = this->frequency;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016FEB0
// Status: matching
HRESULT __stdcall CStreamSound::GetFormat(WAVEFORMATEX * * format) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (format != NULL) {
			*format = this->format;
			hr = S_OK;
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016FEE0
// Status: matching
// origin is 0 for the start of the data, 1 for where the stream is, 2 for the end. The position is one of whole blocks of
// 64 bytes at least.
HRESULT __stdcall CStreamSound::SetPlayPosition(int ms, int origin) {
	HRESULT hr;
	if (this->stream != NULL) {
		if (this->notifier != NULL) {
			this->notifier->ClearLastPosition();
		}
		DWORD bytes = (DWORD)((LONGLONG)this->format->nAvgBytesPerSec * ms / 1000);
		DWORD start;
		unsigned __int64 current;
		DWORD length;
		this->stream->GetFormat(NULL, &start, &length);
		if (origin == FILE_CURRENT) {
			this->stream->GetPosition(&current);
			bytes += (DWORD)current - start;
		} else if (origin == FILE_END) {
			bytes += length;
		}
		UINT align = this->format->nBlockAlign;
		if (this->format->nBlockAlign <= 0x40) {
			align = 0x40;
		}
		bytes = bytes / align * align;
		if (bytes >= length) {
			bytes = length;
		}
		hr = this->stream->Seek(start + bytes, FILE_BEGIN);
		this->state &= ~STREAM_STATE_ENDED;
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016FFE0
// Status: matching
HRESULT __stdcall CStreamSound::SetPaused(DWORD paused) {
	if (this->directSoundBuffer != NULL) {
		DWORD status;
		this->GetStateFlags(&status);
		if (paused != 0) {
			if ((this->pausedState & SOUND_STATE_PLAYING) == 0 && (status & SOUND_STATE_PLAYING) != 0) {
				this->StopPlayback(0);
				this->pausedState = status;
				return S_OK;
			}
		} else if ((this->pausedState & SOUND_STATE_PLAYING) != 0) {
			if ((this->pausedState & SOUND_STATE_REPEATS) != 0) {
				this->StartPlaying(SOUND_START_REPEAT);
				this->pausedState = 0;
				return S_OK;
			}
			this->StartPlaying(0);
			this->pausedState = 0;
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00170070
// Status: matching
HRESULT __stdcall CStreamSound::GetNextBlockIndex(UINT * out) {
	if (out != NULL) {
		*out = this->queuePosition + 1;
	}
	return S_OK;
}

// Address: 0x00170090
// Status: matching
HRESULT __stdcall CStreamSound::SetNotifyDescription(const NotifyDescription * description) {
	if (this->notifier != NULL) {
		return this->notifier->SetDescription(description);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001700B0
// Status: matching
HRESULT __stdcall CStreamSound::GetNotifyDescription(NotifyDescription * description) {
	if (this->notifier != NULL) {
		return this->notifier->GetDescription(description);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001700D0
// Status: matching
// In milliseconds, or in bytes with SOUND_IN_BYTES.
HRESULT __stdcall CStreamSound::GetLength(LONGLONG * length, DWORD flags) {
	HRESULT hr;
	if (this->stream != NULL) {
		if (length != NULL) {
			*length = 0;
			DWORD bytes;
			hr = this->stream->GetFormat(NULL, NULL, &bytes);
			if (hr >= 0) {
				if ((flags & SOUND_IN_BYTES) != 0) {
					*length = bytes;
				} else {
					*length = (LONGLONG)UInt32x32To64(bytes, 1000) / this->format->nAvgBytesPerSec;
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

// Address: 0x00170170
// Status: matching
HRESULT __stdcall CStreamSound::QueryInterface(REFIID riid, void * * ppvObject) {
	HRESULT hr;
	if (IsSameIID(riid, IID_IUnknown) || IsSameIID(riid, IID_ISoundObject)) {
		*ppvObject = this;
		this->AddRef();
		hr = S_OK;
	} else if (this->owner != NULL) {
		hr = this->owner->QueryInterface(riid, ppvObject);
	} else {
		*ppvObject = NULL;
		hr = E_NOINTERFACE;
	}
	return hr;
}

// Address: 0x00170200
// Status: matching
// Fills in the members that flags ask for, as CSoundBuffer does; the loop comes from the stream.
HRESULT __stdcall CStreamSound::FillParams(SoundParameters * params) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (params != NULL && params->size == sizeof(SoundParameters)) {
			hr = S_OK;
			if ((params->flags & SOUND_PARAM_NOT_IMPLEMENTED) != 0) {
				hr = E_NOTIMPL;
			}
			if ((params->flags & SOUND_PARAM_VOLUME) != 0) {
				hr = this->GetVolumeFraction(&params->volume);
			}
			if ((params->flags & SOUND_PARAM_FREQUENCY) != 0) {
				hr = this->GetFrequency(&params->frequency);
			}
			DWORD flags = params->flags;
			if ((flags & SOUND_PARAM_BUFFER_3D) != 0 && this->buffer3D != NULL) {
				Buffer3DBlock * block = (Buffer3DBlock *)params->block3D;
				if ((flags & SOUND_PARAM_BUFFER_3D) == SOUND_PARAM_BUFFER_3D) {
					*block = this->block3D;
				} else if (block != NULL && block->size == sizeof(Buffer3DBlock)) {
					if ((flags & SOUND_PARAM_POSITION) != 0) {
						block->position = this->block3D.position;
					}
					if ((params->flags & SOUND_PARAM_VELOCITY) != 0) {
						block->velocity = this->block3D.velocity;
					}
					if ((params->flags & SOUND_PARAM_CONE_ANGLES) != 0) {
						block->insideConeAngle = this->block3D.insideConeAngle;
						block->outsideConeAngle = this->block3D.outsideConeAngle;
					}
					if ((params->flags & SOUND_PARAM_CONE_ORIENTATION) != 0) {
						block->coneOrientation = this->block3D.coneOrientation;
					}
					if ((params->flags & SOUND_PARAM_CONE_OUTSIDE_VOLUME) != 0) {
						block->coneOutsideVolume = this->block3D.coneOutsideVolume;
					}
					if ((params->flags & SOUND_PARAM_MIN_DISTANCE) != 0) {
						block->minDistance = this->block3D.minDistance;
					}
					if ((params->flags & SOUND_PARAM_MAX_DISTANCE) != 0) {
						block->maxDistance = this->block3D.maxDistance;
					}
					if ((params->flags & SOUND_PARAM_MODE) != 0) {
						block->mode = this->block3D.mode;
					}
					if ((params->flags & SOUND_PARAM_DISTANCE_FACTOR) != 0) {
						block->distanceFactor = this->block3D.distanceFactor;
					}
					if ((params->flags & SOUND_PARAM_ROLLOFF_FACTOR) != 0) {
						block->rolloffFactor = this->block3D.rolloffFactor;
					}
					if ((params->flags & SOUND_PARAM_DOPPLER_FACTOR) != 0) {
						block->dopplerFactor = this->block3D.dopplerFactor;
					}
				}
			}
			flags = params->flags;
			if ((flags & SOUND_PARAM_FADE_STEP) != 0) {
				params->fadeStep = this->fadeStep;
			}
			ExtStreamParams request;
			if ((flags & SOUND_PARAM_LOOP_COUNT) != 0) {
				memset(&request, 0, sizeof(request));
				request.size = sizeof(request);
				request.flags = STREAM_PARAM_LOOP_COUNT;
				this->stream->GetParams(&request);
				params->loopCount = request.loopCount;
			}
			if ((params->flags & SOUND_PARAM_LOOP_START) != 0) {
				memset(&request, 0, sizeof(request));
				request.size = sizeof(request);
				request.flags = STREAM_PARAM_LOOP_START;
				this->stream->GetParams(&request);
				DWORD value = request.loopStart;
				if ((params->flags & SOUND_PARAM_IN_BYTES) == 0) {
					value = value * 1000 / this->format->nAvgBytesPerSec;
				}
				params->loopStart = value;
			}
			if ((params->flags & SOUND_PARAM_LOOP_END) != 0) {
				memset(&request, 0, sizeof(request));
				request.size = sizeof(request);
				request.flags = STREAM_PARAM_LOOP_END;
				this->stream->GetParams(&request);
				if ((params->flags & SOUND_PARAM_IN_BYTES) != 0) {
					params->loopEnd = request.loopEnd;
				} else {
					params->loopEnd = request.loopEnd * 1000 / this->format->nAvgBytesPerSec;
				}
			}
			if ((params->flags & SOUND_PARAM_START_POSITION) != 0) {
				params->startPosition = 0;
			}
			if ((params->flags & SOUND_PARAM_END_POSITION) != 0) {
				DWORD end;
				this->stream->GetFormat(NULL, NULL, &end);
				if ((params->flags & SOUND_PARAM_IN_BYTES) != 0) {
					params->endPosition = end;
				} else {
					params->endPosition = (LONGLONG)UInt32x32To64(end, 1000) / this->format->nAvgBytesPerSec;
				}
			}
			if ((params->flags & SOUND_PARAM_BLOCK_KIND) != 0) {
				params->supportedBlockKind = SOUND_BLOCK_I3DL2;
			}
			if ((params->flags & SOUND_PARAM_I3DL2) != 0 && params->blockKind == SOUND_BLOCK_I3DL2) {
				DWORD mask;
				DSI3DL2BUFFER * dest;
				if ((mask = params->blockMask) != 0 && (dest = (DSI3DL2BUFFER *)params->block) != NULL &&
						(mask & I3DL2_LISTENER) == 0) {
					if ((mask & I3DL2_BUFFER_ALL) == I3DL2_BUFFER_ALL) {
						memcpy(dest, &this->i3dl2Source, sizeof(this->i3dl2Source));
					} else {
						if ((mask & I3DL2_BUFFER_DIRECT) != 0) {
							dest->lDirect = this->i3dl2Source.lDirect;
						}
						if ((params->blockMask & I3DL2_BUFFER_DIRECT_HF) != 0) {
							dest->lDirectHF = this->i3dl2Source.lDirectHF;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM) != 0) {
							dest->lRoom = this->i3dl2Source.lRoom;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM_HF) != 0) {
							dest->lRoomHF = this->i3dl2Source.lRoomHF;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM_ROLLOFF) != 0) {
							dest->flRoomRolloffFactor = this->i3dl2Source.flRoomRolloffFactor;
						}
						mask = params->blockMask;
						if ((mask & (I3DL2_BUFFER_OBSTRUCTION_HF | I3DL2_BUFFER_OBSTRUCTION_LF_RATIO)) != 0) {
							dest->Obstruction = this->i3dl2Source.Obstruction;
						} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_HF) != 0) {
							dest->Obstruction.lHFLevel = this->i3dl2Source.Obstruction.lHFLevel;
						} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_LF_RATIO) != 0) {
							dest->Obstruction.flLFRatio = this->i3dl2Source.Obstruction.flLFRatio;
						}
						mask = params->blockMask;
						if ((mask & (I3DL2_BUFFER_OCCLUSION_HF | I3DL2_BUFFER_OCCLUSION_LF_RATIO)) != 0) {
							dest->Occlusion = this->i3dl2Source.Occlusion;
						} else if ((mask & I3DL2_BUFFER_OCCLUSION_HF) != 0) {
							dest->Occlusion.lHFLevel = this->i3dl2Source.Occlusion.lHFLevel;
						} else if ((mask & I3DL2_BUFFER_OCCLUSION_LF_RATIO) != 0) {
							dest->Occlusion.flLFRatio = this->i3dl2Source.Occlusion.flLFRatio;
						}
					}
				}
			}
			if ((params->flags & SOUND_PARAM_EFFECTS) != 0) {
				EffectBlock * effects = params->effects;
				if (effects != NULL && effects->size == sizeof(EffectBlock)) {
					effects->mixBins.dwMixBinCount = this->effects.mixBins.dwMixBinCount;
					effects->mixBins.lpMixBinVolumePairs = this->effects.mixBins.lpMixBinVolumePairs;
					if ((effects->flags & SOUND_EFFECT_ALL_SET) != 0) {
						effects->flags = this->effects.flags;
					}
					if ((effects->flags & SOUND_EFFECT_CHORUS_MONO) != 0) {
						DWORD * data = this->effects.chorusMonoParams;
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_CHORUS_MONO_STATE), data,
								sizeof(this->effects.chorusMonoParams));
						effects->chorusMonoParams[0] = data[0];
						effects->chorusMonoParams[1] = data[1];
					}
					if ((effects->flags & SOUND_EFFECT_CHORUS_STEREO) != 0) {
						DWORD * data = this->effects.chorusStereoParams;
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_CHORUS_STEREO_STATE), data,
								sizeof(this->effects.chorusStereoParams));
						effects->chorusStereoParams[0] = data[0];
						effects->chorusStereoParams[1] = data[1];
					}
					if ((effects->flags & SOUND_EFFECT_DISTORTION) != 0) {
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_DISTORTION_STATE),
								this->effects.distortionParams, sizeof(this->effects.distortionParams));
						memcpy(effects->distortionParams, this->effects.distortionParams,
								sizeof(this->effects.distortionParams));
					}
					if ((effects->flags & SOUND_EFFECT_ECHO_MONO) != 0) {
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_ECHO_MONO_STATE),
								&this->effects.echoMonoParams, sizeof(this->effects.echoMonoParams));
						effects->echoMonoParams = this->effects.echoMonoParams;
					}
					if ((effects->flags & SOUND_EFFECT_ECHO_STEREO) != 0) {
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_ECHO_STEREO_STATE),
								&this->effects.echoStereoParams, sizeof(this->effects.echoStereoParams));
						effects->echoStereoParams = this->effects.echoStereoParams;
					}
					if ((effects->flags & SOUND_EFFECT_FLANGE_MONO) != 0) {
						DWORD * data = this->effects.flangeMonoParams;
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_FLANGE_MONO_STATE), data,
								sizeof(this->effects.flangeMonoParams));
						effects->flangeMonoParams[0] = data[0];
						effects->flangeMonoParams[1] = data[1];
					}
					if ((effects->flags & SOUND_EFFECT_FLANGE_STEREO) != 0) {
						DWORD * data = this->effects.flangeStereoParams;
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_FLANGE_STEREO_STATE), data,
								sizeof(this->effects.flangeStereoParams));
						effects->flangeStereoParams[0] = data[0];
						effects->flangeStereoParams[1] = data[1];
					}
					if ((effects->flags & SOUND_EFFECT_MINI_REVERB) != 0) {
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_MINIREVERB_STATE),
								this->effects.miniReverbParams, sizeof(this->effects.miniReverbParams));
						memcpy(effects->miniReverbParams, this->effects.miniReverbParams,
								sizeof(this->effects.miniReverbParams));
					}
					if ((effects->flags & SOUND_EFFECT_I3DL2_REVERB) != 0) {
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_I3DL2REVERB_STATE),
								this->effects.i3dl2ReverbParams, sizeof(this->effects.i3dl2ReverbParams));
						memcpy(effects->i3dl2ReverbParams, this->effects.i3dl2ReverbParams,
								sizeof(this->effects.i3dl2ReverbParams));
					}
					if ((effects->flags & SOUND_EFFECT_IIR) != 0) {
						this->directSound->GetEffectData(effects->effectIndex, sizeof(DSFX_IIR_STATE),
								&this->effects.iirParams, sizeof(this->effects.iirParams));
						effects->iirParams = this->effects.iirParams;
					}
					if ((effects->flags & SOUND_EFFECT_LFO) != 0) {
						memcpy(effects->lfoDesc, this->effects.lfoDesc, sizeof(this->effects.lfoDesc));
					}
					if ((effects->flags & SOUND_EFFECT_ENVELOPE) != 0) {
						memcpy(effects->envelopeDesc, this->effects.envelopeDesc, sizeof(this->effects.envelopeDesc));
					}
					if ((effects->flags & SOUND_EFFECT_FILTER) != 0) {
						memcpy(effects->filterDesc, this->effects.filterDesc, sizeof(this->effects.filterDesc));
					}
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

// Address: 0x00172640
// Status: matching
// The sign bit of the description's flags leaves the buffer for later (CreateNotifiedBuffer).
HRESULT __stdcall CStreamSound::InitFromDesc(const SoundDesc * description) {
	if (description != NULL && description->size == sizeof(SoundDesc)) {
		SoundBlock block;
		memset(&block, 0, sizeof(block));
		*(SoundDesc *)&block = *description;
		this->blocks.push_back(block);
		this->description = *description;
		HRESULT hr;
		if ((this->description.flags & SOUND_DESC_BUFFER_LATER) != 0) {
			hr = S_OK;
		} else {
			hr = this->CreateNotifiedBuffer();
		}
		if (hr >= 0) {
			this->description.directSound->AddRef();
			this->directSound = this->description.directSound;
		}
		return hr;
	}
	return E_INVALIDARG;
}

// Address: 0x001726F0
// Status: matching
// Adds a source, and puts it into the queue if it has flags to start with. NULL leaves the first one.
HRESULT __stdcall CStreamSound::AddBlock(const SoundDesc * description) {
	SoundBlock block;
	if (description != NULL) {
		memset(&block, 0, sizeof(block));
		*(SoundDesc *)&block = *description;
		this->blocks.push_back(block);
		DWORD flags = block.defaultStartFlags;
		if (flags != 0) {
			int index = this->blocks.size() - 1;
			QueueEntry entry = { index, flags };
			this->queue.push_back(entry);
		}
	} else {
		for (SoundBlockVector::iterator p = this->blocks.begin() + 1; p != this->blocks.end(); ++p) {
			if (p->stream != NULL) {
				p->stream->Release();
				p->stream = NULL;
			}
		}
		this->blocks.resize(1, block);
	}
	return S_OK;
}

// Address: 0x00170D60
// Status: matching
// Opens the stream of every block and makes a buffer of two regions, each of regionLength milliseconds, in whole blocks for
// ADPCM and in whole sectors for the rest. The size reads the format through the member: through the local the
// multiplication loads its operands the other way round.
HRESULT __stdcall CStreamSound::CreateBuffer() {
	HRESULT hr = E_FAIL;
	SoundBlockVector::iterator block;
	for (block = this->blocks.begin(); block != this->blocks.end(); ++block) {
		if ((block->flags & SOUND_DESC_FILE) != 0) {
			hr = OpenWave(0, block->directory, block->fileName, 0, STREAM_OPEN_FILE | STREAM_OPEN_THREAD, &block->stream,
					0);
		} else if ((block->flags & SOUND_DESC_RESOURCE) != 0) {
			hr = OpenWave(block->module, (const char *)block->type, (const char *)block->name, block->language,
					STREAM_OPEN_RESOURCE, &block->stream, 0);
		} else {
			hr = OpenWave(0, NULL, (const char *)block->data, block->dataSize, STREAM_OPEN_MEMORY, &block->stream, 0);
		}
		if (hr < 0) {
			break;
		}
		ExtStreamParams info;
		memset(&info, 0, sizeof(info));
		info.chunkSize = 0;
		info.size = sizeof(info);
		info.flags = STREAM_PARAM_CHUNK_SIZE;
		block->stream->SetParams(&info);
		DWORD start;
		block->stream->GetFormat(NULL, &start, NULL);
		block->stream->Seek(start, FILE_BEGIN);
	}
	if (hr >= 0) {
		this->queuePosition = 0;
		this->stream = this->blocks.begin()->stream;
		this->stream->AddRef();
		DWORD start;
		this->stream->GetFormat(&this->format, &start, NULL);
		WAVEFORMATEX * format = this->format;
		this->regionSize = (DWORD)((ULONGLONG)this->format->nAvgBytesPerSec * this->description.regionLength / 1000);
		if (format->wFormatTag == WAVE_FORMAT_XBOX_ADPCM) {
			this->regionSize = this->regionSize / format->nBlockAlign * format->nBlockAlign;
			ExtStreamParams info;
			memset(&info, 0, sizeof(info));
			info.size = sizeof(info);
			info.flags = STREAM_PARAM_LOOP_START;
			this->stream->GetParams(&info);
			if (info.loopStart == 0) {
				info.loopStart = start;
				info.flags = STREAM_PARAM_LOOP_START;
				this->stream->SetParams(&info);
			}
			this->stream->Seek(start, FILE_BEGIN);
		} else {
			this->regionSize = this->regionSize / DVD_SECTOR_SIZE * DVD_SECTOR_SIZE;
		}
		memset(&this->bufferDesc, 0, sizeof(this->bufferDesc));
		this->bufferDesc.dwSize = sizeof(DSBUFFERDESC);
		this->bufferDesc.dwFlags = this->description.bufferFlags;
		this->bufferDesc.dwBufferBytes = this->regionSize * 2;
		this->bufferDesc.lpwfxFormat = this->format;
		if ((this->speakerConfig & DSSPEAKER_ENABLE_AC3) != 0 && (this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) == 0) {
			this->descMixBins.dwMixBinCount = 2;
			this->descMixBins.lpMixBinVolumePairs = &g_mixBinVolumePairs[2];
			this->bufferDesc.lpMixBins = &this->descMixBins;
		}
		hr = this->directSound->CreateSoundBuffer(&this->bufferDesc, &this->directSoundBuffer, NULL);
		if (hr >= 0) {
			hr = this->directSoundBuffer->SetCurrentPosition(0);
			if (hr >= 0) {
				return hr;
			}
			if (this->directSoundBuffer != NULL) {
				this->directSoundBuffer->Release();
				this->directSoundBuffer = NULL;
			}
		}
		if (this->stream != NULL) {
			this->stream->Release();
			this->stream = NULL;
		}
	}
	if (hr < 0) {
		for (block = this->blocks.begin(); block != this->blocks.end(); ++block) {
			if (block->stream != NULL) {
				block->stream->Release();
				block->stream = NULL;
			}
		}
	}
	return hr;
}

// Address: 0x00171030
// Status: matching
// Makes the buffer and what watches it.
HRESULT __stdcall CStreamSound::CreateNotifiedBuffer() {
	if (this->directSoundBuffer != NULL) {
		return E_FAIL;
	}
	this->notifier = new CPositionNotifier(NULL);
	this->notifier->SetWatchedObject(this);
	HRESULT hr = this->CreateBuffer();
	if (hr < 0) {
		return hr;
	}
	if ((this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) != 0) {
		this->directSoundBuffer->AddRef();
		this->buffer3D = this->directSoundBuffer;
	}
	return S_OK;
}

// Address: 0x001710E0
// Status: matching
// Applies the members that flags say count, as CSoundBuffer does, or keeps them for the next update (the sign bit). The
// loop goes to the stream. An original defect: both values of the occlusion together give the level alone.
HRESULT __stdcall CStreamSound::ApplyParams(const SoundParameters * params) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (params != NULL && params->size == sizeof(SoundParameters)) {
			if ((params->flags & SOUND_PARAM_DEFERRED) != 0) {
				this->pendingParams = *params;
				this->pendingParams.flags &= ~SOUND_PARAM_DEFERRED;
				hr = S_OK;
			} else {
			hr = S_OK;
			this->pendingParams.flags = 0;
			if ((params->flags & SOUND_PARAM_NOT_IMPLEMENTED) != 0) {
				hr = E_NOTIMPL;
			}
			if ((params->flags & SOUND_PARAM_VOLUME) != 0) {
				hr = this->SetVolumeFraction(params->volume);
			}
			if ((params->flags & SOUND_PARAM_FREQUENCY) != 0) {
				hr = this->SetFrequency(params->frequency);
			}
			DWORD flags = params->flags;
			if ((flags & SOUND_PARAM_BUFFER_3D) != 0 && this->buffer3D != NULL) {
				Buffer3DBlock * block = (Buffer3DBlock *)params->block3D;
				if ((flags & SOUND_PARAM_BUFFER_3D) == SOUND_PARAM_BUFFER_3D) {
					this->block3D = *block;
					hr = this->buffer3D->SetAllParameters((LPCDS3DBUFFER)block, DS3D_DEFERRED);
				} else if (block == NULL || block->size != sizeof(Buffer3DBlock)) {
					hr = E_INVALIDARG;
				} else {
					if ((flags & SOUND_PARAM_POSITION) != 0) {
						this->block3D.position = block->position;
						hr = this->buffer3D->SetPosition(block->position.x, block->position.y, block->position.z,
								DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_VELOCITY) != 0) {
						this->block3D.velocity = block->velocity;
						hr = this->buffer3D->SetVelocity(block->velocity.x, block->velocity.y, block->velocity.z,
								DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_CONE_ANGLES) != 0) {
						this->block3D.insideConeAngle = block->insideConeAngle;
						this->block3D.outsideConeAngle = block->outsideConeAngle;
						hr = this->buffer3D->SetConeAngles(block->insideConeAngle, block->outsideConeAngle, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_CONE_ORIENTATION) != 0) {
						this->block3D.coneOrientation = block->coneOrientation;
						hr = this->buffer3D->SetConeOrientation(block->coneOrientation.x, block->coneOrientation.y,
								block->coneOrientation.z, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_CONE_OUTSIDE_VOLUME) != 0) {
						this->block3D.coneOutsideVolume = block->coneOutsideVolume;
						hr = this->buffer3D->SetConeOutsideVolume(block->coneOutsideVolume, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_MIN_DISTANCE) != 0) {
						this->block3D.minDistance = block->minDistance;
						hr = this->buffer3D->SetMinDistance(block->minDistance, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_MAX_DISTANCE) != 0) {
						this->block3D.maxDistance = block->maxDistance;
						hr = this->buffer3D->SetMaxDistance(block->maxDistance, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_MODE) != 0) {
						this->block3D.mode = block->mode;
						hr = this->buffer3D->SetMode(block->mode, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_DISTANCE_FACTOR) != 0) {
						this->block3D.distanceFactor = block->distanceFactor;
						hr = this->buffer3D->SetDistanceFactor(block->distanceFactor, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_ROLLOFF_FACTOR) != 0) {
						this->block3D.rolloffFactor = block->rolloffFactor;
						hr = this->buffer3D->SetRolloffFactor(block->rolloffFactor, DS3D_DEFERRED);
					}
					if ((params->flags & SOUND_PARAM_DOPPLER_FACTOR) != 0) {
						this->block3D.dopplerFactor = block->dopplerFactor;
						hr = this->buffer3D->SetDopplerFactor(block->dopplerFactor, DS3D_DEFERRED);
					}
				}
			}
			if ((params->flags & SOUND_PARAM_FADE_STEP) != 0) {
				this->fadeStep = params->fadeStep;
			}
			if ((params->flags & SOUND_PARAM_LOOP_COUNT) != 0) {
				ExtStreamParams request;
				memset(&request, 0, sizeof(request));
				request.loopCount = params->loopCount;
				request.size = sizeof(request);
				request.flags = STREAM_PARAM_LOOP_COUNT;
				hr = this->stream->SetParams(&request);
			}
			if ((params->flags & SOUND_PARAM_LOOP_START) != 0) {
				ExtStreamParams request;
				memset(&request, 0, sizeof(request));
				request.size = sizeof(request);
				request.flags = STREAM_PARAM_LOOP_START;
				if ((params->flags & SOUND_PARAM_IN_BYTES) != 0) {
					request.loopStart = params->loopStart;
				} else {
					request.loopStart = this->format->nAvgBytesPerSec * params->loopStart / 1000;
				}
				hr = this->stream->SetParams(&request);
			}
			if ((params->flags & SOUND_PARAM_LOOP_END) != 0) {
				ExtStreamParams request;
				memset(&request, 0, sizeof(request));
				request.size = sizeof(request);
				request.flags = STREAM_PARAM_LOOP_END;
				if ((params->flags & SOUND_PARAM_IN_BYTES) != 0) {
					request.loopEnd = params->loopEnd;
				} else {
					request.loopEnd = this->format->nAvgBytesPerSec * params->loopEnd / 1000;
				}
				hr = this->stream->SetParams(&request);
			}
			if ((params->flags & SOUND_PARAM_I3DL2) != 0 && params->blockKind == SOUND_BLOCK_I3DL2 &&
					params->blockMask != 0 && params->block != NULL && (this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) != 0) {
				this->pendingParams.blockMask |= params->blockMask;
				DWORD mask = params->blockMask;
				if ((mask & I3DL2_LISTENER) == 0) {
					DSI3DL2BUFFER * src = (DSI3DL2BUFFER *)params->block;
					if ((mask & I3DL2_BUFFER_ALL) == I3DL2_BUFFER_ALL) {
						memcpy(&this->i3dl2Source, src, sizeof(this->i3dl2Source));
					} else {
						if ((mask & I3DL2_BUFFER_DIRECT) != 0) {
							this->i3dl2Source.lDirect = src->lDirect;
						}
						if ((params->blockMask & I3DL2_BUFFER_DIRECT_HF) != 0) {
							this->i3dl2Source.lDirectHF = src->lDirectHF;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM) != 0) {
							this->i3dl2Source.lRoom = src->lRoom;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM_HF) != 0) {
							this->i3dl2Source.lRoomHF = src->lRoomHF;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM_ROLLOFF) != 0) {
							this->i3dl2Source.flRoomRolloffFactor = src->flRoomRolloffFactor;
						}
						mask = params->blockMask;
						if ((mask & (I3DL2_BUFFER_OBSTRUCTION_HF | I3DL2_BUFFER_OBSTRUCTION_LF_RATIO)) != 0) {
							this->i3dl2Source.Obstruction = src->Obstruction;
						} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_HF) != 0) {
							this->i3dl2Source.Obstruction.lHFLevel = src->Obstruction.lHFLevel;
						} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_LF_RATIO) != 0) {
							this->i3dl2Source.Obstruction.flLFRatio = src->Obstruction.flLFRatio;
						}
						mask = params->blockMask;
						if ((mask & (I3DL2_BUFFER_OCCLUSION_HF | I3DL2_BUFFER_OCCLUSION_LF_RATIO)) != 0) {
							this->i3dl2Source.Occlusion.lHFLevel = src->Occlusion.lHFLevel;
						} else if ((mask & I3DL2_BUFFER_OCCLUSION_HF) != 0) {
							this->i3dl2Source.Occlusion.lHFLevel = src->Occlusion.lHFLevel;
						} else if ((mask & I3DL2_BUFFER_OCCLUSION_LF_RATIO) != 0) {
							this->i3dl2Source.Occlusion.flLFRatio = src->Occlusion.flLFRatio;
						}
					}
					this->directSoundBuffer->SetI3DL2Source(&this->i3dl2Source, DS3D_DEFERRED);
				}
			}
			if ((params->flags & SOUND_PARAM_EFFECTS) != 0) {
				const EffectBlock * effects = params->effects;
				if (effects != NULL && effects->size == sizeof(EffectBlock)) {
					if (this->directSoundBuffer != NULL && effects->mixBins.dwMixBinCount != 0) {
						DSMIXBINS * bins = &this->effects.mixBins;
						bins->dwMixBinCount = effects->mixBins.dwMixBinCount;
						for (UINT n = 0; n < effects->mixBins.dwMixBinCount; n++) {
							((DSMIXBINVOLUMEPAIR *)this->effects.mixBins.lpMixBinVolumePairs)[n] =
									effects->mixBins.lpMixBinVolumePairs[n];
						}
						this->directSoundBuffer->SetMixBins(bins);
					}
					if ((effects->flags & SOUND_EFFECT_CHORUS_MONO) != 0) {
						memcpy(this->effects.chorusMonoParams, effects->chorusMonoParams,
								sizeof(this->effects.chorusMonoParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_CHORUS_MONO_STATE),
								this->effects.chorusMonoParams, sizeof(this->effects.chorusMonoParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_CHORUS_STEREO) != 0) {
						memcpy(this->effects.chorusStereoParams, effects->chorusStereoParams,
								sizeof(this->effects.chorusStereoParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_CHORUS_STEREO_STATE),
								this->effects.chorusStereoParams, sizeof(this->effects.chorusStereoParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_DISTORTION) != 0) {
						memcpy(this->effects.distortionParams, effects->distortionParams,
								sizeof(this->effects.distortionParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_DISTORTION_STATE),
								this->effects.distortionParams, sizeof(this->effects.distortionParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_ECHO_MONO) != 0) {
						this->effects.echoMonoParams = effects->echoMonoParams;
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_ECHO_MONO_STATE),
								&this->effects.echoMonoParams, sizeof(this->effects.echoMonoParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_ECHO_STEREO) != 0) {
						this->effects.echoStereoParams = effects->echoStereoParams;
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_ECHO_STEREO_STATE),
								&this->effects.echoStereoParams, sizeof(this->effects.echoStereoParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_FLANGE_MONO) != 0) {
						memcpy(this->effects.flangeMonoParams, effects->flangeMonoParams,
								sizeof(this->effects.flangeMonoParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_FLANGE_MONO_STATE),
								this->effects.flangeMonoParams, sizeof(this->effects.flangeMonoParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_FLANGE_STEREO) != 0) {
						memcpy(this->effects.flangeStereoParams, effects->flangeStereoParams,
								sizeof(this->effects.flangeStereoParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_FLANGE_STEREO_STATE),
								this->effects.flangeStereoParams, sizeof(this->effects.flangeStereoParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_MINI_REVERB) != 0) {
						memcpy(this->effects.miniReverbParams, effects->miniReverbParams,
								sizeof(this->effects.miniReverbParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_MINIREVERB_STATE),
								this->effects.miniReverbParams, sizeof(this->effects.miniReverbParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_I3DL2_REVERB) != 0) {
						memcpy(this->effects.i3dl2ReverbParams, effects->i3dl2ReverbParams,
								sizeof(this->effects.i3dl2ReverbParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_I3DL2REVERB_STATE),
								this->effects.i3dl2ReverbParams, sizeof(this->effects.i3dl2ReverbParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_IIR) != 0) {
						this->effects.iirParams = effects->iirParams;
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_IIR_STATE),
								&this->effects.iirParams, sizeof(this->effects.iirParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_IIR2) != 0) {
						memcpy(this->effects.iir2Params, effects->iir2Params, sizeof(this->effects.iir2Params));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_IIR2_STATE),
								this->effects.iir2Params, sizeof(this->effects.iir2Params), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_OSCILLATOR) != 0) {
						memcpy(this->effects.oscillatorParams, effects->oscillatorParams,
								sizeof(this->effects.oscillatorParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_OSCILLATOR_STATE),
								this->effects.oscillatorParams, sizeof(this->effects.oscillatorParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_RMS) != 0) {
						memcpy(this->effects.rmsParams, effects->rmsParams, sizeof(this->effects.rmsParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_RMS_STATE) + sizeof(DWORD),
								this->effects.rmsParams, sizeof(this->effects.rmsParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_SPLITTER) != 0) {
						memcpy(this->effects.splitterParams, effects->splitterParams, sizeof(this->effects.splitterParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_SPLITTER_STATE),
								this->effects.splitterParams, sizeof(this->effects.splitterParams), DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_RATE_CONVERTER) != 0) {
						memcpy(this->effects.rateConverterParams, effects->rateConverterParams,
								sizeof(this->effects.rateConverterParams));
						this->directSound->SetEffectData(effects->effectIndex, sizeof(DSFX_SAMPLE_RATE_CONVERTER_STATE),
								this->effects.rateConverterParams, sizeof(this->effects.rateConverterParams),
								DSFX_IMMEDIATE);
					}
					if ((effects->flags & SOUND_EFFECT_LFO) != 0) {
						memcpy(this->effects.lfoDesc, effects->lfoDesc, sizeof(this->effects.lfoDesc));
						this->directSoundBuffer->SetLFO((LPCDSLFODESC)this->effects.lfoDesc);
					}
					if ((effects->flags & SOUND_EFFECT_ENVELOPE) != 0) {
						memcpy(this->effects.envelopeDesc, effects->envelopeDesc, sizeof(this->effects.envelopeDesc));
						this->directSoundBuffer->SetEG((LPCDSENVELOPEDESC)this->effects.envelopeDesc);
					}
					if ((effects->flags & SOUND_EFFECT_FILTER) != 0) {
						memcpy(this->effects.filterDesc, effects->filterDesc, sizeof(this->effects.filterDesc));
						this->directSoundBuffer->SetFilter((LPCDSFILTERDESC)this->effects.filterDesc);
					}
				}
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

// Address: 0x00171A20
// Status: matching
// Starts to read the next part of the stream into a region.
HRESULT __stdcall CStreamSound::FillRegion(DWORD index) {
	HRESULT hr;
	if ((this->state & STREAM_STATE_FILLING) != 0) {
		hr = E_FAIL;
	} else {
		unsigned __int64 position;
		hr = this->stream->GetPosition(&position);
		if (hr >= 0) {
			DWORD offset = this->regionSize * index;
			this->region = index;
			this->regions[index].start = position;
			this->regions[index].end = position + this->regionSize;
			this->regions[index].filled = 0;
			this->regions[index].stream = this->stream;
			hr = this->directSoundBuffer->Lock(offset, this->regionSize, (void * *)&this->lockedData, &this->lockedSize,
					NULL, NULL, 0);
			if (hr >= 0) {
				DWORD flags = XMO_DIRECT | XMO_STREAM;
				DWORD locked = this->lockedSize;
				this->bytesToRead = locked;
				this->bytesRead = 0;
				if ((this->state & STREAM_STATE_ENDED) != 0) {
					flags = XMO_DIRECT;
				}
				hr = this->stream->Read(this->lockedData, locked, &this->bytesRead, flags);
				this->state |= STREAM_STATE_FILLING;
				if (hr >= 0) {
					this->FinishRegion();
				}
			}
		}
	}
	return hr;
}

// Address: 0x00170890
// Status: matching
HRESULT __stdcall CStreamSound::SetVolumeFraction(int fraction) {
	if (this->directSoundBuffer != NULL) {
		return this->directSoundBuffer->SetVolume(this->volume = this->minVolume +
				(this->maxVolume - this->minVolume) * fraction / SOUND_VOLUME_FULL);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x001708F0
// Status: matching
HRESULT __stdcall CStreamSound::SetFrequency(DWORD frequency) {
	HRESULT hr;
	LPDIRECTSOUNDBUFFER buffer = this->directSoundBuffer;
	if (buffer != NULL) {
		this->frequency = frequency;
		hr = buffer->SetFrequency(frequency);
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00170920
// Status: matching
// The volume keeps its place within the range.
HRESULT __stdcall CStreamSound::SetVolumeRange(int minVolume, int maxVolume) {
	if (this->directSoundBuffer != NULL) {
		int fraction;
		HRESULT hr = GetVolumeFraction(&fraction);
		if (hr < 0) {
			return hr;
		}
		this->minVolume = minVolume;
		this->maxVolume = maxVolume;
		return SetVolumeFraction(fraction);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00170970
// Status: matching
// The start of the region that plays and the place in it, in milliseconds, or in bytes with SOUND_IN_BYTES. An
// original defect: without a buffer the result is never set.
HRESULT __stdcall CStreamSound::GetPlayPosition(LONGLONG * position, DWORD flags) {
	HRESULT hr;
	if (this->stream != NULL) {
		if (position != NULL) {
			UINT index = 0;
			DWORD offset = 0;
			if (this->directSoundBuffer != NULL) {
				hr = this->directSoundBuffer->GetCurrentPosition(&offset, NULL);
				if (hr >= 0) {
					index = offset / this->regionSize;
					offset = offset % this->regionSize;
				}
			}
			if ((flags & SOUND_IN_BYTES) != 0) {
				*position = this->regions[index].start + offset;
			} else {
				*position = (LONGLONG)((this->regions[index].start +
						offset) * 1000) / (LONGLONG)this->format->nAvgBytesPerSec;
			}
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x00170A50
// Status: matching
// Waits for the read into the region, and when it came short of it (the stream has ended) goes on with the next block of
// the queue or, when there is none, with silence. A read that isn't done yet is left for the next update.
HRESULT __stdcall CStreamSound::FinishRegion() {
	if (this->directSoundBuffer != NULL) {
		if ((this->state & STREAM_STATE_FILLING) != 0) {
			HRESULT hr = this->stream->Poll(0);
			if (hr >= 0) {
				if (this->bytesRead < this->bytesToRead) {
					DWORD flags = XMO_DIRECT | XMO_STREAM;
					if (this->StartQueueEntry(0) == 1) {
						if ((this->state & STREAM_STATE_REPEATS) != 0) {
							flags = XMO_DIRECT | XMO_LOOP | XMO_STREAM;
						} else {
							DWORD status;
							this->directSoundBuffer->GetStatus(&status);
							if ((this->state & STREAM_STATE_PLAYING) != 0 && (status & DSBSTATUS_PLAYING) == 0) {
								this->state |= STREAM_STATE_ENDED;
							}
							flags = XMO_DIRECT;
						}
						flags |= XMO_FILL;
					}
					this->bytesToRead -= this->bytesRead;
					DWORD done = this->lockedSize - this->bytesToRead;
					BYTE * dest = this->lockedData + this->lockedSize - this->bytesToRead;
					if (done % this->format->nBlockAlign != 0) {
						ExtStreamParams info;
						memset(&info, 0, sizeof(info));
						info.size = sizeof(info);
						info.flags = STREAM_PARAM_SILENCE;
						this->stream->GetParams(&info);
						while (done < this->lockedSize && done % this->format->nBlockAlign != 0) {
							*dest = info.silence;
							dest++;
							done++;
							this->bytesToRead--;
						}
					}
					if (this->bytesToRead != 0) {
						hr = this->stream->Read(dest, this->bytesToRead, &this->bytesRead, flags);
						if (hr == E_PENDING) {
							// Quality: stand-in (the read's result is returned through a conditional, which folds to S_OK; a plain return S_OK loads the rest into another register)
							return hr == E_PENDING ? S_OK : hr;
						}
					}
				}
				hr = this->directSoundBuffer->Unlock(this->lockedData, this->lockedSize, NULL, 0);
				if (hr >= 0) {
					this->lockedData = 0;
					this->lockedSize = 0;
					this->regions[this->region].filled = 1;
					this->state &= ~STREAM_STATE_FILLING;
				}
			}
			return hr;
		} else {
			return S_OK;
		}
	} else {
		return CO_E_NOTINITIALIZED;
	}
}

// Address: 0x00170C50
// Status: matching
// flags are SOUND_STOP_*. When the region can't be finished the next update stops the sound.
HRESULT __stdcall CStreamSound::StopPlayback(DWORD flags) {
	if (this->directSoundBuffer != NULL) {
		this->lastTickCount = GetTickCount();
		if ((flags & SOUND_STOP_FADE) != 0) {
			this->stopFlags = flags;
			this->startFlags &= ~SOUND_START_FADE_IN;
			return this->GetVolumeFraction(&this->fadeLevel);
		}
		HRESULT hr = this->FinishRegion();
		this->stopFlags = 0;
		if (hr >= 0) {
			this->state &= ~(STREAM_STATE_PLAYING | STREAM_STATE_REPEATS | STREAM_STATE_STOP);
			this->startFlags = 0;
			this->pausedState = 0;
			this->lastCursor = 0;
			this->directSoundBuffer->Stop();
			return this->directSoundBuffer->SetCurrentPosition(0);
		}
		this->state = (this->state & ~(STREAM_STATE_PLAYING | STREAM_STATE_REPEATS)) | STREAM_STATE_STOP |
				STREAM_STATE_UNFINISHED;
		return hr;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00170D10
// Status: matching
// The next block of the queue; the member is one less.
HRESULT __stdcall CStreamSound::SetNextBlock(UINT index) {
	if (index < this->blocks.size()) {
		this->queuePosition = index - 1;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x00171B50
// Status: matching
// Every update: does what was left to do, fades, finishes the region that is being filled, starts the buffer when it
// doesn't play yet and fills the region that has been played.
HRESULT __stdcall CStreamSound::UpdatePlayback() {
	HRESULT hr = this->ApplyPendingSettings();
	if (hr >= 0 && this->directSoundBuffer != NULL && this->state != 0) {
		DWORD status;
		DWORD cursor;
		this->directSoundBuffer->GetStatus(&status);
		this->directSoundBuffer->GetCurrentPosition(&cursor, NULL);
		if ((status & DSBSTATUS_PLAYING) != 0) {
			DWORD fade = this->stopFlags;
			if ((fade & SOUND_STOP_FADE) != 0) {
				int level = this->fadeLevel - this->fadeStep;
				if (level > 0) {
					this->fadeLevel = level;
					this->SetVolumeFraction(level);
				} else {
					this->StopPlayback(fade & ~SOUND_STOP_FADE);
				}
			} else {
				fade = this->queueFlags;
				if ((fade & SOUND_QUEUE_FADE) != 0) {
					int level = this->fadeLevel - this->fadeStep;
					if (level > 0) {
						this->fadeLevel = level;
						this->SetVolumeFraction(level);
					} else {
						this->StartQueueEntry(fade & ~SOUND_QUEUE_FADE);
						this->startFlags |= SOUND_START_FADE_IN;
					}
				} else if ((this->startFlags & SOUND_START_FADE_IN) != 0) {
					if (this->regions[(cursor / this->regionSize) & 1].stream == this->stream) {
						if (this->fadeLevel + this->fadeStep >= SOUND_VOLUME_FULL) {
							this->fadeLevel = SOUND_VOLUME_FULL;
							this->startFlags &= ~SOUND_START_FADE_IN;
						} else {
							this->fadeLevel += this->fadeStep;
						}
						this->SetVolumeFraction(this->fadeLevel);
					}
				}
			}
		}
		hr = this->stream->Finish();
		if (hr == 0) {
			hr = this->FinishRegion();
			if (hr >= 0) {
				if ((this->state & STREAM_STATE_UNFINISHED) != 0) {
					this->state &= ~STREAM_STATE_UNFINISHED;
				}
				if ((this->state & STREAM_STATE_STOP) != 0) {
					this->state &= ~STREAM_STATE_STOP;
					this->StopPlayback(0);
				} else if ((this->state & STREAM_STATE_PLAYING) != 0 && (this->state & STREAM_STATE_FILLING) == 0 &&
						(status & DSBSTATUS_PLAYING) == 0) {
					hr = this->directSoundBuffer->Play(0, 0, DSBPLAY_LOOPING);
					if (hr >= 0) {
						hr = this->FillRegion(((cursor / this->regionSize) - 1) & 1);
					}
				}
			} else {
				this->state |= STREAM_STATE_UNFINISHED;
			}
		}
		if (this->notifier != NULL) {
			this->notifier->CheckPoints();
		}
		if (hr >= 0 && (this->state & STREAM_STATE_FILLING) == 0 && (status & DSBSTATUS_PLAYING) != 0) {
			DWORD now = cursor / this->regionSize;
			DWORD wait;
			if (this->lastCursor / this->regionSize != now) {
				wait = 0;
			} else {
				wait = WAIT_TIMEOUT;
			}
			this->lastCursor = cursor;
			if (wait == 0 && (this->state & STREAM_STATE_PLAYING) != 0) {
				if ((this->state & STREAM_STATE_ENDED) != 0) {
					this->StopPlayback(wait);
				} else {
					DWORD flags;
					this->stream->GetStatus(&flags);
					if ((flags & STREAM_STATUS_END) != 0) {
						this->state |= STREAM_STATE_ENDED;
					}
					this->regions[cursor / this->regionSize].filled = 0;
					hr = this->FillRegion(((cursor / this->regionSize) - 1) & 1);
				}
			}
		}
	}
	return hr;
}

// Address: 0x00171E00
// Status: matching
// Starts the sound; flags are SOUND_START_*.
HRESULT __stdcall CStreamSound::StartPlaying(DWORD flags) {
	if (this->directSoundBuffer != NULL) {
		if ((this->state & STREAM_STATE_PLAYING) != 0 && (this->state & STREAM_STATE_STOP) == 0) {
			return S_OK;
		}
		if ((flags & SOUND_START_DEFAULT) != 0) {
			flags = (this->description.defaultStartFlags | flags) & ~SOUND_START_DEFAULT;
		}
		this->lastTickCount = GetTickCount();
		this->StopPlayback(0);
		if ((flags & SOUND_START_FADE_IN) != 0) {
			this->startFlags |= SOUND_START_FADE_IN;
			this->GetVolumeFraction(&this->fadeLevel);
		}
		if ((flags & (SOUND_START_REPEAT | SOUND_START_HARDWARE_LOOP)) != 0) {
			this->state |= STREAM_STATE_PLAYING | STREAM_STATE_REPEATS;
		} else {
			this->state = (this->state & ~STREAM_STATE_REPEATS) | STREAM_STATE_PLAYING;
		}
		if ((flags & SOUND_START_FROM_START) != 0) {
			this->SetPlayPosition(0, FILE_BEGIN);
		}
		memset(this->regions, 0, sizeof(this->regions));
		this->FillRegion(0);
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00171EC0
// Status: matching
// Goes on with the stream of the next block of the queue: at once, or after a fade. flags are SOUND_QUEUE_*. The sound
// stops when nothing is left; S_FALSE while a region is being filled.
HRESULT __stdcall CStreamSound::StartQueueEntry(DWORD flags) {
	if (this->directSoundBuffer != NULL) {
		if ((flags & SOUND_QUEUE_ANEW) != 0) {
			this->queuePosition = -1;
		}
		if ((flags & (SOUND_QUEUE_KEEP | SOUND_QUEUE_DEFERRED)) != 0) {
			this->queueFlags = flags;
			return S_OK;
		}
		QueueEntry first = { 0, 0 };
		int remembered = -1;
		QueueEntry * entry;
		HRESULT hr;
		if (this->queuePosition == -1) {
			entry = &first;
		} else {
			entry = NULL;
			int index = 0;
			for (QueueList::iterator it = this->queue.begin(); it != this->queue.end(); ++it, index++) {
				if ((it->flags & SOUND_QUEUE_RESTART) != 0) {
					remembered = index;
				}
				if (index == this->queuePosition) {
					entry = &*it;
					break;
				}
			}
			if (entry == NULL) {
				if ((this->state & STREAM_STATE_FILLING) != 0) {
					return 1;
				}
				hr = this->StopPlayback(0);
				this->queueFlags = 0;
				return hr;
			}
		}
		if ((this->state & STREAM_STATE_PLAYING) == 0 || (flags & SOUND_QUEUE_FADE) == 0) {
			this->queueFlags = 0;
			SoundBlock * block = &this->blocks[entry->index];
			this->stream->GetFormat(NULL, &flags, NULL);
			this->stream->Seek(flags, FILE_BEGIN);
			if (this->stream != NULL) {
				this->stream->Release();
				this->stream = NULL;
			}
			this->stream = block->stream;
			this->stream->AddRef();
			hr = S_OK;
		} else {
			this->queueFlags = flags;
			hr = this->GetVolumeFraction(&this->fadeLevel);
		}
		if ((entry->flags & SOUND_QUEUE_LAST) != 0) {
			this->queuePosition = remembered;
		} else {
			this->queuePosition++;
		}
		return hr;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x00172070
// Status: matching
// Lets go of everything the sound was given but its description. The volume range and the fade are not those of a new one.
HRESULT __stdcall CStreamSound::Reset() {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		this->FinishRegion();
		if (this->directSoundBuffer != NULL) {
			this->directSoundBuffer->Stop();
		}
		if (this->stream != NULL) {
			this->stream->Release();
			this->stream = NULL;
		}
		if (this->notifier != NULL) {
			this->notifier->Release();
			this->notifier = NULL;
		}
		if (this->directSoundBuffer != NULL) {
			this->directSoundBuffer->Release();
			this->directSoundBuffer = NULL;
		}
		if (this->buffer3D != NULL) {
			this->buffer3D->Release();
			this->buffer3D = NULL;
		}
		memset(&this->bufferDesc, 0, sizeof(this->bufferDesc));
		memset(&this->pendingParams, 0, sizeof(this->pendingParams));
		this->startFlags = 0;
		this->stopFlags = 0;
		this->queueFlags = 0;
		this->unused_0x118 = 0;
		this->unused_0x11C = 0;
		this->regionSize = 0;
		this->lockedData = 0;
		this->lockedSize = 0;
		this->unused_0x130 = 0;
		this->fadeLevel = 0;
		this->minVolume = -2000;
		this->maxVolume = DSBVOLUME_MAX;
		this->fadeStep = 1000;
		this->unused_0x114 = 0;
		this->lastCursor = 0;
		this->unused_0x374 = 0;
		for (SoundBlockVector::iterator block = this->blocks.begin(); block != this->blocks.end(); ++block) {
			if (block->stream != NULL) {
				block->stream->Release();
				block->stream = NULL;
			}
		}
		this->queue.clear();
		this->queuePosition = 0;
		hr = S_OK;
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x001721D0
// Status: matching
CStreamSound::~CStreamSound() {
	this->Reset();
	if (this->directSound != NULL) {
		this->directSound->Release();
		this->directSound = NULL;
	}
	this->blocks.clear();
	if (this->owner != NULL) {
		this->owner->Release();
		this->owner = NULL;
	}
	_InterlockedDecrement(&g_libraryObjectCount);
}

// Address: 0x001722D0
// Status: matching

// Address: 0x001722F0
// Status: matching
CStreamSound::CStreamSound(IUnknown * owner)
 : owner(owner), refCnt(1), directSound(NULL), directSoundBuffer(NULL), buffer3D(NULL),
   volume(DSBVOLUME_MIN), frequency(0), pausedState(0), format(NULL), startFlags(0), stopFlags(0),
   queueFlags(0), fadeLevel(0), minVolume(DSBVOLUME_MIN), maxVolume(DSBVOLUME_MAX), fadeStep(SOUND_VOLUME_FULL / 120),
   unused_0x114(0), unused_0x118(0), unused_0x11C(0), regionSize(0), lockedData(0), lockedSize(0),
   stream(NULL), unused_0x130(0), lastCursor(0), unused_0x374(0), unused_0x37C(0), state(0),
   queuePosition(0), bytesToRead(0), bytesRead(0), notifier(NULL), speakerConfig(0) {
	if (this->owner != NULL) {
		this->owner->AddRef();
	}
	memset(&this->pendingParams, 0, sizeof(this->pendingParams));
	memset(&this->bufferDesc, 0, sizeof(this->bufferDesc));
	memset(&this->block3D, 0, sizeof(this->block3D));
	this->block3D.size = sizeof(Buffer3DBlock);
	this->block3D.position.x = 0;
	this->block3D.position.y = 0;
	this->block3D.position.z = 0;
	this->block3D.velocity.x = 0;
	this->block3D.velocity.y = 0;
	this->block3D.velocity.z = 0;
	this->block3D.insideConeAngle = DS3D_DEFAULTCONEANGLE;
	this->block3D.outsideConeAngle = DS3D_DEFAULTCONEANGLE;
	this->block3D.coneOrientation.x = 0;
	this->block3D.coneOrientation.y = 0;
	this->block3D.coneOrientation.z = 1.0f;
	this->block3D.maxDistance = DS3D_DEFAULTMAXDISTANCE;
	this->block3D.coneOutsideVolume = 0;
	this->block3D.minDistance = DS3D_DEFAULTMINDISTANCE;
	this->block3D.mode = 0;
	memset(&this->i3dl2Source, 0, sizeof(this->i3dl2Source));
	this->i3dl2Source.lDirect = 0;
	this->i3dl2Source.lDirectHF = 0;
	this->i3dl2Source.lRoom = 0;
	this->i3dl2Source.lRoomHF = 0;
	this->i3dl2Source.flRoomRolloffFactor = 0;
	this->i3dl2Source.Obstruction.lHFLevel = 0;
	this->i3dl2Source.Obstruction.flLFRatio = 0;
	this->i3dl2Source.Occlusion.lHFLevel = 0;
	this->i3dl2Source.Occlusion.flLFRatio = 0.25f;
	memset(&this->effects, 0, sizeof(EffectBlock));
	this->effects.mixBins.dwMixBinCount = 0;
	this->effects.mixBins.lpMixBinVolumePairs = this->mixBinVolumePairs;
	memset(this->regions, 0, sizeof(this->regions));
	_InterlockedIncrement(&g_libraryObjectCount);
}

// Address: 0x00172540
// Status: matching
// Puts a block at the end of the queue; flags are SOUND_QUEUE_* and say what offset counts from.
HRESULT __stdcall CStreamSound::AddQueueEntry(int offset, DWORD flags) {
	DWORD origin = flags & SOUND_QUEUE_ORIGIN;
	if ((flags & SOUND_QUEUE_EMPTY) != 0) {
		this->queue.clear();
		this->queuePosition = 0;
	}
	int position;
	if (origin == FILE_BEGIN) {
		position = offset;
	} else if (origin == FILE_CURRENT) {
		position = this->queuePosition + offset;
	} else {
		position = this->blocks.size() + offset;
	}
	if (position >= 0 && position < (int)this->blocks.size()) {
		QueueEntry entry;
		entry.index = position;
		entry.flags = flags;
		this->queue.push_back(entry);
	}
	return S_OK;
}
