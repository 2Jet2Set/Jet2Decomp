// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 1997-2001 Microsoft Corporation. All Rights Reserved.
   DirectSound common code: the memory manager, checked against the 4134 XBE. The 4134
   library counts pool and physical use in the globals g_dwDirectSound*Usage. */
#include "dsoundi.h"

using namespace DirectSound;

// Address: 0x001A0DE3
// Status: matching
PVOID CMemoryManager::PoolAlloc(DSOUND_POOL_TAG nPoolTag, ULONG cbBuffer, BOOL fZeroInit)
{
    PVOID pvBuffer;

    if(pvBuffer = ExAllocatePoolWithTag(cbBuffer, nPoolTag))
    {
        cbBuffer = ExQueryPoolBlockSize(pvBuffer);
        g_dwDirectSoundPoolMemoryUsage += cbBuffer;

        if(fZeroInit)
        {
            ZeroMemory(pvBuffer, cbBuffer);
        }
    }

    return pvBuffer;
}

// Address: 0x001A0E28
// Status: matching
void CMemoryManager::PoolFree(PVOID pvBuffer)
{
    ULONG cbBuffer;

    cbBuffer = ExQueryPoolBlockSize(pvBuffer);

    g_dwDirectSoundPoolMemoryUsage -= cbBuffer;

    ExFreePool(pvBuffer);
}

// Address: 0x001A0E3E
// Status: matching
PVOID CMemoryManager::PhysicalAlloc(ULONG cbBuffer, ULONG cbAlignment, DWORD dwFlags, BOOL fZeroInit)
{
    PVOID pvBuffer;

    if(pvBuffer = MmAllocateContiguousMemoryEx(cbBuffer, 0, 0xFFFFFFFF, cbAlignment, dwFlags))
    {
        cbBuffer = MmQueryAllocationSize(pvBuffer);
        g_dwDirectSoundPhysicalMemoryUsage += cbBuffer;

        if(fZeroInit)
        {
            ZeroMemory(pvBuffer, cbBuffer);
        }
    }

    return pvBuffer;
}

// Address: 0x001A0E8B
// Status: matching
void CMemoryManager::PhysicalFree(PVOID pvBuffer)
{
    ULONG cbBuffer;

    cbBuffer = MmQueryAllocationSize(pvBuffer);

    g_dwDirectSoundPhysicalMemoryUsage -= cbBuffer;

    MmFreeContiguousMemory(pvBuffer);
}

// Slop memory (unused physical pages) is tried first; pool memory is prefixed
// with an allocator signature so that MemFree can tell the sources apart.
// Address: 0x001A0EA1
// Status: matching
PVOID CMemoryManager::MemAlloc(DSOUND_POOL_TAG nPoolTag, ULONG cbBuffer, BOOL fZeroInit)
{
    PVOID pvBuffer;

    if(CMcpxSlopMemoryHeap::m_pSlopMemoryHeap)
    {
        if(pvBuffer = CMcpxSlopMemoryHeap::m_pSlopMemoryHeap->Alloc(cbBuffer))
        {
            if(fZeroInit)
            {
                ZeroMemory(pvBuffer, cbBuffer);
            }
        }
    }
    else
    {
        pvBuffer = NULL;
    }

    if(!pvBuffer)
    {
        if(pvBuffer = PoolAlloc(nPoolTag, cbBuffer + sizeof(DWORD), fZeroInit))
        {
            *(LPDWORD)pvBuffer = DSOUND_ALLOCATOR_POOL;
            pvBuffer = (LPDWORD)pvBuffer + 1;
        }
    }

    return pvBuffer;
}

// Address: 0x001A0F09
// Status: matching
void CMemoryManager::MemFree(PVOID pvBuffer)
{
    LPDWORD pdwSignature;

    pdwSignature = (LPDWORD)pvBuffer - 1;

    if(DSOUND_ALLOCATOR_POOL == *pdwSignature)
    {
        PoolFree(pdwSignature);
    }
    else if(DSOUND_ALLOCATOR_SLOP == *pdwSignature)
    {
        if(CMcpxSlopMemoryHeap::m_pSlopMemoryHeap)
        {
            CMcpxSlopMemoryHeap::m_pSlopMemoryHeap->Free(pvBuffer);
        }
    }
}

// Not in the image: unused, dropped by /OPT:REF (in dsound's dscommon.obj, empty there too).
void CMemoryManager::DumpMemoryUsage(BOOL fAssertNone)
{
}
