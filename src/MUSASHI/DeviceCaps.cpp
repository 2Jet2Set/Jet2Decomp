/* JSRF Decompilation: MUSASHI/DeviceCaps.cpp
What the graphics hardware can do, the drawing functions that the buffers share, and the packing of colours.
*/

#include "fold_DeviceCaps.h"
#include "GraphicsInitialize.hpp"

// Address: 0x001554F0
// Status: matching
HRESULT __stdcall CountDisplayMode(D3DDISPLAYMODE * mode, UINT index, void * context) {
	++*(UINT *)context;
	return 0;
}

// Address: 0x00155500
// Status: matching
// Packs a display mode into a word: width, height and the depth in bits. An original defect: every mode goes into the same
// word, the first one of the list.
HRESULT __stdcall PackDisplayMode(D3DDISPLAYMODE * mode, UINT index, void * context) {
	DWORD value = (mode->Height & 0xFFF) | (mode->Width << 12);
	value <<= 8;
	if (mode->Format == D3DFMT_LIN_X8R8G8B8) *(DWORD *)context = value | 0x20;
	else *(DWORD *)context = value | 0x10;
	return 0;
}

// Address: 0x00155540
// Status: matching
void __stdcall CMGameGL::FreeCapabilities(void * allocation) {
	if (allocation != NULL && allocation != (void *)-1) GlobalFree(allocation);
}


// Address: 0x00155560
// Status: matching
// Whether the device can do what query asks for, value being the constant of Direct3D meant; for some queries the
// capability itself.
UINT __stdcall CMGameGL::QueryCaps(D3DCAPS8 * caps, UINT query, UINT value) {
	if (caps != NULL && caps != (D3DCAPS8 *)-1) {
		UINT i;
		DWORD flags;
		switch (query) {
		case eCAPS_DISPLAYMODE:
			{
				MGLCaps * list = (MGLCaps *)caps;
				for (i = 0; i < list->modeCount; i++) {
					if (list->modes[i] == value) return 1;
				}
			}
			break;
		case eCAPS_FULLSCREENGAMMA: return (caps->Caps2 & D3DCAPS2_FULLSCREENGAMMA) != 0;
		case eCAPS_HWTRANSFORMANDLIGHT: return (caps->DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) != 0;
		case eCAPS_NPATCHES: return (caps->DevCaps & D3DDEVCAPS_NPATCHES) != 0;
		case eCAPS_CULL:
			for (i = 0; i < 3; i++) {
				if (value == g_cullCapBits[i].value) return (g_cullCapBits[i].mask & caps->PrimitiveMiscCaps) != 0;
			}
			return 0;
		case eCAPS_MASKZ: return (caps->PrimitiveMiscCaps & D3DPMISCCAPS_MASKZ) != 0;
		case eCAPS_DITHER: return caps->RasterCaps & D3DPRASTERCAPS_DITHER;
		case eCAPS_FOGTABLE: return (caps->RasterCaps & D3DPRASTERCAPS_FOGTABLE) != 0;
		case eCAPS_WBUFFER: return (caps->RasterCaps & D3DPRASTERCAPS_WBUFFER) != 0;
		case eCAPS_ZCMP:
			for (i = 0; i < 8; i++) {
				if (value == g_compareCapBits[i].value) return (g_compareCapBits[i].mask & caps->ZCmpCaps) != 0;
			}
			return 0;
		case eCAPS_SRCBLEND:
		case eCAPS_DESTBLEND:
			if (query == eCAPS_SRCBLEND) flags = caps->SrcBlendCaps;
			else flags = caps->DestBlendCaps;
			for (i = 0; i < 10; i++) {
				if (value == g_blendCapBits[i].value) return (g_blendCapBits[i].mask & flags) != 0;
			}
			return 0;
		case eCAPS_TEXTUREALPHA: return (caps->TextureCaps & D3DPTEXTURECAPS_ALPHA) != 0;
		case eCAPS_CUBEMAP: return (caps->TextureCaps & D3DPTEXTURECAPS_CUBEMAP) != 0;
		case eCAPS_MIPMAP: return (caps->TextureCaps & D3DPTEXTURECAPS_MIPMAP) != 0;
		case eCAPS_VOLUMEMAP: return (caps->TextureCaps & D3DPTEXTURECAPS_VOLUMEMAP) != 0;
		case eCAPS_PROJECTED: return (caps->TextureCaps & D3DPTEXTURECAPS_PROJECTED) != 0;
		case eCAPS_MAGFLINEAR: return (caps->TextureFilterCaps & D3DPTFILTERCAPS_MAGFLINEAR) != 0;
		case eCAPS_MIPFPOINT: return (caps->TextureFilterCaps & D3DPTFILTERCAPS_MIPFPOINT) != 0;
		case eCAPS_TEXTUREFILTER:
			for (i = 0; i < 4; i++) {
				if (value == g_textureFilterCapBits[i].value) {
					return (g_textureFilterCapBits[i].mask & caps->TextureFilterCaps) != 0;
				}
			}
			return 0;
		case eCAPS_MIPFLINEAR: return (caps->TextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR) != 0;
		case eCAPS_VOLUMEMAGFLINEAR: return (caps->VolumeTextureFilterCaps & D3DPTFILTERCAPS_MAGFLINEAR) != 0;
		case eCAPS_VOLUMEMIPFPOINT: return (caps->VolumeTextureFilterCaps & D3DPTFILTERCAPS_MIPFPOINT) != 0;
		case eCAPS_VOLUMEMIPFLINEAR: return (caps->VolumeTextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR) != 0;
		case eCAPS_TEXTUREADDRESS:
		case eCAPS_VOLUMETEXTUREADDRESS:
			if (query == eCAPS_TEXTUREADDRESS) {
				flags = caps->TextureAddressCaps;
				DWORD mode = value & 0x300; // u or v alone needs a bit of its own
				if ((mode == 0x100 || mode == 0x200) && (flags & D3DPTADDRESSCAPS_INDEPENDENTUV) == 0) return 0;
			} else {
				flags = caps->VolumeTextureAddressCaps;
			}
			value &= ~eADDRESSMODE_AXES;
			for (i = 0; i < 3; i++) {
				if (value == g_addressCapBits[i].value) return (g_addressCapBits[i].mask & flags) != 0;
			}
			return 0;
		case eCAPS_MAXTEXTUREWIDTH: return caps->MaxTextureWidth;
		case eCAPS_MAXVOLUMEEXTENT: return caps->MaxVolumeExtent;
		case eCAPS_MAXTEXTUREREPEAT: return caps->MaxTextureRepeat;
		case eCAPS_STENCILOP:
			for (i = 0; i < 8; i++) {
				if (value == g_stencilOpCapBits[i].value) return (g_stencilOpCapBits[i].mask & caps->StencilCaps) != 0;
			}
			return 0;
		case eCAPS_TEXTUREOP:
			for (i = 0; i < 26; i++) {
				if (value == g_textureOpCapBits[i].value) return (g_textureOpCapBits[i].mask & caps->TextureOpCaps) != 0;
			}
			return 0;
		case eCAPS_MAXSIMULTANEOUSTEXTURES: return caps->MaxSimultaneousTextures;
		case eCAPS_MAXVERTEXBLENDMATRICES: return caps->MaxVertexBlendMatrices;
		case eCAPS_MAXVERTEXBLENDMATRIXINDEX: return caps->MaxVertexBlendMatrixIndex;
		case eCAPS_MAXACTIVELIGHTS: return caps->MaxActiveLights;
		case eCAPS_MAXPRIMITIVECOUNT: return caps->MaxPrimitiveCount;
		case eCAPS_MAXVERTEXINDEX: return caps->MaxVertexIndex;
		case eCAPS_TWEENING: return (caps->VertexProcessingCaps & D3DVTXPCAPS_TWEENING) != 0;
		case eCAPS_POINTSIZE:
			if (caps->MaxPointSize > 1.0f) return 1;
			break;
		case eCAPS_MAXSTREAMS: return caps->MaxStreams;
		case eCAPS_MAXSTREAMSTRIDE: return caps->MaxStreamStride;
		case eCAPS_VERTEXSHADERVERSION: return caps->VertexShaderVersion & 0xFFFF;
		case eCAPS_PIXELSHADERVERSION: return caps->PixelShaderVersion & 0xFFFF;
		case eCAPS_DIRECTIONALLIGHTS: return caps->VertexProcessingCaps & D3DVTXPCAPS_DIRECTIONALLIGHTS;
		case eCAPS_POSITIONALLIGHTS: return caps->VertexProcessingCaps & D3DVTXPCAPS_POSITIONALLIGHTS;
		case eCAPS_MATERIALSOURCE7: return caps->VertexProcessingCaps & D3DVTXPCAPS_MATERIALSOURCE7;
		case eCAPS_TEXGEN: return caps->VertexProcessingCaps & D3DVTXPCAPS_TEXGEN;
		}
	}
	return 0;
}

// Address: 0x001559D0
// Status: matching
// Quality: stand-in (volatile, see note)
// The volatile read keeps the load of the context ahead of the loop.
// Calls back for each display mode in one of the three formats that the game takes. A callback that fails ends it.
HRESULT __cdecl EnumerateDisplayModes(IDirect3D8 * direct3D, AdapterModeCallback callback, void * context) {
	void * userContext = *(void * volatile *)&context;
	UINT found = 0;
	UINT count = direct3D->GetAdapterModeCount(D3DADAPTER_DEFAULT);
	for (UINT mode = 0; mode < count; mode++) {
		D3DDISPLAYMODE info;
		memset(&info, 0, sizeof(info));
		if (direct3D->EnumAdapterModes(D3DADAPTER_DEFAULT, mode, &info) >= 0
			&& (info.Format == D3DFMT_LIN_X8R8G8B8 || info.Format == D3DFMT_LIN_R5G6B5 ||
					info.Format == D3DFMT_LIN_X1R5G5B5)) {
			if (callback(&info, found, userContext) < 0) return E_FAIL;
			found++;
		}
	}
	return 0;
}

// Address: 0x00155A60
// Status: matching
// The capabilities of the device, before there is one: FreeCapabilities frees them. -1 when there is a Direct3D already.
MGLCaps * __stdcall CMGameGL::getCapabilities(DWORD unused) {
	if (g_direct3D == NULL) {
		MGLCaps * result = NULL;
		g_direct3D = Direct3DCreate8(D3D_SDK_VERSION);
		if (g_direct3D != NULL) {
			UINT count = 0;
			EnumerateDisplayModes(g_direct3D, CountDisplayMode, &count);
			if (count != 0) {
				MGLCaps * caps = (MGLCaps *)GlobalAlloc(GPTR, count * 4 + sizeof(MGLCaps));
				if (caps != NULL) {
					EnumerateDisplayModes(g_direct3D, PackDisplayMode, caps->modes);
					caps->modeCount = count;
					if (g_direct3D->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, caps) >= 0) result = caps;
					else GlobalFree(caps);
				}
			}
			g_direct3D = NULL;
		}
		return result != NULL ? result : (MGLCaps *)-1;
	}
	return (MGLCaps *)-1;
}


// Address: 0x00155B20
// Status: matching
HRESULT __stdcall CBufferBase::SetStreamSource(UINT stream) {
	D3DDevice_SetStreamSource(stream, this->vertexBuffer, this->vertexSize);
	return 0;
}

// Address: 0x00155B40
// Status: matching
// Selects the buffer's vertex format, unless a shader is selected.
HRESULT __stdcall CBufferBase::SelectVertexShader() {
	if (g_selectedShader == 0) {
		if (g_currentShader != this->vertexFormat) {
			D3DDevice_SetVertexShader(this->vertexFormat);
			g_currentShader = this->vertexFormat;
		}
		return 0;
	}
	return 1;
}

// Address: 0x00155B80
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferStrip() {
	UINT triangles = this->vertexCount - 2;
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_TRIANGLESTRIP, 0, triangles + 2);
	return 0;
}

// Address: 0x00155BC0
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferTriangles() {
	UINT triangles = this->vertexCount / 3;
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_TRIANGLELIST, 0, triangles * 3);
	return 0;
}

// Address: 0x00155C00
// Status: matching
HRESULT __stdcall CBufferBase::DrawTriangleStrip(UINT triangles) {
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_TRIANGLESTRIP, 0, triangles + 2);
	return 0;
}

// Address: 0x00155C30
// Status: matching
HRESULT __stdcall CBufferBase::DrawTriangleList(UINT triangles) {
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_TRIANGLELIST, 0, triangles * 3);
	return 0;
}

// Address: 0x00155C70
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferQuads() {
	g_perfCounters->frameTriangleCnt += this->vertexCount >> 2;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_QUADLIST, 0, this->vertexCount);
	return 0;
}

// Address: 0x00155CB0
// Status: matching
HRESULT __stdcall CBufferBase::DrawQuadList(UINT quads) {
	g_perfCounters->frameTriangleCnt += quads;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_QUADLIST, 0, quads * 4);
	return 0;
}

// Address: 0x00155CE0
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferLineStrip() {
	UINT lines = this->vertexCount - 1;
	g_perfCounters->frameTriangleCnt += lines;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_LINESTRIP, 0, lines + 1);
	return 0;
}

// Address: 0x00155D20
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferLines() {
	UINT lines = this->vertexCount >> 1;
	g_perfCounters->frameTriangleCnt += lines;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_LINELIST, 0, lines * 2);
	return 0;
}

// Address: 0x00155D60
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferPoints() {
	UINT points = this->vertexCount;
	g_perfCounters->frameTriangleCnt += points;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_POINTLIST, 0, points);
	return 0;
}

// Address: 0x00155DA0
// Status: matching
HRESULT __stdcall CBufferBase::DrawLineStrip(UINT lines) {
	g_perfCounters->frameTriangleCnt += lines;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_LINESTRIP, 0, lines + 1);
	return 0;
}

// Address: 0x00155DD0
// Status: matching
HRESULT __stdcall CBufferBase::DrawLineList(UINT lines) {
	g_perfCounters->frameTriangleCnt += lines;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_LINELIST, 0, lines * 2);
	return 0;
}

// Address: 0x00155E00
// Status: matching
HRESULT __stdcall CBufferBase::DrawPointList(UINT points) {
	g_perfCounters->frameTriangleCnt += points;
	g_perfCounters->drawCallCount++;
	D3DDevice_DrawVertices(D3DPT_POINTLIST, 0, points);
	return 0;
}

// Address: 0x00155E30
// Status: matching
HRESULT __stdcall CBufferBase::LockVertices(BYTE * * data, DWORD flags) {
	this->vertexBuffer->Lock(0, 0, data, flags);
	return 0;
}

// Address: 0x00155E50
// Status: matching
// 0 when the buffer isn't there
DWORD __stdcall CBufferBase::GetBufferProperty(UINT query) {
	switch (query) {
	case eBUFFERPROPERTY_FORMAT: return this->vertexFormat;
	case eBUFFERPROPERTY_STRIDE: return this->vertexSize;
	case eBUFFERPROPERTY_VERTEXCOUNT: if (this->vertexBuffer != NULL) return this->vertexCount; break;
	case eBUFFERPROPERTY_INDEXCOUNT: if (this->indexBuffer != NULL) return this->indexCount; break;
	case eBUFFERPROPERTY_VERTEXBUFFER:
		if (this->vertexBuffer != NULL) {
			this->vertexBuffer->AddRef();
			return (DWORD)this->vertexBuffer;
		}
		break;
	case eBUFFERPROPERTY_INDEXBUFFER:
		if (this->indexBuffer != NULL) {
			this->indexBuffer->AddRef();
			return (DWORD)this->indexBuffer;
		}
		break;
	}
	return 0;
}

// Where the device keeps the indices of the buffer that is set
#define MGL_INDEX_DATA (D3D__IndexData)

// Address: 0x00155EF0
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferIndexedTriangles() {
	UINT triangles = this->triangleCount;
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_SetIndices(this->indexBuffer, 0);
	D3DDevice_DrawIndexedVertices(D3DPT_TRIANGLELIST, triangles * 3, MGL_INDEX_DATA);
	return 0;
}

// Address: 0x00155F40
// Status: matching
HRESULT __stdcall CBufferBase::DrawIndexedTriangleList(UINT triangles, UINT firstIndex) {
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_SetIndices(this->indexBuffer, 0);
	D3DDevice_DrawIndexedVertices(D3DPT_TRIANGLELIST, triangles * 3, MGL_INDEX_DATA + firstIndex);
	return 0;
}

// Address: 0x00155F90
// Status: matching
HRESULT __stdcall CBufferBase::DrawBufferIndexedStrip() {
	UINT triangles = this->indexCount - 2;
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_SetIndices(this->indexBuffer, 0);
	D3DDevice_DrawIndexedVertices(D3DPT_TRIANGLESTRIP, triangles + 2, MGL_INDEX_DATA);
	return 0;
}

// Address: 0x00155FE0
// Status: matching
HRESULT __stdcall CBufferBase::DrawIndexedTriangleStrip(UINT triangles, UINT firstIndex) {
	g_perfCounters->frameTriangleCnt += triangles;
	g_perfCounters->drawCallCount++;
	D3DDevice_SetIndices(this->indexBuffer, 0);
	D3DDevice_DrawIndexedVertices(D3DPT_TRIANGLESTRIP, triangles + 2, MGL_INDEX_DATA + firstIndex);
	return 0;
}

// Address: 0x00156030
// Status: matching
HRESULT __stdcall CBufferBase::GetIndexData(WORD * * data, DWORD unused) {
	*data = (WORD *)this->indexBuffer->Data;
	return 0;
}

// Address: 0x00156050
// Status: matching
// The D3DCOLOR of a colour from 0 to 1, whose w is the alpha
DWORD CColourPacker::PackColour(D3DVECTOR4 * v) {
	int x = rint(v->x * 255.0f);
	int y = rint(v->y * 255.0f);
	int z = rint(v->z * 255.0f);
	int w = rint(v->w * 255.0f);
	return (((w << 8 | x) << 8 | y) << 8) | z;
}

// Address: 0x001560C0
// Status: matching
// The same without an alpha
DWORD CColourPacker::PackColourRGB(D3DVECTOR * v) {
	int x = rint(v->x * 255.0f);
	int y = rint(v->y * 255.0f);
	int z = rint(v->z * 255.0f);
	return z | (x << 8 | y) << 8;
}

// Address: 0x0022E7C0
CapBit g_textureOpCapBits[26] = {
	{ D3DTEXOPCAPS_ADD, D3DTOP_ADD },
	{ D3DTEXOPCAPS_ADDSIGNED, D3DTOP_ADDSIGNED },
	{ D3DTEXOPCAPS_ADDSIGNED2X, D3DTOP_ADDSIGNED2X },
	{ D3DTEXOPCAPS_ADDSMOOTH, D3DTOP_ADDSMOOTH },
	{ D3DTEXOPCAPS_BLENDCURRENTALPHA, D3DTOP_BLENDCURRENTALPHA },
	{ D3DTEXOPCAPS_BLENDDIFFUSEALPHA, D3DTOP_BLENDDIFFUSEALPHA },
	{ D3DTEXOPCAPS_BLENDFACTORALPHA, D3DTOP_BLENDFACTORALPHA },
	{ D3DTEXOPCAPS_BLENDTEXTUREALPHA, D3DTOP_BLENDTEXTUREALPHA },
	{ D3DTEXOPCAPS_BLENDTEXTUREALPHAPM, D3DTOP_BLENDTEXTUREALPHAPM },
	{ D3DTEXOPCAPS_BUMPENVMAP, D3DTOP_BUMPENVMAP },
	{ D3DTEXOPCAPS_BUMPENVMAPLUMINANCE, D3DTOP_BUMPENVMAPLUMINANCE },
	{ D3DTEXOPCAPS_DISABLE, D3DTOP_DISABLE },
	{ D3DTEXOPCAPS_DOTPRODUCT3, D3DTOP_DOTPRODUCT3 },
	{ D3DTEXOPCAPS_LERP, D3DTOP_LERP },
	{ D3DTEXOPCAPS_MODULATE, D3DTOP_MODULATE },
	{ D3DTEXOPCAPS_MODULATE2X, D3DTOP_MODULATE2X },
	{ D3DTEXOPCAPS_MODULATE4X, D3DTOP_MODULATE4X },
	{ D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR, D3DTOP_MODULATEALPHA_ADDCOLOR },
	{ D3DTEXOPCAPS_MODULATECOLOR_ADDALPHA, D3DTOP_MODULATECOLOR_ADDALPHA },
	{ D3DTEXOPCAPS_MODULATEINVALPHA_ADDCOLOR, D3DTOP_MODULATEINVALPHA_ADDCOLOR },
	{ D3DTEXOPCAPS_MODULATEINVCOLOR_ADDALPHA, D3DTOP_MODULATEINVCOLOR_ADDALPHA },
	{ D3DTEXOPCAPS_MULTIPLYADD, D3DTOP_MULTIPLYADD },
	{ D3DTEXOPCAPS_PREMODULATE, D3DTOP_PREMODULATE },
	{ D3DTEXOPCAPS_SELECTARG1, D3DTOP_SELECTARG1 },
	{ D3DTEXOPCAPS_SELECTARG2, D3DTOP_SELECTARG2 },
	{ D3DTEXOPCAPS_SUBTRACT, D3DTOP_SUBTRACT }
};

// Address: 0x0022E890
CapBit g_stencilOpCapBits[8] = {
	{ D3DSTENCILCAPS_KEEP, D3DSTENCILOP_KEEP },
	{ D3DSTENCILCAPS_ZERO, D3DSTENCILOP_ZERO },
	{ D3DSTENCILCAPS_REPLACE, D3DSTENCILOP_REPLACE },
	{ D3DSTENCILCAPS_INCRSAT, D3DSTENCILOP_INCRSAT },
	{ D3DSTENCILCAPS_DECRSAT, D3DSTENCILOP_DECRSAT },
	{ D3DSTENCILCAPS_INVERT, D3DSTENCILOP_INVERT },
	{ D3DSTENCILCAPS_INCR, D3DSTENCILOP_INCR },
	{ D3DSTENCILCAPS_DECR, D3DSTENCILOP_DECR }
};

// Address: 0x0022E8D0
CapBit g_addressCapBits[3] = {
	{ D3DPTADDRESSCAPS_CLAMP, eADDRESSMODE_CLAMP },
	{ D3DPTADDRESSCAPS_WRAP, eADDRESSMODE_WRAP },
	{ D3DPTADDRESSCAPS_MIRROR, eADDRESSMODE_MIRROR }
};

// Address: 0x0022E8E8
CapBit g_textureFilterCapBits[4] = {
	{ D3DPTFILTERCAPS_MAGFPOINT, 0 },
	{ D3DPTFILTERCAPS_MAGFLINEAR, 1 },
	{ D3DPTFILTERCAPS_MAGFAFLATCUBIC, 3 },
	{ D3DPTFILTERCAPS_MAGFGAUSSIANCUBIC, 4 }
};

// Address: 0x0022E908
CapBit g_blendCapBits[10] = {
	{ D3DPBLENDCAPS_ZERO, D3DBLEND_ZERO },
	{ D3DPBLENDCAPS_ONE, D3DBLEND_ONE },
	{ D3DPBLENDCAPS_SRCCOLOR, D3DBLEND_SRCCOLOR },
	{ D3DPBLENDCAPS_INVSRCCOLOR, D3DBLEND_INVSRCCOLOR },
	{ D3DPBLENDCAPS_SRCALPHA, D3DBLEND_SRCALPHA },
	{ D3DPBLENDCAPS_INVSRCALPHA, D3DBLEND_INVSRCALPHA },
	{ D3DPBLENDCAPS_DESTCOLOR, D3DBLEND_DESTCOLOR },
	{ D3DPBLENDCAPS_INVDESTCOLOR, D3DBLEND_INVDESTCOLOR },
	{ D3DPBLENDCAPS_DESTALPHA, D3DBLEND_DESTALPHA },
	{ D3DPBLENDCAPS_INVDESTALPHA, D3DBLEND_INVDESTALPHA }
};

// Address: 0x0022E958
CapBit g_compareCapBits[8] = {
	{ D3DPCMPCAPS_ALWAYS, D3DCMP_ALWAYS },
	{ D3DPCMPCAPS_EQUAL, D3DCMP_EQUAL },
	{ D3DPCMPCAPS_GREATER, D3DCMP_GREATER },
	{ D3DPCMPCAPS_GREATEREQUAL, D3DCMP_GREATEREQUAL },
	{ D3DPCMPCAPS_LESS, D3DCMP_LESS },
	{ D3DPCMPCAPS_LESSEQUAL, D3DCMP_LESSEQUAL },
	{ D3DPCMPCAPS_NEVER, D3DCMP_NEVER },
	{ D3DPCMPCAPS_NOTEQUAL, D3DCMP_NOTEQUAL }
};

// Address: 0x0022E998
CapBit g_cullCapBits[3] = {
	{ D3DPMISCCAPS_CULLCCW, eCULLMODE_CCW },
	{ D3DPMISCCAPS_CULLCW, eCULLMODE_CW },
	{ D3DPMISCCAPS_CULLNONE, eCULLMODE_NONE }
};

// The counters the buffers count into; their constructors set it.
// Address: 0x002650EC
SGraphicsPerformanceCounters * g_perfCounters;
