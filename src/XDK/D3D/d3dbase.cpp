// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* The device's basic state: its caps, the render target and depth buffer, the viewport and scissors, the
   textures, indices, tiles and lights bound to it, the gamma ramp and the display's filters, and the copies
   of rectangles between surfaces. */
#include "precomp.hpp"

// The line the raster has reached
#define NV_PCRTC_RASTER                 0x00600808

// Light::Flags, beside device.hpp's: SetLight has written the light
#define LIGHT_CHANGED                   0x00000002

// NV097_SET_SURFACE_FORMAT's antialiasing field
#define NV097_SET_SURFACE_FORMAT_ANTI_ALIASING_CENTER_CORNER_2  0x00001000
#define NV097_SET_SURFACE_FORMAT_ANTI_ALIASING_SQUARE_OFFSET_4  0x00002000

// Address: 0x0019A058
// Symbol: ?g_TextureFormat@D3D@@3QBEB
// Address: 0x0019A0A0
// Symbol: ?g_TilePitches@D3D@@3QBKB

namespace D3D {

// Address: 0x0019B1FC
BOOL g_FlickerFilterSet;

// Address: 0x0019B1F8
BOOL g_SoftDisplayFilterSet;

// Address: 0x0019B1F4
DWORD g_FlickerFilterValue;

// Address: 0x0019B1F0
BOOL g_SoftDisplayFilterValue;

// Address: 0x0018E410
// Status: matching
// Symbol: _$E1
const D3DCAPS8 g_DeviceCaps =
{
    D3DDEVTYPE_HAL,
    0,
    D3DCAPS_READ_SCANLINE,
    0,
    0,
    D3DPRESENT_INTERVAL_IMMEDIATE | D3DPRESENT_INTERVAL_ONE | D3DPRESENT_INTERVAL_TWO,
    0,
    D3DDEVCAPS_EXECUTESYSTEMMEMORY | D3DDEVCAPS_EXECUTEVIDEOMEMORY | D3DDEVCAPS_TLVERTEXSYSTEMMEMORY |
        D3DDEVCAPS_TLVERTEXVIDEOMEMORY | D3DDEVCAPS_TEXTUREVIDEOMEMORY | D3DDEVCAPS_DRAWPRIMTLVERTEX |
        D3DDEVCAPS_CANRENDERAFTERFLIP | D3DDEVCAPS_TEXTURENONLOCALVIDMEM | D3DDEVCAPS_DRAWPRIMITIVES2 |
        D3DDEVCAPS_DRAWPRIMITIVES2EX | D3DDEVCAPS_HWTRANSFORMANDLIGHT | D3DDEVCAPS_CANBLTSYSTONONLOCAL |
        D3DDEVCAPS_HWRASTERIZATION | D3DDEVCAPS_PUREDEVICE | D3DDEVCAPS_QUINTICRTPATCHES | D3DDEVCAPS_RTPATCHES,
    D3DPMISCCAPS_MASKZ | D3DPMISCCAPS_CULLNONE | D3DPMISCCAPS_CULLCW | D3DPMISCCAPS_CULLCCW |
        D3DPMISCCAPS_COLORWRITEENABLE | D3DPMISCCAPS_TSSARGTEMP | D3DPMISCCAPS_BLENDOP,
    D3DPRASTERCAPS_DITHER | D3DPRASTERCAPS_FOGTABLE | D3DPRASTERCAPS_ANTIALIASEDGES | D3DPRASTERCAPS_MIPMAPLODBIAS |
        D3DPRASTERCAPS_ZBIAS | D3DPRASTERCAPS_FOGRANGE | D3DPRASTERCAPS_ANISOTROPY | D3DPRASTERCAPS_WBUFFER |
        D3DPRASTERCAPS_WFOG | D3DPRASTERCAPS_ZFOG,
    D3DPCMPCAPS_NEVER | D3DPCMPCAPS_LESS | D3DPCMPCAPS_EQUAL | D3DPCMPCAPS_LESSEQUAL | D3DPCMPCAPS_GREATER |
        D3DPCMPCAPS_NOTEQUAL | D3DPCMPCAPS_GREATEREQUAL | D3DPCMPCAPS_ALWAYS,
    D3DPBLENDCAPS_ZERO | D3DPBLENDCAPS_ONE | D3DPBLENDCAPS_SRCCOLOR | D3DPBLENDCAPS_INVSRCCOLOR |
        D3DPBLENDCAPS_SRCALPHA | D3DPBLENDCAPS_INVSRCALPHA | D3DPBLENDCAPS_DESTALPHA | D3DPBLENDCAPS_INVDESTALPHA |
        D3DPBLENDCAPS_DESTCOLOR | D3DPBLENDCAPS_INVDESTCOLOR | D3DPBLENDCAPS_SRCALPHASAT |
        D3DPBLENDCAPS_BOTHSRCALPHA | D3DPBLENDCAPS_BOTHINVSRCALPHA,
    D3DPBLENDCAPS_ZERO | D3DPBLENDCAPS_ONE | D3DPBLENDCAPS_SRCCOLOR | D3DPBLENDCAPS_INVSRCCOLOR |
        D3DPBLENDCAPS_SRCALPHA | D3DPBLENDCAPS_INVSRCALPHA | D3DPBLENDCAPS_DESTALPHA | D3DPBLENDCAPS_INVDESTALPHA |
        D3DPBLENDCAPS_DESTCOLOR | D3DPBLENDCAPS_INVDESTCOLOR | D3DPBLENDCAPS_SRCALPHASAT |
        D3DPBLENDCAPS_BOTHSRCALPHA | D3DPBLENDCAPS_BOTHINVSRCALPHA,
    D3DPCMPCAPS_NEVER | D3DPCMPCAPS_LESS | D3DPCMPCAPS_EQUAL | D3DPCMPCAPS_LESSEQUAL | D3DPCMPCAPS_GREATER |
        D3DPCMPCAPS_NOTEQUAL | D3DPCMPCAPS_GREATEREQUAL | D3DPCMPCAPS_ALWAYS,
    D3DPSHADECAPS_COLORGOURAUDRGB | D3DPSHADECAPS_SPECULARGOURAUDRGB | D3DPSHADECAPS_ALPHAGOURAUDBLEND |
        D3DPSHADECAPS_FOGGOURAUD,
    D3DPTEXTURECAPS_PERSPECTIVE | D3DPTEXTURECAPS_POW2 | D3DPTEXTURECAPS_ALPHA | D3DPTEXTURECAPS_ALPHAPALETTE |
        D3DPTEXTURECAPS_PROJECTED | D3DPTEXTURECAPS_CUBEMAP | D3DPTEXTURECAPS_VOLUMEMAP | D3DPTEXTURECAPS_MIPMAP |
        D3DPTEXTURECAPS_MIPVOLUMEMAP | D3DPTEXTURECAPS_MIPCUBEMAP | D3DPTEXTURECAPS_CUBEMAP_POW2 |
        D3DPTEXTURECAPS_VOLUMEMAP_POW2,
    D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MINFANISOTROPIC |
        D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR | D3DPTFILTERCAPS_MAGFPOINT |
        D3DPTFILTERCAPS_MAGFLINEAR | D3DPTFILTERCAPS_MAGFANISOTROPIC | D3DPTFILTERCAPS_MAGFAFLATCUBIC |
        D3DPTFILTERCAPS_MAGFGAUSSIANCUBIC,
    D3DPTFILTERCAPS_MINFPOINT | D3DPTFILTERCAPS_MINFLINEAR | D3DPTFILTERCAPS_MINFANISOTROPIC |
        D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR | D3DPTFILTERCAPS_MAGFPOINT |
        D3DPTFILTERCAPS_MAGFLINEAR | D3DPTFILTERCAPS_MAGFANISOTROPIC | D3DPTFILTERCAPS_MAGFAFLATCUBIC |
        D3DPTFILTERCAPS_MAGFGAUSSIANCUBIC,
    0,
    D3DPTADDRESSCAPS_WRAP | D3DPTADDRESSCAPS_MIRROR | D3DPTADDRESSCAPS_CLAMP | D3DPTADDRESSCAPS_INDEPENDENTUV,
    0,
    D3DLINECAPS_TEXTURE | D3DLINECAPS_ZTEST | D3DLINECAPS_BLEND | D3DLINECAPS_ALPHACMP | D3DLINECAPS_FOG,
    4096, 4096,
    0,
    8192,
    0,
    2,
    1.0e10f,
    KELVIN_CAPS_GUARD_BAND_LEFT,
    KELVIN_CAPS_GUARD_BAND_TOP,
    KELVIN_CAPS_GUARD_BAND_RIGHT,
    KELVIN_CAPS_GUARD_BAND_BOTTOM,
    0.0f,
    D3DSTENCILCAPS_KEEP | D3DSTENCILCAPS_ZERO | D3DSTENCILCAPS_REPLACE | D3DSTENCILCAPS_INCRSAT |
        D3DSTENCILCAPS_DECRSAT | D3DSTENCILCAPS_INVERT | D3DSTENCILCAPS_INCR | D3DSTENCILCAPS_DECR,
    D3DFVFCAPS_DONOTSTRIPELEMENTS | (D3DFVFCAPS_TEXCOORDCOUNTMASK & 4),
    D3DTEXOPCAPS_DISABLE | D3DTEXOPCAPS_SELECTARG1 | D3DTEXOPCAPS_SELECTARG2 | D3DTEXOPCAPS_MODULATE |
        D3DTEXOPCAPS_MODULATE2X | D3DTEXOPCAPS_MODULATE4X | D3DTEXOPCAPS_ADD | D3DTEXOPCAPS_ADDSIGNED |
        D3DTEXOPCAPS_ADDSIGNED2X | D3DTEXOPCAPS_SUBTRACT | D3DTEXOPCAPS_ADDSMOOTH |
        D3DTEXOPCAPS_BLENDDIFFUSEALPHA | D3DTEXOPCAPS_BLENDTEXTUREALPHA | D3DTEXOPCAPS_BLENDFACTORALPHA |
        D3DTEXOPCAPS_BLENDTEXTUREALPHAPM | D3DTEXOPCAPS_BLENDCURRENTALPHA | D3DTEXOPCAPS_PREMODULATE |
        D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR | D3DTEXOPCAPS_MODULATECOLOR_ADDALPHA |
        D3DTEXOPCAPS_MODULATEINVALPHA_ADDCOLOR | D3DTEXOPCAPS_MODULATEINVCOLOR_ADDALPHA | D3DTEXOPCAPS_BUMPENVMAP |
        D3DTEXOPCAPS_BUMPENVMAPLUMINANCE | D3DTEXOPCAPS_DOTPRODUCT3,
    8,
    4,
    D3DVTXPCAPS_TEXGEN | D3DVTXPCAPS_MATERIALSOURCE7 | D3DVTXPCAPS_DIRECTIONALLIGHTS |
        D3DVTXPCAPS_POSITIONALLIGHTS | D3DVTXPCAPS_LOCALVIEWER | D3DVTXPCAPS_NO_VSDT_UBYTE4,
    8,
    0,
    4,
    0,
    64.0f,
    0xffff,
    0xffff,
    16,
    255,
    D3DPS_VERSION(1, 1),  // VertexShaderVersion (original defect)
    96,
    D3DPS_VERSION(1, 1),
    1.0f,
};

float __stdcall nvInv(float x);

// Address: 0x0018CB40
// Status: matching
extern "C"
void WINAPI D3DDevice_GetDeviceCaps(
    D3DCAPS8* pCaps) 
{
    *pCaps = g_DeviceCaps;
}

// Address: 0x0018CB60
// Status: matching
extern "C"
void WINAPI D3DDevice_SetGammaRamp(
    DWORD Flags,
    CONST D3DGAMMARAMP* pRamp)
{
    CDevice *pDevice = g_pDevice;
    CMiniport *pMiniport = &pDevice->m_Miniport;
    DWORD Index = pDevice->m_SwapCount & 1;

    pMiniport->m_GammaRamp[Index] = *pRamp;
    pMiniport->m_GammaCurrentIndex = Index;

    if (Flags & D3DSGR_IMMEDIATE)
    {
        pMiniport->DacProgramGammaRamp(&pMiniport->m_GammaRamp[Index]);
    }
    else
    {
        pMiniport->m_GammaUpdated[Index] = TRUE;
    }
}

// Address: 0x0018CBC0
// Status: matching
extern "C"
void WINAPI D3DDevice_GetGammaRamp(
    D3DGAMMARAMP* pRamp)
{
    CDevice *pDevice = g_pDevice;

    *pRamp = pDevice->m_Miniport.m_GammaRamp[pDevice->m_Miniport.m_GammaCurrentIndex];
}

// Address: 0x0018CBF0
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_CreateTexture(
    UINT Width,
    UINT Height,
    UINT Levels,
    DWORD Usage,
    D3DFORMAT Format,
    D3DPOOL Pool,
    D3DTexture** ppTexture) 
{
    return CreateTexture(Width, Height, 1, Levels, Usage, Format, false, false, (D3DBaseTexture **)ppTexture);
}

// Address: 0x0018CC20
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_CreateVolumeTexture(
    UINT Width,
    UINT Height,
    UINT Depth,
    UINT Levels,
    DWORD Usage,
    D3DFORMAT Format,
    D3DPOOL Pool,
    D3DVolumeTexture** ppVolumeTexture) 
{
    return CreateTexture(Width, Height, Depth, Levels, Usage, Format, false, true, (D3DBaseTexture **)ppVolumeTexture);
}

// Address: 0x0018CC50
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_CreateImageSurface(
    UINT Width,
    UINT Height,
    D3DFORMAT D3DFormat,
    D3DSurface** ppSurface) 
{
    return CreateStandAloneSurface(Width, Height, D3DFormat, ppSurface);
}

// Address: 0x0019A130
D3DCONST FLOAT g_LODBias2x[] = { 0.000f, 0.585f, 1.000f, 1.322f, 1.585f };

// Address: 0x0019A108
D3DCONST DWORD g_TransformDirtyTable[] =
{
    D3DDIRTYFLAG_LIGHTS | D3DDIRTYFLAG_TRANSFORM,  // D3DTS_VIEW
    D3DDIRTYFLAG_TRANSFORM,                        // D3DTS_PROJECTION
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                // D3DTS_TEXTURE0
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                // D3DTS_TEXTURE1
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                // D3DTS_TEXTURE2
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                // D3DTS_TEXTURE3
    D3DDIRTYFLAG_TRANSFORM,                        // D3DTS_WORLD
    D3DDIRTYFLAG_TRANSFORM,                        // D3DTS_WORLD1
    D3DDIRTYFLAG_TRANSFORM,                        // D3DTS_WORLD2
    D3DDIRTYFLAG_TRANSFORM,                        // D3DTS_WORLD3
};

// Address: 0x0018CC60
// Status: matching
extern "C"
void WINAPI D3DDevice_SetTransform(
    DWORD State,
    CONST D3DMATRIX* pMatrix)
{
    CDevice *pDevice = g_pDevice;

    pDevice->m_Transform[State] = *pMatrix;
    D3D__DirtyFlags |= g_TransformDirtyTable[State];

    if (State == D3DTS_PROJECTION)
    {
        if (pMatrix->_33 != pMatrix->_34 && pMatrix->_33 != 0.0f)
        {
            pDevice->m_WNear = pMatrix->_44 - pMatrix->_43 / pMatrix->_33 * pMatrix->_34;
            pDevice->m_WFar = (pMatrix->_44 - pMatrix->_43) / (pMatrix->_33 - pMatrix->_34) * pMatrix->_34 +
                pMatrix->_44;
        }
        else
        {
            pDevice->m_WNear = 0.0f;
            pDevice->m_WFar = 1.0f;
        }

        pDevice->m_InverseWFar = 1.0f / pDevice->m_WFar;

        // Fog by the source depth holds only for a projection that leaves w alone.
        pDevice->m_StateFlags &= ~STATE_FOGSOURCEZ;
        if (pMatrix->_14 == 0.0f && pMatrix->_24 == 0.0f && pMatrix->_34 == 0.0f && pMatrix->_44 == 1.0f)
        {
            pDevice->m_StateFlags |= STATE_FOGSOURCEZ;
        }

        UpdateProjectionViewportTransform();
        CommonSetPassthroughProgram(pDevice);
    }
}

// Address: 0x0018CD70
// Status: matching
extern "C"
void WINAPI D3DDevice_GetTransform(
    DWORD State,
    D3DMATRIX* pMatrix)
{
    CDevice *pDevice = g_pDevice;

    *pMatrix = pDevice->m_Transform[State];
}

// Address: 0x0018CDA0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetMaterial(
    CONST D3DMATERIAL8* pMaterial)
{
    CDevice *pDevice = g_pDevice;

    pDevice->m_Material = *pMaterial;
    D3D__DirtyFlags |= D3DDIRTYFLAG_LIGHTS;
}

// Address: 0x0018CDD0
// Status: matching
extern "C"
ULONG WINAPI D3DDevice_AddRef()
{
    CDevice *pDevice = g_pDevice;

    return ++pDevice->m_cRefs;
}

// Address: 0x0018CDF0
// Status: matching
extern "C"
ULONG WINAPI D3DDevice_Release()
{
    CDevice *pDevice = g_pDevice;

    if (pDevice->m_cRefs == 1)
    {
        pDevice->UnInit();

        g_pPushBuffer = NULL;
        g_pDevice = NULL;
        memset(pDevice, 0, sizeof(*pDevice));

        return 0;
    }

    return --pDevice->m_cRefs;
}

}

// Address: 0x0018CE30
// Status: matching
extern "C"
void WINAPI D3DDevice_SetVerticalBlankCallback(
    D3DVBLANKCALLBACK pCallback)
{
    D3D::CDevice *pDevice = D3D::g_pDevice;

    pDevice->m_Miniport.m_pVerticalBlankCallback = pCallback;
}

namespace D3D {

// Address: 0x0018CE50
// Status: matching
extern "C"
void WINAPI D3DDevice_BlockUntilVerticalBlank()
{
    CDevice *pDevice = g_pDevice;

    pDevice->m_Miniport.m_VerticalBlankEvent.Header.SignalState = 0;
    KeWaitForSingleObject(&pDevice->m_Miniport.m_VerticalBlankEvent, UserRequest, UserMode, FALSE, NULL);
}

// Address: 0x0018CE80
// Status: matching
extern "C"
void WINAPI D3DDevice_GetTile(
    DWORD Index,
    D3DTILE* pTile)
{
    *pTile = g_pDevice->m_Tile[Index];
}

// Address: 0x0018CEB0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetFlickerFilter(
    DWORD Filter)
{
    CDevice *pDevice = g_pDevice;

    if (!g_FlickerFilterSet || g_FlickerFilterValue != Filter)
    {
        AvSendTVEncoderOption(pDevice->m_Miniport.m_RegisterBase, AV_OPTION_FLICKER_FILTER, Filter, NULL);

        g_FlickerFilterSet = TRUE;
        g_FlickerFilterValue = Filter;
    }
}

// Address: 0x0018CF00
// Status: matching
extern "C"
void WINAPI D3DDevice_SetSoftDisplayFilter(
    BOOL Enable)
{
    CDevice *pDevice = g_pDevice;

    if (!g_SoftDisplayFilterSet || g_SoftDisplayFilterValue != (Enable != 0))
    {
        AvSendTVEncoderOption(pDevice->m_Miniport.m_RegisterBase, AV_OPTION_ENABLE_LUMA_FILTER, Enable, NULL);

        g_SoftDisplayFilterSet = TRUE;
        g_SoftDisplayFilterValue = (Enable != 0);
    }
}

// Address: 0x0018CF60
// Status: matching
DWORD PixelJar::GetPitch(
    D3DPixelContainer *pPixels
    )
{
    if (!pPixels->Size)
    {
        DWORD Width = 1 << GetLogWidth(pPixels);
        D3DFORMAT Format = GetFormat(pPixels);

        switch (Format)
        {
        case D3DFMT_DXT1:
            return Width * 2;

        case D3DFMT_DXT2:
        case D3DFMT_DXT4:
            return Width * 4;

        default:
            return BitsPerPixelOfD3DFORMAT(Format) * Width / 8;
        }
    }

    return GetLinearPitch(pPixels);
}

// Address: 0x0018CFC0
// Status: matching
DWORD PixelJar::GetSlice(
    D3DPixelContainer *pPixels
    )
{
    D3DFORMAT Format = GetFormat(pPixels);
    DWORD BitsPerPixel = BitsPerPixelOfD3DFORMAT(Format);
    DWORD Size = pPixels->Size;
    DWORD MinSize = MinimumTextureSizeOfD3DFORMAT(Format);

    if (!Size)
    {
        DWORD LogWidth = max(MinSize, GetLogWidth(pPixels));
        DWORD LogHeight = max(MinSize, GetLogHeight(pPixels));

        return (1 << (LogWidth + LogHeight)) * BitsPerPixel / 8;
    }

    return (((Size & D3DSIZE_HEIGHT_MASK) >> D3DSIZE_HEIGHT_SHIFT) + 1) * PitchFromSize(Size);
}

// Address: 0x0018D040
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_Reset(
    D3DPRESENT_PARAMETERS* pPresentationParams)
{
    CDevice *pDevice = g_pDevice;

    KickOffAndWaitForIdle();
    while (pDevice->m_Miniport.IsFlipPending())
    {
    }

    pDevice->FreeFrameBuffers();

    HRESULT hr = pDevice->InitializeFrameBuffers(pPresentationParams);
    if (FAILED(hr))
    {
        pDevice->FreeFrameBuffers();
        return hr;
    }

    pDevice->m_Miniport.SetVideoMode(pPresentationParams->BackBufferWidth,
        pPresentationParams->BackBufferHeight,
        pPresentationParams->FullScreen_RefreshRateInHz,
        pPresentationParams->Flags,
        pPresentationParams->BackBufferFormat,
        pPresentationParams->FullScreen_PresentationInterval,
        PixelJar::GetPitch(pDevice->m_pFrameBuffer[1]));

    D3DDevice_SetRenderTarget(pDevice->m_pFrameBuffer[0], pDevice->m_pAutoDepthBuffer);
    D3DDevice_Clear(0, NULL, D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0, 1.0f, 0);

    return S_OK;
}

// Address: 0x0018D0F0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderTarget(
    D3DSurface* pRenderTarget,
    D3DSurface* pZBuffer)
{
    CDevice *pDevice = g_pDevice;

    if (!pRenderTarget)
    {
        pRenderTarget = pDevice->m_pRenderTarget;
    }

    DWORD ColorPitch = PixelJar::GetPitch(pRenderTarget);
    DWORD ZPitch = pZBuffer ? PixelJar::GetPitch(pZBuffer) : ColorPitch;

    DWORD MultiSampleMode;
    float ScaleX, ScaleY;
    DWORD Width, Height;

    if (pRenderTarget == pDevice->m_pFrameBuffer[0])
    {
        // The first buffer is drawn to at the antialiasing's size, which the second one gives.
        MultiSampleMode = D3D__RenderState[D3DRS_MULTISAMPLEMODE];
        ScaleX = pDevice->m_AntiAliasScaleX;
        ScaleY = pDevice->m_AntiAliasScaleY;

        Width = Round(PixelJar::GetWidth(pDevice->m_pFrameBuffer[1]) * ScaleX);
        Height = Round(PixelJar::GetHeight(pDevice->m_pFrameBuffer[1]) * ScaleY);

        Width = min(Width, PixelJar::GetWidth(pDevice->m_pFrameBuffer[0]));
        Height = min(Height, PixelJar::GetHeight(pDevice->m_pFrameBuffer[0]));
    }
    else
    {
        MultiSampleMode = D3D__RenderState[D3DRS_MULTISAMPLERENDERTARGETMODE];
        ScaleX = 1.0f;
        ScaleY = 1.0f;

        Width = PixelJar::GetWidth(pRenderTarget);
        Height = PixelJar::GetHeight(pRenderTarget);
    }

    DWORD AntiAliasing = 0;
    pDevice->m_StateFlags &= ~STATE_MULTISAMPLING;

    if (MultiSampleMode != D3DMULTISAMPLEMODE_1X)
    {
        pDevice->m_StateFlags |= STATE_MULTISAMPLING;

        ScaleX *= 0.5f;
        Width = (Width + 1) >> 1;
        AntiAliasing = NV097_SET_SURFACE_FORMAT_ANTI_ALIASING_CENTER_CORNER_2;

        if (MultiSampleMode == D3DMULTISAMPLEMODE_4X)
        {
            ScaleY *= 0.5f;
            Height = (Height + 1) >> 1;
            AntiAliasing = NV097_SET_SURFACE_FORMAT_ANTI_ALIASING_SQUARE_OFFSET_4;
        }
    }

    InternalAddRefSurface(pRenderTarget);
    if (pDevice->m_pRenderTarget)
    {
        pDevice->RecordSurfaceWritePush(pDevice->m_pRenderTarget);
        InternalReleaseSurface(pDevice->m_pRenderTarget);
    }
    pDevice->m_pRenderTarget = pRenderTarget;

    if (pDevice->m_pZBuffer)
    {
        pDevice->RecordSurfaceWritePush(pDevice->m_pZBuffer);
        InternalReleaseSurface(pDevice->m_pZBuffer);
    }
    pDevice->m_pZBuffer = pZBuffer;

    if (pZBuffer)
    {
        InternalAddRefSurface(pZBuffer);
        PixelJar::GetDepthBufferScale(pZBuffer, &pDevice->m_ZScale);
    }

    PPUSH pPush = pDevice->StartPush();

    DWORD ColorOffset = pRenderTarget->Data;
    DWORD ZetaOffset = pZBuffer ? pZBuffer->Data : 0;

    // Each of the three is written with the chip idle on both sides, and all of it twice.
    for (DWORD i = 0; i < 2; i++)
    {
        Push1(pPush, NV097_NO_OPERATION, 0);
        Push1(pPush + 2, NV097_SET_SURFACE_PITCH, (ColorPitch & 0xffff) | (ZPitch << 16));
        Push1(pPush + 4, NV097_NO_OPERATION, 0);
        Push1(pPush + 6, NV097_WAIT_FOR_IDLE, 0);
        pPush += 8;

        Push1(pPush, NV097_NO_OPERATION, 0);
        Push1(pPush + 2, NV097_SET_SURFACE_COLOR_OFFSET, ColorOffset);
        Push1(pPush + 4, NV097_NO_OPERATION, 0);
        Push1(pPush + 6, NV097_WAIT_FOR_IDLE, 0);
        pPush += 8;

        Push1(pPush, NV097_NO_OPERATION, 0);
        Push1(pPush + 2, NV097_SET_SURFACE_ZETA_OFFSET, ZetaOffset);
        Push1(pPush + 4, NV097_NO_OPERATION, 0);
        Push1(pPush + 6, NV097_WAIT_FOR_IDLE, 0);
        pPush += 8;
    }

    Push2(pPush, NV097_SET_SURFACE_CLIP_HORIZONTAL, Width << 16, Height << 16);
    pPush = CommonSetControl0(pDevice, pPush + 3);

    Push1(pPush, NV097_SET_DEPTH_TEST_ENABLE, D3D__RenderState[D3DRS_ZENABLE] && pDevice->m_pZBuffer);
    Push1(pPush + 2, NV097_SET_STENCIL_TEST_ENABLE, D3D__RenderState[D3DRS_STENCILENABLE] && pDevice->m_pZBuffer);
    pPush += 4;

    if ((pDevice->m_StateFlags & STATE_FLIPSTALLPENDING) && pRenderTarget == pDevice->m_pFrameBuffer[0])
    {
        pDevice->m_StateFlags &= ~STATE_FLIPSTALLPENDING;
        Push1(pPush, NV097_FLIP_STALL, 0);
        pPush += 2;
    }

    Push1(pPush, NV097_SET_SURFACE_FORMAT, PixelJar::GetSurfaceFormat(pRenderTarget, pZBuffer) | AntiAliasing);
    pDevice->EndPush(pPush + 2);

    pDevice->m_SuperSampleScaleX = ScaleX;
    pDevice->m_SuperSampleScaleY = ScaleY;

    float Scale = min(ScaleX, ScaleY);
    if (Scale != pDevice->m_SuperSampleScale)
    {
        pDevice->m_SuperSampleScale = Scale;
        pDevice->m_SuperSampleLODBias = g_LODBias2x[Round(Scale * 2.0f) - 2];

        D3D__DirtyFlags |= D3DDIRTYFLAG_POINTPARAMS;
        D3DDevice_SetRenderStateNotInline(D3DRS_LINEWIDTH, D3D__RenderState[D3DRS_LINEWIDTH]);
    }

    CommonSetPassthroughProgram(pDevice);

    D3DVIEWPORT8 Viewport;
    Viewport.Width = 0x7fffffff;
    Viewport.Height = 0x7fffffff;
    Viewport.X = 0;
    Viewport.Y = 0;
    Viewport.MinZ = 0.0f;
    Viewport.MaxZ = 1.0f;
    D3DDevice_SetViewport(&Viewport);

    D3DDevice_SetRenderState_Dxt1NoiseEnable(D3D__RenderState[D3DRS_DXT1NOISEENABLE]);
}

// Address: 0x0018D620
// Status: matching
extern "C"
void WINAPI D3DDevice_GetBackBuffer(
    INT BackBuffer,
    DWORD Type,
    D3DSurface** ppBackBuffer)
{
    CDevice *pDevice = g_pDevice;
    D3DSurface *pSurface = pDevice->m_pFrameBuffer[(BackBuffer == -1) ? 1 : (BackBuffer ? 2 : 0)];

    *ppBackBuffer = pSurface;
    pSurface->AddRef();
}

// Address: 0x0018D660
// Status: matching
extern "C"
void WINAPI D3DDevice_GetRasterStatus(
    D3DRASTER_STATUS* pRasterStatus)
{
    CDevice *pDevice = g_pDevice;
    DWORD Line = REG_RD32(pDevice->m_NvBase, NV_PCRTC_RASTER) & 0x7ff;

    if (Line && Line < PixelJar::GetHeight(pDevice->m_pFrameBuffer[1]))
    {
        pRasterStatus->InVBlank = FALSE;
        pRasterStatus->ScanLine = Line;
    }
    else
    {
        pRasterStatus->InVBlank = TRUE;
        pRasterStatus->ScanLine = 0;
    }
}

// Address: 0x0018D6D0
// Status: matching
VOID GPUCopyVideoRectangle(
    DWORD Format,
    DWORD SourceOffset,
    DWORD SourcePitch,
    DWORD DestOffset,
    DWORD DestPitch,
    DWORD Count,
    RECT *pRect,
    POINT *pPoint)
{
    CDevice *pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    PushCount(pPush, SUBCH_RECTCOPYSURFACES, NV062_SET_COLOR_FORMAT, 4);
    pPush[1] = Format;
    pPush[2] = (SourcePitch & 0xffff) | (DestPitch << 16);
    pPush[3] = SourceOffset;
    pPush[4] = DestOffset;

    pDevice->EndPush(pPush + 5);

    while (Count--)
    {
        PPUSH pPush = pDevice->StartPush();
        DWORD Source = (pRect->left & 0xffff) | (pRect->top << 16);
        DWORD Dest = (pPoint->x & 0xffff) | (pPoint->y << 16);
        DWORD Size = ((pRect->right - pRect->left) & 0xffff) ^ ((pRect->bottom - pRect->top) << 16);

        Push3(pPush, SUBCH_RECTCOPY, NV09F_CONTROL_POINT_IN,
            Source,
            Dest,
            Size);

        pDevice->EndPush(pPush + 4);
        pRect++;
        pPoint++;
    }
}

// Address: 0x0018D7C0
// Status: matching
extern "C"
void WINAPI D3DDevice_CopyRects(
    D3DSurface* pSourceSurface,
    CONST RECT* pSourceRectsArray,
    UINT cRects,
    D3DSurface* pDestinationSurface,
    CONST POINT* pDestPointsArray)
{
    POINT Points[16];
    RECT Rects[16];

    DWORD Format = PixelJar::GetFormat(pSourceSurface);
    DWORD BytesPerPixel = BitsPerPixelOfD3DFORMAT(Format) / 8;
    DWORD SourcePitch = PixelJar::GetPitch(pSourceSurface);
    DWORD DestPitch = PixelJar::GetPitch(pDestinationSurface);

    // Swizzled and compressed surfaces are copied whole, as blocks of memory.
    BOOL WholeSurface = IsSwizzledD3DFORMAT((D3DFORMAT)Format) || IsCompressedD3DFORMAT(Format);

    CDevice *pDevice = g_pDevice;
    DWORD ColorFormat = pDevice->m_CopyRectState.ColorFormat;

    if (!cRects)
    {
        cRects = 1;
    }

    DWORD Width;
    DWORD Height;
    if (WholeSurface)
    {
        DWORD Size = PixelJar::GetSlice(pSourceSurface);

        if (Size <= 0x1fc0)
        {
            SourcePitch = (Size + 63) & ~63;
            DestPitch = SourcePitch;
            Width = Size;
            Height = 1;
        }
        else
        {
            SourcePitch = 0x1000;
            DestPitch = 0x1000;
            Width = 0x1000;
            Height = Size >> 12;
        }

        if (!ColorFormat)
        {
            BytesPerPixel = 1;
        }
        else
        {
            Width /= BytesPerPixel;
        }
    }

    DWORD CopyFormat;
    if (!ColorFormat)
    {
        switch (BytesPerPixel)
        {
        case 1:
            CopyFormat = D3DCOPYRECT_COLOR_FORMAT_Y8;
            break;

        case 2:
            CopyFormat = D3DCOPYRECT_COLOR_FORMAT_R5G6B5;
            break;

        default:
            CopyFormat = D3DCOPYRECT_COLOR_FORMAT_A8R8G8B8;
            break;
        }
    }
    else
    {
        CopyFormat = ColorFormat;
    }

    do
    {
        DWORD Count = min(16, cRects);
        cRects -= Count;

        RECT *pRects;
        if (pSourceRectsArray)
        {
            pRects = (RECT *)pSourceRectsArray;
            pSourceRectsArray += 16;
        }
        else
        {
            pRects = Rects;
            for (DWORD i = 0; i < Count; i++)
            {
                pRects[i].top = 0;
                pRects[i].bottom = PixelJar::GetHeight(pSourceSurface);
                pRects[i].left = 0;
                pRects[i].right = PixelJar::GetWidth(pSourceSurface);
            }
        }

        POINT *pPoints;
        if (pDestPointsArray)
        {
            pPoints = (POINT *)pDestPointsArray;
            pDestPointsArray += 16;
        }
        else
        {
            pPoints = Points;
            for (DWORD i = 0; i < Count; i++)
            {
                pPoints[i].x = pRects[i].left;
                pPoints[i].y = pRects[i].top;
            }
        }

        if (WholeSurface)
        {
            for (DWORD i = 0; i < Count; i++)
            {
                pRects[i].left = 0;
                pRects[i].top = 0;
                pRects[i].right = Width;
                pRects[i].bottom = Height;
            }
        }

        GPUCopyVideoRectangle(CopyFormat, pSourceSurface->Data, SourcePitch, pDestinationSurface->Data, DestPitch,
            Count, pRects, pPoints);
    }
    while (cRects);

    pDevice->RecordSurfaceWritePush(pSourceSurface);
    pDevice->RecordSurfaceWritePush(pDestinationSurface);
}

// Address: 0x0018DA70
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_GetDepthStencilSurface(
    D3DSurface** ppZStencilSurface)
{
    D3DSurface *pSurface = g_pDevice->m_pZBuffer;

    *ppZStencilSurface = pSurface;

    if (pSurface)
    {
        pSurface->AddRef();
        return S_OK;
    }

    return D3DERR_NOTFOUND;
}

// Address: 0x0018DAA0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetViewport(
    CONST D3DVIEWPORT8* pViewport)
{
    CDevice *pDevice = g_pDevice;
    D3DSurface *pRenderTarget;

    if (pDevice->m_pRenderTarget == pDevice->m_pFrameBuffer[0])
    {
        pRenderTarget = pDevice->m_pFrameBuffer[1];
    }
    else
    {
        pRenderTarget = pDevice->m_pRenderTarget;
    }

    DWORD X = max(pViewport->X, 0);
    DWORD Y = max(pViewport->Y, 0);
    DWORD Right = min(pViewport->X + pViewport->Width, PixelJar::GetWidth(pRenderTarget));
    DWORD Bottom = min(pViewport->Y + pViewport->Height, PixelJar::GetHeight(pRenderTarget));

    pDevice->m_Viewport.X = X;
    pDevice->m_Viewport.Y = Y;
    pDevice->m_Viewport.Width = Right - X;
    pDevice->m_Viewport.Height = Bottom - Y;
    pDevice->m_Viewport.MinZ = pViewport->MinZ;
    pDevice->m_Viewport.MaxZ = pViewport->MaxZ;

    UpdateProjectionViewportTransform();
    D3DDevice_SetScissors(0, FALSE, NULL);

    PPUSH pPush = pDevice->StartPush();
    pPush = CommonSetViewport(pDevice, pPush);
    pDevice->EndPush(pPush);

    D3D__DirtyFlags |= D3DDIRTYFLAG_POINTPARAMS;
}

// Address: 0x0018DC00
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_SetLight(
    DWORD Index,
    CONST D3DLIGHT8* pLight8)
{
    CDevice *pDevice = g_pDevice;
    DWORD LightCount = pDevice->m_LightCount;

    if (Index >= LightCount)
    {
        // Room is made for sixteen lights at a time.
        DWORD NewCount = (Index + 16) & ~15;

        Light *pLights = (Light *)MemAllocNoZero(NewCount * sizeof(Light));
        if (!pLights)
        {
            return E_OUTOFMEMORY;
        }

        // The links of the enabled lights move with them.
        LONG Offset = (BYTE *)pLights - (BYTE *)pDevice->m_pLights;
        for (Light **ppLink = &pDevice->m_pActiveLights; *ppLink; )
        {
            Light **ppNext = &(*ppLink)->pNext;
            *ppLink = (Light *)((BYTE *)*ppLink + Offset);
            ppLink = ppNext;
        }

        memcpy(pLights, pDevice->m_pLights, LightCount * sizeof(Light));
        memset(pLights + LightCount, 0, (NewCount - LightCount) * sizeof(Light));

        MemFree(pDevice->m_pLights);

        pDevice->m_pLights = pLights;
        pDevice->m_LightCount = NewCount;
    }

    Light *pLight = &pDevice->m_pLights[Index];

    pLight->Light8 = *pLight8;
    pLight->Flags |= LIGHT_SET | LIGHT_CHANGED;

    if (pLight->Light8.Type != D3DLIGHT_POINT)
    {
        ReverseVector3(&pLight->Direction, &pLight->Light8.Direction);
        NormalizeVector3(&pLight->Direction);

        if (pLight->Light8.Type == D3DLIGHT_SPOT)
        {
            Explut(pLight->Light8.Falloff, &pLight->Falloff_L, &pLight->Falloff_M);
            pLight->Falloff_N = pLight->Falloff_L + 1.0f - pLight->Falloff_M;

            float CosTheta = Cos(pLight->Light8.Theta * 0.5f);
            float CosPhi = Cos(pLight->Light8.Phi * 0.5f);

            // The inner cone has to be the narrower one.
            if (CosPhi >= CosTheta)
            {
                CosPhi = CosTheta * 0.999f;
            }

            pLight->Scale = nvInv(CosTheta - CosPhi);
            pLight->W = -(pLight->Scale * CosPhi);
        }
    }

    D3D__DirtyFlags |= D3DDIRTYFLAG_LIGHTS;

    return S_OK;
}

// Address: 0x0018DDE0
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_LightEnable(
    DWORD Index,
    BOOL Enable)
{
    CDevice *pDevice = g_pDevice;

    // A light that was never set is a white one from the front.
    if (Index >= pDevice->m_LightCount || !(pDevice->m_pLights[Index].Flags & LIGHT_SET))
    {
        D3DLIGHT8 DefaultLight;

        memset(&DefaultLight, 0, sizeof(DefaultLight));
        DefaultLight.Type = D3DLIGHT_DIRECTIONAL;
        DefaultLight.Direction.z = 1.0f;
        DefaultLight.Diffuse.r = 1.0f;
        DefaultLight.Diffuse.g = 1.0f;
        DefaultLight.Diffuse.b = 1.0f;

        HRESULT hr = D3DDevice_SetLight(Index, &DefaultLight);
        if (hr != S_OK)
        {
            return hr;
        }
    }

    Light *pLight = &pDevice->m_pLights[Index];

    pLight->Flags |= LIGHT_STATEBLOCK_ENABLED;

    Light *pPrevious = CONTAINING_RECORD(&pDevice->m_pActiveLights, Light, pNext);
    for (Light *pOther = pDevice->m_pActiveLights; pOther; pPrevious = pOther, pOther = pOther->pNext)
    {
        if (pOther == pLight)
        {
            pPrevious->pNext = pOther->pNext;
            break;
        }
    }

    if (Enable)
    {
        pLight->pNext = pDevice->m_pActiveLights;
        pDevice->m_pActiveLights = pLight;
    }

    D3D__DirtyFlags |= D3DDIRTYFLAG_LIGHTS;

    return S_OK;
}

// Address: 0x0018DED0
// Status: matching
extern "C"
void WINAPI D3DDevice_GetTexture(
    DWORD Stage,
    D3DBaseTexture** ppTexture)
{
    D3DBaseTexture **ppStage = &g_pDevice->m_Textures[Stage];

    if (*ppStage)
    {
        (*ppStage)->AddRef();
    }

    *ppTexture = *ppStage;
}

// Address: 0x0018DF10
// Status: matching
extern "C"
void WINAPI D3DDevice_SetTexture(
    DWORD Stage,
    D3DBaseTexture* pTexture)
{
    CDevice *pDevice = g_pDevice;
    D3DBaseTexture *pOldTexture = pDevice->m_Textures[Stage];

    if (pOldTexture)
    {
        pDevice->RecordResourceReadPush(pOldTexture);
        InternalRelease(pOldTexture);
    }

    pDevice->m_Textures[Stage] = pTexture;

    if (!pTexture)
    {
        PPUSH pPush = pDevice->StartPush();
        Push1(pPush, NV097_SET_TEXTURE_CONTROL0(Stage), 0);
        pDevice->EndPush(pPush + 2);

        pDevice->m_TextureCubemapAndDimension[Stage] = 0xffffffff;
        D3D__DirtyFlags |= D3DDIRTYFLAG_COMBINERS | D3DDIRTYFLAG_SHADER_STAGE_PROGRAM;
    }
    else
    {
        InternalAddRef(pTexture);

        PPUSH pPush = pDevice->StartPush();

        Push2(pPush, NV097_SET_TEXTURE_OFFSET(Stage), pTexture->Data, pTexture->Format);
        pPush += 3;

        DWORD Size = pTexture->Size;
        if (Size)
        {
            DWORD Width = PixelJar::GetLinearWidth(pTexture);
            DWORD Height = PixelJar::GetLinearHeight(pTexture);
            DWORD Pitch = PixelJar::GetLinearPitch(pTexture);

            Push1(pPush, NV097_SET_TEXTURE_CONTROL1(Stage), Pitch << 16);
            Push1(pPush + 2, NV097_SET_TEXTURE_IMAGE_RECT(Stage), (Width << 16) | Height);
            pPush += 4;
        }

        DWORD CubemapAndDimension = pTexture->Format &
            (NV097_SET_TEXTURE_FORMAT_CUBEMAP_ENABLE | NV097_SET_TEXTURE_FORMAT_DIMENSIONALITY);

        if (pDevice->m_TextureCubemapAndDimension[Stage] != CubemapAndDimension)
        {
            pDevice->m_TextureCubemapAndDimension[Stage] = CubemapAndDimension;
            D3D__DirtyFlags |= D3DDIRTYFLAG_SHADER_STAGE_PROGRAM;

            // The stage was off while it had no texture.
            if (!pOldTexture)
            {
                Push1(pPush, NV097_SET_TEXTURE_CONTROL0(Stage), pDevice->m_TextureControl0Enabled[Stage]);
                pPush += 2;
                D3D__DirtyFlags |= D3DDIRTYFLAG_COMBINERS;
            }
        }

        pDevice->EndPush(pPush);
    }
}

// Address: 0x0018E090
// Status: matching
extern "C"
void WINAPI D3DDevice_SetIndices(
    D3DIndexBuffer* pIndexBuffer,
    UINT BaseVertexIndex)
{
    CDevice *pDevice = g_pDevice;

    if (pIndexBuffer)
    {
        InternalAddRef(pIndexBuffer);
        D3D__IndexData = (WORD *)pIndexBuffer->Data;
    }
    else
    {
        D3D__IndexData = NULL;
    }

    if (pDevice->m_pIndexBuffer)
    {
        InternalRelease(pDevice->m_pIndexBuffer);
    }

    pDevice->m_pIndexBuffer = pIndexBuffer;
    pDevice->m_IndexBase = BaseVertexIndex;
}

// Address: 0x0018E120
// Status: matching
extern "C"
BOOL WINAPI D3DDevice_IsBusy()
{
    CDevice *pDevice = g_pDevice;
    volatile Nv206eControl *pControl = pDevice->m_pControlDma;
    BYTE *NvBase = pDevice->m_NvBase;

    if (GetPhysicalOffset((void *)pDevice->m_pKickOff) != GetPhysicalOffset((void *)pControl->Get))
    {
        return TRUE;
    }

    return REG_RD32(NvBase, NV_PGRAPH_STATUS) != 0;
}

// Address: 0x0018E160
// Status: matching
extern "C"
void WINAPI D3DDevice_SetTile(
    DWORD Index,
    CONST D3DTILE* pTile)
{
    CDevice *pDevice = g_pDevice;

    if (pTile && pTile->pMemory)
    {
        if (DBG_CHECK(TRUE))
        {
            DWORD i;

            for (i = 0; i < ARRAYSIZE(g_TilePitches); i++)
            {
                if (g_TilePitches[i] == pTile->Pitch)
                {
                    break;
                }
            }

            if (i == ARRAYSIZE(g_TilePitches))
            {
                DPF_ERR("The chip has no such pitch");
            }
        }

        D3DTILE Tile = *pTile;

        // Only a compressed tile takes tags.
        if (!(Tile.Flags & D3DTILE_FLAGS_ZCOMPRESS))
        {
            Tile.ZStartTag = Tile.ZOffset = 0;
        }

        pDevice->m_Tile[Index] = Tile;

        pDevice->m_Miniport.CreateTile(Index, GetGPUAddress(Tile.pMemory), Tile.Size, Tile.Pitch, Tile.Flags,
            Tile.ZStartTag, Tile.ZOffset);
    }
    else
    {
        pDevice->m_Miniport.DestroyTile(Index, pDevice->m_Tile[Index].ZOffset);
        memset(&pDevice->m_Tile[Index], 0, sizeof(pDevice->m_Tile[Index]));
    }
}

// Address: 0x0018E220
// Status: matching
extern "C"
void WINAPI D3DDevice_SetScissors(
    DWORD Count,
    BOOL Exclusive,
    CONST D3DRECT *pRects)
{
    CDevice *pDevice = g_pDevice;
    CONST D3DRECT *pRect;
    D3DRECT Viewport;
    DWORD i;

    if (DBG_CHECK(TRUE))
    {
        for (pRect = pRects, i = 0; i < Count; i++, pRect++)
        {
            if (pRect->x1 >= pRect->x2 || pRect->y1 >= pRect->y2)
            {
                DPF_ERR("Empty rectangle");
            }
        }
    }

    // No rectangles stand for the viewport.
    if (!Count)
    {
        Viewport.x1 = pDevice->m_Viewport.X;
        Viewport.y1 = pDevice->m_Viewport.Y;
        Viewport.x2 = pDevice->m_Viewport.X + pDevice->m_Viewport.Width;
        Viewport.y2 = pDevice->m_Viewport.Y + pDevice->m_Viewport.Height;

        pRects = &Viewport;
        Count = 1;
        Exclusive = FALSE;
    }

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_WINDOW_CLIP_TYPE, Exclusive);

    pPush += 2;

    float ScaleX = pDevice->m_SuperSampleScaleX;
    float ScaleY = pDevice->m_SuperSampleScaleY;

    for (pRect = pRects, i = 0; i < Count; i++, pRect++)
    {
        Push1(pPush, NV097_SET_WINDOW_CLIP_HORIZONTAL(i),
            Round(pRect->x1 * ScaleX) | ((Round(pRect->x2 * ScaleX) - 1) << 16));
        Push1(pPush + 2, NV097_SET_WINDOW_CLIP_VERTICAL(i),
            Round(pRect->y1 * ScaleY) | ((Round(pRect->y2 * ScaleY) - 1) << 16));
        pPush += 4;
    }

    pDevice->EndPush(pPush);

    memcpy(pDevice->m_ScissorsRects, pRects, Count * sizeof(D3DRECT));
    pDevice->m_ScissorsCount = Count;
    pDevice->m_ScissorsExclusive = Exclusive;
}

// Address: 0x0018E3C0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetScreenSpaceOffset(
    float x,
    float y)
{
    CDevice *pDevice = g_pDevice;

    pDevice->m_ScreenSpaceOffsetX = x + KELVIN_BORDER;
    pDevice->m_ScreenSpaceOffsetY = y + KELVIN_BORDER;

    CommonSetPassthroughProgram(pDevice);

    PPUSH pPush = pDevice->StartPush();
    pPush = CommonSetViewport(pDevice, pPush);
    pDevice->EndPush(pPush);
}

}
