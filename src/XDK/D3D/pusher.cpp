// CompileFlags: /Ogityb1 /GF /GX /Gz /Gy
// Pch: precomp.hpp
/* Copyright (C) Microsoft Corporation. All Rights Reserved.
   The push buffer. Its fences are in a ring of 64, indexed by time. */
#include "precomp.hpp"

// The words StartPush may write past the threshold without asking for space
#define PUSHER_THRESHOLD_SIZE               128
#define PUSHER_THRESHOLD_SIZE_PLUS_OVERHEAD (PUSHER_THRESHOLD_SIZE + 1)

// A time counts fences in its upper bits; bit 0 tells it from no time at all.
#define PUSHER_TIME_SHIFT                   1
#define PUSHER_TIME_VALID_FLAG              1

namespace D3D {

DWORD D3DFASTCALL ComputeGap(CDevice *pDevice, Fence *pFence);

// Short time-waster, used while spinning on the get pointer. Volatile keeps
// the counter in memory so the loop is not removed.
// Address: 0x00190F90
// Status: matching
void BusyLoop()
{
    volatile DWORD i = 400;

    do {} while (--i != 0);
}

// Address: 0x00190FB0
// Status: matching
void WINAPI DumpMatrixTransposed(
    PPUSH pPush,
    DWORD encodedMethod,
    const D3DMATRIX *pMatrix)
{
    *(pPush) = encodedMethod;

    *(pPush + 1) = *((DWORD*) &pMatrix->_11);
    *(pPush + 2) = *((DWORD*) &pMatrix->_21);
    *(pPush + 3) = *((DWORD*) &pMatrix->_31);
    *(pPush + 4) = *((DWORD*) &pMatrix->_41);
    *(pPush + 5) = *((DWORD*) &pMatrix->_12);
    *(pPush + 6) = *((DWORD*) &pMatrix->_22);
    *(pPush + 7) = *((DWORD*) &pMatrix->_32);
    *(pPush + 8) = *((DWORD*) &pMatrix->_42);
    *(pPush + 9) = *((DWORD*) &pMatrix->_13);
    *(pPush + 10) = *((DWORD*) &pMatrix->_23);
    *(pPush + 11) = *((DWORD*) &pMatrix->_33);
    *(pPush + 12) = *((DWORD*) &pMatrix->_43);
    *(pPush + 13) = *((DWORD*) &pMatrix->_14);
    *(pPush + 14) = *((DWORD*) &pMatrix->_24);
    *(pPush + 15) = *((DWORD*) &pMatrix->_34);
    *(pPush + 16) = *((DWORD*) &pMatrix->_44);
}

// Sets up the push buffer. No allocation is checked.
// Address: 0x00191020
// Status: matching
void CDevice::InitializePushBuffer()
{
    CDevice *pDevice = this;

    pDevice->m_pPushBase = (PPUSH)AllocateContiguousMemory(CDevice::m_PushBufferSize, 0);

    pDevice->m_pPushLimit = pDevice->m_pPushBase + (CDevice::m_PushBufferSize / sizeof(DWORD));

    pDevice->m_Pusher.m_pPut = pDevice->m_pPushBase;
    pDevice->m_Pusher.m_pThreshold = pDevice->m_pPushBase
                          + (CDevice::m_PushSegmentSize / sizeof(DWORD))
                          - PUSHER_THRESHOLD_SIZE_PLUS_OVERHEAD;

    // GPU time never equals CPU time, and neither are ever zero.

    pDevice->m_CpuTime = (2 << PUSHER_TIME_SHIFT) | PUSHER_TIME_VALID_FLAG;
    *pDevice->m_pGpuTime = (1 << PUSHER_TIME_SHIFT) | PUSHER_TIME_VALID_FLAG;
    pDevice->m_LastRunPushBufferTime = (1 << PUSHER_TIME_SHIFT) | PUSHER_TIME_VALID_FLAG;

    // Round the segment count up to a power of two.

    DWORD segments = (CDevice::m_PushBufferSize - 1) / CDevice::m_PushSegmentSize;
    DWORD power = 0;

    do {
        power++;
        segments >>= 1;

    } while (segments != 0);

    segments = (1 << power);

    pDevice->m_PusherSegmentMask = (segments - 1);
    pDevice->m_PusherSegment = (Fence *)MemAlloc(segments * sizeof(Fence));
}

// Address: 0x001910C0
// Status: matching
void CDevice::UninitializePushBuffer()
{
    CDevice *pDevice = this;

    if (pDevice->m_pPushBase)
    {
        FreeContiguousMemory((void *)pDevice->m_pPushBase);
    }

    if (pDevice->m_PusherSegment)
    {
        MemFree(pDevice->m_PusherSegment);
    }
}

// Distance in bytes the GPU still has to consume before it passes a fence.
// Address: 0x001910E0
// Status: matching
DWORD D3DFASTCALL ComputeGap(
    CDevice *pDevice,
    Fence *pFence)
{
    PPUSH pGet = pDevice->GpuGet();

    DWORD get = (DWORD) pGet;
    if (pGet <= pDevice->m_Pusher.m_pPut)
        get += pDevice->m_PusherLastSize;

    DWORD fence = (DWORD) pFence->pEncoding;
    if ((DWORD*) fence <= pDevice->m_Pusher.m_pPut)
        fence += pDevice->m_PusherLastSize;

    INT distance = fence - get;
    if (distance < 0)
        return 0;

    INT run = pFence->RunTotal - pDevice->m_Miniport.m_PusherGetRunTotal;
    if (run < 0)
        run = 0;

    return run + distance;
}

// Finds the fence (frame or segment) that bounds a target time.
// Address: 0x00191150
// Status: matching
static Fence * FindFence(
    DWORD TargetTime)
{
    Fence *pFence;
    CDevice *pDevice = g_pDevice;

    DWORD targetAge = pDevice->Age(TargetTime);
    DWORD iFence = (DWORD) -1;
    DWORD iSegment;

    if (targetAge <= (PUSHER_FENCE_COUNT << PUSHER_TIME_SHIFT))
    {
        iFence = (TargetTime >> PUSHER_TIME_SHIFT) & (PUSHER_FENCE_COUNT - 1);
    }
    else
    {
        iSegment = pDevice->m_PusherLastSegment;

        if (pDevice->Age(pDevice->m_PusherSegment[iSegment].Time) > targetAge)
        {
            iFence = (pDevice->m_CpuTime >> PUSHER_TIME_SHIFT)
                   & (PUSHER_FENCE_COUNT - 1);
        }
        else
        {
            do {
                iSegment = (iSegment + 1) & pDevice->m_PusherSegmentMask;
            } while (pDevice->Age(pDevice->m_PusherSegment[iSegment].Time)
                        > targetAge);
        }
    }

    if (iFence != (DWORD) -1)
    {
        pFence = &pDevice->m_PusherFence[iFence];

        DWORD fence = (DWORD) pFence->pEncoding;
        if ((DWORD*) fence <= pDevice->m_Pusher.m_pPut)
            fence += pDevice->m_PusherLastSize;

        DWORD iOldest = (pDevice->m_CpuTime >> PUSHER_TIME_SHIFT)
                      & (PUSHER_FENCE_COUNT - 1);

        while (TRUE)
        {
            iFence = (iFence + 1) & (PUSHER_FENCE_COUNT - 1);

            if (iFence == iOldest)
                break;

            DWORD newerFence = (DWORD) pDevice->m_PusherFence[iFence].pEncoding;
            if ((DWORD*) newerFence <= pDevice->m_Pusher.m_pPut)
                newerFence += pDevice->m_PusherLastSize;

            if (newerFence < fence)
                return NULL;
        }
    }
    else
    {
        pFence = &pDevice->m_PusherSegment[iSegment];

        DWORD segment = (DWORD) pFence->pEncoding;
        if ((DWORD*) segment <= pDevice->m_Pusher.m_pPut)
            segment += pDevice->m_PusherLastSize;

        DWORD iOldest = (pDevice->m_PusherLastSegment + 1)
                      & pDevice->m_PusherSegmentMask;

        while (TRUE)
        {
            iSegment = (iSegment + 1) & pDevice->m_PusherSegmentMask;

            if (iSegment == iOldest)
                break;

            DWORD newerSegment = (DWORD) pDevice->m_PusherSegment[iSegment].pEncoding;
            if ((DWORD*) newerSegment <= pDevice->m_Pusher.m_pPut)
                newerSegment += pDevice->m_PusherLastSize;

            if (newerSegment < segment)
                return NULL;
        }
    }

    return pFence;
}

// Flushes the write-combine cache and waits for the chip to sync.
// Address: 0x00191270
// Status: matching
inline void FlushWCCache()
{
    BYTE *RegisterBase = (BYTE*)g_pDevice->m_Miniport.m_RegisterBase;

    _asm sfence;

    REG_WR32(RegisterBase, NV_PFB_WBC, REG_RD32(RegisterBase, NV_PFB_WBC) | NV_PFB_WBC_FLUSH);

    while (REG_RD32(RegisterBase, NV_PFB_WBC) & NV_PFB_WBC_FLUSH)
        ;
}

// Address: 0x001912A0
// Status: matching
void CDevice::KickOff()
{
    if (!(m_StateFlags & STATE_NULLHARDWARE))
    {
        PPUSH pPut = (m_StateFlags & STATE_RECORDPUSHBUFFER)
                    ? m_pPushBufferRecordSavedPut
                    : m_Pusher.m_pPut;

        FlushWCCache();

        HwPut(pPut);

        m_pKickOff = pPut;

        if (D3D__NullHardware)
        {
            while (D3DDevice_IsBusy())
                ;

            m_StateFlags |= STATE_NULLHARDWARE;
        }
    }
    else
    {
        // Null hardware: pretend the GPU consumed everything instantly.
        m_pControlDma = (volatile Nv206eControl *)(g_NullHardwareGetPut - NV_USER_PUT / 4);

        DWORD getPut = GetGPUAddress((void*) m_Pusher.m_pPut);

        m_pControlDma->Put = getPut;
        m_pControlDma->Get = getPut;

        *m_pGpuTime = m_CpuTime - (1 << PUSHER_TIME_SHIFT);

        m_Miniport.m_VBlankFlipCount = m_SwapCount;

        m_Miniport.m_PusherGetRunTotal = m_PusherPutRunTotal;
    }
}

// Puts a fence in the push buffer and returns its time.
// Address: 0x00191390
// Status: matching
DWORD WINAPI SetFence(
    DWORD Flags)
{
    CDevice *pDevice = g_pDevice;

    PPUSH pPush = pDevice->m_Pusher.m_pPut;
    if (pPush >= pDevice->m_Pusher.m_pThreshold)
        pPush = MakeRequestedSpace(CDevice::m_PushSegmentSize / 2, CDevice::m_PushSegmentSize);

    DWORD time = pDevice->m_CpuTime;

    FenceEncoding *pEncoding = (FenceEncoding *)pPush;

    pEncoding->m_SemaphoreCommand = D3DPUSH_ENCODE(NV097_BACK_END_WRITE_SEMAPHORE_RELEASE, 1);
    pEncoding->m_Time = time;
    pEncoding->m_SetColorClearCommand1 = D3DPUSH_ENCODE(NV097_SET_COLOR_CLEAR_VALUE, 1);
    pEncoding->m_SetColorClearArgument1 = 0;
    pEncoding->m_SetColorClearCommand2 = D3DPUSH_ENCODE(NV097_SET_COLOR_CLEAR_VALUE, 1);
    pEncoding->m_SetColorClearArgument2 = 0;

    pDevice->m_Pusher.m_pPut = pPush + sizeof(FenceEncoding) / sizeof(DWORD);

    DWORD runTotal = pDevice->m_PusherPutRunTotal;
    DWORD fence = (time >> PUSHER_TIME_SHIFT) & (PUSHER_FENCE_COUNT - 1);

    pDevice->m_PusherFence[fence].Time = time;
    pDevice->m_PusherFence[fence].pEncoding = pEncoding;
    pDevice->m_PusherFence[fence].RunTotal = runTotal;

    if (Flags & SETFENCE_SEGMENT)
    {
        DWORD segment
            = (pDevice->m_PusherLastSegment + 1) & pDevice->m_PusherSegmentMask;

        pDevice->m_PusherLastSegment = segment;

        pDevice->m_PusherSegment[segment].Time = time;
        pDevice->m_PusherSegment[segment].pEncoding = pEncoding;
        pDevice->m_PusherSegment[segment].RunTotal = runTotal;
    }

    pDevice->m_CpuTime += (1 << PUSHER_TIME_SHIFT);

    if (!(Flags & SETFENCE_NOKICKOFF))
    {
        pDevice->KickOff();
    }

    return time;
}

// Address: 0x001916B0
// Status: matching
PPUSH WINAPI MakeSpace()
{
    return MakeRequestedSpace(CDevice::m_PushSegmentSize / 2, CDevice::m_PushSegmentSize);
}

// Address: 0x001916C0
// Status: matching
extern "C"
PPUSH WINAPI XMETAL_StartPushCount(
    CDevice *pDevice,
    DWORD count)
{
    if (pDevice->m_Pusher.m_pPut + count < pDevice->m_Pusher.m_pThreshold + PUSHER_THRESHOLD_SIZE)
    {
        return pDevice->m_Pusher.m_pPut;
    }

    DWORD maximumSpace = CDevice::m_PushSegmentSize;
    DWORD minimumSpace = CDevice::m_PushSegmentSize / 2;
    DWORD neededSpace = (count + PUSHER_THRESHOLD_SIZE + 1) * sizeof(DWORD);

    if (neededSpace > minimumSpace)
    {
        minimumSpace = neededSpace;
    }
    if (neededSpace > maximumSpace)
    {
        maximumSpace = neededSpace;
    }

    return MakeRequestedSpace(minimumSpace, maximumSpace);
}

// Address: 0x00191710
// Status: matching
void WINAPI KickOffAndWaitForIdle()
{
    BlockOnTime(g_pDevice->m_CpuTime, FALSE);
}

}

namespace D3D {

// Address: 0x00191730
// Status: matching
void WINAPI BlockOnResource(
    D3DResource *pResource)
{
    if (g_pDevice == NULL)
        return;

    D3DResource *pParent = NULL;
    if ((pResource->Common & D3DCOMMON_TYPE_MASK) == D3DCOMMON_TYPE_SURFACE)
        pParent = ((D3DSurface *)pResource)->Parent;

    if (pParent)
    {
        if (IsResourceSetInDevice(pResource))
        {
            BlockOnTime(g_pDevice->m_CpuTime, FALSE);
            return;
        }

        pResource = pParent;
    }

    DWORD ResourceTime = pResource->Lock;

    if (IsResourceSetInDevice(pResource))
    {
        BlockOnTime(g_pDevice->m_CpuTime, FALSE);
    }
    else
    {
        if (ResourceTime != 0)
        {
            BlockOnTime(ResourceTime, FALSE);
        }
    }
}

// Waits for the GPU to finish with a vertex buffer or other non-surface
// resource.  A resource with a set bit in the type field (palette, index
// data in use) is waited on at the current CPU time.
// Address: 0x001917B0
// Status: matching
void WINAPI BlockOnNonSurfaceResource(
    D3DResource *pResource)
{
    if (g_pDevice == NULL)
        return;

    DWORD ResourceTime = pResource->Lock;

    if (pResource->Common & 0x00780000)
    {
        BlockOnTime(g_pDevice->m_CpuTime, FALSE);
    }
    else if (ResourceTime != 0)
    {
        BlockOnTime(ResourceTime, FALSE);
    }
}

// Blocks until the GPU has passed Time, spinning when the wait is short and
// sleeping on the busy-block event otherwise.
// Address: 0x00191440
// Status: matching
void WINAPI BlockOnTime(
    DWORD Time,
    BOOL MakeSpace)
{
    CDevice *pDevice = g_pDevice;

    if (!pDevice->IsTimePending(Time))
        return;

    if (Time == pDevice->m_CpuTime)
        SetFence(0);

    DWORD spinTime = Time;

    Fence *targetFence = FindFence(Time);
    if (targetFence == NULL)
        return;

    DWORD gap = ComputeGap(pDevice, targetFence);

    if (gap >= 0x8000)
    {
        FenceEncoding *pEncoding = targetFence->pEncoding;

        pDevice->m_Miniport.m_BusyBlockEvent.Header.SignalState = 0;

        if (!MakeSpace)
        {
            pEncoding->m_WaitForIdleCommand = D3DPUSH_ENCODE(NV097_WAIT_FOR_IDLE, 1);
            pEncoding->m_WaitForIdleArgument = 0;
        }

        pEncoding->m_NoOperationCommand = D3DPUSH_ENCODE(NV097_NO_OPERATION, 1);
        pEncoding->m_FenceCommand = NVX_FENCE;

        FlushWCCache();

        DWORD newGap = ComputeGap(pDevice, targetFence);

        if (newGap < 0x8000)
        {
            pEncoding->m_WaitForIdleCommand = D3DPUSH_ENCODE(NV097_NO_OPERATION, 1);
            pEncoding->m_WaitForIdleArgument = 0;
            pEncoding->m_NoOperationCommand = D3DPUSH_ENCODE(NV097_NO_OPERATION, 1);
            pEncoding->m_FenceCommand = 0;

            FlushWCCache();

            spinTime = targetFence->Time;
            goto Spin;
        }

        while (KeWaitForSingleObject(&pDevice->m_Miniport.m_BusyBlockEvent, UserRequest, UserMode, FALSE, NULL))
            ;
    }
    else
    {
Spin:
        while (pDevice->IsTimePending(spinTime))
            ;
    }
}

// Makes room for the next push buffer segment, wrapping to the beginning of
// the buffer or waiting for the GPU to drain a segment as needed.
// Address: 0x00191530
// Status: matching
PPUSH WINAPI MakeRequestedSpace(
    DWORD MinimumSpace,
    DWORD RequestedSpace)
{
    CDevice *pDevice = g_pDevice;

    if (pDevice->m_StateFlags & STATE_RECORDPUSHBUFFER)
    {
        pDevice->m_PushBufferRecordWrapSize
            += (DWORD) pDevice->m_Pusher.m_pPut
             - ((D3DResource *)pDevice->m_pPushBufferRecordResource)->Data;
        pDevice->m_Pusher.m_pPut
            = (PPUSH) ((D3DResource *)pDevice->m_pPushBufferRecordResource)->Data;
        return pDevice->m_Pusher.m_pPut;
    }

    PPUSH pStart = pDevice->m_Pusher.m_pPut;
    PPUSH pEnd = (PPUSH) ((DWORD) pStart + RequestedSpace);

    DWORD gpuTime = pDevice->GpuTime();

    PPUSH pGet = pDevice->GpuGet();

    if ((DWORD) pEnd + 0x4000 >= (DWORD) pDevice->m_pPushLimit)
    {
        if ((DWORD) pStart + MinimumSpace <= (DWORD) pDevice->m_pPushLimit)
        {
            pEnd = pDevice->m_pPushLimit;
        }
        else
        {
            // Jump back to the beginning of the push buffer.
            pDevice->m_PusherLastSize = (DWORD) pDevice->m_Pusher.m_pPut
                                      - (DWORD) pDevice->m_pPushBase;

            *pDevice->m_Pusher.m_pPut = GetPhysicalOffset((void*) pDevice->m_pPushBase) + 1;

            if (pGet > pDevice->m_Pusher.m_pPut)
            {
                pGet = pDevice->m_pPushBase + 1;
            }

            if (pGet == pDevice->m_pPushBase)
            {
                pGet = pDevice->m_pPushBase + 1;
            }

            pStart = pDevice->m_pPushBase;
            pEnd = (PPUSH) ((DWORD) pStart + RequestedSpace);
            pDevice->m_Pusher.m_pPut = pStart;
        }
    }

    // Wait if the GPU is still inside the region we want to fill.

    if ((pStart < pGet) && (pGet <= pEnd))
    {
        PPUSH pSegment;
        DWORD blockTime;

        PPUSH pTarget
            = (PPUSH) ((DWORD) pStart + (CDevice::m_PushBufferSize / 2));

        DWORD i = pDevice->m_PusherLastSegment;

        do {
            blockTime = pDevice->m_PusherSegment[i].Time;

            i = (i - 1) & pDevice->m_PusherSegmentMask;

            pSegment = (PPUSH) pDevice->m_PusherSegment[i].pEncoding;

            if (pSegment < pStart)
            {
                pSegment = (PPUSH) ((DWORD) pSegment + pDevice->m_PusherLastSize);
            }

        } while ((pSegment > pTarget) && (i != pDevice->m_PusherLastSegment)
                 && pDevice->m_PusherSegment[i].Time > gpuTime);

        BlockOnTime(blockTime, TRUE);
    }

    pDevice->m_Pusher.m_pThreshold = pEnd - PUSHER_THRESHOLD_SIZE_PLUS_OVERHEAD;

    if (pDevice->m_StateFlags & STATE_BEGINENDBRACKET)
    {
        pDevice->m_StateFlags |= STATE_SEGMENTFENCEPENDING;
    }
    else
    {
        SetFence(SETFENCE_SEGMENT);
    }

    pDevice->KickOff();

    return pDevice->m_Pusher.m_pPut;
}

}

