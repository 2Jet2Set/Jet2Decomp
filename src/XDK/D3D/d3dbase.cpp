// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   The device's entry points: caps, gamma, resources, transforms, lights, streams and the render target. */
#include "precomp.hpp"

// The tables of the headers that this file uses
// Address: 0x0019A058
// Symbol: ?g_TextureFormat@D3D@@3QBEB
// Address: 0x0019A0A0
// Symbol: ?g_TilePitches@D3D@@3QBKB

namespace D3D {

// What the flicker filter and the soft display filter were last set to, and whether they were
// Address: 0x0019B1FC
BOOL g_FlickerFilterSet;
// Address: 0x0019B1F8
BOOL g_SoftDisplayFilterSet;
// Address: 0x0019B1F4
DWORD g_FlickerFilterValue;
// Address: 0x0019B1F0
BOOL g_SoftDisplayFilterValue;

// The dynamic initializer that stores the guard band entries is the compiler's
// $E1 for this definition (data at 0x0022E480).
// Address: 0x0018E410
// Status: matching
// Symbol: _$E1
const D3DCAPS8 g_DeviceCaps =
{
   D3DDEVTYPE_HAL                           , // DeviceType
   0x0                                      , // AdapterOrdinal
   0x00020000                               , // Caps: D3DCAPS_READ_SCANLINE
   0                                        , // Caps2
   0x0                                      , // Caps3
   0x80000003                               , // PresentationIntervals
   0x0                                      , // CursorCaps
   0x007bbef0                               , // DevCaps
   0x00000cf2                               , // PrimitiveMiscCaps
   0x00377101                               , // RasterCaps
   0x000000ff                               , // ZCmpCaps
   0x00001fff                               , // SrcBlendCaps
   0x00001fff                               , // DestBlendCaps
   0x000000ff                               , // AlphaCmpCaps
   0x00084208                               , // ShadeCaps
   0x0007ec87                               , // TextureCaps
   0x1f030700                               , // TextureFilterCaps
   0x1f030700                               , // CubeTextureFilterCaps
   0x0                                      , // VolumeTextureFilterCaps
   0x00000017                               , // TextureAddressCaps
   0x0                                      , // VolumeTextureAddressCaps
   0x0000001f                               , // LineCaps
   0x1000                                   , // MaxTextureWidth
   0x1000                                   , // MaxTextureHeight
   0x0                                      , // MaxVolumeExtent
   0x00002000                               , // MaxTextureRepeat
   0x0                                      , // MaxTextureAspectRatio
   2                                        , // MaxAnisotropy
   1.0e10                                   , // MaxVertexW
   KELVIN_CAPS_GUARD_BAND_LEFT              , // GuardBandLeft
   KELVIN_CAPS_GUARD_BAND_TOP               , // GuardBandTop
   KELVIN_CAPS_GUARD_BAND_RIGHT             , // GuardBandRight
   KELVIN_CAPS_GUARD_BAND_BOTTOM            , // GuardBandBottom
   0                                        , // ExtentsAdjust
   0x000000ff                               , // StencilCaps
   0x00080004                               , // FVFCaps
   0x00ffffff                               , // TextureOpCaps
   8                                        , // MaxTextureBlendStages
   4                                        , // MaxSimultaneousTextures
   0x000000bb                               , // VertexProcessingCaps
   8                                        , // MaxActiveLights
   0                                        , // MaxUserClipPlanes
   4                                        , // MaxVertexBlendMatrices
   0                                        , // MaxVertexBlendMatrixIndex
   64.0f                                    , // MaxPointSize
   0xffff                                   , // MaxPrimitiveCount
   0xffff                                   , // MaxVertexIndex
   16                                       , // MaxStreams
   0xff                                     , // MaxStreamStride
   0xffff0101                               , // VertexShaderVersion
   0x60                                     , // MaxVertexShaderConst
   0xffff0101                               , // PixelShaderVersion
   1                                        , // MaxPixelShaderValue
};

float __stdcall nvInv(float x);

// Address: 0x0018CB40
// Status: matching
extern "C"
void WINAPI D3DDevice_GetDeviceCaps(
    D3DCAPS8* pCaps) 
{ 
    COUNT_API(API_D3DDEVICE_GETDEVICECAPS);
  
    *pCaps = g_DeviceCaps;
}

// Address: 0x0018CB60
// Status: matching
extern "C"
void WINAPI D3DDevice_SetGammaRamp(
    DWORD Flags,
    CONST D3DGAMMARAMP* pRamp)
{
    COUNT_API(API_D3DDEVICE_SETGAMMARAMP);

    CDevice* pDevice = g_pDevice;
    CMiniport* pMiniport = &(pDevice->m_Miniport);

    // We can only ever have a maximum of two Presents queued up in the push
    // buffer, since we throttle.  Choose between the two gamma ramps based on
    // the LSB of the current present count.

    ULONG RampNo = ((pDevice->m_SwapCount) & 1);

    memcpy(&(pMiniport->m_GammaRamp[RampNo]), pRamp, sizeof(D3DGAMMARAMP));

    pMiniport->m_GammaCurrentIndex = RampNo;

    if (Flags & D3DSGR_IMMEDIATE)
    {
        // Immediately set the gamma ramp values.

        pMiniport->DacProgramGammaRamp(&(pMiniport->m_GammaRamp[RampNo]));
    }
    else
    {
        // Synchronize it with the Vblank flip or immediate flips.

        pMiniport->m_GammaUpdated[RampNo] = TRUE;
    }
}

// Address: 0x0018CBC0
// Status: matching
extern "C"
void WINAPI D3DDevice_GetGammaRamp(
    D3DGAMMARAMP* pRamp)
{
    COUNT_API(API_D3DDEVICE_GETGAMMARAMP);

    CDevice* pDevice = g_pDevice;

    ULONG RampNo = pDevice->m_Miniport.m_GammaCurrentIndex;
    memcpy(pRamp, &(pDevice->m_Miniport.m_GammaRamp[RampNo]), sizeof(D3DGAMMARAMP));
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
    COUNT_API(API_D3DDEVICE_CREATETEXTURE);

    return CreateTexture(Width,
                         Height,
                         1,         // Depth
                         Levels, 
                         Usage,
                         Format,
                         false,     // isCubeMap
                         false,     // isVolumeTexture
                         (D3DBaseTexture **)ppTexture);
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
    COUNT_API(API_D3DDEVICE_CREATEVOLUMETEXTURE);

    return CreateTexture(Width,
                         Height,
                         Depth,
                         Levels, 
                         Usage,
                         Format,
                         false,
                         true,
                         (D3DBaseTexture **)ppVolumeTexture);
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
    COUNT_API(API_D3DDEVICE_CREATEIMAGESURFACE);

    return CreateStandAloneSurface(Width,
                                   Height,
                                   D3DFormat,
                                   ppSurface);
}

//------------------------------------------------------------------------------
// D3DDevice_SetTransform

// Address: 0x0019A130
// A simple log2 table of LOD bias for the super-sampling scale (1.0 .. 3.0).
D3DCONST FLOAT g_LODBias2x[] = { 0.000f, 0.585f, 1.000f, 1.322f, 1.585f };

// Address: 0x0019A108
// Dirty flags raised by each D3DTS_* transform state.
D3DCONST DWORD g_TransformDirtyTable[] =
{
    D3DDIRTYFLAG_TRANSFORM | D3DDIRTYFLAG_LIGHTS,       // D3DTS_VIEW
    D3DDIRTYFLAG_TRANSFORM,                             // D3DTS_PROJECTION
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                     // D3DTS_TEXTURE0
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                     // D3DTS_TEXTURE1
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                     // D3DTS_TEXTURE2
    D3DDIRTYFLAG_TEXTURE_TRANSFORM,                     // D3DTS_TEXTURE3
    D3DDIRTYFLAG_TRANSFORM,                             // D3DTS_WORLD
    D3DDIRTYFLAG_TRANSFORM,                             // D3DTS_WORLD1
    D3DDIRTYFLAG_TRANSFORM,                             // D3DTS_WORLD2
    D3DDIRTYFLAG_TRANSFORM,                             // D3DTS_WORLD3
};

// Address: 0x0018CC60
// Status: matching
extern "C"
void WINAPI D3DDevice_SetTransform(
    DWORD State,
    CONST D3DMATRIX* pMatrix)
{
    COUNT_API(API_D3DDEVICE_SETTRANSFORM);

    DWORD state = (DWORD) State;

    CDevice *pDevice = g_pDevice;

    pDevice->m_Transform[state] = *pMatrix;
    D3D__DirtyFlags |= g_TransformDirtyTable[state];

    // We do a bunch more work here for the infrequently changed projection
    // matrix:

    if (State == D3DTS_PROJECTION)
    {
        // Logic taken from UpdateWInfo:

        if ((pMatrix->_33 == pMatrix->_34) || (pMatrix->_33 == 0.0f))
        {
            pDevice->m_WNear = 0.0f;
            pDevice->m_WFar = 1.0f;
        }
        else
        {
            pDevice->m_WNear = pMatrix->_44 - pMatrix->_43
                / pMatrix->_33 * pMatrix->_34;

            pDevice->m_WFar = (pMatrix->_44 - pMatrix->_43)
                / (pMatrix->_33 - pMatrix->_34)*pMatrix->_34 + pMatrix->_44;
        }

        pDevice->m_InverseWFar = 1.0f / pDevice->m_WFar;

        // Determine if the fog source is Z or W.

        pDevice->m_StateFlags &= ~STATE_FOGSOURCEZ;
        if ((pMatrix->_14 == 0.0f) &&
            (pMatrix->_24 == 0.0f) &&
            (pMatrix->_34 == 0.0f) &&
            (pMatrix->_44 == 1.0f))
        {
            pDevice->m_StateFlags |= STATE_FOGSOURCEZ;
        }

        // Update our cached projection-viewport transform:

        UpdateProjectionViewportTransform();

        // If the fog source has changed and passthrough is active, we need
        // to update the current passthrough program here:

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
    COUNT_API(API_D3DDEVICE_GETTRANSFORM);

    DWORD state = (DWORD) State;

    CDevice *pDevice = g_pDevice;

    *pMatrix = pDevice->m_Transform[state];
}

// Address: 0x0018CDA0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetMaterial(
    CONST D3DMATERIAL8* pMaterial)
{
    COUNT_API(API_D3DDEVICE_SETMATERIAL);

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
    COUNT_API(API_D3DDEVICE_SETVERTICALBLANKCALLBACK);

    D3D::g_pDevice->m_Miniport.m_pVerticalBlankCallback = pCallback;
}

namespace D3D {

// Address: 0x0018CE50
// Status: matching
extern "C"
void WINAPI D3DDevice_BlockUntilVerticalBlank()
{
    COUNT_API(API_D3DDEVICE_BLOCKUNTILVERTICALBLANK);

    CDevice *pDevice = g_pDevice;

    // Reset the event, then block on it.

    pDevice->m_Miniport.m_VerticalBlankEvent.Header.SignalState = 0;

    KeWaitForSingleObject(&pDevice->m_Miniport.m_VerticalBlankEvent,
                          UserRequest,
                          UserMode,
                          FALSE,
                          NULL);
}

// Address: 0x0018CE80
// Status: matching
extern "C"
void WINAPI D3DDevice_GetTile(
    DWORD Index,
    D3DTILE* pTile)
{
    COUNT_API(API_D3DDEVICE_GETTILE);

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
        AvSendTVEncoderOption(pDevice->m_Miniport.m_RegisterBase,
                              AV_OPTION_FLICKER_FILTER,
                              Filter,
                              NULL);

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

    if (!g_SoftDisplayFilterSet || g_SoftDisplayFilterValue != !!Enable)
    {
        AvSendTVEncoderOption(pDevice->m_Miniport.m_RegisterBase,
                              AV_OPTION_ENABLE_LUMA_FILTER,
                              Enable,
                              NULL);

        g_SoftDisplayFilterSet = TRUE;
        g_SoftDisplayFilterValue = !!Enable;
    }
}

// Address: 0x0018CF60
// Status: matching
DWORD PixelJar::GetPitch(
    D3DPixelContainer *pPixels
    )
{
    DWORD Size = pPixels->Size;

    if (!Size)
    {
        DWORD Width = 1 << GetLogWidth(pPixels);

        switch(GetFormat(pPixels))
        {
        case D3DFMT_DXT1:
            return Width * 2;

        case D3DFMT_DXT2:
        case D3DFMT_DXT4:
            return Width * 4;

        default:
            return Width * GetBitsPerPixel(pPixels) / 8;
        }
    }
    else
    {
        return GetLinearPitch(pPixels);
    }
}

// Address: 0x0018CFC0
// Status: matching
DWORD PixelJar::GetSlice(
    D3DPixelContainer *pPixels
    )
{
    DWORD Size = pPixels->Size;
    DWORD BitsPerPixel = PixelJar::GetBitsPerPixel(pPixels);
    DWORD LogMin = MinimumTextureSizeOfD3DFORMAT(GetFormat(pPixels));

    if (!Size)
    {
        DWORD LogWidth = max(LogMin, GetLogWidth(pPixels));
        DWORD LogHeight = max(LogMin, GetLogHeight(pPixels));

        return (1 << (LogWidth + LogHeight)) * BitsPerPixel / 8;
    }
    else
    {
        return PitchFromSize(Size)
               * (/* GetHeight */((Size & D3DSIZE_HEIGHT_MASK) >> D3DSIZE_HEIGHT_SHIFT) + 1);
    }
}

// D3DDevice_Reset
// Address: 0x0018D040
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_Reset(
    D3DPRESENT_PARAMETERS* pPresentationParams)
{
    COUNT_API(API_D3DDEVICE_RESET);
    HRESULT hr;

    CDevice* pDevice = g_pDevice;

    // Flush in case there is still rendering pending in the push buffer,
    // so that the reset is synchronous.

    KickOffAndWaitForIdle();

    // Wait for any last synchronized flip to get processed, in order to
    // make sure that the final frame is displayed, and so that the flip
    // synchronization code doesn't get messed up by the INCREMENT_READ_3D
    // done at the Vblank interrupt.

    while (pDevice->m_Miniport.IsFlipPending())
        ;

    // Recreate the frame and back buffers.

    pDevice->FreeFrameBuffers();
    hr = pDevice->InitializeFrameBuffers(pPresentationParams);

    if (FAILED(hr))
    {
        // This is very bad, an application can't present now, and we're
        // in the wrong mode:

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

    // Set the render target with the new buffers.

    D3DDevice_SetRenderTarget(pDevice->m_pFrameBuffer[0], pDevice->m_pAutoDepthBuffer);

    // Clear the Z and stencil buffers.  We do this mainly to clear stencil
    // to ensure that there's no random bits left in there which may muck
    // up the Z compression.
    //
    // Note that we don't bother with clearing the color buffer.

    D3DDevice_Clear(0, NULL, 3 /* D3DCLEAR_STENCIL | D3DCLEAR_ZBUFFER */, 0, 1.0f, 0);

    return S_OK;
}

// Address: 0x0018D0F0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetRenderTarget(
    D3DSurface* pRenderTarget,
    D3DSurface* pZBuffer)
{
    DWORD multisampleType;
    FLOAT xScale;
    FLOAT yScale;
    DWORD width;
    DWORD height;

    COUNT_API(API_D3DDEVICE_SETRENDERTARGET);

    CDevice* pDevice = g_pDevice;

    // If the render target is NULL, just reuse the existing target.

    if (pRenderTarget == NULL)
    {
        pRenderTarget = pDevice->m_pRenderTarget;
    }

    DWORD pitch = PixelJar::GetPitch(pRenderTarget);
    DWORD Zpitch = pZBuffer ? PixelJar::GetPitch(pZBuffer) : pitch;

    if (pRenderTarget == pDevice->m_pFrameBuffer[0])
    {
        // We're rendering to the back-buffer.  Compute the effective
        // dimensions from the post-filter buffer size multiplied by
        // the antialiasing scale factor:

        multisampleType = D3D__RenderState[D3DRS_MULTISAMPLEMODE];
        xScale = pDevice->m_AntiAliasScaleX;
        yScale = pDevice->m_AntiAliasScaleY;
        width = Round(xScale *
                      PixelJar::GetWidth(pDevice->m_pFrameBuffer[1]));
        height = Round(yScale *
                       PixelJar::GetHeight(pDevice->m_pFrameBuffer[1]));

        // Make sure the resulting dimensions don't exceed our target
        // surface size:

        width = min(width, PixelJar::GetWidth(pDevice->m_pFrameBuffer[0]));
        height = min(height, PixelJar::GetHeight(pDevice->m_pFrameBuffer[0]));
    }
    else
    {
        // We're rendering to a non-back-buffer render target.

        multisampleType = D3D__RenderState[D3DRS_MULTISAMPLERENDERTARGETMODE];
        xScale = 1.0f;
        yScale = 1.0f;
        width = PixelJar::GetWidth(pRenderTarget);
        height = PixelJar::GetHeight(pRenderTarget);
    }

    // Do what we can using hardware multisampling.  'width' and 'height' as
    // given to SET_SURFACE_CLIP should not be expanded values when
    // multisampling.

    DWORD setSurfaceFormatAntiAliasing = 0;
    pDevice->m_StateFlags &= ~STATE_MULTISAMPLING;
    if (multisampleType != D3DMULTISAMPLEMODE_1X)
    {
        pDevice->m_StateFlags |= STATE_MULTISAMPLING;

        // When multisampling, the hardware automatically scales
        // everything for us...

        xScale /= 2.0f;
        width = (width + 1) >> 1;
        setSurfaceFormatAntiAliasing = 0x1000;  // _CENTER_CORNER_2

        if (multisampleType == D3DMULTISAMPLEMODE_4X)
        {
            yScale /= 2.0f;
            height = (height + 1) >> 1;
            setSurfaceFormatAntiAliasing = 0x2000;  // _SQUARE_OFFSET_4
        }
    }

    // Set the render target surface.  'm_pRenderTarget' can be NULL during
    // initialization.

    InternalAddRefSurface(pRenderTarget);

    if (pDevice->m_pRenderTarget)
    {
        pDevice->RecordSurfaceWritePush(pDevice->m_pRenderTarget);

        InternalReleaseSurface(pDevice->m_pRenderTarget);
    }

    pDevice->m_pRenderTarget = pRenderTarget;

    // Set the z-buffer surface.

    if (pDevice->m_pZBuffer)
    {
        pDevice->RecordSurfaceWritePush(pDevice->m_pZBuffer);

        InternalReleaseSurface(pDevice->m_pZBuffer);
    }

    pDevice->m_pZBuffer = pZBuffer;

    if (pZBuffer)
    {
        InternalAddRefSurface(pDevice->m_pZBuffer);

        PixelJar::GetDepthBufferScale(pZBuffer, &pDevice->m_ZScale);
    }

    // Tell the hardware about the new buffers.

    PPUSH pPush = pDevice->StartPush();

    // Work around a hardware problem: hitting the surface registers twice
    // makes sure the hardware registers the new stride and offset values.

    DWORD colorOffset = pRenderTarget->Data;
    DWORD Zoffset = (pZBuffer != NULL) ? pZBuffer->Data : 0;

    for (DWORD iterations = 0; iterations < 2; iterations++)
    {
        Push1(pPush, NV097_NO_OPERATION, 0);
        Push1(pPush + 2, NV097_SET_SURFACE_PITCH, (Zpitch << 16) | (pitch & 0xffff));
        Push1(pPush + 4, NV097_NO_OPERATION, 0);
        Push1(pPush + 6, NV097_WAIT_FOR_IDLE, 0);
        pPush += 8;

        Push1(pPush, NV097_NO_OPERATION, 0);
        Push1(pPush + 2, NV097_SET_SURFACE_COLOR_OFFSET, colorOffset);
        Push1(pPush + 4, NV097_NO_OPERATION, 0);
        Push1(pPush + 6, NV097_WAIT_FOR_IDLE, 0);
        pPush += 8;

        Push1(pPush, NV097_NO_OPERATION, 0);
        Push1(pPush + 2, NV097_SET_SURFACE_ZETA_OFFSET, Zoffset);
        Push1(pPush + 4, NV097_NO_OPERATION, 0);
        Push1(pPush + 6, NV097_WAIT_FOR_IDLE, 0);
        pPush += 8;
    }

    Push2(pPush, NV097_SET_SURFACE_CLIP_HORIZONTAL,
           width << 16,
           height << 16);

    // Set the special Z formats.

    pPush = CommonSetControl0(pDevice, pPush + 3);

    // Enable Z (or not).

    Push1(pPush,
           NV097_SET_DEPTH_TEST_ENABLE,
           ((D3D__RenderState[D3DRS_ZENABLE] != 0) &&
            (pDevice->m_pZBuffer != NULL)));

    // Enable stencil (or not).

    Push1(pPush + 2,
           NV097_SET_STENCIL_TEST_ENABLE,
           (D3D__RenderState[D3DRS_STENCILENABLE] &&
            (pDevice->m_pZBuffer != NULL)));

    pPush += 4;

    // Handle any pending flip synchronization:

    if ((pDevice->m_StateFlags & STATE_FLIPSTALLPENDING) &&
        (pRenderTarget == pDevice->m_pFrameBuffer[0]))
    {
        pDevice->m_StateFlags &= ~STATE_FLIPSTALLPENDING;

        Push1(pPush, NV097_FLIP_STALL, 0);

        pPush += 2;
    }

    // Set the surface type and multisampling mode.

    Push1(pPush, NV097_SET_SURFACE_FORMAT,
           setSurfaceFormatAntiAliasing
           | PixelJar::GetSurfaceFormat(pRenderTarget, pZBuffer));

    pDevice->EndPush(pPush + 2);

    pDevice->m_SuperSampleScaleX = xScale;
    pDevice->m_SuperSampleScaleY = yScale;

    FLOAT minScale = min(xScale, yScale);

    if (minScale != pDevice->m_SuperSampleScale)
    {
        pDevice->m_SuperSampleScale = minScale;
        pDevice->m_SuperSampleLODBias = g_LODBias2x[Round(2.0f * minScale) - 2];

        // Point sprites and line widths are both affected by the super-
        // sampling factor:

        D3D__DirtyFlags |= D3DDIRTYFLAG_POINTPARAMS;

        D3DDevice_SetRenderStateNotInline(D3DRS_LINEWIDTH,
                                          D3D__RenderState[D3DRS_LINEWIDTH]);
    }

    // Changing the antialiasing scale factors will affect the XYZRHW program
    // if loaded.

    CommonSetPassthroughProgram(pDevice);

    // Update the viewport, to reflect the new dimensions, possible new
    // ZScale, and new supersampling scaling.

    D3DVIEWPORT8 viewport = { 0, 0, 0x7fffffff, 0x7fffffff, 0.0f, 1.0f };

    D3DDevice_SetViewport(&viewport);

    // Update the DXT noise-enable status if necessary:

    D3DDevice_SetRenderState_Dxt1NoiseEnable(
                                D3D__RenderState[D3DRS_DXT1NOISEENABLE]);
}

// Address: 0x0018D620
// Status: matching
extern "C"
void WINAPI D3DDevice_GetBackBuffer(
    INT BackBuffer,
    DWORD Type,
    D3DSurface** ppBackBuffer)
{
    DWORD index;

    COUNT_API(API_D3DDEVICE_GETBACKBUFFER);

    CDevice* pDevice = g_pDevice;

    // -1 is the current frame buffer, 0 is the currently rendered back buffer:

    if (BackBuffer == -1)
        index = 1;
    else if (BackBuffer == 0)
        index = 0;
    else
        index = 2;

    *ppBackBuffer = pDevice->m_pFrameBuffer[index];
    (*ppBackBuffer)->AddRef();
}

// Address: 0x0018D660
// Status: matching
extern "C"
void WINAPI D3DDevice_GetRasterStatus(
    D3DRASTER_STATUS* pRasterStatus)
{
    COUNT_API(API_D3DDEVICE_GETRASTERSTATUS);

    ULONG value;
    CDevice* pDevice = g_pDevice;
    BYTE* NvBase = pDevice->m_NvBase;

    value = REG_RD32(NvBase, 0x600808) & 0x7ff;

    if (value == 0 || value >= PixelJar::GetHeight(pDevice->m_pFrameBuffer[1]))
    {
        pRasterStatus->InVBlank = TRUE;
        pRasterStatus->ScanLine = 0;
    }
    else
    {
        pRasterStatus->InVBlank = FALSE;
        pRasterStatus->ScanLine = value;
    }
}

//----------------------------------------------------------------------------
// Helper function to copy rectangles around in video memory.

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

    PPUSH pPush;

    // Set up the surfaces.

    pPush = pDevice->StartPush();

    // NV062_SET_COLOR_FORMAT,
    // NV062_SET_PITCH,
    // NV062_SET_OFFSET_SOURCE and
    // NV062_SET_OFFSET_DESTIN

    pPush[0] = EncodeMethod(SUBCH_RECTCOPYSURFACES, NV062_SET_COLOR_FORMAT, 4);
    pPush[1] = Format;
    pPush[2] = (SourcePitch & 0xffff) | (DestPitch << 16);
    pPush[3] = SourceOffset;
    pPush[4] = DestOffset;

    pDevice->EndPush(pPush + 5);

    // Run the copies.

    while (Count--)
    {
        pPush = pDevice->StartPush();

        DWORD SourcePoint = (pRect->left & 0xffff) | (pRect->top << 16);

        DWORD DestPoint = (pPoint->x & 0xffff) | (pPoint->y << 16);

        DWORD Size = ((pRect->right - pRect->left) & 0xffff)
                     ^ ((pRect->bottom - pRect->top) << 16);

        // NV05F_CONTROL_POINT_IN,
        // NV05F_CONTROL_POINT_OUT,
        // NV05F_SIZE

        pPush[0] = EncodeMethod(SUBCH_RECTCOPY, NV09F_CONTROL_POINT_IN, 3);
        pPush[1] = SourcePoint;
        pPush[2] = DestPoint;
        pPush[3] = Size;

        pDevice->EndPush(pPush + 4);

        pRect++;
        pPoint++;
    }
}

// The library keeps only the release-build path: the debug validation is
// compiled out.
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
    COUNT_API(API_D3DDEVICE_COPYRECTS);

    const DWORD MaxRectangles = 16;

    RECT Rectangles[MaxRectangles];
    POINT Points[MaxRectangles];
    DWORD SwizzledColumns;
    DWORD SwizzledRows;

    DWORD BytesPerPixel = PixelJar::GetBitsPerPixel(pSourceSurface) / 8;
    DWORD SourcePitch = PixelJar::GetPitch(pSourceSurface);
    DWORD DestPitch = PixelJar::GetPitch(pDestinationSurface);
    BOOL IsSwizzledFormat = IsSwizzledD3DFORMAT(PixelJar::GetFormat(pSourceSurface))
                         || IsCompressedD3DFORMAT(PixelJar::GetFormat(pSourceSurface));

    CDevice* pDevice = g_pDevice;
    DWORD CopyRectColorFormat = pDevice->m_CopyRectState.ColorFormat;

    // Special case, passing cRects == 0 will copy the entire first
    // surface to the second.

    if (cRects == 0)
    {
        cRects = 1;
    }

    // Swizzled and compressed textures need to be jiggled to get them to
    // copy using these routines, especially because this class has a
    // minimum pitch of 64 bytes.

    if (IsSwizzledFormat)
    {
        DWORD Slice = PixelJar::GetSlice(pSourceSurface);

        // The max pitch is 8128.  Just do one row if it fits.

        if (Slice <= 8128)
        {
            SourcePitch = (Slice + 63) & ~63;
            DestPitch = SourcePitch;

            SwizzledColumns = Slice;
            SwizzledRows = 1;
        }
        else
        {
            SourcePitch = 4096;
            DestPitch = 4096;

            SwizzledColumns = 4096;
            SwizzledRows = Slice / 4096;
        }

        if (CopyRectColorFormat == 0)
        {
            BytesPerPixel = 1;
        }
        else
        {
            SwizzledColumns /= BytesPerPixel;
        }
    }

    // Set up our ColorFormat.

    DWORD ColorFormat;

    if (CopyRectColorFormat == 0)
    {
        switch (BytesPerPixel)
        {
        default:
            ColorFormat = 0xa;  // NV062_SET_COLOR_FORMAT_LE_A8R8G8B8
            break;

        case 2:
            ColorFormat = 4;    // NV062_SET_COLOR_FORMAT_LE_R5G6B5
            break;

        case 1:
            ColorFormat = 1;    // NV062_SET_COLOR_FORMAT_LE_Y8
            break;
        }
    }
    else
    {
        ColorFormat = CopyRectColorFormat;
    }

    // Copy 16 rectangles at a time.

    do
    {
        RECT *pRectangles;
        POINT *pPoints;

        DWORD RectangleCount = min(MaxRectangles, cRects);
        cRects -= RectangleCount;

        // Figure out the arrays of rectangles to copy.

        if (pSourceRectsArray)
        {
            pRectangles = (RECT *)pSourceRectsArray;

            pSourceRectsArray += MaxRectangles;
        }
        else
        {
            pRectangles = Rectangles;

            for (DWORD i = 0; i < RectangleCount; i++)
            {
                Rectangles[i].top = 0;
                Rectangles[i].bottom = PixelJar::GetHeight(pSourceSurface);
                Rectangles[i].left = 0;
                Rectangles[i].right = PixelJar::GetWidth(pSourceSurface);
            }
        }

        if (pDestPointsArray)
        {
            pPoints = (POINT *)pDestPointsArray;

            pDestPointsArray += MaxRectangles;
        }
        else
        {
            pPoints = Points;

            for (DWORD i = 0; i < RectangleCount; i++)
            {
                Points[i].x = pRectangles[i].left;
                Points[i].y = pRectangles[i].top;
            }
        }

        // Adjust the rectangles to handle swizzled and compressed
        // textures.

        if (IsSwizzledFormat)
        {
            for (DWORD i = 0; i < RectangleCount; i++)
            {
                pRectangles[i].left = 0;
                pRectangles[i].top = 0;
                pRectangles[i].right = SwizzledColumns;
                pRectangles[i].bottom = SwizzledRows;
            }
        }

        GPUCopyVideoRectangle(
            ColorFormat,
            pSourceSurface->Data,
            SourcePitch,
            pDestinationSurface->Data,
            DestPitch,
            RectangleCount,
            pRectangles,
            pPoints);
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
    COUNT_API(API_D3DDEVICE_GETDEPTHSTENCILSURFACE);

    CDevice *pDevice = g_pDevice;

    *ppZStencilSurface = pDevice->m_pZBuffer;

    if (*ppZStencilSurface)
    {
        (*ppZStencilSurface)->AddRef();
        return S_OK;
    }
    else
    {
        return D3DERR_NOTFOUND;
    }
}

// Address: 0x0018DAA0
// Status: matching
extern "C"
void WINAPI D3DDevice_SetViewport(
    CONST D3DVIEWPORT8* pViewport)
{
    D3DSurface* pSurface;

    COUNT_API(API_D3DDEVICE_SETVIEWPORT);

    CDevice* pDevice = g_pDevice;

    // Clip to the current render target.  For antialiasing, we always
    // use the size of the post-filter buffer:

    if (pDevice->m_pRenderTarget == pDevice->m_pFrameBuffer[0])
        pSurface = pDevice->m_pFrameBuffer[1];
    else
        pSurface = pDevice->m_pRenderTarget;

    DWORD left = max(pViewport->X, 0);
    DWORD top = max(pViewport->Y, 0);
    DWORD right = min(pViewport->X + pViewport->Width,
                      (INT) PixelJar::GetWidth(pSurface));
    DWORD bottom = min(pViewport->Y + pViewport->Height,
                       (INT) PixelJar::GetHeight(pSurface));

    // Stash away the result:

    pDevice->m_Viewport.X = left;
    pDevice->m_Viewport.Y = top;
    pDevice->m_Viewport.Width = right - left;
    pDevice->m_Viewport.Height = bottom - top;
    pDevice->m_Viewport.MinZ = pViewport->MinZ;
    pDevice->m_Viewport.MaxZ = pViewport->MaxZ;

    // Update the cached projection-viewport transform, and dirty the
    // transforms:

    UpdateProjectionViewportTransform();

    // Set the window clipping.

    D3DDevice_SetScissors(0, 0, NULL);

    // Set the viewport scaling.

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetViewport(pDevice, pPush);

    pDevice->EndPush(pPush);

    // Point parameters are dependent upon the viewport height:

    D3D__DirtyFlags |= D3DDIRTYFLAG_POINTPARAMS;
}

// Address: 0x0018DC00
// Status: matching
extern "C"
HRESULT WINAPI D3DDevice_SetLight(
    DWORD Index,
    CONST D3DLIGHT8* pLight8)
{
    COUNT_API(API_D3DDEVICE_SETLIGHT);

    CDevice* pDevice = g_pDevice;

    // Grow the lights array if necessary:

    DWORD count = pDevice->m_LightCount;

    if (Index >= count)
    {
        // Always round up to a multiple of 16:

        DWORD newCount = (Index + 16) & ~0xf;

        Light* pLights = (Light*) MemAllocNoZero(newCount * sizeof(Light));

        if (pLights == NULL)
        {
            return E_OUTOFMEMORY;
        }

        // Before the copy, run through the active lights linked-list
        // and add the offset to every pointer, thereby updating all
        // the 'Next' pointers:

        DWORD delta = (DWORD) pLights - (DWORD) pDevice->m_pLights;

        Light** ppNext = &pDevice->m_pActiveLights;
        Light** ppNextNext;

        while (*ppNext != NULL)
        {
            ppNextNext = &((*ppNext)->pNext);
            *((DWORD*) ppNext) += delta;
            ppNext = ppNextNext;
        }

        // Copy:

        memcpy(pLights, pDevice->m_pLights, count * sizeof(Light));
        memset(pLights + count, 0, (newCount - count) * sizeof(Light));

        // Free the old array and remember the new values:

        MemFree(pDevice->m_pLights);

        pDevice->m_LightCount = newCount;
        pDevice->m_pLights = pLights;
    }

    Light* pLight = &pDevice->m_pLights[Index];

    pLight->Light8 = *pLight8;
    pLight->Flags |= (LIGHT_SET | 2 /* LIGHT_STATEBLOCK_SET */);

    if (pLight->Light8.Type != D3DLIGHT_POINT)
    {
        // Negate direction vector to align with OpenGL:

        ReverseVector3(&pLight->Direction, &pLight->Light8.Direction);

        NormalizeVector3(&pLight->Direction);

        if (pLight->Light8.Type == D3DLIGHT_SPOT)
        {
            // Calculate falloff and direction:

            Explut(pLight->Light8.Falloff, &pLight->Falloff_L, &pLight->Falloff_M);

            pLight->Falloff_N = 1.0f + pLight->Falloff_L - pLight->Falloff_M;

            // Attenuate the spot direction to get falloff to work:

            FLOAT theta2 = Cos(0.5f * pLight->Light8.Theta);
            FLOAT phi2 = Cos(0.5f * pLight->Light8.Phi);

            // Handle case in which theta gets close to or overtakes phi, since
            // hardware can't:

            if (phi2 >= theta2)     // Outer angle <= inner angle, oops
            {
                // Make outer angle cosine slightly smaller:

                phi2 = 0.999f * theta2;
            }

            pLight->Scale = nvInv(theta2 - phi2);
            pLight->W = -phi2 * pLight->Scale;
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
    COUNT_API(API_D3DDEVICE_LIGHTENABLE);

    CDevice* pDevice = g_pDevice;

    // If the light hasn't already been created, we create a default light:

    if ((Index >= pDevice->m_LightCount) ||
        !(pDevice->m_pLights[Index].Flags & LIGHT_SET))
    {
        // Set the light's default value:

        D3DLIGHT8 light;
        memset(&light, 0, sizeof(light));

        light.Type = D3DLIGHT_DIRECTIONAL;
        light.Direction.z = 1.0f;
        light.Diffuse.r = 1.0f;
        light.Diffuse.g = 1.0f;
        light.Diffuse.b = 1.0f;

        // Ugh, even on retail we do a run-time check for failure here, to
        // account for allocation failure:

        HRESULT res = D3DDevice_SetLight(Index, &light);

        if (res != S_OK)
            return res;
    }

    Light* pLight = &pDevice->m_pLights[Index];

    // Make a note that this light has been enabled or disabled, for the
    // purposes of our state-block support:

    pLight->Flags |= LIGHT_STATEBLOCK_ENABLED;

    // First remove the light from the active list, if it's there.
    // Initially, &pPrevious->pNext == &pDevice->m_pActiveLights:

    Light* pPrevious = (Light*) ((BYTE*) &pDevice->m_pActiveLights
                                            - offsetof(Light, pNext));
    Light* pThis = pDevice->m_pActiveLights;

    while (pThis != NULL)
    {
        if (pThis == pLight)
        {
            pPrevious->pNext = pThis->pNext;

            break;          // ======>
        }

        // Advance:

        pPrevious = pThis;
        pThis = pThis->pNext;
    }

    // If enabling, insert the light at the head of the list:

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
    COUNT_API(API_D3DDEVICE_GETTEXTURE);

    CDevice *pDevice = g_pDevice;
    D3DBaseTexture **Textures = pDevice->m_Textures;

    if (Textures[Stage])
    {
        Textures[Stage]->AddRef();
    }

    *ppTexture = Textures[Stage];
}

// Address: 0x0018DF10
// Status: matching
extern "C"
void WINAPI D3DDevice_SetTexture(
    DWORD Stage,
    D3DBaseTexture* pTexture)
{
    PPUSH pPush;

    COUNT_API(API_D3DDEVICE_SETTEXTURE);

    CDevice *pDevice = g_pDevice;

    D3DBaseTexture* pPrevious = pDevice->m_Textures[Stage];

    if (pPrevious)
    {
        pDevice->RecordResourceReadPush(pPrevious);

        InternalRelease(pPrevious);
    }

    pDevice->m_Textures[Stage] = pTexture;

    if (!pTexture)
    {
        pPush = pDevice->StartPush();

        // Disable the texture unit:

        Push1(pPush, NV097_SET_TEXTURE_CONTROL0(Stage), 0);

        pDevice->EndPush(pPush + 2);

        // Set it up so that the new SetTexture will re-enable the shader
        // program again:

        pDevice->m_TextureCubemapAndDimension[Stage] = ~0;

        // The combiner logic needs to know whether a texture is present or
        // not.  We also need to update the shader program:

        D3D__DirtyFlags |= (D3DDIRTYFLAG_COMBINERS |
                                  D3DDIRTYFLAG_SHADER_STAGE_PROGRAM);
    }
    else
    {
        // Reference the new texture:

        InternalAddRef(pTexture);

        pPush = pDevice->StartPush();

        // Tell the hardware where and what format:

        Push2(pPush,
              NV097_SET_TEXTURE_OFFSET(Stage),
              pTexture->Data,
              pTexture->Format);

        pPush += 3;

        if (pTexture->Size != 0)
        {
            DWORD width = PixelJar::GetLinearWidth(pTexture);
            DWORD height = PixelJar::GetLinearHeight(pTexture);
            DWORD pitch = PixelJar::GetLinearPitch(pTexture);

            // It's an image format, so we have to set the dimension and
            // stride:

            Push1(pPush,
                  NV097_SET_TEXTURE_CONTROL1(Stage),
                  pitch << 16);

            Push1(pPush + 2,
                  NV097_SET_TEXTURE_IMAGE_RECT(Stage),
                  (width << 16) | height);

            pPush += 4;
        }

        // If the cubemap-ness or dimensionality of the new texture is
        // different from that of the old, we have to reprogram the
        // shader stage program:

        DWORD cubenessAndDimensionality = pTexture->Format & 0xf4;

        if (pDevice->m_TextureCubemapAndDimension[Stage]
                != cubenessAndDimensionality)
        {
            pDevice->m_TextureCubemapAndDimension[Stage]
                = cubenessAndDimensionality;

            // Recompute the shader program because of the new texture type:

            D3D__DirtyFlags |= D3DDIRTYFLAG_SHADER_STAGE_PROGRAM;

            if (pPrevious == NULL)
            {
                // Enable the texture unit, since we got here because the
                // previously set texture was NULL:

                Push1(pPush,
                      NV097_SET_TEXTURE_CONTROL0(Stage),
                      pDevice->m_TextureControl0Enabled[Stage]);

                pPush += 2;

                // The combiner logic needs to know whether a texture is
                // present or not.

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
    COUNT_API(API_D3DDEVICE_SETINDICES);

    CDevice* pDevice = g_pDevice;

    // Reference the new, release the old, remembering that either may be
    // NULL:

    if (pIndexBuffer)
    {
        InternalAddRef(pIndexBuffer);

        D3D__IndexData = (WORD*) pIndexBuffer->Data;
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
    COUNT_API(API_D3DDEVICE_ISBUSY);

    CDevice *pDevice = g_pDevice;

    BYTE *reg = pDevice->m_NvBase;

    // See if the chip is idle.

    if (GetPhysicalOffset((void*) pDevice->HwGet()) !=
        GetPhysicalOffset((void*) pDevice->m_pKickOff))
    {
        return TRUE;
    }

    // Note that the status check has to come AFTER the push-buffer
    // 'get' check:

    return (REG_RD32(reg, 0x400700) != 0);
}

// Address: 0x0018E160
// Status: matching
extern "C"
void WINAPI D3DDevice_SetTile(
    DWORD Index,
    CONST D3DTILE* pTile)
{
    COUNT_API(API_D3DDEVICE_SETTILE);

    CDevice* pDevice = g_pDevice;

    if ((pTile == NULL) || (pTile->pMemory == NULL))
    {
        // Note that we let the same tile be cleared multiple times.

        pDevice->m_Miniport.DestroyTile(Index, pDevice->m_Tile[Index].ZOffset);
        memset(&pDevice->m_Tile[Index], 0, sizeof(D3DTILE));
        return;
    }

    if (DBG_CHECK(TRUE))
    {
        DWORD i;

        for (i = 0; i < ARRAYSIZE(g_TilePitches); i++)
        {
            if (pTile->Pitch == g_TilePitches[i])
                break;
        }

        if (i == ARRAYSIZE(g_TilePitches))
        {
            DPF_ERR("D3DDevice_SetTile - invalid pitch");
        }
    }

    D3DTILE tile = *pTile;

    if (!(tile.Flags & D3DTILE_FLAGS_ZCOMPRESS))
    {
        tile.ZOffset = 0;
        tile.ZStartTag = 0;
    }

    pDevice->m_Tile[Index] = tile;

    pDevice->m_Miniport.CreateTile(Index,
                                   GetGPUAddress(tile.pMemory),
                                   tile.Size,
                                   tile.Pitch,
                                   tile.Flags,
                                   tile.ZStartTag,
                                   tile.ZOffset);
}

// Sets the window clip rectangles (scissors), scaled for supersampling.
// Address: 0x0018E220
// Status: matching
extern "C"
void WINAPI D3DDevice_SetScissors(
    DWORD Count,
    BOOL Exclusive,
    CONST D3DRECT *pRects)
{
    COUNT_API(API_D3DDEVICE_SETSCISSORS);

    CONST D3DRECT* pRect;
    D3DRECT rect;
    DWORD i;

    CDevice* pDevice = g_pDevice;

    if (DBG_CHECK(TRUE))
    {
        if (Count >= D3DSCISSORS_MAX)
        {
            DPF_ERR("Count can't be more than D3DSCISSORS_MAX (8)");
        }
        if (Exclusive > TRUE)
        {
            DPF_ERR("Invalid Exclusive value");
        }
        if ((pRects == NULL) && (Count > 0))
        {
            DPF_ERR("pRects can be NULL only if Count is zero");
        }
        for (pRect = pRects, i = 0; i < Count; i++, pRect++)
        {
            if ((pRect->x1 >= pRect->x2) ||
                (pRect->y1 >= pRect->y2) ||
                (pRect->x1 < 0) ||
                (pRect->y1 < 0) ||
                (pRect->x2 > 4095) ||
                (pRect->y2 > 4095))
            {
                DPF_ERR("Rectangle dimension invalid or out of range");
            }
        }
    }

    if (Count == 0)
    {
        rect.x1 = pDevice->m_Viewport.X;
        rect.y1 = pDevice->m_Viewport.Y;
        rect.x2 = rect.x1 + pDevice->m_Viewport.Width;
        rect.y2 = rect.y1 + pDevice->m_Viewport.Height;

        Exclusive = FALSE;
        pRects = &rect;
        Count = 1;
    }

    // Let the hardware know:

    PPUSH pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_WINDOW_CLIP_TYPE, Exclusive);

    pPush += 2;

    FLOAT xScale = pDevice->m_SuperSampleScaleX;
    FLOAT yScale = pDevice->m_SuperSampleScaleY;

    for (pRect = pRects, i = 0; i < Count; i++, pRect++)
    {
        Push1(pPush,
              NV097_SET_WINDOW_CLIP_HORIZONTAL(i),
              Round(xScale * pRect->x1) |
              ((Round(xScale * pRect->x2) - 1) << 16));

        Push1(pPush + 2,
              NV097_SET_WINDOW_CLIP_VERTICAL(i),
              Round(yScale * pRect->y1) |
              ((Round(yScale * pRect->y2) - 1) << 16));

        pPush += 4;
    }

    pDevice->EndPush(pPush);

    // Remember the new settings:

    memcpy(&pDevice->m_ScissorsRects[0], pRects, Count * sizeof(D3DRECT));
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
    COUNT_API(API_D3DDEVICE_SETSCREENSPACEOFFSET);

    CDevice* pDevice = g_pDevice;

    // We always add KELVIN_BORDER to the offset to match D3D's pixel
    // conventions.

    pDevice->m_ScreenSpaceOffsetX = KELVIN_BORDER + x;
    pDevice->m_ScreenSpaceOffsetY = KELVIN_BORDER + y;

    CommonSetPassthroughProgram(pDevice);

    PPUSH pPush = pDevice->StartPush();

    pPush = CommonSetViewport(pDevice, pPush);

    pDevice->EndPush(pPush);
}

}
