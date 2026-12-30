/* JSRF Decompilation: MUSASHI/CGammaRamp.cpp
The gamma ramp, and the functions of CMGameGL that make it and keep the one the console started with.
*/

#include "MGameGL.hpp"

// Address: 0x00264E68
D3DGAMMARAMP * g_savedGammaRamp = 0;

// Address: 0x00151D70
// Status: matching
HRESULT __stdcall CGammaRamp::QueryInterface(REFIID riid, void * * ppvObject) {
	if (IsEqualIID(riid, IID_CGammaRamp)) {
		*ppvObject = this;
		this->AddRef();
		return 0;
	}
	*ppvObject = 0;
	return E_NOINTERFACE;
}

// Address: 0x00151DB0
// Status: matching
// Back to what the device had when the object was made
void __stdcall CGammaRamp::ResetRamp() {
	memcpy(&this->currentRamp, &this->originalRamp, sizeof(D3DGAMMARAMP));
}

// Address: 0x00151DD0
// Status: matching
// contrast and luminance are -1 to 1. A contrast above 0 makes the slope around the middle steeper, up to a step at 128;
// one below 0 makes it flatter. The device takes the ramp with commitGammaRamp.
HRESULT __stdcall CGammaRamp::setGammaRampChannel(float contrast, float luminance, Channel channel) {
	BYTE table[256];
	if (contrast <= 1.0f && contrast >= -1.0f && luminance <= 1.0f && luminance >= -1.0f) {
		if (contrast == 1.0f) {
			memset(table, 0, 128);
			memset(table + 128, 0xFF, 128);
		} else if (contrast >= 0.0f) {
			float n = contrast * 128.0f;
			float m = 255.0f - contrast * 128.0f;
			float slope = 255.0f / (m - n);
			float offset = (m * 0.0f - n * 255.0f) / (m - n);
			UINT i = 0;
			do {
				float x = FSat((float)i * slope + offset, 0.0f, 255.0f);
				table[i] = (BYTE)tint(x);
				i++;
			} while (i < 256);
		} else {
			if (contrast <= 1.0f) {
				float n = contrast * -128.0f;
				float m = contrast * 128.0f + 255.0f;
				float slope = (m - n) * 0.003921569f;
				float offset = (n * 255.0f - m * 0.0f) * 0.003921569f;
				UINT i = 0;
				do {
					float x = FSat((float)i * slope + offset, 0.0f, 255.0f);
					table[i] = (BYTE)tint(x);
					i++;
				} while (i < 256);
			}
		}
		if (luminance != 0.0f) {
			int add = tint(luminance * 255.0f);
			UINT i = 0;
			do {
				table[i] = (BYTE)clamp(table[i] + add, 0, 255);
				i++;
			} while (i < 256);
		}
		if (channel == CHANNEL_R || channel == CHANNEL_ALL) {
			memcpy(this->currentRamp.red, table, 256);
		}
		if (channel == CHANNEL_G || channel == CHANNEL_ALL) {
			memcpy(this->currentRamp.green, table, 256);
		}
		if (channel == CHANNEL_B || channel == CHANNEL_ALL) {
			memcpy(this->currentRamp.blue, table, 256);
		}
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x00152060
// Status: matching
// Hands out a copy of a channel, which UnlockChannel writes back. Only one can be out at a time.
HRESULT __stdcall CGammaRamp::LockChannel(BYTE * * out, UINT channel) {
	if (this->lockedChannel == 0) {
		if (out != 0) {
			RampCopy * mem = (RampCopy *)GlobalAlloc(GPTR, sizeof(RampCopy));
			if (mem != 0) {
				this->lockedChannel = mem;
				switch (channel) {
				case CHANNEL_R:
					mem->channel = this->currentRamp.red;
					break;
				case CHANNEL_G:
					mem->channel = this->currentRamp.green;
					break;
				case CHANNEL_B:
					mem->channel = this->currentRamp.blue;
					break;
				default:
					GlobalFree(mem);
					this->lockedChannel = 0;
					return E_INVALIDARG;
				}
				memcpy(this->lockedChannel->entries, this->lockedChannel->channel, 256);
				*out = this->lockedChannel->entries;
				return 0;
			}
			return E_OUTOFMEMORY;
		}
		return E_INVALIDARG;
	}
	return E_FAIL;
}

// Address: 0x00152110
// Status: matching
void __stdcall CGammaRamp::UnlockChannel() {
	if (this->lockedChannel != 0) {
		memcpy(this->lockedChannel->channel, this->lockedChannel->entries, 256);
		GlobalFree(this->lockedChannel);
		this->lockedChannel = 0;
	}
}

// Address: 0x00152150
// Status: matching
ULONG __stdcall CGammaRamp::AddRef() {
	return ++this->refCnt;
}

// Address: 0x00152170
// Status: matching
// RestoreGammaRamp puts it back when the graphics object goes.
HRESULT CMGameGL::SaveGammaRamp(MGLCLASS * params) {
	g_savedGammaRamp = 0;
	D3DGAMMARAMP * ramp = (D3DGAMMARAMP *)GlobalAlloc(GPTR, sizeof(D3DGAMMARAMP));
	if (ramp != 0) {
		D3DDevice_GetGammaRamp(ramp);
		g_savedGammaRamp = ramp;
		return 0;
	}
	return E_OUTOFMEMORY;
}

// Address: 0x001521B0
// Status: matching
void __cdecl RestoreGammaRamp() {
	if (g_savedGammaRamp != 0) {
		D3DDevice_SetGammaRamp(1, g_savedGammaRamp);
		GlobalFree(g_savedGammaRamp);
	}
	g_savedGammaRamp = 0;
}

// Address: 0x001521E0
// Status: matching
HRESULT CGammaRamp::ReadGammaRamps() {
	D3DDevice_GetGammaRamp(&this->originalRamp);
	D3DDevice_GetGammaRamp(&this->currentRamp);
	g_gameGL->AddResource(this);
	return 0;
}

// Address: 0x00152210
// Status: matching
void __stdcall CGammaRamp::commitGammaRamp() {
	D3DDevice_SetGammaRamp(1, &this->currentRamp);
}

inline CGammaRamp::CGammaRamp() {
	memset(&this->originalRamp, 0, sizeof(D3DGAMMARAMP));
	memset(&this->currentRamp, 0, sizeof(D3DGAMMARAMP));
	this->lockedChannel = 0;
	this->refCnt = 0;
}

inline CGammaRamp::~CGammaRamp() {
	g_gameGL->RemoveResource(this);
}

// Address: 0x00152270
// Status: matching
HRESULT __stdcall CMGameGL::CreateGammaRamp(CGammaRamp * * out) {
	HRESULT hr;
	if (g_savedGammaRamp != 0) {
		CGammaRamp * child = new CGammaRamp;
		if (child != 0) {
			hr = child->QueryInterface(IID_CGammaRamp, (void * *)&child);
			if (hr >= 0) {
				hr = child->ReadGammaRamps();
				if (hr >= 0) {
					*out = child;
					return 0;
				}
			}
			delete child;
			*out = 0;
			return hr;
		}
		*out = 0;
		return E_OUTOFMEMORY;
	}
	return E_NOTIMPL;
}

// Address: 0x00152230
// Status: matching
ULONG __stdcall CGammaRamp::Release() {
	if (--this->refCnt == 0) {
		delete this;
		return 0;
	}
	return this->refCnt;
}
