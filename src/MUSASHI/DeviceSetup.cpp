/* JSRF Decompilation: MUSASHI/DeviceSetup.cpp
How CMGameGL makes the device and sets it up; the declarations and the sizes of vertex formats.
*/
#include "GraphicsInitialize.hpp"

// Address: 0x00156120
// Status: matching
// The alpha is a factor for the three colours. It is taken for a signed byte, and 0 for 1.
__declspec(naked) void __fastcall UnpackColourRGBScaled(D3DVECTOR * out, DWORD packed) {
	__asm {
		mov eax, 0xFF
		cvtsi2ss xmm4, eax
		mov eax, edx
		shr eax, 0x18
		test eax, eax
		jne alphaSet
		mov eax, 1
alphaSet:
		movsx eax, al
		rcpss xmm4, xmm4
		cvtsi2ss xmm3, eax
		mov eax, edx
		sar eax, 0x10
		and eax, 0xFF
		cvtsi2ss xmm0, eax
		mov eax, edx
		sar eax, 8
		and edx, 0xFF
		and eax, 0xFF
		mulss xmm3, xmm4
		cvtsi2ss xmm2, edx
		cvtsi2ss xmm1, eax
		mulss xmm0, xmm3
		mulss xmm1, xmm3
		mulss xmm2, xmm3
		movss dword ptr [ecx], xmm0
		movss dword ptr [ecx + 4], xmm1
		movss dword ptr [ecx + 8], xmm2
		ret
		ALIGN 16
	}
}

// Address: 0x00156190
// Status: matching
// Writes the declaration of a vertex shader for a flexible vertex format, the same for each stream; the numbers of the
// registers go on from one stream to the next. All texture coordinates have two floats.
HRESULT VertexDeclaration::WriteVertexDeclaration(DWORD format, DWORD * out, DWORD streams) {
	DWORD reg = 0;
	for (DWORD stream = 0; stream < streams; stream++) {
		*out++ = D3DVSD_STREAM(stream);
		switch (format & D3DFVF_POSITION_MASK) {
		case D3DFVF_XYZ:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
			break;
		case D3DFVF_XYZRHW:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT4);
			break;
		case D3DFVF_XYZB1:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
			if (format & eVERTEXFORMAT_LASTBETAPBYTE4) *out++ = D3DVSD_REG(reg++, D3DVSDT_PBYTE4);
			else *out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT1);
			break;
		case D3DFVF_XYZB2:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
			if (format & eVERTEXFORMAT_LASTBETAPBYTE4) {
				*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT1);
				*out++ = D3DVSD_REG(reg++, D3DVSDT_PBYTE4);
			} else {
				*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT2);
			}
			break;
		case D3DFVF_XYZB3:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
			if (format & eVERTEXFORMAT_LASTBETAPBYTE4) {
				*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT2);
				*out++ = D3DVSD_REG(reg++, D3DVSDT_PBYTE4);
			} else {
				*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
			}
			break;
		case D3DFVF_XYZB4:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
			if (format & eVERTEXFORMAT_LASTBETAPBYTE4) {
				*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
				*out++ = D3DVSD_REG(reg++, D3DVSDT_PBYTE4);
			} else {
				*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT4);
			}
			break;
		default:
			return E_INVALIDARG;
		}
		if (format & D3DFVF_NORMAL) *out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT3);
		if (format & D3DFVF_DIFFUSE) *out++ = D3DVSD_REG(reg++, D3DVSDT_D3DCOLOR);
		if (format & D3DFVF_SPECULAR) *out++ = D3DVSD_REG(reg++, D3DVSDT_D3DCOLOR);
		switch (format & D3DFVF_TEXCOUNT_MASK) {
		case D3DFVF_TEX4:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT2);
		case D3DFVF_TEX3:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT2);
		case D3DFVF_TEX2:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT2);
		case D3DFVF_TEX1:
			*out++ = D3DVSD_REG(reg++, D3DVSDT_FLOAT2);
		}
	}
	*out = D3DVSD_END();
	return 0;
}

// Address: 0x001563A0
// Status: matching
// The size of a vertex of the format, or 0x80070057
DWORD VertexFormat::GetVertexSize(DWORD format) {
	DWORD size;
	switch (format & D3DFVF_POSITION_MASK) {
	case D3DFVF_XYZ: size = 3; break;
	case D3DFVF_XYZRHW: size = 4; break;
	case D3DFVF_XYZB1: size = 4; break;
	case D3DFVF_XYZB2: size = 5; break;
	case D3DFVF_XYZB3: size = 6; break;
	case D3DFVF_XYZB4: size = 7; break;
	default: return E_INVALIDARG;
	}
	if (format & D3DFVF_NORMAL) size += 3;
	if (format & D3DFVF_DIFFUSE) size++;
	if (format & D3DFVF_SPECULAR) size++;
	DWORD sets = 0;
	switch (format & D3DFVF_TEXCOUNT_MASK) {
	case D3DFVF_TEX4: sets++;
	case D3DFVF_TEX3: sets++;
	case D3DFVF_TEX2: sets++;
	case D3DFVF_TEX1: sets++;
	}
	size <<= 2;
	for (DWORD i = 0; i < sets; i++) {
		switch ((format >> (16 + i * 2)) & 3) {
		case D3DFVF_TEXTUREFORMAT3: size += 12; break;
		case D3DFVF_TEXTUREFORMAT4: size += 16; break;
		case D3DFVF_TEXTUREFORMAT1: size += 4; break;
		default: size += 8; break;
		}
	}
	return size;
}

// Address: 0x001564A0
// Status: matching
void CMGameGL::ClearDefaultState() {
	this->ClearDefaultViewport();
}

// MGLCLASS as a caller may give it with a size of 0x40
struct MGLCLASSPushBuffer : MGLCLASS {
	DWORD pushBufferSize;      // 0x38
	DWORD pushBufferAlignment; // 0x3C
};

static inline DWORD FtoDW(float f) {
	return *(DWORD *)&f;
}

// Address: 0x001564B0
// Status: matching
// The depth test as params asks for it, no blending, no fog, no light, the stencil test off, the first texture times the
// colour of the vertices, and no transform. An original defect: the bump mapping of stage 1 is set twice, that of stage 0
// never.
HRESULT CMGameGL::SetDefaultState(MGLCLASS * params) {
	D3DDevice_SetRenderState(D3DRS_ZENABLE, params->depthEnabled);
	D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
	D3DDevice_SetRenderState(D3DRS_ZBIAS, 0);
	D3DDevice_SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
	D3DDevice_SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
	D3DDevice_SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	D3DDevice_SetRenderState(D3DRS_DITHERENABLE, TRUE);
	D3DDevice_SetRenderState(D3DRS_SPECULARENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_EDGEANTIALIAS, FALSE);
	D3DDevice_SetRenderState(D3DRS_VERTEXBLEND, D3DVBF_DISABLE);
	D3DDevice_SetRenderState(D3DRS_LIGHTING, FALSE);
	D3DDevice_SetRenderState(D3DRS_AMBIENT, 0);
	D3DDevice_SetRenderState(D3DRS_COLORVERTEX, TRUE);
	D3DDevice_SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
	D3DDevice_SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
	D3DDevice_SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1);
	if (g_caps.VertexProcessingCaps & D3DVTXPCAPS_MATERIALSOURCE7) {
		D3DDevice_SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_COLOR2);
	} else {
		D3DDevice_SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_COLOR1);
	}
	D3DDevice_SetRenderState(D3DRS_LOCALVIEWER, FALSE);
	D3DDevice_SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
	D3DDevice_SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	D3DDevice_SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	D3DDevice_SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFFFFFF);
	D3DDevice_SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
	D3DDevice_SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_ALPHAREF, 0);
	D3DDevice_SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	D3DDevice_SetRenderState(D3DRS_FOGENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_FOGCOLOR, 0xFFFFFF);
	D3DDevice_SetRenderState(D3DRS_RANGEFOGENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
	D3DDevice_SetRenderState(D3DRS_FOGDENSITY, FtoDW(1.0f));
	D3DDevice_SetRenderState(D3DRS_FOGSTART, FtoDW(100.0f));
	D3DDevice_SetRenderState(D3DRS_FOGEND, FtoDW(500.0f));
	D3DDevice_SetRenderState(D3DRS_STENCILENABLE, FALSE);
	if (params->stencilBuffer != 0) {
		D3DDevice_SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP);
		D3DDevice_SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP);
		D3DDevice_SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE);
		D3DDevice_SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
		D3DDevice_SetRenderState(D3DRS_STENCILREF, 0);
		D3DDevice_SetRenderState(D3DRS_STENCILMASK, 0xFFFFFFFF);
		D3DDevice_SetRenderState(D3DRS_STENCILWRITEMASK, 0xFFFFFFFF);
	}
	D3DDevice_SetRenderState(D3DRS_POINTSPRITEENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_POINTSCALEENABLE, FALSE);
	D3DDevice_SetRenderState(D3DRS_POINTSIZE, FtoDW(1.0f));
	if (this->pointSizeSupported != 0) {
		D3DDevice_SetRenderState(D3DRS_POINTSIZE_MIN, FtoDW(0.0f));
		D3DDevice_SetRenderState(D3DRS_POINTSIZE_MAX, FtoDW(g_caps.MaxPointSize));
		D3DDevice_SetRenderState(D3DRS_POINTSCALE_A, FtoDW(0.0f));
		D3DDevice_SetRenderState(D3DRS_POINTSCALE_B, FtoDW(0.0f));
		D3DDevice_SetRenderState(D3DRS_POINTSCALE_C, FtoDW(1.0f));
	}
	D3DDevice_SetRenderState(D3DRS_LINEWIDTH, FtoDW(1.0f));
	for (UINT stage = 0; stage < 4; stage++) {
		D3DDevice_SetTextureStageState(stage, D3DTSS_TEXCOORDINDEX, stage);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLOROP, D3DTOP_DISABLE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
		D3DDevice_SetTextureStageState(stage, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
		D3DDevice_SetTextureStageState(stage, D3DTSS_MIPFILTER, D3DTEXF_NONE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSU, D3DTADDRESS_WRAP);
		D3DDevice_SetTextureStageState(stage, D3DTSS_ADDRESSV, D3DTADDRESS_WRAP);
		if (this->bumpMapSupported != 0 && stage < 2) {
			D3DDevice_SetTextureStageState(1, D3DTSS_BUMPENVMAT00, FtoDW(1.0f));
			D3DDevice_SetTextureStageState(1, D3DTSS_BUMPENVMAT01, 0);
			D3DDevice_SetTextureStageState(1, D3DTSS_BUMPENVMAT10, 0);
			D3DDevice_SetTextureStageState(1, D3DTSS_BUMPENVMAT11, FtoDW(1.0f));
			D3DDevice_SetTextureStageState(1, D3DTSS_BUMPENVLSCALE, FtoDW(1.0f));
			D3DDevice_SetTextureStageState(1, D3DTSS_BUMPENVLOFFSET, 0);
		}
		D3DDevice_SetTextureStageState(stage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORKEYCOLOR, 0);
		D3DDevice_SetTextureStageState(stage, D3DTSS_COLORKEYOP, D3DTCOLORKEYOP_DISABLE);
	}
	D3DDevice_SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	D3DDevice_SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	D3DDevice_SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	D3DDevice_SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	D3DDevice_SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	D3DDevice_SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	for (UINT i = 0; i < 4; i++) {
		this->setTransform(i + 6, NULL);
	}
	this->setTransform(D3DTS_VIEW, NULL);
	for (UINT i = 2; i < 6; i++) {
		this->setTransform(i + D3DTS_TEXTURE0, NULL);
	}
	this->setTransform(D3DTS_VIEW, NULL);
	this->setTransform(D3DTS_PROJECTION, NULL);
	HRESULT result = this->ResetShadowColour(params);
	if (result < 0) {
		return result;
	}
	return 0;
}

// Address: 0x001569A0
// Status: matching
// The format of a display mode with the size and the depth of colour in params, or -1
int CMGameGL::FindDisplayFormat(MGLCLASS * params) {
	UINT count = g_direct3D->GetAdapterModeCount(0);
	D3DDISPLAYMODE mode;
	for (UINT i = 0; i < count; i++) {
		memset(&mode, 0, sizeof mode);
		if (g_direct3D->EnumAdapterModes(0, i, &mode) >= 0 && mode.Width == params->width && mode.Height == params->height) {
			if (params->colorBits == 32) {
				if (mode.Format == D3DFMT_LIN_X8R8G8B8) goto found;
			} else if (params->colorBits == 16) {
				if (mode.Format == D3DFMT_LIN_R5G6B5 || mode.Format == D3DFMT_LIN_X1R5G5B5) goto found;
			}
		}
	}
	return -1;
found:
	return mode.Format;
}

extern DWORD g_depthFormats[4];   // without and with stencil bits

// Address: 0x00156A30
// Status: matching
// The format of the depth buffer, with stencil bits if params asks for them, or -1; stencil tells whether it has them
int CMGameGL::FindDepthFormat(MGLCLASS * params, DWORD format, BOOL * stencil) {
	DWORD * formats = &g_depthFormats[1];
	if (params->stencilBuffer == 0) {
		formats = &g_depthFormats[0];
	}
	for (UINT i = 0; i < 1; i++) {
		if (Direct3D::CheckDeviceFormat(0, D3DDEVTYPE_HAL, (D3DFORMAT)format, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE,
				(D3DFORMAT)formats[i]) >= 0) {
			if (Direct3D::CheckDepthStencilMatch(0, D3DDEVTYPE_HAL, (D3DFORMAT)format, (D3DFORMAT)format,
					(D3DFORMAT)formats[i]) >= 0) {
				if (stencil != NULL) {
					*stencil = params->stencilBuffer != 0;
				}
				return formats[i];
			}
		}
	}
	return -1;
}


// Address: 0x00156AB0
// Status: matching
// Notes what the device can do, then makes it (create) or resets it, for the picture that the video settings of the console
// ask for. The push buffer's size must be a multiple of its alignment, a power of two.
HRESULT CMGameGL::CreateOrResetDevice(MGLCLASS * params, BOOL create) {
	memset(&g_caps, 0, sizeof g_caps);
	HRESULT hr = g_direct3D->GetDeviceCaps(0, D3DDEVTYPE_HAL, &g_caps);
	if (hr >= 0) {
		if (g_caps.MaxStreams != 0) {
			this->maxStreams = g_caps.MaxStreams;
		} else {
			this->maxStreams = 1;
		}
		if (g_caps.MaxPointSize > 1.0f) this->pointSizeSupported = 1;
		if (g_caps.VertexShaderVersion >= D3DVS_VERSION(1, 0)) this->vertexShadersSupported = 1;
		if (g_caps.PixelShaderVersion >= D3DPS_VERSION(1, 0)) this->pixelShadersSupported = 1;
		if (g_caps.MaxVertexBlendMatrixIndex >= 2) this->indexedVertexBlendSupported = 1;
		if (g_caps.TextureOpCaps & (D3DTEXOPCAPS_BUMPENVMAP | D3DTEXOPCAPS_BUMPENVMAPLUMINANCE)) this->bumpMapSupported = 1;
		if (g_caps.TextureCaps & D3DPTEXTURECAPS_VOLUMEMAP) this->volumeTextureSupported = 1;
		if (g_caps.TextureCaps & D3DPTEXTURECAPS_PROJECTED) this->projectedTextureSupported = 1;
		if (g_caps.RasterCaps & D3DPRASTERCAPS_FOGTABLE) this->tableFogSupported = 1;
		MGLCLASSPushBuffer * init = (MGLCLASSPushBuffer *)params;
		if (init->size == sizeof(MGLCLASSPushBuffer)) {
			if ((init->pushBufferAlignment & (init->pushBufferAlignment - 1)) != 0) {
				return E_INVALIDARG;
			}
			if (init->pushBufferSize % init->pushBufferAlignment != 0) {
				return E_INVALIDARG;
			}
			g_direct3D->SetPushBufferSize(init->pushBufferSize, init->pushBufferAlignment);
		}
		D3DPRESENT_PARAMETERS pp;
		memset(&pp, 0, sizeof pp);
		DWORD standard = XGetVideoStandard();
		DWORD videoFlags = XGetVideoFlags();
		DWORD avPack = XGetAVPack();
		UINT width = this->viewportWidth;
		UINT height = this->viewportHeight;
		pp.BackBufferWidth = width;
		pp.BackBufferHeight = height;
		pp.BackBufferFormat = (D3DFORMAT)this->backBufferFormat;
		pp.BackBufferCount = init->backBufferCount;
		pp.MultiSampleType = D3DMULTISAMPLE_NONE;
		if (init->multiSampleType != 0) {
			if (init->multiSampleType != 1) {
				pp.MultiSampleType = init->multiSampleType;
			}
			pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
		} else {
			pp.SwapEffect = D3DSWAPEFFECT_COPY;
		}
		pp.hDeviceWindow = NULL;
		pp.Windowed = FALSE;
		pp.AutoDepthStencilFormat = (D3DFORMAT)this->depthStencilFormat;
		pp.EnableAutoDepthStencil = TRUE;
		pp.Flags = 0;
		pp.FullScreen_RefreshRateInHz = 0;
		pp.FullScreen_PresentationInterval = init->vsync != 0 ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
		if ((standard == XC_VIDEO_STANDARD_NTSC_J || standard == XC_VIDEO_STANDARD_NTSC_M) && videoFlags == 0 &&
				width == 640 && height == 480) {
			pp.Flags = D3DPRESENTFLAG_10X11PIXELASPECTRATIO;
		}
		if (standard == XC_VIDEO_STANDARD_PAL_I && (videoFlags & XC_VIDEO_FLAGS_PAL_60Hz) != 0) {
			pp.FullScreen_RefreshRateInHz = 60;
		}
		if (avPack == XC_AV_PACK_HDTV) {
			if (width == 640 && height == 480) {
				pp.Flags = ((BYTE)videoFlags & XC_VIDEO_FLAGS_HDTV_480p) != 0 ? D3DPRESENTFLAG_PROGRESSIVE
						: D3DPRESENTFLAG_INTERLACED;
			}
			if ((videoFlags & XC_VIDEO_FLAGS_HDTV_720p) != 0 && width == 1280 && height == 720) {
				pp.Flags = D3DPRESENTFLAG_WIDESCREEN | D3DPRESENTFLAG_PROGRESSIVE;
			}
			if ((videoFlags & XC_VIDEO_FLAGS_HDTV_1080i) != 0 && width == 1920 && height == 1080) {
				pp.Flags = D3DPRESENTFLAG_WIDESCREEN | D3DPRESENTFLAG_INTERLACED;
			}
		}
		HRESULT result;
		if (create) {
			void * window = (void *)this->window;
			result = g_direct3D->CreateDevice(0, D3DDEVTYPE_HAL, window, D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp,
					&g_device);
		} else {
			result = D3DDevice_Reset(&pp);
		}
		if (result >= 0) {
			D3DDevice_GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &this->backBuffer);
			this->backBuffer->Release();
			D3DDevice_GetDepthStencilSurface(&this->depthStencil);
			this->depthStencil->Release();
		}
		return result;
	} else {
		return hr;
	}
}

HRESULT __stdcall CMGameGL::NotSupportedPair(DWORD a, DWORD b) {
	return E_NOTIMPL;
}

// Address: 0x0022E9B0
DWORD g_depthFormats[4] = { D3DFMT_LIN_D16, D3DFMT_LIN_D24S8 };

