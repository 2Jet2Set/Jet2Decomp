/* JSRF Decompilation: MUSASHI/Textures.cpp
The textures of CMGameGL: their sizes, the swizzled layout, the loader and the depth buffers.
*/

#include "MGameGL.hpp"

// Address: 0x0022E60C
// A swizzled format and the linear one with the same texels
int g_linearFormatPairs[7][2] = {
	{ D3DFMT_X1R5G5B5, D3DFMT_LIN_X1R5G5B5 },
	{ D3DFMT_R5G6B5, D3DFMT_LIN_R5G6B5 },
	{ D3DFMT_A1R5G5B5, D3DFMT_LIN_A1R5G5B5 },
	{ D3DFMT_A4R4G4B4, D3DFMT_LIN_A4R4G4B4 },
	{ D3DFMT_X8R8G8B8, D3DFMT_LIN_X8R8G8B8 },
	{ D3DFMT_A8R8G8B8, D3DFMT_LIN_A8R8G8B8 },
	{ D3DFMT_L8, D3DFMT_LIN_L8 }
};

// Address: 0x0014E4F0
// Status: matching
// The size of a square level of width texels; a compressed one comes in blocks of 16.
static inline UINT LevelSize(UINT width, UINT format) {
	if (format & eTEXTURE_COMPRESSED) {
		switch (format & eTEXTURE_FORMATMASK) {
		case eTEXTUREFORMAT_A4R4G4B4:
		case eTEXTUREFORMAT_A8R8G8B8:
			return width * width / 16 * 16;
		}
		return width * width / 16 * 8;
	}
	UINT bpp = format & eTEXTURE_FORMATMASK;
	if (bpp >= 5) {
		if (bpp > 6) {
			if (bpp == eTEXTUREFORMAT_L8) {
				return width * width;
			}
		} else {
			return width * width * 4;
		}
	}
	return width * width * 2;
}

// Address: 0x0014E540
// Status: matching
// The size of a row, or of a row of blocks for a compressed format
static UINT LevelRowSize(UINT width, UINT format) {
	if (format & eTEXTURE_COMPRESSED) {
		switch (format & eTEXTURE_FORMATMASK) {
		case eTEXTUREFORMAT_A4R4G4B4:
		case eTEXTUREFORMAT_A8R8G8B8:
			return width / 4 * 16;
		}
		return width / 4 * 8;
	}
	UINT bpp = format & eTEXTURE_FORMATMASK;
	if (bpp >= 5) {
		if (bpp > 6) {
			if (bpp == eTEXTUREFORMAT_L8) {
				return width;
			}
		} else {
			return width * 4;
		}
	}
	return width * 2;
}

// Address: 0x0014E580
// Status: matching
// Lets go of a depth buffer; with its last user its tile and its memory go.
static void ReleaseTile(TiledSurface * entry, D3DSurface * texture) {
	if (texture != NULL) {
		DWORD index;
		entry += 2;
		index = 2;
		do {
			if (entry->surface == texture) {
				break;
			}
			entry++;
			index++;
		} while (index < 8);
		if (--entry->refCount == 0) {
			D3DTILE tile;
			memset(&tile, 0, sizeof(tile));
			D3DDevice_GetTile(index, &tile);
			D3DDevice_SetTile(index, NULL);
			D3D_FreeContiguousMemory(tile.pMemory);
			delete texture;
			memset(entry, 0, sizeof(*entry));
		}
	}
}

// Address: 0x0014E600
// Status: matching
// The size of all levels. The levels of a volume texture are as deep as desc says and halve down to 1.
UINT __stdcall CMGameGL::TextureDataSize(TextureDesc * desc) {
	DWORD flags = desc->flags;
	UINT size = 0;
	UINT levels;
	UINT i;
	if (flags & eTEXTURE_LEVELS) {
		levels = desc->levels;
	} else {
		levels = 1;
	}
	if (flags & eTEXTURE_VOLUME) {
		UINT width = desc->width;
		UINT depth = desc->height;
		for (i = 0; i < levels; i++) {
			size += LevelSize(width, desc->flags) * depth;
			depth >>= 1;
			width >>= 1;
			if (depth == 0) {
				depth = 1;
			}
		}
		return size;
	}
	UINT width = desc->dimensions;
	for (i = 0; i < levels; i++) {
		size += LevelSize(width, desc->flags);
		width >>= 1;
	}
	return size;
}

// Address: 0x0014E730
// Status: matching
// Checks what the device can do, and that the sizes are powers of two, and tells the format of the texels that are given
// and that of the texture. They differ for a compressed texture.
HRESULT CMGameGL::ChooseTextureFormats(DWORD slot, TextureDesc * desc, int * memoryFormat, int * surfaceFormat) {
	UINT width = desc->dimensions & 0xFFFF;
	if ((width & (width - 1)) != 0) {
		return E_INVALIDARG;
	}
	UINT height = desc->height;
	if (height != 0 && (height & (height - 1)) != 0) {
		return E_INVALIDARG;
	}
	UINT format = desc->flags & eTEXTURE_FORMATMASK;
	switch (format) {
	case eTEXTUREFORMAT_X1R5G5B5:
		if (!g_textureFormatSupported[eTEXTUREFORMAT_X1R5G5B5]) {
			return E_INVALIDARG;
		}
		*memoryFormat = D3DFMT_X1R5G5B5;
		*surfaceFormat = D3DFMT_X1R5G5B5;
		break;
	case eTEXTUREFORMAT_R5G6B5:
		if (!g_textureFormatSupported[eTEXTUREFORMAT_R5G6B5]) {
			return E_INVALIDARG;
		}
		*memoryFormat = D3DFMT_R5G6B5;
		*surfaceFormat = D3DFMT_R5G6B5;
		break;
	case eTEXTUREFORMAT_A1R5G5B5:
		if (!g_textureFormatSupported[eTEXTUREFORMAT_A1R5G5B5]) {
			return E_INVALIDARG;
		}
		*memoryFormat = D3DFMT_A1R5G5B5;
		*surfaceFormat = D3DFMT_A1R5G5B5;
		break;
	case eTEXTUREFORMAT_A4R4G4B4:
		if (!g_textureFormatSupported[eTEXTUREFORMAT_A4R4G4B4]) {
			return E_INVALIDARG;
		}
		*memoryFormat = D3DFMT_A4R4G4B4;
		*surfaceFormat = D3DFMT_A4R4G4B4;
		break;
	case eTEXTUREFORMAT_X8R8G8B8:
		if (!g_textureFormatSupported[eTEXTUREFORMAT_X8R8G8B8]) {
			return E_INVALIDARG;
		}
		*memoryFormat = D3DFMT_X8R8G8B8;
		*surfaceFormat = D3DFMT_X8R8G8B8;
		break;
	case eTEXTUREFORMAT_A8R8G8B8:
		if (!g_textureFormatSupported[eTEXTUREFORMAT_A8R8G8B8]) {
			return E_INVALIDARG;
		}
		*memoryFormat = D3DFMT_A8R8G8B8;
		*surfaceFormat = D3DFMT_A8R8G8B8;
		break;
	case eTEXTUREFORMAT_L8:
		if (!g_textureFormatSupported[eTEXTUREFORMAT_L8]) {
			return E_INVALIDARG;
		}
		*memoryFormat = D3DFMT_L8;
		*surfaceFormat = D3DFMT_L8;
		break;
	default:
		*memoryFormat = D3DFMT_UNKNOWN;
		*surfaceFormat = D3DFMT_UNKNOWN;
		break;
	}
	DWORD flags = desc->flags & eTEXTURE_TYPEMASK;
	if (flags & eTEXTURE_COMPRESSED) {
		if (flags & eTEXTURE_DXT1) {
			if (format != eTEXTUREFORMAT_A4R4G4B4 && format != eTEXTUREFORMAT_A8R8G8B8) {
				if (!g_textureFormatSupported[eTEXTUREFORMAT_DXT1]) {
					return E_INVALIDARG;
				}
				*surfaceFormat = D3DFMT_DXT1;
			} else {
				if (!g_textureFormatSupported[eTEXTUREFORMAT_DXT2]) {
					return E_INVALIDARG;
				}
				*surfaceFormat = D3DFMT_DXT2;
			}
		} else {
			if (format != eTEXTUREFORMAT_A4R4G4B4 && format != eTEXTUREFORMAT_A8R8G8B8) {
				return E_INVALIDARG;
			}
			if (flags & eTEXTURE_DXT2) {
				if (!g_textureFormatSupported[eTEXTUREFORMAT_DXT2]) {
					return E_INVALIDARG;
				}
				*surfaceFormat = D3DFMT_DXT2;
			} else if (flags & eTEXTURE_DXT3) {
				if (!g_textureFormatSupported[eTEXTUREFORMAT_DXT3]) {
					return E_INVALIDARG;
				}
				*surfaceFormat = D3DFMT_DXT3;
			} else if (flags & eTEXTURE_DXT4) {
				if (!g_textureFormatSupported[eTEXTUREFORMAT_DXT4]) {
					return E_INVALIDARG;
				}
				*surfaceFormat = D3DFMT_DXT4;
			} else if (flags & eTEXTURE_DXT5) {
				if (!g_textureFormatSupported[eTEXTUREFORMAT_DXT5]) {
					return E_INVALIDARG;
				}
				*surfaceFormat = D3DFMT_DXT5;
			}
		}
	}
	if (flags & eTEXTURE_BUMPMAP) {
		if (this->bumpMapSupported == 0) {
			return E_INVALIDARG;
		}
		if (!g_textureFormatSupported[eTEXTUREFORMAT_V8U8] && !g_textureFormatSupported[eTEXTUREFORMAT_L6V5U5]) {
			return E_INVALIDARG;
		}
		if (g_textureFormatSupported[eTEXTUREFORMAT_V8U8]) {
			*memoryFormat = D3DFMT_V8U8;
			*surfaceFormat = D3DFMT_V8U8;
		} else {
			*memoryFormat = D3DFMT_L6V5U5;
			*surfaceFormat = D3DFMT_L6V5U5;
		}
	}
	if ((flags & eTEXTURE_VOLUME) && this->volumeTextureSupported == 0) {
		return E_INVALIDARG;
	} else {
		if (flags & eTEXTURE_LINEAR) {
			UINT i = 0;
			do {
				if (*surfaceFormat == g_linearFormatPairs[i][0]) {
					*surfaceFormat = g_linearFormatPairs[i][1];
					break;
				}
				i++;
			} while (i < 7);
		}
		if (!(desc->flags & eTEXTURE_SWIZZLED)) {
			UINT i = 0;
			do {
				if (*memoryFormat == g_linearFormatPairs[i][0]) {
					*memoryFormat = g_linearFormatPairs[i][1];
					break;
				}
				i++;
			} while (i < 7);
		}
		return 0;
	}
}

// Address: 0x0014EA40
// Status: matching
// Symbol: ??0SwizzleCursor@@QAE@III@Z
// The bits of the address go to the axes in turn, as long as an axis has bits left. It is the Swizzler of XGraphics.h,
// whose constructor calls Init: that is too long to be expanded.
SwizzleCursor::SwizzleCursor(UINT width, UINT height, UINT depth) {
	this->height = height;
	this->width = width;
	this->depth = depth;
	this->maskZ = 0;
	this->maskY = 0;
	this->maskX = 0;
	this->curZ = 0;
	this->curY = 0;
	this->curX = 0;
	UINT axisBit = 1;
	UINT bit = 1;
	UINT next;
	do {
		next = 0;
		if (axisBit < width) {
			this->maskX |= bit;
			bit <<= 1;
			next = bit;
		}
		if (axisBit < height) {
			this->maskY |= bit;
			bit <<= 1;
			next = bit;
		}
		if (axisBit < depth) {
			this->maskZ |= bit;
			bit <<= 1;
			next = bit;
		}
		axisBit <<= 1;
	} while (next != 0);
}

// Address: 0x0014EAC0
// Status: matching
// Copies a level into the swizzled layout; bpp is in bits. The row is a copy of src: with src itself it is read later.
HRESULT __stdcall SwizzleTexels2D(SwizzleCursor * state, BYTE * dst, BYTE * src, int bpp) {
	if (bpp == 8) {
		UINT y;
		BYTE * line = src;
		state->curY = 0;
		for (y = 0; y < state->height; y++) {
			UINT x;
			state->curX = 0;
			for (x = 0; x < state->width; x++) {
				dst[state->curY | state->curX] = line[x];
				state->curX = (state->curX - state->maskX) & state->maskX;
			}
			line += state->width;
			state->curY = (state->curY - state->maskY) & state->maskY;
		}
		return 0;
	}
	if (bpp == 16) {
		UINT y;
		BYTE * line = src;
		state->curY = 0;
		for (y = 0; y < state->height; y++) {
			UINT x;
			state->curX = 0;
			for (x = 0; x < state->width; x++) {
				((WORD *)dst)[state->curY | state->curX] = ((WORD *)line)[x];
				state->curX = (state->curX - state->maskX) & state->maskX;
			}
			line += state->width * 2;
			state->curY = (state->curY - state->maskY) & state->maskY;
		}
		return 0;
	}
	if (bpp == 32) {
		UINT y;
		BYTE * line = src;
		state->curY = 0;
		for (y = 0; y < state->height; y++) {
			UINT x;
			state->curX = 0;
			for (x = 0; x < state->width; x++) {
				((DWORD *)dst)[state->curY | state->curX] = ((DWORD *)line)[x];
				state->curX = (state->curX - state->maskX) & state->maskX;
			}
			line += state->width * 4;
			state->curY = (state->curY - state->maskY) & state->maskY;
		}
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x0014EC20
// Status: matching
HRESULT __stdcall SwizzleTexelsVolume(SwizzleCursor * state, BYTE * dst, BYTE * src, int bpp) {
	if (bpp == 8) {
		UINT z;
		BYTE * line = src;
		state->curZ = 0;
		for (z = 0; z < state->depth; z++) {
			UINT y;
			state->curY = 0;
			for (y = 0; y < state->height; y++) {
				UINT x;
				state->curX = 0;
				for (x = 0; x < state->width; x++) {
					dst[state->curY | state->curZ | state->curX] = line[x];
					state->curX = (state->curX - state->maskX) & state->maskX;
				}
				line += state->width;
				state->curY = (state->curY - state->maskY) & state->maskY;
			}
			state->curZ = (state->curZ - state->maskZ) & state->maskZ;
		}
		return 0;
	}
	if (bpp == 16) {
		UINT z;
		BYTE * line = src;
		state->curZ = 0;
		for (z = 0; z < state->depth; z++) {
			UINT y;
			state->curY = 0;
			for (y = 0; y < state->height; y++) {
				UINT x;
				state->curX = 0;
				for (x = 0; x < state->width; x++) {
					((WORD *)dst)[state->curY | state->curZ | state->curX] = ((WORD *)line)[x];
					state->curX = (state->curX - state->maskX) & state->maskX;
				}
				line += state->width * 2;
				state->curY = (state->curY - state->maskY) & state->maskY;
			}
			state->curZ = (state->curZ - state->maskZ) & state->maskZ;
		}
		return 0;
	}
	if (bpp == 32) {
		UINT z;
		BYTE * line = src;
		state->curZ = 0;
		for (z = 0; z < state->depth; z++) {
			UINT y;
			state->curY = 0;
			for (y = 0; y < state->height; y++) {
				UINT x;
				state->curX = 0;
				for (x = 0; x < state->width; x++) {
					((DWORD *)dst)[state->curY | state->curZ | state->curX] = ((DWORD *)line)[x];
					state->curX = (state->curX - state->maskX) & state->maskX;
				}
				line += state->width * 4;
				state->curY = (state->curY - state->maskY) & state->maskY;
			}
			state->curZ = (state->curZ - state->maskZ) & state->maskZ;
		}
		return 0;
	}
	return E_INVALIDARG;
}

// Address: 0x0014EE50
// Status: matching
// The depth is that of a volume texture.
static HRESULT SwizzleLevel(BYTE * dst, BYTE * src, UINT size, DWORD flags, UINT depth) {
	UINT format;
	if (!(flags & eTEXTURE_VOLUME)) {
		SwizzleCursor state(size, size, 1);
		format = flags & eTEXTURE_FORMATMASK;
		if (format >= 5) {
			if (format > 6) {
				if (format == eTEXTUREFORMAT_L8) {
					return SwizzleTexels2D(&state, dst, src, 8);
				}
			} else {
				return SwizzleTexels2D(&state, dst, src, 32);
			}
		}
		return SwizzleTexels2D(&state, dst, src, 16);
	}
	SwizzleCursor state(size, size, depth);
	format = flags & eTEXTURE_FORMATMASK;
	if (format >= 5) {
		if (format > 6) {
			if (format == eTEXTUREFORMAT_L8) {
				return SwizzleTexelsVolume(&state, dst, src, 8);
			}
		} else {
			return SwizzleTexelsVolume(&state, dst, src, 32);
		}
	}
	return SwizzleTexelsVolume(&state, dst, src, 16);
}

// Address: 0x0014EF20
// Status: matching
// Reads a level from the file, or copies, compresses or swizzles it from source, which moves on to the next level. With
// eTEXTURE_TOMEMORY target is where to write, which moves on too, and the result is the size.
static HRESULT LoadTextureLevel(TextureDesc * desc, void * target, DWORD format, UINT level, BYTE * * source,
		DWORD destFormat) {
	D3DLOCKED_RECT rect;
	D3DSURFACE_DESC surfaceDesc;
	UINT size;
	UINT pitch;
	DWORD kind = desc->flags & eTEXTURE_SOURCEMASK;
	if (kind != eTEXTURE_TOMEMORY) {
		HRESULT hr = ((D3DTexture *)target)->LockRect(level, &rect, NULL, 0);
		if (hr < 0) {
			return hr;
		}
		DWORD flags = desc->flags;
		UINT width = desc->dimensions >> level;
		size = LevelSize(width, flags);
		if (kind == eTEXTURE_FILE) {
			if (flags & (eTEXTURE_COMPRESSED | eTEXTURE_SWIZZLED | eTEXTURE_LINEAR)) {
				ReadFromFile((HANDLE)desc->data, rect.pBits, size);
				return 0;
			}
			void * mem = GlobalAlloc(GPTR, size + 32);
			if (mem != NULL) {
				BYTE * aligned = (BYTE *)(((DWORD)mem + 31) & ~31);
				ReadFromFile((HANDLE)desc->data, aligned, size);
				SwizzleLevel((BYTE *)rect.pBits, aligned, desc->dimensions >> level, desc->flags, 0);
				GlobalFree(mem);
				return 0;
			}
			return E_OUTOFMEMORY;
		}
		if (kind == eTEXTURE_DEVICELAYOUT) {
			memcpy(rect.pBits, *source, size);
			*source += size;
			return 0;
		} else if (flags & eTEXTURE_COMPRESSED) {
			pitch = width * 2;
			DWORD bpp = flags & eTEXTURE_FORMATMASK;
			if (bpp == eTEXTUREFORMAT_X8R8G8B8 || bpp == eTEXTUREFORMAT_A8R8G8B8) {
				pitch <<= 1;
			}
			memset(&surfaceDesc, 0, sizeof surfaceDesc);
			((D3DTexture *)target)->GetLevelDesc(level, &surfaceDesc);
			DWORD alpha = 0;
			if (surfaceDesc.Format == D3DFMT_DXT3 || surfaceDesc.Format == D3DFMT_DXT5) {
				alpha = 1;
			}
			XGCompressRect(rect.pBits, (D3DFORMAT)surfaceDesc.Format, rect.Pitch, surfaceDesc.Width, surfaceDesc.Height,
					*source, (D3DFORMAT)format, pitch, 0.0f, alpha);
			*source += surfaceDesc.Height * pitch;
			return 0;
		} else if (flags & (eTEXTURE_SWIZZLED | eTEXTURE_LINEAR)) {
			memcpy(rect.pBits, *source, size);
			*source += size;
			return 0;
		} else {
			SwizzleLevel((BYTE *)rect.pBits, *source, width, flags, 0);
			*source += size;
			return 0;
		}
	}
	UINT width = desc->dimensions >> level;
	size = LevelSize(width, desc->flags);
	if (desc->flags & eTEXTURE_COMPRESSED) {
		pitch = width * 2;
		DWORD bpp = desc->flags & eTEXTURE_FORMATMASK;
		if (bpp == eTEXTUREFORMAT_X8R8G8B8 || bpp == eTEXTUREFORMAT_A8R8G8B8) {
			pitch <<= 1;
		}
		DWORD alpha = 0;
		if (destFormat == D3DFMT_DXT3 || destFormat == D3DFMT_DXT5) {
			alpha = 1;
		}
		XGCompressRect(*(BYTE * *)target, (D3DFORMAT)destFormat, LevelRowSize(width, desc->flags), width, width, *source,
				(D3DFORMAT)format, pitch, 0.0f, alpha);
		*source += width * pitch;
		*(BYTE * *)target += size;
	} else if (desc->flags & (eTEXTURE_SWIZZLED | eTEXTURE_LINEAR)) {
		memcpy(*(BYTE * *)target, *source, size);
		*source += size;
		*(BYTE * *)target += size;
	} else {
		SwizzleLevel(*(BYTE * *)target, *source, width, desc->flags, 0);
		*source += size;
		*(BYTE * *)target += size;
	}
	return size;
}

// Address: 0x0014F1E0
// Status: matching
// As LoadTextureLevel, for a volume texture, which is not compressed here.
static HRESULT LoadVolumeLevel(TextureDesc * desc, D3DVolumeTexture * texture, DWORD format, UINT level,
		BYTE * * source) {
	DWORD kind = desc->flags & eTEXTURE_SOURCEMASK;
	D3DLOCKED_BOX box;
	HRESULT hr = texture->LockBox(level, &box, NULL, 0);
	if (hr >= 0) {
		UINT width = (desc->dimensions & 0xFFFF) >> level;
		UINT depth = desc->height >> level;
		if (depth == 0) {
			depth = 1;
		}
		UINT size = LevelSize(width, desc->flags) * depth;
		if (kind & eTEXTURE_FILE) {
			if (desc->flags & (eTEXTURE_COMPRESSED | eTEXTURE_SWIZZLED | eTEXTURE_LINEAR)) {
				ReadFromFile((HANDLE)desc->data, box.pBits, size);
				return 0;
			}
			void * mem = GlobalAlloc(GPTR, size + 32);
			if (mem != NULL) {
				BYTE * aligned = (BYTE *)(((DWORD)mem + 31) & ~31);
				ReadFromFile((HANDLE)desc->data, aligned, size);
				SwizzleLevel((BYTE *)box.pBits, aligned, width, desc->flags, depth);
				GlobalFree(mem);
				return 0;
			}
			return E_OUTOFMEMORY;
		}
		if (kind & eTEXTURE_DEVICELAYOUT) {
			memcpy(box.pBits, *source, size);
		} else if (desc->flags & (eTEXTURE_COMPRESSED | eTEXTURE_SWIZZLED | eTEXTURE_LINEAR)) {
			memcpy(box.pBits, *source, size);
		} else {
			SwizzleLevel((BYTE *)box.pBits, *source, width, desc->flags, depth);
		}
		*source += size;
		return 0;
	}
	return hr;
}

// Address: 0x0014F340
// Status: matching
// Finds the depth buffer of this size and format, or makes one in a tile of its own, behind the last one in the memory for
// their compression. With antialiasing (the back buffer twice the size of the front buffer) it isn't compressed. An
// original defect: without memory for it the surface is lost.
static HRESULT CreateDepthSurface(UINT width, UINT height, UINT format, D3DSurface * * out, TiledSurface * table) {
	int doubled = 0;
	D3DSurface * back = NULL;
	D3DDevice_GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &back);
	if (back != NULL) {
		back->Release();
		D3DSurface * front = NULL;
		D3DDevice_GetBackBuffer(-1, D3DBACKBUFFER_TYPE_MONO, &front);
		if (front != NULL) {
			front->Release();
			D3DSURFACE_DESC desc;
			D3DSURFACE_DESC frontDesc;
			back->GetDesc(&desc);
			front->GetDesc(&frontDesc);
			if (desc.Width == frontDesc.Width * 2 && desc.Height == frontDesc.Height * 2) {
				doubled = 1;
			}
		}
	}
	for (UINT i = 2; i < 8; i++) {
		if (table[i].size == width && table[i].size == height && table[i].format == format) {
			*out = table[i].surface;
			table[i].refCount++;
			return 0;
		}
	}
	D3DSurface * surface = new D3DSurface;
	XGSetSurfaceHeader(width, height, (D3DFORMAT)format, surface, 0, 0);
	UINT bytes = (format == D3DFMT_LIN_D16) ? 2 : 4;
	PVOID memory = D3D_AllocContiguousMemory(bytes * width * height, D3DTILE_ALIGNMENT);
	if (memory != NULL) {
		surface->Register(memory);
		*out = surface;
		// The free tile with the lowest number; tiles 0 and 1 are those of the frame buffers.
		DWORD index = 0;
		for (UINT i = 2; i < 8; i++) {
			D3DTILE tile;
			memset(&tile, 0, sizeof(tile));
			D3DDevice_GetTile(i, &tile);
			if (tile.pMemory == NULL) {
				index = i;
				break;
			}
		}
		if (index != 0) {
			D3DDevice_SetTile(index, NULL);
			D3DSURFACE_DESC surfaceDesc;
			memset(&surfaceDesc, 0, sizeof(surfaceDesc));
			surface->GetDesc(&surfaceDesc);
			D3DTILE best;
			memset(&best, 0, sizeof(best));
			D3DDevice_GetTile(1, &best);
			for (UINT i = 2; i < 8; i++) {
				D3DTILE tile;
				memset(&tile, 0, sizeof(tile));
				D3DDevice_GetTile(i, &tile);
				if (tile.pMemory != NULL && tile.ZStartTag > best.ZStartTag) {
					best = tile;
				}
			}
			D3DTILE newTile;
			memset(&newTile, 0, sizeof(newTile));
			newTile.Flags = D3DTILE_FLAGS_ZBUFFER | D3DTILE_FLAGS_ZCOMPRESS | ((format == D3DFMT_LIN_D16)
					? D3DTILE_FLAGS_Z16BITS : D3DTILE_FLAGS_Z32BITS);
			if (doubled) {
				newTile.Flags &= ~D3DTILE_FLAGS_ZCOMPRESS;
			}
			newTile.Pitch = surfaceDesc.Size / surfaceDesc.Height;
			newTile.Size = surfaceDesc.Size;
			newTile.pMemory = memory;
			newTile.ZOffset = 0;
			newTile.ZStartTag = ((best.Size >> 6) + best.ZStartTag + 255) & ~255;
			D3DDevice_SetTile(index, &newTile);
			table[index].size = surfaceDesc.Width;
			table[index].format = format;
			table[index].surface = surface;
			table[index].refCount = 1;
			return 0;
		}
		D3D_FreeContiguousMemory(memory);
		delete surface;
		*out = NULL;
		return E_FAIL;
	}
	*out = NULL;
	return E_OUTOFMEMORY;
}

// Address: 0x0014F640
// Status: matching
void CMGameGL::FreeTexture(UINT index) {
	if (g_textures[index] != NULL) {
		if (!IsVolumeTexture(index)) {
			while (g_textures[index]->Release() != 0) {
			}
			g_textures[index] = NULL;
		} else {
			while (((D3DVolumeTexture *)g_textures[index])->Release() != 0) {
			}
			g_textures[index] = NULL;
		}
	}
	if (g_depthSurfaces[index] != NULL) {
		ReleaseTile(g_tiles, g_depthSurfaces[index]);
		g_depthSurfaces[index] = NULL;
	}
}

// Address: 0x0014F6D0
// Status: matching
// -1 frees all.
void __stdcall CMGameGL::FreeTextures(int index) {
	if (index == -1) {
		for (UINT i = 0; i < g_textureCount; i++) {
			FreeTexture(i);
		}
	} else if ((UINT)index < g_textureCount) {
		FreeTexture(index);
	}
}

// Address: 0x0014F720
// Status: matching
// Makes the texture of a slot. With eTEXTURE_TOMEMORY slot is an address, the levels are written there and the result is
// their size. Volume textures, render targets and empty textures have their own arms.
HRESULT __stdcall CMGameGL::LoadTexture(UINT slot, TextureDesc * desc) {
	int sourceFormat;
	int format;
	UINT levels;
	HRESULT hr;
	DWORD kind;
	DWORD type;
	sourceFormat = -1;
	format = -1;
	hr = ChooseTextureFormats(slot, desc, &sourceFormat, &format);
	if (hr >= 0) {
		kind = desc->flags & eTEXTURE_SOURCEMASK;
		if (kind != eTEXTURE_TOMEMORY) {
			FreeTexture(slot);
		}
		type = desc->flags & eTEXTURE_TYPEMASK;
		if ((type & (eTEXTURE_VOLUME | eTEXTURE_RENDERTARGET | eTEXTURE_EMPTY)) == 0) {
			if (type & eTEXTURE_LEVELS) {
				levels = desc->levels;
			} else {
				levels = 1;
			}
			if (kind != eTEXTURE_TOMEMORY) {
				D3DTexture * texture = NULL;
				hr = D3DDevice_CreateTexture(desc->dimensions, desc->dimensions, levels, 0, (D3DFORMAT)format,
						D3DPOOL_DEFAULT, &texture);
				if (hr >= 0) {
					BYTE * source = (BYTE *)desc->data;
					for (UINT i = 0; i < levels; i++) {
						LoadTextureLevel(desc, texture, sourceFormat, i, &source, -1);
					}
					g_textures[slot] = texture;
					return hr;
				}
			} else if (slot & 0xFFFF0000) {
				HRESULT size = 0;
				BYTE * faceSource = (BYTE *)desc->data;
				BYTE * dest = (BYTE *)slot;
				for (UINT i = 0; i < levels; i++) {
					size += LoadTextureLevel(desc, &dest, sourceFormat, i, &faceSource, format);
				}
				return size;
			} else {
				hr = E_INVALIDARG;
			}
		} else if (type & eTEXTURE_VOLUME) {
			UINT volumeLevels = (type & eTEXTURE_LEVELS) ? desc->levels : 1;
			UINT depth = desc->height != 0 ? desc->height : 1;
			D3DVolumeTexture * texture = NULL;
			hr = D3DDevice_CreateVolumeTexture(desc->width, desc->width, depth, volumeLevels, 0, (D3DFORMAT)format,
					D3DPOOL_DEFAULT, &texture);
			if (hr >= 0) {
				BYTE * source = (BYTE *)desc->data;
				for (UINT i = 0; i < volumeLevels; i++) {
					LoadVolumeLevel(desc, texture, sourceFormat, i, &source);
				}
				g_textures[slot] = (D3DTexture *)texture;
			}
		} else if (type & eTEXTURE_EMPTY) {
			D3DTexture * texture = NULL;
			hr = D3DDevice_CreateTexture(desc->dimensions, desc->dimensions, 1, 0, (D3DFORMAT)format, D3DPOOL_DEFAULT,
					&texture);
			if (hr >= 0) {
				g_textures[slot] = texture;
			}
		} else if (type & eTEXTURE_RENDERTARGET) {
			D3DSURFACE_DESC backDesc;
			D3DSurface * stencil;
			D3DTexture * depthTexture = NULL;
			DWORD depthFormat = backBufferFormat;
			D3DSurface * back;
			if (desc->flags & eTEXTURE_FORMATMASK) {
				depthFormat = FormatFromIndex(desc->flags & eTEXTURE_FORMATMASK, 1);
			}
			hr = D3DDevice_CreateTexture(desc->dimensions, desc->dimensions, 1, D3DUSAGE_RENDERTARGET,
					(D3DFORMAT)depthFormat, D3DPOOL_DEFAULT, &depthTexture);
			if (hr >= 0) {
				hr = Direct3D::CheckDeviceFormat(0, D3DDEVTYPE_HAL, (D3DFORMAT)backBufferFormat, D3DUSAGE_RENDERTARGET,
						D3DRTYPE_TEXTURE, (D3DFORMAT)depthFormat);
				if (hr >= 0) {
					back = NULL;
					D3DDevice_GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &back);
					back->GetDesc(&backDesc);
					UINT width = backDesc.Width;
					UINT height = backDesc.Height;
					if (desc->dimensions > width || desc->dimensions > height) {
						hr = Direct3D::CheckDepthStencilMatch(0, D3DDEVTYPE_HAL, (D3DFORMAT)backBufferFormat,
								(D3DFORMAT)backBufferFormat, (D3DFORMAT)depthStencilFormat);
						if (hr >= 0) {
							stencil = NULL;
							hr = CreateDepthSurface(desc->dimensions, desc->dimensions, depthStencilFormat, &stencil,
									g_tiles);
							if (hr >= 0) {
								g_depthSurfaces[slot] = stencil;
							}
						}
					}
					if (hr >= 0) {
						g_textures[slot] = depthTexture;
					}
				}
			}
		}
	}
	return hr;
}
