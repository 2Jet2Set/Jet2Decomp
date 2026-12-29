// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   What creating and resetting the device does to the hardware, and undoing it. */
#include "precomp.hpp"

// The tiles the driver takes for itself
#define TILE_FRAMEBUFFER            0
#define TILE_ZBUFFER                1

// The fields of a D3DMULTISAMPLE_TYPE
#define ANTIALIAS_NONE              0x00011
#define ANTIALIAS_ACTIVE            0x03000
#define ANTIALIAS_MULTISAMPLE       0x01000
#define ANTIALIAS_QUINCUNX          0x00100
#define ANTIALIAS_GAUSSIAN          0x00200
#define ANTIALIAS_SCALE_MASK        0x000ff
#define ANTIALIAS_FORMAT_MASK       0xf0000
#define ANTIALIAS_XSCALE(Type)      (((Type) >> 4) & 0xf)
#define ANTIALIAS_YSCALE(Type)      ((Type) & 0xf)

// Writes back and invalidates the processor caches.
__forceinline void FlushCpuCache()
{
    __asm wbinvd
}

namespace D3D {

// Creates the DMA contexts and graphics objects, points the pusher at the
// push buffer, then builds the frame buffers and the default state.  This is
// called only by Direct3D_CreateDevice, not by Reset.  The inline asm keeps
// the compiler from optimizing the body, which is why every member access
// reloads `this` from the stack.  Both asm pieces come in through
// __forceinline helpers (FlushCpuCache, KeGetCurrentPrcb): asm written in the
// body itself forces a biased ebp frame, inlined asm keeps an esp
// frame with `this` at [esp+0].
// Address: 0x00192090
// Status: matching
HRESULT CDevice::Init(
    D3DPRESENT_PARAMETERS *pPresentationParams)
{
    HRESULT hr;

    // Calculate the amount of cached contiguous memory we need and allocate
    // it: a 32 byte semaphore and four notifiers (2 kelvin, 2 memcpy).

    DWORD SemaphoreSize = 32;
    DWORD NotifierSize = sizeof(NvNotification) * 4;
    DWORD CachedSize = SemaphoreSize + NotifierSize;

    m_pCachedContiguousMemoryBase =
        (BYTE *)MmAllocateContiguousMemoryEx(CachedSize,
                                             0,
                                             AGP_APERTURE_BYTES - 1,
                                             0,
                                             PAGE_READWRITE);

    if (!m_pCachedContiguousMemoryBase)
    {
        return E_OUTOFMEMORY;
    }

    // Remember the semaphore location.

    m_pGpuTime = (volatile DWORD *)(m_pCachedContiguousMemoryBase);

    // Set up the notification buffers

    m_pKelvinNotifiers = (volatile NvNotification *)
        ((BYTE *)m_pGpuTime + SemaphoreSize);
    m_pMemCopyNotifiers = m_pKelvinNotifiers + 2;

    memset((void *)m_pKelvinNotifiers, 0, NotifierSize);

    // Initialize the push buffer

    InitializePushBuffer();

    // Make sure the very first DrawPrim initializes all the lazy state:

    D3D__DirtyFlags |= D3DDIRTYFLAG_REALLY_FILTHY;

    // Initialize miniport

    CMiniport* pMiniport = &m_Miniport;
    void *pControlDma;

    ULONG HostMemoryBase = 0;
    ULONG HostMemoryLimit = AGP_APERTURE_BYTES - INSTANCE_MEM_MAXSIZE - 1;

    CMiniport::OBJECTINFO InMemoryCtxDma;
    CMiniport::OBJECTINFO FromMemoryCtxDma;
    CMiniport::OBJECTINFO ToMemoryCtxDma;
    CMiniport::OBJECTINFO ColorCtxDma;
    CMiniport::OBJECTINFO ZetaCtxDma;
    CMiniport::OBJECTINFO CopyCtxDma;
    CMiniport::OBJECTINFO NotifierCtxDma;
    CMiniport::OBJECTINFO MemCopyNotifierCtxDma;
    CMiniport::OBJECTINFO CachedMemoryCtxDma;
    CMiniport::OBJECTINFO PusherCtxDma;
    CMiniport::OBJECTINFO SemaphoreCtxDma;
    CMiniport::OBJECTINFO KelvinObj;
    CMiniport::OBJECTINFO MemCopyObj;
    CMiniport::OBJECTINFO RectCopyObj;
    CMiniport::OBJECTINFO RectCopySurfacesObj;
    CMiniport::OBJECTINFO RectCopyPatternObj;
    CMiniport::OBJECTINFO RectCopyColorKeyObj;
    CMiniport::OBJECTINFO RectCopyRopObj;
    CMiniport::OBJECTINFO RectCopyBeta1Obj;
    CMiniport::OBJECTINFO RectCopyBeta4Obj;
    CMiniport::OBJECTINFO RectCopyClipRectangleObj;
    CMiniport::OBJECTINFO RectCopyNullObj;

    pMiniport->InitHardware();

    // Create DMA contexts for video memory

    pMiniport->CreateCtxDmaObject(3, NV01_CONTEXT_DMA_IN_MEMORY,
                                  (PVOID)HostMemoryBase, HostMemoryLimit,
                                  &InMemoryCtxDma);
    pMiniport->CreateCtxDmaObject(5, NV01_CONTEXT_DMA_FROM_MEMORY,
                                  (PVOID)HostMemoryBase, HostMemoryLimit,
                                  &FromMemoryCtxDma);
    pMiniport->CreateCtxDmaObject(4, NV01_CONTEXT_DMA_TO_MEMORY,
                                  (PVOID)HostMemoryBase, HostMemoryLimit,
                                  &ToMemoryCtxDma);

    // Create DMA context for renderable buffers

    pMiniport->CreateCtxDmaObject(9, NV01_CONTEXT_DMA_IN_MEMORY,
                                  (PVOID)HostMemoryBase, HostMemoryLimit,
                                  &ColorCtxDma);
    m_ColorContextDmaInstance = ColorCtxDma.Instance;

    pMiniport->CreateCtxDmaObject(10, NV01_CONTEXT_DMA_IN_MEMORY,
                                  (PVOID)HostMemoryBase, HostMemoryLimit,
                                  &ZetaCtxDma);
    m_ZetaContextDmaInstance = ZetaCtxDma.Instance;

    pMiniport->CreateCtxDmaObject(11, NV01_CONTEXT_DMA_IN_MEMORY,
                                  (PVOID)HostMemoryBase, HostMemoryLimit,
                                  &CopyCtxDma);
    m_CopyContextDmaInstance = CopyCtxDma.Instance;

    // Create DMA context for notifications

    pMiniport->CreateCtxDmaObject(2, NV01_CONTEXT_DMA_TO_MEMORY,
                                  (void *)m_pKelvinNotifiers,
                                  (2 * sizeof(NvNotification) - 1),
                                  &NotifierCtxDma);

    pMiniport->CreateCtxDmaObject(7, NV01_CONTEXT_DMA_IN_MEMORY,
                                  (void *)m_pMemCopyNotifiers,
                                  (2 * sizeof(NvNotification) - 1),
                                  &MemCopyNotifierCtxDma);

    // Create DMA context for cached memory.

    pMiniport->CreateCtxDmaObject(12, NV01_CONTEXT_DMA_IN_MEMORY,
                                  (void *)0x80000000,
                                  0x10000000,
                                  &CachedMemoryCtxDma);

    // Allocate context DMA for the semaphore

    pMiniport->CreateCtxDmaObject(8, NV01_CONTEXT_DMA_IN_MEMORY,
                                  (PVOID)((void *)m_pGpuTime),
                                  SemaphoreSize,
                                  &SemaphoreCtxDma);

    // Allocate context DMA for the push buffer

    pMiniport->CreateCtxDmaObject(6, NV01_CONTEXT_DMA_FROM_MEMORY,
                                  (PVOID)HostMemoryBase, HostMemoryLimit,
                                  &PusherCtxDma);

    // Initialize the DMA channel

    pMiniport->InitDMAChannel(NV20_CHANNEL_DMA,
                              NULL,
                              &PusherCtxDma,
                              0,
                              &pControlDma);

    // Bind context DMAs to the channel

    pMiniport->BindToChannel(&PusherCtxDma);
    pMiniport->BindToChannel(&CachedMemoryCtxDma);
    pMiniport->BindToChannel(&NotifierCtxDma);
    pMiniport->BindToChannel(&MemCopyNotifierCtxDma);
    pMiniport->BindToChannel(&ToMemoryCtxDma);
    pMiniport->BindToChannel(&FromMemoryCtxDma);
    pMiniport->BindToChannel(&InMemoryCtxDma);
    pMiniport->BindToChannel(&ColorCtxDma);
    pMiniport->BindToChannel(&ZetaCtxDma);
    pMiniport->BindToChannel(&CopyCtxDma);
    pMiniport->BindToChannel(&SemaphoreCtxDma);

    // Create our various objects

    pMiniport->CreateGrObject(13, NV20_KELVIN_PRIMITIVE, &KelvinObj);
    pMiniport->CreateGrObject(14, NV03_MEMORY_TO_MEMORY_FORMAT, &MemCopyObj);
    pMiniport->CreateGrObject(16, NV15_IMAGE_BLIT, &RectCopyObj);
    pMiniport->CreateGrObject(17, NV10_CONTEXT_SURFACES_2D, &RectCopySurfacesObj);
    pMiniport->CreateGrObject(18, NV04_CONTEXT_PATTERN, &RectCopyPatternObj);
    pMiniport->CreateGrObject(19, NV04_CONTEXT_COLOR_KEY, &RectCopyColorKeyObj);
    pMiniport->CreateGrObject(20, NV03_CONTEXT_ROP, &RectCopyRopObj);
    pMiniport->CreateGrObject(21, NV01_CONTEXT_BETA, &RectCopyBeta1Obj);
    pMiniport->CreateGrObject(22, NV04_CONTEXT_BETA, &RectCopyBeta4Obj);
    pMiniport->CreateGrObject(24, NV01_CONTEXT_CLIP_RECTANGLE, &RectCopyClipRectangleObj);
    pMiniport->CreateGrObject(25, NV01_NULL, &RectCopyNullObj);

    // Remember the base address.

    m_NvBase = (BYTE *)pMiniport->m_RegisterBase;

    // Use the returned control DMA

    m_pControlDma = (volatile Nv206eControl *)pControlDma;

    // This is exported to the DVD player:

    D3D__GpuReg = (DWORD)m_NvBase;

    // We need to get the control DMA to point to the beginning of our push
    // buffer instead of offset zero in its context DMA.  Slip a jump into the
    // first 4 bytes of memory and run the pusher past it.  This memory is
    // mapped cached, so flush the processor's cache to make it visible to
    // the GPU.

    *(volatile DWORD *)0x80000000 = GetPhysicalOffset((void *)m_pPushBase) + 1;

    FlushCpuCache();

    KickOff();

    while (GetPhysicalOffset((void *)HwGet())
        != GetPhysicalOffset((void *)m_Pusher.m_pPut))
    {
        BusyLoop();
    }

    // Whack the memory back to an invalid value so a stray jump back to zero
    // is caught.

    *(volatile DWORD *)0x80000000 = 0xDEADBEEF;

    // Initialize the hardware, load the classes and set up the push buffer.

    InitializeHardware();

    // Set up the frame buffers

    hr = InitializeFrameBuffers(pPresentationParams);

    if (FAILED(hr))
    {
        return hr;
    }

    pMiniport->SetVideoMode(pPresentationParams->BackBufferWidth,
                            pPresentationParams->BackBufferHeight,
                            pPresentationParams->FullScreen_RefreshRateInHz,
                            pPresentationParams->Flags,
                            pPresentationParams->BackBufferFormat,
                            pPresentationParams->FullScreen_PresentationInterval,
                            PixelJar::GetPitch(m_pFrameBuffer[1]));

    // Initialize the vertex shader:

    m_pVertexShader = &g_FvfVertexShader;

    SetVertexShader(D3DFVF_XYZ);

    // Set the render target.

    SetRenderTarget(m_pFrameBuffer[0], m_pAutoDepthBuffer);

    // Initialize the rest of the D3D state to the default.

    InitializeD3dState();

    // Clear the Z and stencil buffers (mainly the stencil bits, so nothing is
    // left to disturb Z compression).

    Clear(0, NULL, D3DCLEAR_STENCIL | D3DCLEAR_ZBUFFER, 0, 1.0f, 0);

    // Tell the debugger's perf framework about our frame counter.  The
    // VBlankFlipCount is incremented only when the actual flip happens.

    DMGD *pdmgd = DmGetCurrentDmgd();

    if (pdmgd)
    {
        pdmgd->FrameCounter = &m_Miniport.m_VBlankFlipCount;
        pdmgd->FlipCounter = &m_SwapCount;
        pdmgd->Surface = m_pFrameBuffer[1];
        pdmgd->RegisterBase = &m_Miniport.m_RegisterBase;
        pdmgd->pdwOpcode = &m_dwOpcode;
        pdmgd->ppSnapshotBuffer = (BYTE **)&m_pShaderCaptureBuffer;
    }

    // Reset the flicker filter and soft display filter.

    SetFlickerFilter(5);
    SetSoftDisplayFilter(FALSE);

    return S_OK;
}

// Address: 0x001925A0
// Status: matching
void CDevice::UnInit()
{
    DWORD i;

    if (m_Pusher.m_pPut)
    {
        // Flush everything, then park the GPU on the start of the push buffer.

        KickOffAndWaitForIdle();

        *m_Pusher.m_pPut = GetPhysicalOffset((void*) m_pPushBase) + 1;

        m_Pusher.m_pPut = m_pPushBase;

        KickOff();

        while (GetPhysicalOffset((void*) HwGet())
            != GetPhysicalOffset((void*) m_pPushBase))
        {
            BusyLoop();
        }
    }

    CMiniport *pMiniport = &m_Miniport;

    while (pMiniport->IsFlipPending())
        ;

    FreeFrameBuffers();

    UninitializePushBuffer();

    if (m_pIndexBuffer)
    {
        InternalRelease(m_pIndexBuffer);
    }

    for (i = 0; i < 4; i++)
    {
        if (m_Textures[i])
        {
            InternalRelease(m_Textures[i]);
        }

        if (m_Palettes[i])
        {
            InternalRelease(m_Palettes[i]);
        }
    }

    for (i = 0; i < 16; i++)
    {
        if (D3D::g_Stream[i].pVertexBuffer)
        {
            InternalRelease(D3D::g_Stream[i].pVertexBuffer);
        }
    }

    for (i = 0; i < 16; i++)
    {
        if (m_ReportAllocations[i])
        {
            FreeContiguousMemory(m_ReportAllocations[i]);
        }
    }

    if (m_pCachedContiguousMemoryBase)
    {
        FreeContiguousMemory(m_pCachedContiguousMemoryBase);
    }

    if (m_pLights)
    {
        MemFree(m_pLights);
    }

    if (pMiniport->m_RegisterBase)
    {
        // DisableInterrupts, then ShutdownEngines.
        REG_WR32(pMiniport->m_RegisterBase, 0x140, 0);
        pMiniport->ShutdownEngines();
    }

    memset(&D3D::g_Stream, 0, sizeof(D3D::g_Stream));
}

// Address: 0x0019A5C0
// Initial render states D3DRS_PS_MAX (57) .. D3DRS_MAX; the MULTISAMPLEMODE and
// SWAPFILTER entries are skipped by InitializeD3dState.
D3DCONST DWORD g_InitialRenderStates[89] =
{
    0x00000203, 0x00000207, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000000, 0x00000001,
    0x00000000, 0x00001d01, 0x01010101, 0x00001e00,
    0x00001e00, 0x00000207, 0x00000000, 0xffffffff,
    0xffffffff, 0x00008006, 0x00000000, 0x00000004,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x3f800000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000001,
    0x00000000, 0x00000001, 0x00000001, 0x00000002,
    0x00000001, 0x00000000, 0x00000000, 0x00000002,
    0x00000001, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x3f800000, 0x00000000, 0x00000000,
    0x42800000, 0x00000000, 0x3f800000, 0xdeadbeef,
    0x00000000, 0x00000000, 0x00000000, 0x00001b02,
    0x00001b02, 0x00000000, 0x00000000, 0x00000002,
    0x00000000, 0x00001e00, 0x00000900, 0x00000901,
    0xffffffff, 0x00000000, 0x00000000, 0x00000000,
    0x00000001, 0xffffffff, 0xdeadbeef, 0x00000000,
    0x00000200, 0x3f800000, 0x00000001, 0x00000000,
    0x00000001, 0x00000001, 0x00000000, 0x00000000,
    0x00000000,
};

// Address: 0x0019A5A0
// Initial D3DTSS_* values (D3DTSS_COLOROP.. in table order), one byte per state.
D3DCONST BYTE g_InitialTextureStates[32] =
{
    0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x01,
    0x01, 0x01, 0x02, 0x01, 0x01, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

// Programs the Kelvin (3D) object context and default engine state.
// Address: 0x001917F0
// Status: matching
void WINAPI InitializeKelvin()
{
    CDevice *pDevice = g_pDevice;

    PPUSH pPush = pDevice->StartPush();

    PushCount(pPush, NV097_SET_CONTEXT_DMA_NOTIFIES, 3);
    *(pPush + 1) = 2;
    *(pPush + 2) = 3;
    *(pPush + 3) = 3;

    PushCount(pPush + 4, NV097_SET_CONTEXT_DMA_STATE, 6);
    *(pPush + 5) = 4;
    *(pPush + 6) = 9;
    *(pPush + 7) = 10;
    *(pPush + 8) = 3;
    *(pPush + 9) = 3;
    *(pPush + 10) = 8;

    PushCount(pPush + 11, NV097_SET_CONTEXT_DMA_REPORT, 1);
    *(pPush + 12) = 12;

    Push1(pPush + 13, NV097_SET_SEMAPHORE_OFFSET, 0);

    pDevice->EndPush(pPush + 15);

    // State the driver never changes.

    pPush = pDevice->StartPush();

    Push1(pPush, NV097_SET_FLAT_SHADE_OP, 1);
    Push4f(pPush + 2, NV097_SET_EYE_POSITION, 0.0f, 0.0f, 0.0f, 1.0f);
    Push1(pPush + 7, NV097_SET_EDGE_FLAG, 1);
    Push1(pPush + 9, NV097_SET_SHADER_OTHER_STAGE_INPUT, 0x210000);
    Push1(pPush + 11, NV097_SET_COMPRESS_ZBUFFER_EN, TRUE);
    Push1(pPush + 13, NV097_SET_SHADOW_ZSLOPE_THRESHOLD, 0x7f800000);

    pDevice->EndPush(pPush + 15);

    pDevice->SetShaderConstantMode(0);
}

// Binds the copy and 3D objects to their subchannels and resets the CopyRect state.
// The order (both ZeroMemory calls, then the state fields, then the
// Push2) and the volatile PPUSH place `pPush += 7` after the second rep stosd setup.
// Address: 0x001918E0
// Status: matching
void WINAPI InitializeHardware()
{
    PPUSH pPush;

    CDevice *pDevice = g_pDevice;

    // The stock subchannels:

    pPush = pDevice->StartPush();

    Push1(pPush, SUBCH_MEMCOPY, NV039_SET_OBJECT, 0xe);
    Push1(pPush + 2, SUBCH_RECTCOPY, NV09F_SET_OBJECT, 0x10);
    Push1(pPush + 4, SUBCH_RECTCOPYSURFACES, NV062_SET_OBJECT, 0x11);
    Push1(pPush + 6, SUBCH_3D, NV097_SET_OBJECT, 0xd);
    pPush += 8;

    Push1(pPush, SUBCH_MEMCOPY, NV039_SET_CONTEXT_DMA_NOTIFIES, 7);
    Push1(pPush + 2, SUBCH_RECTCOPY, NV09F_SET_OPERATION, NV09F_SET_OPERATION_SRCCOPY);

    // The CopyRect operation is now SRCCOPY.

    memset(&pDevice->m_CopyRectRopState, 0, sizeof(pDevice->m_CopyRectRopState));

    memset(&pDevice->m_CopyRectState, 0, sizeof(pDevice->m_CopyRectState));

    pDevice->m_CopyRectState.Operation = D3DCOPYRECT_SRCCOPY;
    pDevice->m_CopyRectState.ColorFormat = D3DCOPYRECT_COLOR_FORMAT_DEFAULT;

    // The copy's source, and behind it its destination:

    Push2(pPush + 4, SUBCH_RECTCOPYSURFACES, NV062_SET_CONTEXT_DMA_IMAGE_SOURCE, 3, 0xb);

    pPush += 7;

    // No color key, clip, pattern, rop or beta objects; the copy-surfaces object.

    PushCount(pPush, SUBCH_RECTCOPY, NV09F_SET_CONTEXT_COLOR_KEY, 7);

    pPush[1] = 0x19;
    pPush[2] = 0x19;
    pPush[3] = 0x19;
    pPush[4] = 0x19;
    pPush[5] = 0x19;
    pPush[6] = 0x19;
    pPush[7] = 0x11;

    pDevice->EndPush(pPush + 8);

    InitializeKelvin();
}

// Sets the default transforms, render states and texture stage states.
// Address: 0x001919C0
// Status: matching
void WINAPI InitializeD3dState()
{
    DWORD i;
    DWORD stage;

    CDevice *pDevice = g_pDevice;

    for (i = 0; i < 10; i++)
    {
        pDevice->SetTransform((D3DTRANSFORMSTATETYPE)i, &g_IdentityMatrix);
    }

    for (i = 57; i < 57 + 89; i++)
    {
        // D3DRS_MULTISAMPLEMODE and D3DRS_SWAPFILTER keep their reset values.
        if ((i != 57 + 78) && (i != 57 + 59))
        {
            pDevice->SetRenderStateNotInline((D3DRENDERSTATETYPE)i, g_InitialRenderStates[i - 57]);
        }
    }

    pDevice->SetRenderStateNotInline(D3DRS_ZENABLE, pDevice->m_pAutoDepthBuffer != NULL);

    for (stage = 0; stage < 4; stage++)
    {
        for (i = 0; i < 32; i++)
        {
            pDevice->SetTextureStageStateNotInline(stage, (D3DTEXTURESTAGESTATETYPE)i, g_InitialTextureStates[i]);
        }

        pDevice->SetTextureStageStateNotInline(stage, D3DTSS_TEXCOORDINDEX, stage);
    }

    pDevice->SetTextureStageStateNotInline(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pDevice->SetTextureStageStateNotInline(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

    pDevice->SetScreenSpaceOffset(0, 0);
}
// Address: 0x00191A80
// Status: matching
void CDevice::FreeFrameBuffers()
{
    DWORD i;

    // Blank the screen unless the boot animation left the video on.

    if (!AvGetSavedDataAddress())
    {
        AvSendTVEncoderOption(m_Miniport.m_RegisterBase,
                              AV_OPTION_BLANK_SCREEN,
                              TRUE,
                              NULL);
    }

    if (m_pRenderTarget)
    {
        RecordSurfaceWritePush(m_pRenderTarget);
        InternalReleaseSurface(m_pRenderTarget);
        m_pRenderTarget = NULL;
    }

    if (m_pZBuffer)
    {
        RecordSurfaceWritePush(m_pZBuffer);
        InternalReleaseSurface(m_pZBuffer);
        m_pZBuffer = NULL;
    }

    for (i = 0; i < m_FrameBufferCount; i++)
    {
        m_pFrameBuffer[i]->Release();
        m_pFrameBuffer[i] = NULL;
    }

    if (m_pAutoDepthBuffer != NULL)
    {
        m_pAutoDepthBuffer->Release();
        m_pAutoDepthBuffer = NULL;
    }

    if (m_pAutoDepthBufferBase)
    {
        SetTile(TILE_ZBUFFER, NULL);
        FreeContiguousMemory(m_pAutoDepthBufferBase);
        m_pAutoDepthBufferBase = NULL;
    }

    if (m_pFrameBufferBase)
    {
        SetTile(TILE_FRAMEBUFFER, NULL);
        FreeContiguousMemory(m_pFrameBufferBase);
        m_pFrameBufferBase = NULL;
    }

    if (m_pAntiAliasBufferBase)
    {
        FreeContiguousMemory(m_pAntiAliasBufferBase);
        m_pAntiAliasBufferBase = NULL;
    }
}

// Creates the frame buffers, the optional anti-aliasing post-filter buffers
// and the automatic depth buffer, then initializes the flip counters.
// Their surface objects are inside the device (m_BufferSurfaces, m_DepthStencilSurface).
// Address: 0x00191BA0
// Status: matching
HRESULT CDevice::InitializeFrameBuffers(
    D3DPRESENT_PARAMETERS* pPresentationParams)
{
    DWORD format;
    DWORD size;
    D3DTILE tile;
    DWORD i;

    DWORD backBufferCount = max(1, pPresentationParams->BackBufferCount);

    D3DFORMAT postfilterFormat
        = MapToLinearD3DFORMAT(pPresentationParams->BackBufferFormat);
    D3DFORMAT autoDepthStencilFormat
        = MapToLinearD3DFORMAT(pPresentationParams->AutoDepthStencilFormat);

    DWORD backBufferWidth = pPresentationParams->BackBufferWidth;
    DWORD backBufferHeight = pPresentationParams->BackBufferHeight;

    m_PresentationInterval = pPresentationParams->FullScreen_PresentationInterval;
    m_SwapEffect = pPresentationParams->SwapEffect;

    // Number of frame buffers: the back buffers plus the front buffer.

    m_FrameBufferCount = backBufferCount + 1;

    m_StateFlags &= ~STATE_COPYSWAP;

    BOOL doAntiAlias = FALSE;

    if ((pPresentationParams->MultiSampleType & ANTIALIAS_ACTIVE) ||
        (pPresentationParams->SwapEffect == D3DSWAPEFFECT_COPY))
    {
        doAntiAlias = TRUE;
        m_StateFlags |= STATE_COPYSWAP;
    }

    DWORD presentSampleType = pPresentationParams->MultiSampleType;

    if (presentSampleType == 0)
        presentSampleType = ANTIALIAS_NONE;

    m_MultiSampleType = presentSampleType;

    DWORD xScale = ANTIALIAS_XSCALE(presentSampleType);
    DWORD yScale = ANTIALIAS_YSCALE(presentSampleType);

    m_AntiAliasScaleX = (FLOAT) xScale;
    m_AntiAliasScaleY = (FLOAT) yScale;

    DWORD typeRenderState = D3DMULTISAMPLEMODE_1X;

    if (presentSampleType & ANTIALIAS_MULTISAMPLE)
    {
        typeRenderState = D3DMULTISAMPLEMODE_4X;

        if ((presentSampleType & ANTIALIAS_SCALE_MASK) == 0x21)
        {
            typeRenderState = D3DMULTISAMPLEMODE_2X;
        }
    }

    DWORD filterRenderState = D3DTEXF_LINEAR;

    if (presentSampleType & ANTIALIAS_QUINCUNX)
        filterRenderState = D3DTEXF_QUINCUNX;
    else if (presentSampleType & ANTIALIAS_GAUSSIAN)
        filterRenderState = D3DTEXF_GAUSSIANCUBIC;

    D3D__RenderState[D3DRS_MULTISAMPLEMODE] = typeRenderState;
    D3D__RenderState[D3DRS_SWAPFILTER] = filterRenderState;

    if (pPresentationParams->BufferSurfaces[0] != NULL)
    {
        // The title supplied its own surfaces; they are used in place.

        for (i = 0; i < backBufferCount + 1; i++)
        {
            m_pFrameBuffer[i] = (D3DSurface *)pPresentationParams->BufferSurfaces[i];
        }

        if (pPresentationParams->DepthStencilSurface != NULL)
        {
            m_pAutoDepthBuffer = (D3DSurface *)pPresentationParams->DepthStencilSurface;
        }
    }
    else
    {
        D3DFORMAT prefilterFormat = postfilterFormat;

        switch (pPresentationParams->MultiSampleType & ANTIALIAS_FORMAT_MASK)
        {
        case D3DMULTISAMPLE_PREFILTER_FORMAT_X1R5G5B5:
            prefilterFormat = D3DFMT_LIN_X1R5G5B5;
            break;

        case D3DMULTISAMPLE_PREFILTER_FORMAT_R5G6B5:
            prefilterFormat = D3DFMT_LIN_R5G6B5;
            break;

        case D3DMULTISAMPLE_PREFILTER_FORMAT_X8R8G8B8:
            prefilterFormat = D3DFMT_LIN_X8R8G8B8;
            break;

        case D3DMULTISAMPLE_PREFILTER_FORMAT_A8R8G8B8:
            prefilterFormat = D3DFMT_LIN_A8R8G8B8;
            break;
        }

        DWORD width = xScale * backBufferWidth;
        DWORD height = yScale * backBufferHeight;

        DWORD pitch = CalcTilePitch(width, prefilterFormat);

        DWORD frameSize = PixelJar::EncodeFormat(width,
                                                 height,
                                                 1,          // Depth
                                                 1,          // Levels
                                                 prefilterFormat,
                                                 pitch,
                                                 false,      // isCubeMap
                                                 false,      // isVolume
                                                 &format,
                                                 &size);

        DWORD frameCount = (doAntiAlias) ? 1 : (backBufferCount + 1);

        DWORD allocationSize = frameSize * frameCount;

        allocationSize = (allocationSize + D3D_TILED_SURFACE_ALIGNMENT - 1)
                       & ~(D3D_TILED_SURFACE_ALIGNMENT - 1);

        BYTE* pFrame = (BYTE*) AllocateContiguousMemory(allocationSize,
                                                        D3D_TILED_SURFACE_ALIGNMENT);

        if (!pFrame)
        {
            return E_OUTOFMEMORY;
        }

        m_pFrameBufferBase = pFrame;

        for (i = 0; i < frameCount; i++)
        {
            m_pFrameBuffer[i] = &m_BufferSurfaces[i];

            InitializeSurface(m_pFrameBuffer[i], format, size, pFrame);

            pFrame += frameSize;
        }

        if (width != 1920)
        {
            tile.Flags = 0;
            tile.pMemory = m_pFrameBufferBase;
            tile.Size = allocationSize;
            tile.Pitch = PixelJar::GetPitch(m_pFrameBuffer[0]);

            SetTile(TILE_FRAMEBUFFER, &tile);
        }

        if (doAntiAlias)
        {
            // The post-filter buffers are the back buffers that actually get
            // presented; the pre-filter buffer above is the render target.

            frameSize = PixelJar::EncodeFormat(backBufferWidth,
                                               backBufferHeight,
                                               1,          // Depth
                                               1,          // Levels
                                               postfilterFormat,
                                               0,
                                               false,      // isCubeMap
                                               false,      // isVolume
                                               &format,
                                               &size);

            DWORD allocationSize = frameSize * backBufferCount;

            BYTE *pFrame = (BYTE *)AllocateContiguousMemory(allocationSize,
                                                            D3D_TILED_SURFACE_ALIGNMENT);

            if (!pFrame)
            {
                return E_OUTOFMEMORY;
            }

            m_pAntiAliasBufferBase = pFrame;

            for (i = 1; i <= backBufferCount; i++)
            {
                m_pFrameBuffer[i] = &m_BufferSurfaces[i];

                InitializeSurface(m_pFrameBuffer[i], format, size, pFrame);

                pFrame += frameSize;
            }
        }

        if (pPresentationParams->EnableAutoDepthStencil)
        {
            pitch = CalcTilePitch(width, autoDepthStencilFormat);

            DWORD depthSize = PixelJar::EncodeFormat(width,
                                                     height,
                                                     1,
                                                     1,
                                                     autoDepthStencilFormat,
                                                     pitch,
                                                     false,
                                                     false,
                                                     &format,
                                                     &size);

            depthSize = (depthSize + D3D_TILED_SURFACE_ALIGNMENT - 1)
                      & ~(D3D_TILED_SURFACE_ALIGNMENT - 1);

            BYTE *pDepthBuffer
                = (BYTE *)AllocateContiguousMemory(depthSize,
                                                   D3D_TILED_SURFACE_ALIGNMENT);

            if (!pDepthBuffer)
            {
                return E_OUTOFMEMORY;
            }

            m_pAutoDepthBufferBase = pDepthBuffer;
            m_pAutoDepthBuffer = &m_DepthStencilSurface;

            InitializeSurface(m_pAutoDepthBuffer, format, size, pDepthBuffer);

            if (width != 1920)
            {
                tile.Flags = D3DTILE_FLAGS_ZBUFFER | D3DTILE_FLAGS_ZCOMPRESS;
                tile.pMemory = pDepthBuffer;
                tile.Size = depthSize;
                tile.Pitch = PixelJar::GetPitch(m_pAutoDepthBuffer);
                tile.ZOffset = 0;
                tile.ZStartTag = 0;

                if (BitsPerPixelOfD3DFORMAT(autoDepthStencilFormat) == 32)
                {
                    tile.Flags = D3DTILE_FLAGS_ZBUFFER | D3DTILE_FLAGS_ZCOMPRESS
                               | D3DTILE_FLAGS_Z32BITS;
                }

                SetTile(TILE_ZBUFFER, &tile);
            }
        }
    }

    for (i = 0; i < m_FrameBufferCount; i++)
    {
        m_pFrameBuffer[i]->AddRef();
    }

    if (m_pAutoDepthBuffer != NULL)
    {
        m_pAutoDepthBuffer->AddRef();
    }

    // Initialize the flip counters: NV097_SET_FLIP_READ, WRITE and MODULO.

    PPUSH pPush = StartPush();

    Push3(pPush, SUBCH_3D, NV097_SET_FLIP_READ, 0, 1, m_FrameBufferCount);

    EndPush(pPush + 4);

    return S_OK;
}

}

// Address: 0x0019E32C
DWORD D3D::CDevice::m_PushBufferSize;

// Address: 0x0019E328
DWORD D3D::CDevice::m_PushSegmentSize;
