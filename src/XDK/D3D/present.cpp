// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   Swap: the back buffer is copied, or flipped to. */
#include "precomp.hpp"

namespace D3D {

// The render states and texture stage 0's states a swap draws its copy with, each with its value

// Address: 0x0019B160
D3DCONST DWORD g_AntiAliasedRenderStates[] =
{
    D3DRS_FILLMODE,                     D3DFILL_SOLID,
    D3DRS_BACKFILLMODE,                 D3DFILL_SOLID,
    D3DRS_CULLMODE,                     D3DCULL_NONE,
    D3DRS_DITHERENABLE,                 TRUE,
    D3DRS_ALPHATESTENABLE,              FALSE,
    D3DRS_ALPHABLENDENABLE,             FALSE,
    D3DRS_FOGENABLE,                    FALSE,
    D3DRS_EDGEANTIALIAS,                FALSE,
    D3DRS_STENCILENABLE,                FALSE,
    D3DRS_LIGHTING,                     FALSE,
    D3DRS_MULTISAMPLEMASK,              0xffffffff,
    D3DRS_LOGICOP,                      D3DLOGICOP_NONE,
    D3DRS_COLORWRITEENABLE,             D3DCOLORWRITEENABLE_ALL,
    D3DRS_YUVENABLE,                    FALSE,
    D3DRS_SPECULARENABLE,               FALSE,
    D3DRS_ZBIAS,                        0,
    D3DRS_MULTISAMPLERENDERTARGETMODE,  D3DMULTISAMPLEMODE_1X,
    D3DRS_SWATHWIDTH,                   D3DSWATH_OFF,
};
#define g_AntiAliasedRenderStatesCount (ARRAYSIZE(g_AntiAliasedRenderStates) / 2)

// Address: 0x0019B108
D3DCONST DWORD g_AntiAliasedTextureStates[] =
{
    D3DTSS_COLOROP,                     D3DTOP_SELECTARG1,
    D3DTSS_COLORARG1,                   D3DTA_TEXTURE,
    D3DTSS_ALPHAOP,                     D3DTOP_DISABLE,
    D3DTSS_TEXCOORDINDEX,               0,
    D3DTSS_ADDRESSU,                    D3DTADDRESS_CLAMP,
    D3DTSS_ADDRESSV,                    D3DTADDRESS_CLAMP,
    D3DTSS_COLORKEYOP,                  D3DTCOLORKEYOP_DISABLE,
    D3DTSS_COLORSIGN,                   0,
    D3DTSS_ALPHAKILL,                   D3DTALPHAKILL_DISABLE,
    D3DTSS_MINFILTER,                   D3DTEXF_LINEAR,
    D3DTSS_MAGFILTER,                   D3DTEXF_LINEAR,
};
#define g_AntiAliasedTextureStatesCount (ARRAYSIZE(g_AntiAliasedTextureStates) / 2)

struct SwapSavedState
{
    void *pPixelShader;
    DWORD VertexShaderHandle;
    DWORD Stage1ColorOp;
    DWORD PSTextureModes;
    DWORD RenderState[g_AntiAliasedRenderStatesCount];
    DWORD TextureState[g_AntiAliasedTextureStatesCount];
    DWORD PixelShaderState[D3DRS_PS_MAX];
    DWORD VertexShaders[4 * 12];
};

__forceinline void SwapSetRenderState(D3DRENDERSTATETYPE State, DWORD Value, BOOL Restore)
{
    // D3D does not save the state if we are a pure device and the state is
    // simple.

    BOOL saved = (State >= D3DRS_SIMPLE_MAX) ||
                 !(g_pDevice->m_StateFlags & STATE_PUREDEVICE);

    if ((Restore) && (!saved))
    {
        return;
    }

    if ((saved) && (Value == D3D__RenderState[State]))
    {
        return;
    }

    D3DDevice_SetRenderStateNotInline(State, Value);
}

__forceinline void SwapSetTextureState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
    if (Value == D3D__TextureState[Stage][Type])
    {
        return;
    }

    D3DDevice_SetTextureStageStateNotInline(Stage, Type, Value);
}

// Address: 0x00198520
// Status: matching
static void SwapSaveState(SwapSavedState *pSave)
{
    DWORD i;
    CDevice *pDevice = g_pDevice;

    pSave->pPixelShader = pDevice->m_pPixelShader;
    pSave->VertexShaderHandle = pDevice->m_VertexShaderHandle;
    pSave->Stage1ColorOp = D3D__TextureState[1][D3DTSS_COLOROP];

    for (i = 0; i < g_AntiAliasedRenderStatesCount; i++)
    {
        pSave->RenderState[i] = D3D__RenderState[g_AntiAliasedRenderStates[2*i]];
    }

    for (i = 0; i < g_AntiAliasedTextureStatesCount; i++)
    {
        pSave->TextureState[i] = D3D__TextureState[0][g_AntiAliasedTextureStates[2*i]];
    }

    if (pSave->pPixelShader)
    {
        for (i = 0; i < D3DRS_PS_MAX; i++)
        {
            pSave->PixelShaderState[i] = D3D__RenderState[i];
        }

        pSave->PSTextureModes = D3D__RenderState[D3DRS_PSTEXTUREMODES];
    }

    memcpy(pSave->VertexShaders, &pDevice->m_VertexShaderProgramSlots[0][0],
           sizeof(pSave->VertexShaders));
}

// Address: 0x00198670
// Status: matching
// AvSendTVEncoderOption and MmPersistContiguousMemory are dllimport functions:
// VC7 loads the AvSendTVEncoderOption import pointer once into
// ebx for the repeated calls.
// Helper function to handle the very first flip.
static void SwapFirstFlip(CDevice *pDevice)
{
    DWORD DisplayMode = pDevice->m_Miniport.m_DisplayMode;
    DWORD Format = pDevice->m_Miniport.m_Format;
    DWORD Pitch = pDevice->m_Miniport.m_SurfacePitch;
    void *RegisterBase = pDevice->m_Miniport.m_RegisterBase;
    void *SavedDataAddress;
    ULONG Step;
    ULONG Field;

    KickOffAndWaitForIdle();

    // Set the pitch for a field-rendered mode to half of its true value.

    if (pDevice->m_Miniport.m_CurrentAvInfo & AV_FLAGS_FIELD)
    {
        Pitch /= 2;
    }

    DWORD flipAddress = pDevice->m_pFrameBuffer[1]->Data;

    Step = 0;

    do
    {
        D3DDevice_BlockUntilVerticalBlank();

        Step = AvSetDisplayMode(RegisterBase, Step, DisplayMode, Format, Pitch, flipAddress);
    }
    while (Step);

    // Field-rendered modes require that we turn off the flicker filter.

    if (pDevice->m_Miniport.m_CurrentAvInfo & AV_FLAGS_FIELD)
    {
        AvSendTVEncoderOption(pDevice->m_Miniport.m_RegisterBase,
                              AV_OPTION_FLICKER_FILTER, 0, NULL);
    }

    // Guess as to which field is currently being displayed and synchronize
    // the vblank count with it.

    AvSendTVEncoderOption(pDevice->m_Miniport.m_RegisterBase,
                          AV_OPTION_GUESS_FIELD, 0, &Field);

    if ((pDevice->m_Miniport.m_VBlankCount & 1) == (Field & 1))
    {
        pDevice->m_Miniport.m_VBlankCount++;
    }

    // Make sure that the next call to these APIs don't get short-circuited.

    g_FlickerFilterSet = FALSE;
    g_SoftDisplayFilterSet = FALSE;

    // Clean up any buffers that were saved across reboots.

    SavedDataAddress = AvGetSavedDataAddress();

    if (SavedDataAddress != NULL)
    {
        ULONG AllocSize = MmQueryAllocationSize(SavedDataAddress);
        MmPersistContiguousMemory(SavedDataAddress, AllocSize, FALSE);
        MmFreeContiguousMemory(SavedDataAddress);
        AvSetSavedDataAddress(NULL);
    }

    // Unblank the screen that was blanked when the mode change first started.

    AvSendTVEncoderOption(RegisterBase, AV_OPTION_BLANK_SCREEN, FALSE, NULL);

    pDevice->m_Miniport.m_FirstFlip = FALSE;
}

// Address: 0x00198780
// Status: matching
// Sets a bunch of Kelvin state to what is needed by SwapCopyBlt.
static void SwapSetState(SwapSavedState *pSave)
{
    DWORD i;

    for (i = 0; i < g_AntiAliasedRenderStatesCount; i++)
    {
        SwapSetRenderState((D3DRENDERSTATETYPE)g_AntiAliasedRenderStates[2*i],
                           g_AntiAliasedRenderStates[2*i + 1], FALSE);
    }

    for (i = 0; i < g_AntiAliasedTextureStatesCount; i++)
    {
        SwapSetTextureState(0, (D3DTEXTURESTAGESTATETYPE)g_AntiAliasedTextureStates[2*i],
                            g_AntiAliasedTextureStates[2*i + 1]);
    }

    D3DDevice_SetPixelShader(0);
    D3DDevice_SetVertexShader(D3DFVF_XYZRHW | D3DFVF_TEX1);

    DWORD filter = D3D__RenderState[D3DRS_SWAPFILTER];

    SwapSetTextureState(0, D3DTSS_MINFILTER, filter);
    SwapSetTextureState(0, D3DTSS_MAGFILTER, filter);
    SwapSetTextureState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);

    // Whack the hardware with the new state so that we are all set to go
    // when we enter SwapCopyBlt.

    SetState();
}

// Address: 0x00198850
// Status: matching
static void SwapRestoreState(SwapSavedState *pSave)
{
    DWORD i;

    CDevice *pDevice = g_pDevice;

    D3DDevice_SetPixelShader((DWORD)pSave->pPixelShader);
    D3DDevice_SetVertexShader(pSave->VertexShaderHandle);

    BOOL pure = pDevice->m_StateFlags & STATE_PUREDEVICE;

    SwapSetTextureState(1, D3DTSS_COLOROP, pSave->Stage1ColorOp);

    for (i = 0; i < g_AntiAliasedRenderStatesCount; i++)
    {
        SwapSetRenderState((D3DRENDERSTATETYPE)g_AntiAliasedRenderStates[2*i],
                           pSave->RenderState[i], TRUE);
    }

    for (i = 0; i < g_AntiAliasedTextureStatesCount; i++)
    {
        SwapSetTextureState(0, (D3DTEXTURESTAGESTATETYPE)g_AntiAliasedTextureStates[2*i],
                            pSave->TextureState[i]);
    }

    if (!pure)
    {
        if (pSave->pPixelShader)
        {
            for (i = 0; i < D3DRS_PS_MAX; i++)
            {
                D3DDevice_SetRenderStateNotInline((D3DRENDERSTATETYPE)i, pSave->PixelShaderState[i]);
            }

            D3DDevice_SetRenderStateNotInline(D3DRS_PSTEXTUREMODES, pSave->PSTextureModes);
        }

        RestoreVertexShaders(pSave->VertexShaders, 4 * 12);
    }
}

// Address: 0x00198950
// Status: matching
static void SwapSaveSurfaces(CDevice *pDevice)
{
    pDevice->m_pSaveRenderTarget = pDevice->m_pRenderTarget;
    pDevice->m_pSaveRenderTarget->AddRef();

    pDevice->m_pSaveZBuffer = pDevice->m_pZBuffer;
    if (pDevice->m_pSaveZBuffer)
        pDevice->m_pSaveZBuffer->AddRef();

    pDevice->m_pSaveTexture = pDevice->m_Textures[0];
    if (pDevice->m_pSaveTexture)
        pDevice->m_pSaveTexture->AddRef();

    // SetRenderTarget nukes the current viewport, so save that as well.

    pDevice->m_SaveViewport = pDevice->m_Viewport;
}

// Address: 0x001989B0
// Status: matching
static void SwapRestoreSurfaces(CDevice *pDevice)
{
    D3DDevice_SetRenderTarget(pDevice->m_pSaveRenderTarget, pDevice->m_pSaveZBuffer);
    pDevice->m_pSaveRenderTarget->Release();
    if (pDevice->m_pSaveZBuffer)
        pDevice->m_pSaveZBuffer->Release();

    D3DDevice_SetTexture(0, pDevice->m_pSaveTexture);
    if (pDevice->m_pSaveTexture)
        pDevice->m_pSaveTexture->Release();

    D3DDevice_SetViewport(&pDevice->m_SaveViewport);
}

// Address: 0x00198A10
// Status: matching
// Does a minification filtered blt, using the current state.
static void SwapCopyBlt(CDevice *pDevice)
{
    PPUSH pPush = pDevice->StartPush();

    FLOAT xScale = pDevice->m_AntiAliasScaleX;
    FLOAT yScale = pDevice->m_AntiAliasScaleY;

    DWORD right = PixelJar::GetWidth(pDevice->m_pRenderTarget);
    DWORD bottom = PixelJar::GetHeight(pDevice->m_pRenderTarget);

    PushCount(pPush++, NV097_SET_VERTEX_DATA_ARRAY_FORMAT(0), 16);

    for (DWORD i = 0; i < 16; i++)
    {
        *pPush++ = SIZEANDTYPE_DISABLED;
    }

    Push1(pPush, NV097_SET_VERTEX_DATA_ARRAY_FORMAT(0) + 0 * 4, 0x22);
    Push1(pPush + 2, NV097_SET_VERTEX_DATA_ARRAY_FORMAT(0) + 9 * 4, 0x22);
    Push1(pPush + 4, NV097_SET_BEGIN_END, 5);

    PushCount(pPush + 6, 0x40000000 | NV097_INLINE_ARRAY, 12);

    DWORD filter = D3D__TextureState[0][D3DTSS_MINFILTER];

    FLOAT uAdjust = 0.0f;
    FLOAT vAdjust = 0.0f;

    if ((filter == D3DTEXF_QUINCUNX) || (filter == D3DTEXF_GAUSSIANCUBIC))
    {
        if (xScale == 2.0f)
            uAdjust = 0.5f;
        if (yScale == 2.0f)
            vAdjust = 0.5f;
    }

    FLOAT xAdjust = -pDevice->m_ScreenSpaceOffsetX;
    FLOAT yAdjust = -pDevice->m_ScreenSpaceOffsetY;

    FLOAT *pVertices = (FLOAT *)(pPush + 7);

    pVertices[0] = xAdjust;
    pVertices[1] = yAdjust;
    pVertices[2] = uAdjust;
    pVertices[3] = vAdjust;

    pVertices[4] = xAdjust + (4.0f * right);
    pVertices[5] = yAdjust;
    pVertices[6] = uAdjust + (4.0f * (right * xScale));
    pVertices[7] = vAdjust;

    pVertices[8] = xAdjust;
    pVertices[9] = yAdjust + (4.0f * bottom);
    pVertices[10] = uAdjust;
    pVertices[11] = vAdjust + (4.0f * (bottom * yScale));

    Push1(pPush + 19, NV097_SET_BEGIN_END, 0);

    pPush += 21;

    // The vertex format was blown away by accessing the registers directly.

    D3D__DirtyFlags |= 0x70;

    pDevice->EndPush(pPush);
}

// Address: 0x00198BE0
// Status: matching
static void SwapCopy(CDevice *pDevice, DWORD Flags)
{
    PPUSH pPush;
    SwapSavedState savedState;

    if (Flags & (D3DSWAP_COPY | D3DSWAP_BYPASSCOPY))
    {
        // Rotate the back-buffers before doing SwapSetState if there are
        // three, so that index 1 points to the visible surface.

        if (pDevice->m_FrameBufferCount == 3)
        {
            D3DSurface *pBuffer1 = pDevice->m_pFrameBuffer[1];
            D3DSurface *pBuffer2 = pDevice->m_pFrameBuffer[2];

            DWORD OldData = pBuffer2->Data;
            DWORD OldLock = pBuffer2->Lock;

            pBuffer2->Data = pBuffer1->Data;
            pBuffer2->Lock = pBuffer1->Lock;

            pBuffer1->Data = OldData;
            pBuffer1->Lock = OldLock;
        }

        SwapSaveSurfaces(pDevice);

        D3DDevice_SetRenderTarget(pDevice->m_pFrameBuffer[1], NULL);
        D3DDevice_SetTexture(0, (D3DBaseTexture *)pDevice->m_pFrameBuffer[0]);

        if (Flags & D3DSWAP_COPY)
        {
            SwapSaveState(&savedState);
            SwapSetState(&savedState);
        }

        pPush = pDevice->StartPush();

        if (pDevice->m_PresentationInterval != D3DPRESENT_INTERVAL_IMMEDIATE)
        {
            if (pDevice->m_FrameBufferCount < 3)
            {
                // Synchronized flips with one back-buffer: the blt is
                // released at the next vblank.

                Push1(pPush, NV097_WAIT_FOR_IDLE, 0);
                Push1(pPush + 2, NV097_SET_ZSTENCIL_CLEAR_VALUE, pDevice->m_pFrameBuffer[1]->Data);
                Push1(pPush + 4, NV097_NO_OPERATION, NVX_FLIP_SYNCHRONIZED);
                Push1(pPush + 6, NV097_FLIP_INCREMENT_WRITE, 0);
                Push1(pPush + 8, NV097_NO_OPERATION, 0);
                Push1(pPush + 10, NV097_FLIP_STALL, 0);

                pPush += 12;
            }
            else
            {
                // Synchronized flips with two back-buffers.

                Push1(pPush, NV097_FLIP_INCREMENT_WRITE, 0);
                Push1(pPush + 2, NV097_NO_OPERATION, 0);
                Push1(pPush + 4, NV097_FLIP_STALL, 0);

                pPush += 6;
            }
        }

        pDevice->EndPush(pPush);
    }

    if (Flags & D3DSWAP_COPY)
    {
        SwapCopyBlt(pDevice);

        SwapRestoreState(&savedState);
    }

    if (Flags & D3DSWAP_FINISH)
    {
        SwapRestoreSurfaces(pDevice);

        pPush = pDevice->StartPush();

        DWORD flipAddress = pDevice->m_pFrameBuffer[1]->Data;

        if (pDevice->m_PresentationInterval == D3DPRESENT_INTERVAL_IMMEDIATE)
        {
            // For the very first Swap call, wait until the blt completes
            // before letting the flip happen.

            if (pDevice->m_SwapCount == 1)
            {
                Push1(pPush, NV097_WAIT_FOR_IDLE, 0);
                pPush += 2;
            }

            Push1(pPush, NV097_SET_ZSTENCIL_CLEAR_VALUE, flipAddress);
            Push1(pPush + 2, NV097_NO_OPERATION, NVX_FLIP_IMMEDIATE);

            pPush += 4;
        }
        else if (pDevice->m_FrameBufferCount >= 3)
        {
            Push1(pPush, NV097_WAIT_FOR_IDLE, 0);
            Push1(pPush + 2, NV097_SET_ZSTENCIL_CLEAR_VALUE, flipAddress);
            Push1(pPush + 4, NV097_NO_OPERATION, NVX_FLIP_SYNCHRONIZED);

            pPush += 6;
        }

        pDevice->EndPush(pPush);
    }
}

// Address: 0x00198DC0
// Status: matching
static void SwapFlip(CDevice *pDevice)
{
    // Rotate the data and lock members of the frame buffers.

    DWORD i = pDevice->m_FrameBufferCount - 1;

    D3DSurface *pBufferThis = pDevice->m_pFrameBuffer[i];

    DWORD OldData = pBufferThis->Data;
    DWORD OldLock = pBufferThis->Lock;

    do {
        D3DSurface *pBufferNext = pDevice->m_pFrameBuffer[i - 1];

        pBufferThis->Data = pBufferNext->Data;
        pBufferThis->Lock = pBufferNext->Lock;

        pBufferThis = pBufferNext;

    } while (--i != 0);

    pBufferThis->Data = OldData;
    pBufferThis->Lock = OldLock;

    PPUSH pPush = pDevice->StartPush();

    // Buffer one is always the one the DAC will be scanning from.

    Push1(pPush, NV097_WAIT_FOR_IDLE, 0);
    Push1(pPush + 2, NV097_SET_ZSTENCIL_CLEAR_VALUE, pDevice->m_pFrameBuffer[1]->Data);

    if (pDevice->m_PresentationInterval == D3DPRESENT_INTERVAL_IMMEDIATE)
    {
        Push1(pPush + 4, NV097_NO_OPERATION, NVX_FLIP_IMMEDIATE);

        pPush += 6;
    }
    else
    {
        Push1(pPush + 4, NV097_NO_OPERATION, NVX_FLIP_SYNCHRONIZED);
        Push1(pPush + 6, NV097_FLIP_INCREMENT_WRITE, 0);
        Push1(pPush + 8, NV097_NO_OPERATION, 0);

        pPush += 10;

        if (pDevice->m_pRenderTarget == pDevice->m_pFrameBuffer[0])
        {
            Push1(pPush, NV097_FLIP_STALL, 0);

            pPush += 2;
        }
        else
        {
            pDevice->m_StateFlags |= 0x100;
        }
    }

    Push1(pPush, NV097_SET_SURFACE_COLOR_OFFSET, pDevice->m_pFrameBuffer[0]->Data);

    pDevice->EndPush(pPush + 2);
}

// Address: 0x00198ED0
// Status: matching
static void SwapFinish(CDevice *pDevice)
{
    pDevice->RecordSurfaceWritePush(pDevice->m_pFrameBuffer[1]);

    pDevice->m_SwapTime[pDevice->m_SwapCount & 1] = SetFence(0);

    // Mode changes are deferred until after the first flip.

    if (pDevice->m_Miniport.m_FirstFlip)
    {
        SwapFirstFlip(pDevice);
    }
}

__forceinline void SwapStart(CDevice *pDevice)
{
    SetFence(SETFENCE_NOKICKOFF);

    // Flip throttling: never let the app have more than 3 frames queued.

    DWORD blockTime = pDevice->m_SwapTime[(pDevice->m_SwapCount - 1) & 1];

    if (blockTime != 0)
    {
        BlockOnTime(blockTime, FALSE);
    }

    pDevice->m_SwapCount++;
}

// Address: 0x00198F10
// Status: matching
extern "C"
DWORD WINAPI D3DDevice_Swap(
    DWORD Flags)
{
    CDevice *pDevice = g_pDevice;

    if (Flags == 0)
    {
        Flags = D3DSWAP_COPY | D3DSWAP_FINISH;
    }

    if (pDevice->m_StateFlags & STATE_COPYSWAP)
    {
        if (Flags & (D3DSWAP_COPY | D3DSWAP_BYPASSCOPY))
            SwapStart(pDevice);

        SwapCopy(pDevice, Flags);

        if (Flags & D3DSWAP_FINISH)
            SwapFinish(pDevice);
    }
    else if (Flags & D3DSWAP_FINISH)
    {
        SwapStart(pDevice);

        SwapFlip(pDevice);

        SwapFinish(pDevice);
    }

    return pDevice->m_SwapCount;
}

} // namespace D3D
