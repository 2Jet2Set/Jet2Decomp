// Pch: stdafx.h
/* JSRF Decompilation: MUSASHI/CSoundBuffer.cpp
The sound in one buffer, CSoundBuffer (CSoundBuffer.hpp).

The vector's size() stands ahead of the first member that waits; the templates of stdafx.h give that, no order of the
file does.
*/

#include "stdafx.h"
#include "CSoundBuffer.hpp"
#include "CStreamSound.hpp"

// Address: 0x0016F020
// Status: matching
CSoundBuffer::CSoundBuffer(IUnknown * owner)
 : owner(owner), refCount(1), directSound(NULL), directSoundBuffer(NULL), listener(NULL), buffer3D(NULL),
   volume(0), frequency(0), pausedState(0), format(NULL), startFlags(0), stopFlags(0), queueFlags(0),
   fadeLevel(0), minVolume(DSBVOLUME_MIN), maxVolume(DSBVOLUME_MAX), fadeStep(SOUND_VOLUME_FULL / 60), loopCount(INFINITE),
         loopStart(0),
   loopEnd(0), loopsPlayed(0), startPosition(0), endPosition(0), unused_0x280(0), stateFlags(0), lastPosition(0),
   queuePosition(0), notifier(NULL), bufferData(NULL), bufferBytes(0), speakerConfig(0) {
	if (this->owner != NULL) {
		this->owner->AddRef();
	}
	memset(&this->creation, 0, sizeof(this->creation));
	memset(&this->bufferDesc, 0, sizeof(this->bufferDesc));
	memset(&this->deferred, 0, sizeof(this->deferred));
	memset(&this->listenerBlock, 0, sizeof(this->listenerBlock));
	this->listenerBlock.size = sizeof(Listener3DBlock);
	this->listenerBlock.orientFront.z = 1.0f;
	this->listenerBlock.orientTop.y = 1.0f;
	this->listenerBlock.distanceFactor = DS3D_DEFAULTDISTANCEFACTOR;
	this->listenerBlock.rolloffFactor = DS3D_DEFAULTROLLOFFFACTOR;
	this->listenerBlock.dopplerFactor = DS3D_DEFAULTDOPPLERFACTOR;
	this->listenerBlock.position.x = 0;
	this->listenerBlock.position.y = 0;
	this->listenerBlock.position.z = 0;
	this->listenerBlock.velocity.x = 0;
	this->listenerBlock.velocity.y = 0;
	this->listenerBlock.velocity.z = 0;
	this->listenerBlock.orientFront.x = 0;
	this->listenerBlock.orientFront.y = 0;
	this->listenerBlock.orientTop.x = 0;
	this->listenerBlock.orientTop.z = 0;
	memset(&this->buffer3DBlock, 0, sizeof(this->buffer3DBlock));
	this->buffer3DBlock.size = sizeof(Buffer3DBlock);
	this->buffer3DBlock.position.x = 0;
	this->buffer3DBlock.position.y = 0;
	this->buffer3DBlock.position.z = 0;
	this->buffer3DBlock.velocity.x = 0;
	this->buffer3DBlock.velocity.y = 0;
	this->buffer3DBlock.velocity.z = 0;
	this->buffer3DBlock.insideConeAngle = DS3D_DEFAULTCONEANGLE;
	this->buffer3DBlock.outsideConeAngle = DS3D_DEFAULTCONEANGLE;
	this->buffer3DBlock.coneOrientation.x = 0;
	this->buffer3DBlock.coneOrientation.y = 0;
	this->buffer3DBlock.coneOrientation.z = 1.0f;
	this->buffer3DBlock.maxDistance = DS3D_DEFAULTMAXDISTANCE;
	this->buffer3DBlock.coneOutsideVolume = 0;
	this->buffer3DBlock.minDistance = DS3D_DEFAULTMINDISTANCE;
	this->buffer3DBlock.mode = 0;
	this->buffer3DBlock.distanceFactor = DS3D_DEFAULTDISTANCEFACTOR;
	this->buffer3DBlock.rolloffFactor = DS3D_DEFAULTROLLOFFFACTOR;
	this->buffer3DBlock.dopplerFactor = DS3D_DEFAULTDOPPLERFACTOR;
	DSI3DL2LISTENER listener = { DSI3DL2_ENVIRONMENT_PRESET_GENERIC };
	this->i3dl2Listener = listener;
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
	DSMIXBINS * bins = &this->effects.mixBins;
	bins->dwMixBinCount = 0;
	bins->lpMixBinVolumePairs = this->mixBinVolumePairs;
	memset(this->mixBinVolumePairs, 0, sizeof(this->mixBinVolumePairs));
	_InterlockedIncrement(&g_libraryObjectCount);
}

// Address: 0x0016E7E0
// Status: matching
CSoundBuffer::~CSoundBuffer() {
	this->CSoundBuffer::Reset();
	if ((this->creation.flags & SOUND_DESC_BUFFER) != 0 && this->creation.buffer != NULL) {
		this->creation.buffer->Release();
		this->creation.buffer = NULL;
	}
	if ((this->creation.flags & SOUND_DESC_OBJECT) != 0 && this->creation.object != NULL) {
		this->creation.object->Release();
		this->creation.object = NULL;
	}
	if (this->directSound != NULL) {
		this->directSound->Release();
		this->directSound = NULL;
	}
	if (this->format != NULL) {
		HeapFree(GetProcessHeap(), 0, this->format);
		this->format = NULL;
	}
	this->blocks.clear();
	if (this->owner != NULL) {
		this->owner->Release();
		this->owner = NULL;
	}
	_InterlockedDecrement(&g_libraryObjectCount);
}

// Address: 0x0016B720
// Status: matching
// Does what the last update left to do.
HRESULT __stdcall CSoundBuffer::ApplyPendingSettings() {
	HRESULT hr;
	if (this->directSound != NULL) {
		hr = S_OK;
		if (this->deferred.flags != 0) {
			this->ApplyParams(&this->deferred);
		}
		if ((this->startFlags & SOUND_START_DEFERRED) != 0) {
			hr = this->StartPlaying(this->startFlags & ~SOUND_START_DEFERRED);
		}
		if ((this->stopFlags & SOUND_STOP_DEFERRED) != 0) {
			hr = this->StopPlayback(this->stopFlags & ~SOUND_STOP_DEFERRED);
		}
		if ((this->stateFlags & SOUND_STATE_PLAYING) != 0 && (this->queueFlags & SOUND_QUEUE_DEFERRED) != 0) {
			hr = this->StartQueueEntry(this->queueFlags & ~SOUND_QUEUE_DEFERRED);
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016B7B0
// Status: matching
// The state from outside, SOUND_STATE_*
HRESULT __stdcall CSoundBuffer::GetStateFlags(DWORD * flags) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (flags != NULL) {
			DWORD result = 0;
			if ((this->stateFlags & SOUND_STATE_PLAYING) != 0) {
				result = SOUND_STATE_PLAYING;
			}
			if ((this->stateFlags & SOUND_STATE_REPEATS) != 0) {
				result |= SOUND_STATE_REPEATS;
			}
			if ((this->stateFlags & SOUND_STATE_HARDWARE_LOOP) != 0) {
				result |= SOUND_STATE_HARDWARE_LOOP;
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

// Address: 0x0016B810
// Status: matching
HRESULT __stdcall CSoundBuffer::GetBufferInfo(BufferInfo * info) {
	if (info != NULL && info->size == sizeof(BufferInfo)) {
		info->reserved1 = 0;
		info->bufferBytes = this->bufferDesc.dwBufferBytes;
		info->reserved2 = 0;
		return S_OK;
	}
	return E_INVALIDARG;
}

ULONG __stdcall CSoundBuffer::Release() {
	if (_InterlockedDecrement((long *)&this->refCount) == 0) {
		delete this;
		return 0;
	}
	return this->refCount;
}

// Address: 0x0016B840
// Status: matching
// The volume within minVolume and maxVolume, in 1/10000. An original defect: the result is never set when it works, and
// the callers test the sign of what is there.
inline HRESULT __stdcall CSoundBuffer::GetVolumeFraction(int * out) {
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

// Address: 0x0016B8A0
// Status: matching
// An original defect, as in GetVolumeFraction: the result is never set when it works.
HRESULT __stdcall CSoundBuffer::GetFrequency(DWORD * out) {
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

// Address: 0x0016B8D0
// Status: matching
HRESULT __stdcall CSoundBuffer::SetFormat(const WAVEFORMATEX * format) {
	HRESULT hr;
	if (format != NULL) {
		UINT size = format->cbSize + sizeof(WAVEFORMATEX);
		if (this->format != NULL) {
			HeapFree(GetProcessHeap(), 0, this->format);
			this->format = NULL;
		}
		WAVEFORMATEX * copy = (WAVEFORMATEX *)HeapAlloc(GetProcessHeap(), 0, size);
		this->format = copy;
		if (copy != NULL) {
			hr = S_OK;
			memcpy(copy, format, size);
		} else {
			hr = E_OUTOFMEMORY;
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// Address: 0x0016B960
// Status: matching
HRESULT __stdcall CSoundBuffer::GetFormat(WAVEFORMATEX * * format) {
	if (this->directSoundBuffer != NULL) {
		if (format != NULL) {
			*format = this->format;
			return S_OK;
		}
		return E_INVALIDARG;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016B990
// Status: matching
HRESULT __stdcall CSoundBuffer::GetNextBlockIndex(UINT * out) {
	if (out != NULL) {
		*out = this->queuePosition + 1;
	}
	return S_OK;
}

// Address: 0x0016B9B0
// Status: matching
HRESULT __stdcall CSoundBuffer::SetNotifyDescription(const NotifyDescription * description) {
	if (this->notifier != NULL) {
		return this->notifier->SetDescription(description);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016B9D0
// Status: matching
HRESULT __stdcall CSoundBuffer::GetNotifyDescription(NotifyDescription * description) {
	if (this->notifier != NULL) {
		return this->notifier->GetDescription(description);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016B9F0
// Status: matching
// In milliseconds, or in bytes with SOUND_IN_BYTES.
HRESULT __stdcall CSoundBuffer::GetLength(LONGLONG * length, DWORD flags) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (length != NULL) {
			if ((flags & SOUND_IN_BYTES) != 0) {
				*length = (ULONGLONG)(this->endPosition - this->startPosition);
			} else {
				*length = (LONGLONG)UInt32x32To64(this->endPosition - this->startPosition, 1000) /
						this->format->nAvgBytesPerSec;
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

// Address: 0x0016BA70
// Status: matching
// Symbol: ?size@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@QBEIXZ

// Address: 0x0016BAA0
// Status: matching
// Keeps the IDirectSound of a primary buffer or the buffer of a sound with a place.
HRESULT __stdcall CSoundBuffer::Take3DInterface() {
	if ((this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) != 0) {
		if ((this->bufferDesc.dwFlags & DSBCAPS_PRIMARYBUFFER) != 0) {
			this->directSound->AddRef();
			this->listener = this->directSound;
			return S_OK;
		}
		this->directSoundBuffer->AddRef();
		this->buffer3D = this->directSoundBuffer;
	}
	return S_OK;
}

// Address: 0x0016BAE0
// Status: matching
// Fills in the members that flags ask for, the positions in milliseconds or in bytes. A block of another size is an error,
// but the rest is still filled in.
HRESULT __stdcall CSoundBuffer::FillParams(SoundParameters * params) {
	HRESULT hr;
	if (this->directSound != NULL) {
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
			if ((flags & SOUND_PARAM_BUFFER_3D) != 0) {
				if (this->listener != NULL) {
					Listener3DBlock * block = (Listener3DBlock *)params->block3D;
					if ((flags & SOUND_PARAM_LISTENER_3D) == SOUND_PARAM_LISTENER_3D) {
						*block = this->listenerBlock;
					} else if (block != NULL && block->size == sizeof(Listener3DBlock)) {
						if ((flags & SOUND_PARAM_POSITION) != 0) {
							block->position = this->listenerBlock.position;
						}
						if ((params->flags & SOUND_PARAM_VELOCITY) != 0) {
							block->velocity = this->listenerBlock.velocity;
						}
						if ((params->flags & SOUND_PARAM_ORIENTATION) != 0) {
							block->orientFront = this->listenerBlock.orientFront;
							block->orientTop = this->listenerBlock.orientTop;
						}
						if ((params->flags & SOUND_PARAM_DISTANCE_FACTOR) != 0) {
							block->distanceFactor = this->listenerBlock.distanceFactor;
						}
						if ((params->flags & SOUND_PARAM_ROLLOFF_FACTOR) != 0) {
							block->rolloffFactor = this->listenerBlock.rolloffFactor;
						}
						if ((params->flags & SOUND_PARAM_DOPPLER_FACTOR) != 0) {
							block->dopplerFactor = this->listenerBlock.dopplerFactor;
						}
					} else {
						hr = E_INVALIDARG;
					}
				} else if (this->buffer3D != NULL) {
					Buffer3DBlock * block = (Buffer3DBlock *)params->block3D;
					if ((flags & SOUND_PARAM_BUFFER_3D) == SOUND_PARAM_BUFFER_3D) {
						*block = this->buffer3DBlock;
					} else if (block != NULL && block->size == sizeof(Buffer3DBlock)) {
						if ((flags & SOUND_PARAM_POSITION) != 0) {
							block->position = this->buffer3DBlock.position;
						}
						if ((params->flags & SOUND_PARAM_VELOCITY) != 0) {
							block->velocity = this->buffer3DBlock.velocity;
						}
						if ((params->flags & SOUND_PARAM_CONE_ANGLES) != 0) {
							block->insideConeAngle = this->buffer3DBlock.insideConeAngle;
							block->outsideConeAngle = this->buffer3DBlock.outsideConeAngle;
						}
						if ((params->flags & SOUND_PARAM_CONE_ORIENTATION) != 0) {
							block->coneOrientation = this->buffer3DBlock.coneOrientation;
						}
						if ((params->flags & SOUND_PARAM_CONE_OUTSIDE_VOLUME) != 0) {
							block->coneOutsideVolume = this->buffer3DBlock.coneOutsideVolume;
						}
						if ((params->flags & SOUND_PARAM_MIN_DISTANCE) != 0) {
							block->minDistance = this->buffer3DBlock.minDistance;
						}
						if ((params->flags & SOUND_PARAM_MAX_DISTANCE) != 0) {
							block->maxDistance = this->buffer3DBlock.maxDistance;
						}
						if ((params->flags & SOUND_PARAM_MODE) != 0) {
							block->mode = this->buffer3DBlock.mode;
						}
						if ((params->flags & SOUND_PARAM_DISTANCE_FACTOR) != 0) {
							block->distanceFactor = this->buffer3DBlock.distanceFactor;
						}
						if ((params->flags & SOUND_PARAM_ROLLOFF_FACTOR) != 0) {
							block->rolloffFactor = this->buffer3DBlock.rolloffFactor;
						}
						if ((params->flags & SOUND_PARAM_DOPPLER_FACTOR) != 0) {
							block->dopplerFactor = this->buffer3DBlock.dopplerFactor;
						}
					} else {
						hr = E_INVALIDARG;
					}
				}
			}
			flags = params->flags;
			if ((flags & SOUND_PARAM_FADE_STEP) != 0) {
				params->fadeStep = this->fadeStep;
			}
			if ((flags & SOUND_PARAM_LOOP_COUNT) != 0) {
				params->loopCount = this->loopCount;
			}
			if ((flags & SOUND_PARAM_LOOP_START) != 0) {
				if ((flags & SOUND_PARAM_IN_BYTES) != 0) {
					params->loopStart = this->loopStart;
				} else {
					params->loopStart = (LONGLONG)UInt32x32To64(this->loopStart, 1000) / this->format->nAvgBytesPerSec;
				}
			}
			if ((flags & SOUND_PARAM_LOOP_END) != 0) {
				if ((flags & SOUND_PARAM_IN_BYTES) != 0) {
					params->loopEnd = this->loopEnd;
				} else {
					params->loopEnd = (LONGLONG)UInt32x32To64(this->loopEnd, 1000) / this->format->nAvgBytesPerSec;
				}
			}
			if ((flags & SOUND_PARAM_LOOPS_PLAYED) != 0) {
				params->loopsPlayed = this->loopsPlayed;
			}
			if ((flags & SOUND_PARAM_START_POSITION) != 0) {
				if ((flags & SOUND_PARAM_IN_BYTES) != 0) {
					params->startPosition = this->startPosition;
				} else {
					params->startPosition =
							(LONGLONG)UInt32x32To64(this->startPosition, 1000) / this->format->nAvgBytesPerSec;
				}
			}
			if ((flags & SOUND_PARAM_END_POSITION) != 0) {
				if ((flags & SOUND_PARAM_IN_BYTES) != 0) {
					params->endPosition = this->endPosition;
				} else {
					params->endPosition = (LONGLONG)UInt32x32To64(this->endPosition, 1000) / this->format->nAvgBytesPerSec;
				}
			}
			if ((flags & SOUND_PARAM_BLOCK_KIND) != 0) {
				params->supportedBlockKind = SOUND_BLOCK_I3DL2;
			}
			if ((flags & SOUND_PARAM_I3DL2) != 0 && params->blockKind == SOUND_BLOCK_I3DL2) {
				DWORD mask;
				void * dest;
				if ((mask = params->blockMask) != 0 && (dest = params->block) != NULL) {
					if ((mask & I3DL2_LISTENER) != 0) {
						if ((mask & I3DL2_LISTENER_ALL) == I3DL2_LISTENER_ALL) {
							memcpy(dest, &this->i3dl2Listener, sizeof(this->i3dl2Listener));
						} else {
							DSI3DL2LISTENER * listener = (DSI3DL2LISTENER *)dest;
							mask &= ~I3DL2_LISTENER;
							if ((mask & I3DL2_LISTENER_ROOM) != 0) {
								listener->lRoom = this->i3dl2Listener.lRoom;
							}
							if ((mask & I3DL2_LISTENER_ROOM_HF) != 0) {
								listener->lRoomHF = this->i3dl2Listener.lRoomHF;
							}
							if ((mask & I3DL2_LISTENER_ROOM_ROLLOFF) != 0) {
								listener->flRoomRolloffFactor = this->i3dl2Listener.flRoomRolloffFactor;
							}
							if ((mask & I3DL2_LISTENER_DECAY_TIME) != 0) {
								listener->flDecayTime = this->i3dl2Listener.flDecayTime;
							}
							if ((mask & I3DL2_LISTENER_DECAY_HF_RATIO) != 0) {
								listener->flDecayHFRatio = this->i3dl2Listener.flDecayHFRatio;
							}
							if ((mask & I3DL2_LISTENER_REFLECTIONS) != 0) {
								listener->lReflections = this->i3dl2Listener.lReflections;
							}
							if ((mask & I3DL2_LISTENER_REFLECTIONS_DELAY) != 0) {
								listener->flReflectionsDelay = this->i3dl2Listener.flReflectionsDelay;
							}
							if ((mask & I3DL2_LISTENER_REVERB) != 0) {
								listener->lReverb = this->i3dl2Listener.lReverb;
							}
							if ((mask & I3DL2_LISTENER_REVERB_DELAY) != 0) {
								listener->flReverbDelay = this->i3dl2Listener.flReverbDelay;
							}
							if ((mask & I3DL2_LISTENER_DIFFUSION) != 0) {
								listener->flDiffusion = this->i3dl2Listener.flDiffusion;
							}
							if ((mask & I3DL2_LISTENER_DENSITY) != 0) {
								listener->flDensity = this->i3dl2Listener.flDensity;
							}
							if ((mask & I3DL2_LISTENER_HF_REFERENCE) != 0) {
								listener->flHFReference = this->i3dl2Listener.flHFReference;
							}
						}
					} else if ((mask & I3DL2_BUFFER_ALL) == I3DL2_BUFFER_ALL) {
						memcpy(dest, &this->i3dl2Source, sizeof(this->i3dl2Source));
					} else {
						DSI3DL2BUFFER * source = (DSI3DL2BUFFER *)dest;
						if ((mask & I3DL2_BUFFER_DIRECT) != 0) {
							source->lDirect = this->i3dl2Source.lDirect;
						}
						if ((params->blockMask & I3DL2_BUFFER_DIRECT_HF) != 0) {
							source->lDirectHF = this->i3dl2Source.lDirectHF;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM) != 0) {
							source->lRoom = this->i3dl2Source.lRoom;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM_HF) != 0) {
							source->lRoomHF = this->i3dl2Source.lRoomHF;
						}
						if ((params->blockMask & I3DL2_BUFFER_ROOM_ROLLOFF) != 0) {
							source->flRoomRolloffFactor = this->i3dl2Source.flRoomRolloffFactor;
						}
						mask = params->blockMask;
						if ((mask & (I3DL2_BUFFER_OBSTRUCTION_HF | I3DL2_BUFFER_OBSTRUCTION_LF_RATIO)) != 0) {
							source->Obstruction = this->i3dl2Source.Obstruction;
						} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_HF) != 0) {
							source->Obstruction.lHFLevel = this->i3dl2Source.Obstruction.lHFLevel;
						} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_LF_RATIO) != 0) {
							source->Obstruction.flLFRatio = this->i3dl2Source.Obstruction.flLFRatio;
						}
						mask = params->blockMask;
						if ((mask & (I3DL2_BUFFER_OCCLUSION_HF | I3DL2_BUFFER_OCCLUSION_LF_RATIO)) != 0) {
							source->Occlusion = this->i3dl2Source.Occlusion;
						} else if ((mask & I3DL2_BUFFER_OCCLUSION_HF) != 0) {
							source->Occlusion.lHFLevel = this->i3dl2Source.Occlusion.lHFLevel;
						} else if ((mask & I3DL2_BUFFER_OCCLUSION_LF_RATIO) != 0) {
							source->Occlusion.flLFRatio = this->i3dl2Source.Occlusion.flLFRatio;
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

// Address: 0x0016C310
// Status: matching
// origin is 0 for the start of the data, 1 for where it plays, 2 for the end. The position is one of whole blocks of 64
// bytes at least. 0 milliseconds from where it plays go back to the position set last. An original defect: from where it
// plays the start of the data is taken off.
HRESULT __stdcall CSoundBuffer::SetPlayPosition(int ms, int origin) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		int bytes = (int)((LONGLONG)this->format->nAvgBytesPerSec * ms / 1000);
		if (this->notifier != NULL) {
			this->notifier->ClearLastPosition();
		}
		this->loopsPlayed = 0;
		if (origin == FILE_BEGIN) {
			DWORD target = this->startPosition + bytes;
			UINT align = max(this->format->nBlockAlign, 0x40);
			target = target / align * align;
			if (target >= this->endPosition) {
				target = this->endPosition - align;
			}
			this->lastPosition = target;
			hr = this->directSoundBuffer->SetCurrentPosition(target);
		} else if (origin == FILE_CURRENT) {
			if (ms != 0) {
				DWORD position;
				hr = this->directSoundBuffer->GetCurrentPosition(&position, NULL);
				if (hr >= 0) {
					DWORD target = position - this->startPosition + bytes;
					UINT align = max(this->format->nBlockAlign, 0x40);
					target = target / align * align;
					if (target >= this->endPosition) {
						target = this->endPosition - align;
					}
					this->lastPosition = target;
					hr = this->directSoundBuffer->SetCurrentPosition(target);
				}
			} else {
				hr = this->directSoundBuffer->SetCurrentPosition(this->lastPosition);
			}
		} else if (origin == FILE_END) {
			DWORD target = this->endPosition + bytes;
			UINT align = max(this->format->nBlockAlign, 0x40);
			target = target / align * align;
			if (target >= this->endPosition) {
				target = this->endPosition - align;
			}
			this->lastPosition = target;
			hr = this->directSoundBuffer->SetCurrentPosition(target);
		} else {
			hr = E_INVALIDARG;
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016C440
// Status: matching
// In milliseconds, or in bytes with SOUND_IN_BYTES.
HRESULT __stdcall CSoundBuffer::GetPlayPosition(LONGLONG * position, DWORD flags) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if (position != NULL) {
			*position = 0;
			DWORD playCursor;
			LPDIRECTSOUNDBUFFER buffer = this->directSoundBuffer;
			hr = buffer->GetCurrentPosition(&playCursor, NULL);
			if (hr >= 0) {
				if ((flags & SOUND_IN_BYTES) != 0) {
					*position = playCursor - this->startPosition;
				} else {
					*position = (LONGLONG)UInt32x32To64(playCursor - this->startPosition, 1000) /
							this->format->nAvgBytesPerSec;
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

// Address: 0x0016C4F0
// Status: matching
HRESULT __stdcall CSoundBuffer::SetVolumeFraction(int fraction) {
	if (this->directSoundBuffer != NULL) {
		return this->directSoundBuffer->SetVolume(this->volume = this->minVolume +
				(this->maxVolume - this->minVolume) * fraction / SOUND_VOLUME_FULL);
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016C550
// Status: matching
HRESULT __stdcall CSoundBuffer::SetFrequency(DWORD frequency) {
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

// Address: 0x0016C580
// Status: matching
// The volume keeps its place within the range.
HRESULT __stdcall CSoundBuffer::SetVolumeRange(int minVolume, int maxVolume) {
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

// Address: 0x0016C5D0
// Status: matching
// The next block of the queue; the member is one less.
HRESULT __stdcall CSoundBuffer::SetNextBlock(UINT index) {
	if (index < this->blocks.size()) {
		this->queuePosition = index - 1;
		return S_OK;
	}
	return E_INVALIDARG;
}

// Address: 0x0016C620
// Status: matching
// Symbol: ?fill@std@@YAXV?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@1@0ABUSoundBlock@@@Z

// Address: 0x0016C650
// Status: matching
// Symbol: ?_Copy_backward_opt@std@@YA?AV?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@1@V21@00U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016C6A0
// Status: matching
// Makes the buffer from what creation says: one it shares, a copy of another sound (which may share the data), the data of
// its blocks one behind the other, or an empty one. An original defect: without blocks the result is never set.
HRESULT __stdcall CSoundBuffer::CreateBuffer() {
	HRESULT hr;
	if ((this->creation.flags & SOUND_DESC_BUFFER) != 0) {
		this->creation.buffer->AddRef();
		this->directSoundBuffer = this->creation.buffer;
		hr = S_OK;
	} else if ((this->creation.flags & SOUND_DESC_OBJECT) != 0) {
		WAVEFORMATEX * format;
		hr = this->creation.object->GetFormat(&format);
		if (hr >= 0) {
			CSoundBuffer * source = (CSoundBuffer *)this->creation.object;
			if ((this->creation.flags & SOUND_DESC_SHARED_DATA) != 0) {
				this->bufferData = source->bufferData;
				this->bufferBytes = source->bufferBytes;
				memset(&this->bufferDesc, 0, sizeof(DSBUFFERDESC));
				this->bufferDesc.dwSize = sizeof(DSBUFFERDESC);
				this->bufferDesc.dwBufferBytes = 0;
				this->bufferDesc.lpwfxFormat = format;
				if ((this->creation.flags & SOUND_DESC_BUFFER_FLAGS) != 0) {
					this->bufferDesc.dwFlags = this->creation.bufferFlags;
				}
				if ((this->speakerConfig & DSSPEAKER_ENABLE_AC3) != 0 && (this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) == 0) {
					this->descMixBins.dwMixBinCount = 2;
					this->descMixBins.lpMixBinVolumePairs = g_mixBinVolumePairs;
					this->bufferDesc.lpMixBins = &this->descMixBins;
				}
				hr = this->directSound->CreateSoundBuffer(&this->bufferDesc, &this->directSoundBuffer, NULL);
				if (hr >= 0) {
					this->SetFormat(format);
					hr = this->directSoundBuffer->SetBufferData(this->bufferData, this->bufferBytes);
					if (hr >= 0) {
						if ((this->creation.flags & SOUND_DESC_OBJECT_START) != 0) {
							this->startPosition = this->creation.objectStart;
						} else {
							this->startPosition = 0;
						}
						if ((this->creation.flags & SOUND_DESC_OBJECT_END) != 0) {
							this->endPosition = this->creation.objectEnd;
						} else {
							this->endPosition = this->bufferBytes;
						}
						this->loopStart = this->startPosition;
						this->loopEnd = this->endPosition;
						NotifyDescription info;
						memset(&info, 0, sizeof(info));
						info.size = sizeof(info);
						this->creation.object->GetNotifyDescription(&info);
						this->notifier->SetDescription(&info);
						hr = this->directSoundBuffer->SetCurrentPosition(this->startPosition);
					}
					if (hr < 0 && this->directSoundBuffer != NULL) {
						this->directSoundBuffer->Release();
						this->directSoundBuffer = NULL;
					}
				}
			} else {
				LPDIRECTSOUNDBUFFER sourceBuffer = ((CSoundBuffer *)this->creation.object)->directSoundBuffer;
				void * sourceData;
				DWORD sourceBytes;
				hr = sourceBuffer->Lock(0, 0, &sourceData, &sourceBytes, NULL, NULL, DSBLOCK_ENTIREBUFFER);
				if (hr >= 0) {
					memset(&this->bufferDesc, 0, sizeof(DSBUFFERDESC));
					this->bufferDesc.dwSize = sizeof(DSBUFFERDESC);
					this->bufferDesc.dwBufferBytes = sourceBytes;
					this->bufferDesc.lpwfxFormat = format;
					if ((this->creation.flags & SOUND_DESC_BUFFER_FLAGS) != 0) {
						this->bufferDesc.dwFlags = this->creation.bufferFlags;
					}
					if ((this->speakerConfig & DSSPEAKER_ENABLE_AC3) != 0 &&
							(this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) == 0) {
						this->descMixBins.dwMixBinCount = 2;
						this->descMixBins.lpMixBinVolumePairs = g_mixBinVolumePairs;
						this->bufferDesc.lpMixBins = &this->descMixBins;
					}
					if (this->directSound->CreateSoundBuffer(&this->bufferDesc, &this->directSoundBuffer, NULL) >= 0) {
						this->SetFormat(format);
						void * destData;
						DWORD destBytes;
						HRESULT result = this->directSoundBuffer->Lock(0, 0, &destData, &destBytes, NULL, NULL, DSBLOCK_ENTIREBUFFER);
						if (result >= 0) {
							DWORD bytes = sourceBytes < destBytes ? sourceBytes : destBytes;
							memcpy(destData, sourceData, bytes);
							result = this->directSoundBuffer->Unlock(destData, destBytes, NULL, 0);
							if (result >= 0) {
								if ((this->creation.flags & SOUND_DESC_OBJECT_START) != 0) {
									this->startPosition = this->creation.objectStart;
								} else {
									this->startPosition = 0;
								}
								if ((this->creation.flags & SOUND_DESC_OBJECT_END) != 0) {
									this->endPosition = this->creation.objectEnd;
								} else {
									this->endPosition = sourceBytes;
								}
								this->loopStart = this->startPosition;
								this->loopEnd = this->endPosition;
								NotifyDescription info;
								memset(&info, 0, sizeof(info));
								info.size = sizeof(info);
								this->creation.object->GetNotifyDescription(&info);
								this->notifier->SetDescription(&info);
								result = this->directSoundBuffer->SetCurrentPosition(this->startPosition);
							}
						}
						if (result < 0 && this->directSoundBuffer != NULL) {
							this->directSoundBuffer->Release();
							this->directSoundBuffer = NULL;
						}
					}
					hr = sourceBuffer->Unlock(sourceData, sourceBytes, NULL, 0);
				}
			}
		}
	} else if ((this->creation.flags & SOUND_DESC_WAVE) != 0) {
		UINT total = 0;
		SoundBlockVector::iterator block;
		for (block = this->blocks.begin(); block != this->blocks.end(); ++block) {
			if ((block->flags & SOUND_DESC_FILE) != 0) {
				hr = OpenWave(0, block->directory, block->fileName, 0, STREAM_OPEN_FILE, &block->stream, 0);
			} else if ((block->flags & SOUND_DESC_RESOURCE) != 0) {
				hr = OpenWave(block->module, (const char *)block->type, (const char *)block->name, block->language,
						STREAM_OPEN_RESOURCE, &block->stream, 0);
			} else {
				hr = OpenWave(0, NULL, (const char *)block->data, block->dataSize, STREAM_OPEN_MEMORY, &block->stream, 0);
			}
			if (hr < 0) {
				break;
			}
			WAVEFORMATEX * blockFormat;
			DWORD start;
			DWORD length;
			hr = block->stream->GetFormat(&blockFormat, &start, &length);
			if (hr < 0) {
				break;
			}
			block->format = blockFormat;
			block->endPosition = length + total;
			block->loopEnd = length + total;
			block->startPosition = total;
			block->loopStart = total;
			unsigned __int64 size;
			hr = block->stream->GetLength(&size);
			if (hr < 0) {
				break;
			}
			ExtStreamParams request;
			memset(&request, 0, sizeof(request));
			request.size = sizeof(request);
			request.flags = STREAM_PARAM_LOOP_START | STREAM_PARAM_LOOP_END;
			if (block->stream->GetParams(&request) >= 0) {
				if (request.loopStart != 0 || request.loopEnd != (DWORD)size) {
					block->loopStart = request.loopStart - start;
					if (request.loopEnd != (DWORD)size) {
						block->loopEnd = request.loopEnd - start;
					}
				}
			}
			hr = block->stream->Seek(start, FILE_BEGIN);
			if (hr < 0) {
				break;
			}
			total += (block->format->nAvgBytesPerSec / (block->format->nBlockAlign * 30)) * block->format->nBlockAlign +
					length;
		}
		if (hr >= 0) {
			SoundBlockVector::iterator first = this->blocks.begin();
			this->queuePosition = 0;
			UINT chunk = (first->format->nAvgBytesPerSec / (first->format->nBlockAlign * 30)) * first->format->nBlockAlign;
			this->bufferData = HeapAlloc(GetProcessHeap(), 0, total);
			this->bufferBytes = total;
			BYTE * dest = (BYTE *)this->bufferData;
			for (block = this->blocks.begin(); block != this->blocks.end(); ++block) {
				DWORD done;
				block->stream->Read(dest, block->endPosition - block->startPosition + chunk, &done, XMO_DIRECT | XMO_FILL);
				dest += done;
			}
			memset(&this->bufferDesc, 0, sizeof(DSBUFFERDESC));
			this->bufferDesc.dwBufferBytes = 0;
			this->bufferDesc.dwSize = sizeof(DSBUFFERDESC);
			this->bufferDesc.lpwfxFormat = first->format;
			if ((this->creation.flags & SOUND_DESC_BUFFER_FLAGS) != 0) {
				this->bufferDesc.dwFlags = this->creation.bufferFlags;
			}
			if ((this->speakerConfig & DSSPEAKER_ENABLE_AC3) != 0 && (this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) == 0) {
				this->descMixBins.dwMixBinCount = 2;
				this->descMixBins.lpMixBinVolumePairs = g_mixBinVolumePairs;
				this->bufferDesc.lpMixBins = &this->descMixBins;
			}
			hr = this->directSound->CreateSoundBuffer(&this->bufferDesc, &this->directSoundBuffer, NULL);
			if (hr >= 0) {
				hr = this->SetFormat(this->bufferDesc.lpwfxFormat);
				if (hr >= 0) {
					hr = this->directSoundBuffer->SetBufferData(this->bufferData, this->bufferBytes);
					if (hr >= 0) {
						this->startPosition = first->startPosition;
						this->endPosition = first->endPosition;
						this->loopStart = first->loopStart;
						this->loopEnd = first->loopEnd;
						DWORD loopStart = this->loopStart;
						this->directSoundBuffer->SetLoopRegion(loopStart, this->loopEnd - loopStart);
						hr = this->directSoundBuffer->SetCurrentPosition(this->startPosition);
					}
				}
				if (hr < 0 && this->directSoundBuffer != NULL) {
					this->directSoundBuffer->Release();
					this->directSoundBuffer = NULL;
				}
			}
		}
		for (block = this->blocks.begin(); block != this->blocks.end(); ++block) {
			if (block->stream != NULL) {
				block->stream->Release();
				block->stream = NULL;
			}
		}
	} else if ((this->creation.flags & SOUND_DESC_BUFFER_FLAGS) != 0 &&
			(this->creation.bufferFlags & DSBCAPS_PRIMARYBUFFER) != 0) {
		hr = S_OK;
		this->bufferDesc.dwFlags = this->creation.bufferFlags;
		if ((this->creation.flags & SOUND_DESC_FORMAT) != 0) {
			hr = this->SetFormat(this->creation.format);
		}
	} else if ((this->creation.flags & (SOUND_DESC_BUFFER_FLAGS | SOUND_DESC_DATA_SIZE | SOUND_DESC_FORMAT)) != 0) {
		memset(&this->bufferDesc, 0, sizeof(DSBUFFERDESC));
		this->bufferDesc.dwSize = sizeof(DSBUFFERDESC);
		if ((this->creation.flags & SOUND_DESC_BUFFER_FLAGS) != 0) {
			this->bufferDesc.dwFlags = this->creation.bufferFlags;
		}
		if ((this->creation.flags & SOUND_DESC_DATA_SIZE) != 0) {
			this->bufferDesc.dwBufferBytes = this->creation.dataSize;
		}
		if ((this->creation.flags & SOUND_DESC_FORMAT) != 0) {
			this->bufferDesc.lpwfxFormat = this->creation.format;
		}
		if ((this->speakerConfig & DSSPEAKER_ENABLE_AC3) != 0 && (this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) == 0) {
			this->descMixBins.dwMixBinCount = 2;
			this->descMixBins.lpMixBinVolumePairs = g_mixBinVolumePairs;
			this->bufferDesc.lpMixBins = &this->descMixBins;
		}
		hr = this->directSound->CreateSoundBuffer(&this->bufferDesc, &this->directSoundBuffer, NULL);
		if (hr >= 0) {
			hr = this->SetFormat(this->bufferDesc.lpwfxFormat);
			if (hr >= 0) {
				this->startPosition = 0;
				this->loopStart = 0;
				this->endPosition = this->bufferDesc.dwBufferBytes;
				this->loopEnd = this->bufferDesc.dwBufferBytes;
			} else if (this->directSoundBuffer != NULL) {
				this->directSoundBuffer->Release();
				this->directSoundBuffer = NULL;
			}
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// Address: 0x0016CFF0
// Status: matching
// Every update: does what was left to do, fades, stops at the end or starts again, and lets go of the extra copies that
// have ended. The erase stands in both arms of the loop over them: once behind the arms it reads the next node first.
HRESULT __stdcall CSoundBuffer::UpdatePlayback() {
	HRESULT hr = this->ApplyPendingSettings();
	if (hr >= 0 && this->directSoundBuffer != NULL && (this->stateFlags & SOUND_STATE_PLAYING) != 0 &&
			(this->startFlags & SOUND_START_DEFERRED) == 0) {
		int volume;
		DWORD position;
		if ((this->stopFlags & SOUND_STOP_FADE) != 0) {
			volume = this->fadeLevel - this->fadeStep;
			if (volume > 0) {
				this->fadeLevel = volume;
				hr = this->SetVolumeFraction(volume);
			} else {
				hr = this->StopPlayback(this->stopFlags & ~SOUND_STOP_FADE);
			}
		} else if ((this->queueFlags & SOUND_QUEUE_FADE) != 0) {
			volume = this->fadeLevel - this->fadeStep;
			if (volume > 0) {
				this->fadeLevel = volume;
				hr = this->SetVolumeFraction(volume);
			} else {
				this->StartQueueEntry(this->queueFlags & ~SOUND_QUEUE_FADE);
				this->startFlags |= SOUND_START_FADE_IN;
			}
		} else if ((this->startFlags & SOUND_START_FADE_IN) != 0) {
			this->directSoundBuffer->GetCurrentPosition(&position, NULL);
			if (position >= this->startPosition && position < this->endPosition) {
				if (this->fadeStep + this->fadeLevel >= SOUND_VOLUME_FULL) {
					this->fadeLevel = SOUND_VOLUME_FULL;
					this->startFlags &= ~SOUND_START_FADE_IN;
				} else {
					this->fadeLevel = this->fadeStep + this->fadeLevel;
				}
				hr = this->SetVolumeFraction(this->fadeLevel);
			}
		}
		if ((this->stateFlags & SOUND_STATE_HARDWARE_LOOP) == 0) {
			hr = this->directSoundBuffer->GetCurrentPosition(&position, NULL);
			if (hr >= 0) {
				int outside = 0;
				if (this->notifier != NULL) {
					this->notifier->CheckPoints();
				}
				if ((this->stateFlags & SOUND_STATE_REPEATS) != 0) {
					if (position < this->lastPosition || position >= this->loopEnd || position >= this->endPosition) {
						position = this->loopEnd;
						outside = 1;
					}
				} else if (position < this->lastPosition || position >= this->endPosition) {
					outside = 1;
					position = this->endPosition;
				}
				this->lastPosition = position;
				if (outside != 0) {
					if (this->queue.size() != 0) {
						this->StartQueueEntry(0);
					} else if ((this->stateFlags & SOUND_STATE_REPEATS) != 0) {
						if (this->loopCount == INFINITE || ++this->loopsPlayed < this->loopCount) {
							this->directSoundBuffer->Stop();
							DWORD align = this->format->nBlockAlign;
							hr = this->directSoundBuffer->SetCurrentPosition(this->loopStart / align * align);
							if (hr >= 0) {
								hr = this->directSoundBuffer->Play(0, 0, DSBPLAY_LOOPING);
							}
							this->lastPosition = this->loopStart;
						} else {
							this->StopPlayback(0);
						}
					} else {
						this->StopPlayback(0);
					}
				}
			}
		}
	}
	if (this->extraCopies.size() != 0) {
		CopyIterator it = this->extraCopies.begin();
		while (it != this->extraCopies.end()) {
			ISoundObject * object = *it;
			if (object != NULL) {
				object->UpdatePlayback();
				DWORD status;
				if (object->GetStateFlags(&status) >= 0 && ((status & SOUND_STATE_PAUSED) != 0 ||
						(status & SOUND_STATE_PLAYING) != 0)) {
					++it;
				} else {
					if (*it != NULL) {
						(*it)->Release();
						*it = NULL;
					}
					it = this->extraCopies.erase(it);
				}
			} else {
				it = this->extraCopies.erase(it);
			}
		}
	}
	for (SoundObjectVector::iterator it = this->copies.begin(); it != this->copies.end(); ++it) {
		(*it)->UpdatePlayback();
	}
	return hr;
}

// Address: 0x0016CF30
// Status: matching
// Symbol: ?copy@std@@YAPAUSoundBlock@@V?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@1@0PAU2@@Z

// Address: 0x0016CF70
// Status: matching
// Symbol: ?copy_backward@std@@YA?AV?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@1@V21@00@Z

// Address: 0x0016CFB0
// Status: matching
// Symbol: ?_Uninit_copy@std@@YAPAUSoundBlock@@V?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@1@0PAU2@AAV?$allocator@USoundBlock@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016D300
// Status: matching
// Applies the members that flags say count, or keeps them for the next update (the sign bit). The copies get them too.
HRESULT __stdcall CSoundBuffer::ApplyParams(const SoundParameters * params) {
	HRESULT hr;
	if (this->directSound != NULL) {
		if (params != NULL && params->size == sizeof(SoundParameters)) {
			if ((params->flags & SOUND_PARAM_DEFERRED) != 0) {
				this->deferred = *params;
				this->deferred.flags &= ~SOUND_PARAM_DEFERRED;
				if ((params->flags & SOUND_PARAM_I3DL2) != 0) {
					if ((params->blockMask & I3DL2_LISTENER) != 0) {
						memcpy(&this->i3dl2ListenerCopy, params->block, sizeof(this->i3dl2ListenerCopy));
						this->deferred.block = &this->i3dl2ListenerCopy;
					} else {
						memcpy(&this->i3dl2SourceCopy, params->block, sizeof(this->i3dl2SourceCopy));
						this->deferred.block = &this->i3dl2SourceCopy;
					}
				}
				if ((params->flags & SOUND_PARAM_BUFFER_3D) != 0) {
					if (this->listener != NULL) {
						memcpy(&this->listenerCopy, params->block3D, sizeof(this->listenerCopy));
						this->deferred.block3D = &this->listenerCopy;
					} else if (this->buffer3D != NULL) {
						memcpy(&this->buffer3DCopy, params->block3D, sizeof(this->buffer3DCopy));
						this->deferred.block3D = &this->buffer3DCopy;
					}
				}
				hr = S_OK;
			} else {
				hr = S_OK;
				this->deferred.flags = 0;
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
				if ((flags & SOUND_PARAM_BUFFER_3D) != 0) {
					if (this->listener != NULL) {
						Listener3DBlock * block = (Listener3DBlock *)params->block3D;
						if ((flags & SOUND_PARAM_LISTENER_3D) == SOUND_PARAM_LISTENER_3D) {
							this->listenerBlock = *block;
							hr = this->listener->SetAllParameters((LPCDS3DLISTENER)block, DS3D_DEFERRED);
						} else if (block == NULL || block->size != sizeof(Listener3DBlock)) {
							hr = E_INVALIDARG;
						} else {
							if ((flags & SOUND_PARAM_POSITION) != 0) {
								this->listenerBlock.position = block->position;
								hr = this->listener->SetPosition(block->position.x, block->position.y, block->position.z,
										DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_VELOCITY) != 0) {
								this->listenerBlock.velocity = block->velocity;
								hr = this->listener->SetVelocity(block->velocity.x, block->velocity.y, block->velocity.z,
										DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_ORIENTATION) != 0) {
								this->listenerBlock.orientFront = block->orientFront;
								hr = this->listener->SetOrientation(block->orientFront.x, block->orientFront.y,
										block->orientFront.z, block->orientTop.x, block->orientTop.y, block->orientTop.z,
										DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_DISTANCE_FACTOR) != 0) {
								this->listenerBlock.distanceFactor = block->distanceFactor;
								hr = this->listener->SetDistanceFactor(block->distanceFactor, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_ROLLOFF_FACTOR) != 0) {
								this->listenerBlock.rolloffFactor = block->rolloffFactor;
								hr = this->listener->SetRolloffFactor(block->rolloffFactor, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_DOPPLER_FACTOR) != 0) {
								this->listenerBlock.dopplerFactor = block->dopplerFactor;
								hr = this->listener->SetDopplerFactor(block->dopplerFactor, DS3D_DEFERRED);
							}
						}
					} else if (this->buffer3D != NULL) {
						Buffer3DBlock * block = (Buffer3DBlock *)params->block3D;
						if ((flags & SOUND_PARAM_BUFFER_3D) == SOUND_PARAM_BUFFER_3D) {
							this->buffer3DBlock = *block;
							hr = this->buffer3D->SetAllParameters((LPCDS3DBUFFER)block, DS3D_DEFERRED);
						} else if (block == NULL || block->size != sizeof(Buffer3DBlock)) {
							hr = E_INVALIDARG;
						} else {
							if ((flags & SOUND_PARAM_POSITION) != 0) {
								this->buffer3DBlock.position = block->position;
								hr = this->buffer3D->SetPosition(block->position.x, block->position.y, block->position.z,
										DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_VELOCITY) != 0) {
								this->buffer3DBlock.velocity = block->velocity;
								hr = this->buffer3D->SetVelocity(block->velocity.x, block->velocity.y, block->velocity.z,
										DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_CONE_ANGLES) != 0) {
								this->buffer3DBlock.insideConeAngle = block->insideConeAngle;
								this->buffer3DBlock.outsideConeAngle = block->outsideConeAngle;
								hr = this->buffer3D->SetConeAngles(block->insideConeAngle, block->outsideConeAngle,
										DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_CONE_ORIENTATION) != 0) {
								this->buffer3DBlock.coneOrientation = block->coneOrientation;
								hr = this->buffer3D->SetConeOrientation(block->coneOrientation.x, block->coneOrientation.y,
										block->coneOrientation.z, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_CONE_OUTSIDE_VOLUME) != 0) {
								this->buffer3DBlock.coneOutsideVolume = block->coneOutsideVolume;
								hr = this->buffer3D->SetConeOutsideVolume(block->coneOutsideVolume, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_MIN_DISTANCE) != 0) {
								this->buffer3DBlock.minDistance = block->minDistance;
								hr = this->buffer3D->SetMinDistance(block->minDistance, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_MAX_DISTANCE) != 0) {
								this->buffer3DBlock.maxDistance = block->maxDistance;
								hr = this->buffer3D->SetMaxDistance(block->maxDistance, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_MODE) != 0) {
								this->buffer3DBlock.mode = block->mode;
								hr = this->buffer3D->SetMode(block->mode, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_DISTANCE_FACTOR) != 0) {
								this->buffer3DBlock.distanceFactor = block->distanceFactor;
								hr = this->buffer3D->SetDistanceFactor(block->distanceFactor, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_ROLLOFF_FACTOR) != 0) {
								this->buffer3DBlock.rolloffFactor = block->rolloffFactor;
								hr = this->buffer3D->SetRolloffFactor(block->rolloffFactor, DS3D_DEFERRED);
							}
							if ((params->flags & SOUND_PARAM_DOPPLER_FACTOR) != 0) {
								this->buffer3DBlock.dopplerFactor = block->dopplerFactor;
								hr = this->buffer3D->SetDopplerFactor(block->dopplerFactor, DS3D_DEFERRED);
							}
						}
					}
				}
				if ((params->flags & SOUND_PARAM_FADE_STEP) != 0) {
					this->fadeStep = params->fadeStep;
				}
				if ((params->flags & SOUND_PARAM_START_POSITION) != 0) {
					if ((params->flags & SOUND_PARAM_IN_BYTES) != 0) {
						this->startPosition = params->startPosition;
					} else {
						this->startPosition = (LONGLONG)UInt32x32To64(this->format->nAvgBytesPerSec, params->startPosition) /
								1000;
					}
				}
				if ((params->flags & SOUND_PARAM_END_POSITION) != 0) {
					if (params->endPosition != 0) {
						if ((params->flags & SOUND_PARAM_IN_BYTES) != 0) {
							this->endPosition = params->endPosition;
						} else {
							this->endPosition = (LONGLONG)UInt32x32To64(this->format->nAvgBytesPerSec, params->endPosition) /
									1000;
						}
					} else {
						this->endPosition = this->bufferDesc.dwBufferBytes;
					}
				}
				if ((params->flags & SOUND_PARAM_LOOPS_PLAYED) != 0) {
					this->loopsPlayed = params->loopsPlayed;
				}
				if ((params->flags & SOUND_PARAM_LOOP_COUNT) != 0) {
					this->loopCount = params->loopCount;
				}
				if ((params->flags & SOUND_PARAM_LOOP_START) != 0) {
					if ((params->flags & SOUND_PARAM_IN_BYTES) != 0) {
						this->loopStart = params->loopStart;
					} else {
						this->loopStart = this->format->nAvgBytesPerSec * params->loopStart / 1000;
					}
				}
				if ((params->flags & SOUND_PARAM_LOOP_END) != 0) {
					if (params->loopEnd != 0) {
						if ((params->flags & SOUND_PARAM_IN_BYTES) == 0) {
							this->loopEnd = this->format->nAvgBytesPerSec * params->loopEnd / 1000;
						} else {
							this->loopEnd = params->loopEnd;
						}
					} else {
						this->loopEnd = this->endPosition;
					}
				}
				// The I3DL2 settings, the listener's or the sound's own
				if ((params->flags & SOUND_PARAM_I3DL2) != 0 && params->blockKind == SOUND_BLOCK_I3DL2 &&
						params->blockMask != 0 && params->block != NULL &&
						(this->bufferDesc.dwFlags & DSBCAPS_CTRL3D) != 0) {
					this->deferred.blockMask |= params->blockMask;
					DWORD mask = params->blockMask;
					void * src = params->block;
					if ((mask & I3DL2_LISTENER) != 0) {
						if ((mask & I3DL2_LISTENER_ALL) == I3DL2_LISTENER_ALL) {
							memcpy(&this->i3dl2Listener, src, sizeof(this->i3dl2Listener));
						} else {
							DSI3DL2LISTENER * listener = (DSI3DL2LISTENER *)src;
							mask &= ~I3DL2_LISTENER;
							if ((mask & I3DL2_LISTENER_ROOM) != 0) {
								this->i3dl2Listener.lRoom = listener->lRoom;
							}
							if ((mask & I3DL2_LISTENER_ROOM_HF) != 0) {
								this->i3dl2Listener.lRoomHF = listener->lRoomHF;
							}
							if ((mask & I3DL2_LISTENER_ROOM_ROLLOFF) != 0) {
								this->i3dl2Listener.flRoomRolloffFactor = listener->flRoomRolloffFactor;
							}
							if ((mask & I3DL2_LISTENER_DECAY_TIME) != 0) {
								this->i3dl2Listener.flDecayTime = listener->flDecayTime;
							}
							if ((mask & I3DL2_LISTENER_DECAY_HF_RATIO) != 0) {
								this->i3dl2Listener.flDecayHFRatio = listener->flDecayHFRatio;
							}
							if ((mask & I3DL2_LISTENER_REFLECTIONS) != 0) {
								this->i3dl2Listener.lReflections = listener->lReflections;
							}
							if ((mask & I3DL2_LISTENER_REFLECTIONS_DELAY) != 0) {
								this->i3dl2Listener.flReflectionsDelay = listener->flReflectionsDelay;
							}
							if ((mask & I3DL2_LISTENER_REVERB) != 0) {
								this->i3dl2Listener.lReverb = listener->lReverb;
							}
							if ((mask & I3DL2_LISTENER_REVERB_DELAY) != 0) {
								this->i3dl2Listener.flReverbDelay = listener->flReverbDelay;
							}
							if ((mask & I3DL2_LISTENER_DIFFUSION) != 0) {
								this->i3dl2Listener.flDiffusion = listener->flDiffusion;
							}
							if ((mask & I3DL2_LISTENER_DENSITY) != 0) {
								this->i3dl2Listener.flDensity = listener->flDensity;
							}
							if ((mask & I3DL2_LISTENER_HF_REFERENCE) != 0) {
								this->i3dl2Listener.flHFReference = listener->flHFReference;
							}
						}
						this->directSound->SetI3DL2Listener(&this->i3dl2Listener, DS3D_DEFERRED);
					} else {
						if ((mask & I3DL2_BUFFER_ALL) == I3DL2_BUFFER_ALL) {
							memcpy(&this->i3dl2Source, src, sizeof(this->i3dl2Source));
						} else {
							DSI3DL2BUFFER * source = (DSI3DL2BUFFER *)src;
							if ((mask & I3DL2_BUFFER_DIRECT) != 0) {
								this->i3dl2Source.lDirect = source->lDirect;
							}
							if ((params->blockMask & I3DL2_BUFFER_DIRECT_HF) != 0) {
								this->i3dl2Source.lDirectHF = source->lDirectHF;
							}
							if ((params->blockMask & I3DL2_BUFFER_ROOM) != 0) {
								this->i3dl2Source.lRoom = source->lRoom;
							}
							if ((params->blockMask & I3DL2_BUFFER_ROOM_HF) != 0) {
								this->i3dl2Source.lRoomHF = source->lRoomHF;
							}
							if ((params->blockMask & I3DL2_BUFFER_ROOM_ROLLOFF) != 0) {
								this->i3dl2Source.flRoomRolloffFactor = source->flRoomRolloffFactor;
							}
							mask = params->blockMask;
							if ((mask & (I3DL2_BUFFER_OBSTRUCTION_HF | I3DL2_BUFFER_OBSTRUCTION_LF_RATIO)) != 0) {
								this->i3dl2Source.Obstruction = source->Obstruction;
							} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_HF) != 0) {
								this->i3dl2Source.Obstruction.lHFLevel = source->Obstruction.lHFLevel;
							} else if ((mask & I3DL2_BUFFER_OBSTRUCTION_LF_RATIO) != 0) {
								this->i3dl2Source.Obstruction.flLFRatio = source->Obstruction.flLFRatio;
							}
							mask = params->blockMask;
							if ((mask & (I3DL2_BUFFER_OCCLUSION_HF | I3DL2_BUFFER_OCCLUSION_LF_RATIO)) != 0) {
								this->i3dl2Source.Occlusion = source->Occlusion;
							} else if ((mask & I3DL2_BUFFER_OCCLUSION_HF) != 0) {
								this->i3dl2Source.Occlusion.lHFLevel = source->Occlusion.lHFLevel;
							} else if ((mask & I3DL2_BUFFER_OCCLUSION_LF_RATIO) != 0) {
								this->i3dl2Source.Occlusion.flLFRatio = source->Occlusion.flLFRatio;
							}
						}
						hr = this->directSoundBuffer->SetI3DL2Source(&this->i3dl2Source, DS3D_DEFERRED);
					}
				}
				if ((params->flags & SOUND_PARAM_EFFECTS) != 0) {
					EffectBlock * fx = params->effects;
					if (fx != NULL && fx->size == sizeof(EffectBlock)) {
						if (this->directSoundBuffer != NULL && fx->mixBins.dwMixBinCount != 0) {
							DSMIXBINS * bins = &this->effects.mixBins;
							bins->dwMixBinCount = fx->mixBins.dwMixBinCount;
							for (UINT n = 0; n < fx->mixBins.dwMixBinCount; n++) {
								((DSMIXBINVOLUMEPAIR *)this->effects.mixBins.lpMixBinVolumePairs)[n] =
										fx->mixBins.lpMixBinVolumePairs[n];
							}
							this->directSoundBuffer->SetMixBins(bins);
						}
						this->effects.flags |= fx->flags;
						if ((fx->flags & SOUND_EFFECT_CHORUS_MONO) != 0) {
							memcpy(this->effects.chorusMonoParams, &fx->chorusMonoParams[0],
									sizeof(this->effects.chorusMonoParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_CHORUS_MONO_STATE),
									this->effects.chorusMonoParams, sizeof(this->effects.chorusMonoParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_CHORUS_STEREO) != 0) {
							memcpy(this->effects.chorusStereoParams, &fx->chorusStereoParams[0],
									sizeof(this->effects.chorusStereoParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_CHORUS_STEREO_STATE),
									this->effects.chorusStereoParams, sizeof(this->effects.chorusStereoParams),
									DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_DISTORTION) != 0) {
							memcpy(this->effects.distortionParams, fx->distortionParams,
									sizeof(this->effects.distortionParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_DISTORTION_STATE),
									this->effects.distortionParams, sizeof(this->effects.distortionParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_ECHO_MONO) != 0) {
							this->effects.echoMonoParams = fx->echoMonoParams;
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_ECHO_MONO_STATE),
									&this->effects.echoMonoParams, sizeof(this->effects.echoMonoParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_ECHO_STEREO) != 0) {
							this->effects.echoStereoParams = fx->echoStereoParams;
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_ECHO_STEREO_STATE),
									&this->effects.echoStereoParams, sizeof(this->effects.echoStereoParams),
									DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_FLANGE_MONO) != 0) {
							memcpy(this->effects.flangeMonoParams, &fx->flangeMonoParams[0],
									sizeof(this->effects.flangeMonoParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_FLANGE_MONO_STATE),
									this->effects.flangeMonoParams, sizeof(this->effects.flangeMonoParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_FLANGE_STEREO) != 0) {
							memcpy(this->effects.flangeStereoParams, &fx->flangeStereoParams[0],
									sizeof(this->effects.flangeStereoParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_FLANGE_STEREO_STATE),
									this->effects.flangeStereoParams, sizeof(this->effects.flangeStereoParams),
									DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_MINI_REVERB) != 0) {
							memcpy(this->effects.miniReverbParams, fx->miniReverbParams,
									sizeof(this->effects.miniReverbParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_MINIREVERB_STATE),
									this->effects.miniReverbParams, sizeof(this->effects.miniReverbParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_I3DL2_REVERB) != 0) {
							memcpy(this->effects.i3dl2ReverbParams, fx->i3dl2ReverbParams,
									sizeof(this->effects.i3dl2ReverbParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_I3DL2REVERB_STATE),
									this->effects.i3dl2ReverbParams, sizeof(this->effects.i3dl2ReverbParams),
									DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_IIR) != 0) {
							this->effects.iirParams = fx->iirParams;
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_IIR_STATE),
									&this->effects.iirParams, sizeof(this->effects.iirParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_IIR2) != 0) {
							memcpy(this->effects.iir2Params, fx->iir2Params, sizeof(this->effects.iir2Params));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_IIR2_STATE),
									this->effects.iir2Params, sizeof(this->effects.iir2Params), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_OSCILLATOR) != 0) {
							memcpy(this->effects.oscillatorParams, fx->oscillatorParams,
									sizeof(this->effects.oscillatorParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_OSCILLATOR_STATE),
									this->effects.oscillatorParams, sizeof(this->effects.oscillatorParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_RMS) != 0) {
							memcpy(this->effects.rmsParams, fx->rmsParams, sizeof(this->effects.rmsParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_RMS_STATE) + sizeof(DWORD),
									this->effects.rmsParams, sizeof(this->effects.rmsParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_SPLITTER) != 0) {
							memcpy(this->effects.splitterParams, fx->splitterParams, sizeof(this->effects.splitterParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_SPLITTER_STATE),
									this->effects.splitterParams, sizeof(this->effects.splitterParams), DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_RATE_CONVERTER) != 0) {
							memcpy(this->effects.rateConverterParams, fx->rateConverterParams,
									sizeof(this->effects.rateConverterParams));
							this->directSound->SetEffectData(fx->effectIndex, sizeof(DSFX_SAMPLE_RATE_CONVERTER_STATE),
									this->effects.rateConverterParams, sizeof(this->effects.rateConverterParams),
									DSFX_IMMEDIATE);
						}
						if ((fx->flags & SOUND_EFFECT_LFO) != 0) {
							memcpy(this->effects.lfoDesc, fx->lfoDesc, sizeof(this->effects.lfoDesc));
							this->directSoundBuffer->SetLFO((LPCDSLFODESC)this->effects.lfoDesc);
						}
						if ((fx->flags & SOUND_EFFECT_ENVELOPE) != 0) {
							memcpy(this->effects.envelopeDesc, fx->envelopeDesc, sizeof(this->effects.envelopeDesc));
							this->directSoundBuffer->SetEG((LPCDSENVELOPEDESC)this->effects.envelopeDesc);
						}
						if ((fx->flags & SOUND_EFFECT_FILTER) != 0) {
							memcpy(this->effects.filterDesc, fx->filterDesc, sizeof(this->effects.filterDesc));
							this->directSoundBuffer->SetFilter((LPCDSFILTERDESC)this->effects.filterDesc);
						}
					}
				}
			}
			for (CopyIterator it = this->extraCopies.begin(); it != this->extraCopies.end(); ++it) {
				if (*it != NULL) {
					(*it)->ApplyParams(params);
				}
			}
			for (SoundObjectVector::iterator it = this->copies.begin(); it != this->copies.end(); ++it) {
				if (*it != NULL) {
					(*it)->ApplyParams(params);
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

// Address: 0x0016E040
// Status: matching
// Stops the sound, or starts it again where it was. An original defect: the copies of a sound that plays are stopped with
// it and don't start again.
HRESULT __stdcall CSoundBuffer::SetPaused(DWORD paused) {
	if (this->directSoundBuffer != NULL) {
		DWORD status;
		this->GetStateFlags(&status);
		if (paused != 0) {
			if ((this->pausedState & SOUND_STATE_PLAYING) == 0 && (status & SOUND_STATE_PLAYING) != 0) {
				this->StopPlayback(SOUND_STOP_COPIES);
				this->pausedState = status;
			}
		} else if ((this->pausedState & SOUND_STATE_PLAYING) != 0) {
			if ((this->pausedState & SOUND_STATE_REPEATS) != 0) {
				this->StartPlaying(SOUND_START_REPEAT);
			} else {
				this->StartPlaying(0);
			}
			this->pausedState = 0;
		}
		for (CopyIterator it = this->extraCopies.begin(); it != this->extraCopies.end(); ++it) {
			if (*it != NULL) {
				(*it)->SetPaused(paused);
			}
		}
		for (SoundObjectVector::iterator mo = this->copies.begin(); mo != this->copies.end(); ++mo) {
			if (*mo != NULL) {
				(*mo)->SetPaused(paused);
			}
		}
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016E130
// Status: matching
// Starts the next block of the queue: at once, or after a fade. flags are SOUND_QUEUE_*. The sound stops when nothing is
// left.
HRESULT __stdcall CSoundBuffer::StartQueueEntry(DWORD flags) {
	if (this->directSoundBuffer != NULL) {
		if ((flags & SOUND_QUEUE_ANEW) != 0) {
			this->queuePosition = -1;
		}
		if ((flags & (SOUND_QUEUE_KEEP | SOUND_QUEUE_DEFERRED)) != 0) {
			this->queueFlags = flags;
			return S_OK;
		}
		QueueEntry none;
		none.index = 0;
		none.flags = 0;
		int restart = -1;
		QueueEntry * entry = NULL;
		if (this->queuePosition == -1) {
			entry = &none;
		} else {
			int n = 0;
			for (QueueList::iterator it = this->queue.begin(); it != this->queue.end(); ++it, n++) {
				if ((it->flags & SOUND_QUEUE_RESTART) != 0) {
					restart = n;
				}
				if (n == this->queuePosition) {
					entry = &*it;
					break;
				}
			}
		}
		if (entry == NULL) {
			HRESULT hr = this->StopPlayback(0);
			this->queueFlags = 0;
			return hr;
		}
		HRESULT hr;
		if ((this->stateFlags & SOUND_STATE_PLAYING) != 0 && (flags & SOUND_QUEUE_FADE) != 0) {
			this->queueFlags = flags;
			hr = this->GetVolumeFraction(&this->fadeLevel);
		} else {
			this->queueFlags = 0;
			SoundBlock * block = &this->blocks[entry->index];
			this->loopsPlayed = 0;
			this->startPosition = block->startPosition;
			this->endPosition = block->endPosition;
			this->loopStart = block->loopStart;
			this->loopEnd = block->loopEnd;
			this->lastPosition = this->startPosition;
			hr = this->directSoundBuffer->SetCurrentPosition(this->startPosition);
		}
		if ((entry->flags & SOUND_QUEUE_LAST) != 0) {
			this->queuePosition = restart;
		} else {
			this->queuePosition++;
		}
		return hr;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016E2C0
// Status: matching
// Symbol: ?erase@?$list@UQueueEntry@@V?$allocator@UQueueEntry@@@std@@@std@@QAE?AViterator@12@V312@0@Z

// Address: 0x0016E310
// Status: matching
// Symbol: ?_Buynode@?$list@UQueueEntry@@V?$allocator@UQueueEntry@@@std@@@std@@IAEPAU_Node@?$_List_nod@UQueueEntry@@V?$allocator@UQueueEntry@@@std@@@2@XZ

// Address: 0x0016E330
// Status: matching
// Symbol: ?_Buynode@?$list@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@IAEPAU_Node@?$_List_nod@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@2@PAU342@0ABQAUISoundObject@@@Z

// Address: 0x0016E360
// Status: matching
// Symbol: ?_Buynode@?$list@UQueueEntry@@V?$allocator@UQueueEntry@@@std@@@std@@IAEPAU_Node@?$_List_nod@UQueueEntry@@V?$allocator@UQueueEntry@@@std@@@2@PAU342@0ABUQueueEntry@@@Z

// Address: 0x0016E5B0
// Status: matching
// Symbol: ?_Ufill@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@IAEPAUSoundBlock@@PAU3@IABU3@@Z

// Address: 0x0016E390
// Status: matching
// Symbol: ?_Uninit_fill_n@std@@YAXPAUSoundBlock@@IABU2@AAV?$allocator@USoundBlock@@@1@U_Nonscalar_ptr_iterator_tag@1@@Z

// Address: 0x0016E3C0
// Status: matching
// Stops the sound; flags are SOUND_STOP_*.
HRESULT __stdcall CSoundBuffer::StopPlayback(DWORD flags) {
	HRESULT hr;
	if (this->directSoundBuffer != NULL) {
		if ((flags & SOUND_STOP_DEFERRED) != 0) {
			this->stopFlags = flags;
			hr = S_OK;
		} else {
			hr = flags & SOUND_STOP_COPIES;
			if (hr != 0) {
				for (CopyIterator it = this->extraCopies.begin(); it != this->extraCopies.end(); ++it) {
					(*it)->StopPlayback(flags & ~SOUND_STOP_COPIES);
				}
				for (SoundObjectVector::iterator mo = this->copies.begin(); mo != this->copies.end(); ++mo) {
					(*mo)->StopPlayback(flags & ~SOUND_STOP_COPIES);
				}
			}
			if ((flags & SOUND_STOP_FADE) != 0) {
				this->startFlags &= ~SOUND_START_FADE_IN;
				this->stopFlags = flags;
				hr = this->GetVolumeFraction(&this->fadeLevel);
			} else {
				if ((flags & SOUND_STOP_COPIES) != 0) {
					for (CopyIterator it = this->extraCopies.begin(); it != this->extraCopies.end(); ++it) {
						if (*it != NULL) {
							(*it)->Release();
							*it = NULL;
						}
					}
					this->extraCopies.clear();
				}
				this->stopFlags = 0;
				hr = this->directSoundBuffer->Stop();
				if (hr >= 0) {
					this->stateFlags &= ~SOUND_STATE_PLAYING;
				} else {
					this->stopFlags = SOUND_STOP_DEFERRED;
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016E580
// Status: matching
// Symbol: ?_Ucopy@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@IAEPAUSoundBlock@@V?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@2@0PAU3@@Z

// Address: 0x0016E990
// Status: matching
// Symbol: ?_Incsize@?$list@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@IAEXI@Z

// Address: 0x0016EA40
// Status: matching
// Symbol: ?_Xlen@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@IBEXXZ

// Address: 0x0016EAC0
// Status: matching
// Symbol: ?_Incsize@?$list@UQueueEntry@@V?$allocator@UQueueEntry@@@std@@@std@@IAEXI@Z

// Address: 0x0016E5E0
// Status: matching
// Lets go of everything the sound was given but its description.
HRESULT __stdcall CSoundBuffer::Reset() {
	if (this->directSound != NULL) {
		this->directSound->CommitDeferredSettings();
		for (CopyIterator it = this->extraCopies.begin(); it != this->extraCopies.end(); ++it) {
			if (*it != NULL) {
				(*it)->Release();
				*it = NULL;
			}
		}
		this->extraCopies.clear();
		for (SoundObjectVector::iterator mo = this->copies.begin(); mo != this->copies.end(); ++mo) {
			if (*mo != NULL) {
				(*mo)->Release();
				*mo = NULL;
			}
		}
		this->copies.clear();
		if (this->directSoundBuffer != NULL) {
			this->directSoundBuffer->Stop();
		}
		if (this->notifier != NULL) {
			this->notifier->Release();
			this->notifier = NULL;
		}
		if (this->buffer3D != NULL) {
			this->buffer3D->Release();
			this->buffer3D = NULL;
		}
		if (this->listener != NULL) {
			this->listener->Release();
			this->listener = NULL;
		}
		if (this->directSoundBuffer != NULL) {
			this->directSoundBuffer->Release();
			this->directSoundBuffer = NULL;
		}
		memset(&this->deferred, 0, sizeof(this->deferred));
		memset(&this->bufferDesc, 0, sizeof(DSBUFFERDESC));
		this->startFlags = 0;
		this->stopFlags = 0;
		this->queueFlags = 0;
		this->fadeLevel = 0;
		this->minVolume = DSBVOLUME_MIN;
		this->maxVolume = DSBVOLUME_MAX;
		this->fadeStep = SOUND_VOLUME_FULL / 60;
		this->loopCount = INFINITE;
		this->loopsPlayed = 0;
		this->loopStart = 0;
		this->loopEnd = 0;
		this->unused_0x280 = 0;
		this->stateFlags = 0;
		this->endPosition = 0;
		this->lastPosition = 0;
		this->queue.clear();
		this->queuePosition = 0;
		if ((this->creation.flags & SOUND_DESC_SHARED_DATA) == 0) {
			if (this->bufferData != NULL) {
				HeapFree(GetProcessHeap(), 0, this->bufferData);
				this->bufferData = NULL;
			}
		} else {
			this->bufferData = NULL;
		}
		this->bufferBytes = 0;
		return S_OK;
	}
	return CO_E_NOTINITIALIZED;
}

// Address: 0x0016EB70
// Status: matching

// Address: 0x0016EB90
// Status: matching
// Symbol: ?_Insert_n@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@IAEXV?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@2@IABUSoundBlock@@@Z

// Address: 0x0016EEB0
// Status: matching
// Symbol: ?push_back@?$list@PAUISoundObject@@V?$allocator@PAUISoundObject@@@std@@@std@@QAEXABQAUISoundObject@@@Z

// Address: 0x0016EEF0
// Status: matching
// Symbol: ?resize@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@QAEXIUSoundBlock@@@Z

// Address: 0x0016EFB0
// Status: matching
// Symbol: ?insert@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@QAE?AV?$_Ptrit@USoundBlock@@HPAU1@AAU1@PAU1@AAU1@@2@V32@ABUSoundBlock@@@Z

// Address: 0x0016F390
// Status: matching
// A new sound with the settings and the data of this one, with a reference.
HRESULT __stdcall CSoundBuffer::MakeCopy(ISoundObject * * out) {
	if (out != NULL) {
		CSoundBuffer * object = new CSoundBuffer(NULL);
		SoundDesc desc;
		memset(&desc, 0, sizeof(desc));
		desc.size = sizeof desc;
		desc.flags = SOUND_DESC_DIRECT_SOUND | SOUND_DESC_BUFFER_FLAGS | SOUND_DESC_OBJECT | SOUND_DESC_OBJECT_START |
				SOUND_DESC_OBJECT_END | SOUND_DESC_SHARED_DATA | SOUND_DESC_BUFFER_LATER;
		desc.directSound = this->directSound;
		desc.bufferFlags = this->creation.bufferFlags;
		desc.defaultStartFlags = this->creation.defaultStartFlags;
		desc.objectStart = this->startPosition;
		desc.object = this;
		desc.objectEnd = this->endPosition;
		HRESULT hr = object->InitFromDesc(&desc);
		if (hr >= 0) {
			hr = object->CreateNotifiedBuffer();
			object->AddRef();
			*out = object;
		}
		object->Release();
		return hr;
	}
	return E_INVALIDARG;
}

// Address: 0x0016F4B0
// Status: matching
// Starts the sound; flags are SOUND_START_*. When it is a copy that shall start, it is one that doesn't play; when all do,
// a new one, or the one that has come furthest.
HRESULT __stdcall CSoundBuffer::StartPlaying(DWORD flags) {
	HRESULT hr = S_OK;
	if (this->directSoundBuffer != NULL) {
		if ((flags & SOUND_START_DEFAULT) != 0) {
			flags = (this->creation.defaultStartFlags | flags) & ~SOUND_START_DEFAULT;
		}
		if ((flags & SOUND_START_COPY) == 0 || ((flags & SOUND_START_FURTHEST_COPY) != 0 && this->copies.size() == 0)) {
			this->startFlags = flags;
			if ((flags & SOUND_START_DEFERRED) == 0) {
				if ((flags & SOUND_START_FROM_START) != 0) {
					this->SetPlayPosition(0, FILE_BEGIN);
				} else {
					this->SetPlayPosition(0, FILE_CURRENT);
				}
				DWORD loops = flags & SOUND_START_HARDWARE_LOOP;
				if (loops != 0 && this->loopCount == INFINITE) {
					this->directSoundBuffer->SetLoopRegion(this->loopStart, this->loopEnd - this->loopStart);
				} else {
					this->directSoundBuffer->SetLoopRegion(0, this->bufferDesc.dwBufferBytes);
				}
				hr = this->directSoundBuffer->Play(0, 0, DSBPLAY_LOOPING);
				if ((flags & SOUND_START_FROM_START) != 0) {
					hr = this->directSoundBuffer->SetCurrentPosition(this->startPosition);
				}
				if (hr >= 0) {
					if (loops != 0) {
						this->stateFlags = SOUND_STATE_PLAYING | SOUND_STATE_REPEATS | SOUND_STATE_HARDWARE_LOOP;
					} else if ((flags & SOUND_START_REPEAT) != 0) {
						this->stateFlags = SOUND_STATE_PLAYING | SOUND_STATE_REPEATS;
					} else {
						this->stateFlags = SOUND_STATE_PLAYING;
					}
					if ((flags & SOUND_START_FADE_IN) != 0) {
						if (this->fadeLevel != 0) {
							this->stopFlags &= ~SOUND_STOP_FADE;
						}
						hr = this->GetVolumeFraction(&this->fadeLevel);
					}
				}
			}
		} else {
			ISoundObject * object = NULL;
			SoundObjectVector::iterator it = this->copies.begin();
			while (it != this->copies.end()) {
				DWORD status;
				if ((*it)->GetStateFlags(&status) >= 0 && (status & SOUND_STATE_PLAYING) == 0) {
					object = *it;
					break;
				}
				it++;
			}
			if (object != NULL) {
				hr = object->StartPlaying((flags & ~SOUND_START_COPY) | SOUND_START_FROM_START);
			} else if ((flags & SOUND_START_FURTHEST_COPY) != 0) {
				LONGLONG latest;
				hr = this->GetPlayPosition(&latest, SOUND_IN_BYTES);
				if (hr >= 0) {
					object = this;
					for (it = this->copies.begin(); it != this->copies.end(); ++it) {
						LONGLONG position;
						if ((*it)->GetPlayPosition(&position, SOUND_IN_BYTES) >= 0 &&
								(ULONGLONG)position >= (ULONGLONG)latest) {
							object = *it;
						}
					}
					hr = object->StartPlaying((flags & ~SOUND_START_COPY) | SOUND_START_FROM_START);
				}
			} else {
				hr = this->MakeCopy(&object);
				if (hr >= 0) {
					hr = object->StartPlaying(flags & ~SOUND_START_COPY);
					if (hr >= 0) {
						object->AddRef();
						this->extraCopies.push_back(object);
					}
					if (object != NULL) {
						object->Release();
					}
				}
			}
		}
	} else {
		hr = CO_E_NOTINITIALIZED;
	}
	return hr;
}

// Address: 0x0016F760
// Status: matching
// Puts a block at the end of the queue; flags are SOUND_QUEUE_* and say what offset counts from.
HRESULT __stdcall CSoundBuffer::AddQueueEntry(int offset, DWORD flags) {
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

// Address: 0x0016F860
// Status: matching
// Symbol: ?push_back@?$vector@USoundBlock@@V?$allocator@USoundBlock@@@std@@@std@@QAEXABUSoundBlock@@@Z

// Address: 0x0022EBC4
DSMIXBINVOLUMEPAIR g_mixBinVolumePairs[4] = {
	{ DSMIXBIN_FRONT_CENTER, 0 }, { DSMIXBIN_FRONT_CENTER, 0 }, { DSMIXBIN_FRONT_CENTER, 0 }, { DSMIXBIN_FRONT_CENTER, 0 }
};

// Address: 0x0016F8F0
// Status: matching
// Makes the buffer and what watches it, and gives it the settings of the sound it is a copy of or makes its copies.
HRESULT __stdcall CSoundBuffer::CreateNotifiedBuffer() {
	if (this->directSoundBuffer != NULL) {
		return E_FAIL;
	}
	CPositionNotifier * notifier = new CPositionNotifier(NULL);
	this->notifier = notifier;
	notifier->SetWatchedObject(this);
	HRESULT hr = this->CreateBuffer();
	if (hr >= 0) {
		HRESULT made = this->Take3DInterface();
		if (made >= 0) {
			if ((this->creation.flags & SOUND_DESC_OBJECT) != 0) {
				SoundParameters params;
				DSI3DL2BUFFER source;
				Buffer3DBlock block4c;
				EffectBlock effect;
				memset(&block4c, 0, sizeof(block4c));
				memset(&effect, 0, sizeof(effect));
				memset(&source, 0, sizeof(source));
				memset(&params, 0, sizeof(params));
				block4c.size = sizeof(Buffer3DBlock);
				effect.size = sizeof(EffectBlock);
				effect.flags = SOUND_EFFECT_LFO | SOUND_EFFECT_ENVELOPE | SOUND_EFFECT_FILTER | SOUND_EFFECT_ALL_SET;
				params.size = sizeof(SoundParameters);
				params.flags = SOUND_PARAM_BUFFER_3D | SOUND_PARAM_I3DL2 | SOUND_PARAM_EFFECTS;
				params.block3D = &block4c;
				params.effects = &effect;
				params.block = &source;
				params.blockMask = I3DL2_BUFFER_ALL;
				params.blockKind = SOUND_BLOCK_I3DL2;
				this->creation.object->FillParams(&params);
				this->ApplyParams(&params);
			} else if ((this->creation.defaultStartFlags & SOUND_START_COPY) != 0) {
				this->copies.resize(this->creation.copyCount);
				if (this->creation.copyCount > 0) {
					UINT i = 0;
					do {
						hr = this->MakeCopy(&this->copies[i]);
						i++;
					} while (i < this->creation.copyCount);
					return hr;
				}
			}
		}
		return made;
	}
	return hr;
}

// Address: 0x0016FAD0
// Status: matching
// The sign bit of the description's flags leaves the buffer for later (CreateNotifiedBuffer).
HRESULT __stdcall CSoundBuffer::InitFromDesc(const SoundDesc * desc) {
	HRESULT hr;
	if (desc != NULL && desc->size == sizeof(SoundDesc) && (desc->flags & SOUND_DESC_DIRECT_SOUND) != 0 &&
			desc->directSound != NULL) {
		SoundBlock block;
		memset(&block, 0, sizeof(block));
		memcpy(&block, desc, sizeof(*desc));
		this->blocks.push_back(block);
		this->creation = *desc;
		this->creation.directSound->AddRef();
		this->directSound = this->creation.directSound;
		if ((this->creation.flags & SOUND_DESC_BUFFER_LATER) != 0) {
			hr = S_OK;
		} else {
			hr = this->CreateNotifiedBuffer();
		}
		if (hr >= 0) {
			if ((this->creation.flags & SOUND_DESC_BUFFER) != 0 && this->creation.buffer != NULL) {
				this->creation.buffer->AddRef();
			}
			if ((this->creation.flags & SOUND_DESC_OBJECT) != 0) {
				if (this->creation.object != NULL) {
					this->creation.object->AddRef();
				}
			}
		} else if (this->directSound != NULL) {
			this->directSound->Release();
			this->directSound = NULL;
		}
	} else {
		hr = E_INVALIDARG;
	}
	return hr;
}

// Address: 0x0016FBF0
// Status: matching
// Adds a source, and puts it into the queue if it has flags to start with. NULL leaves the first one. Original defects:
// with none there it makes one of what is on the stack, and the entry of the queue has the index behind the source's.
HRESULT __stdcall CSoundBuffer::AddBlock(const SoundDesc * desc) {
	SoundBlock block;
	if (desc != NULL) {
		memset(&block, 0, sizeof(block));
		memcpy(&block, desc, sizeof(*desc));
		this->blocks.push_back(block);
		DWORD flags = block.defaultStartFlags;
		if (flags != 0) {
			QueueEntry entry;
			entry.index = this->blocks.size();
			entry.flags = flags;
			this->queue.push_back(entry);
		}
	} else {
		this->blocks.resize(1, block);
	}
	return S_OK;
}
