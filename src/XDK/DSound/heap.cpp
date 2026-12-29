// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound MCPX heaps: the buffer SGE heap and the slop memory heap,
   checked against the 4134 XBE. The SGE heap keeps its free element count as
   a plain member. */
#include "dsoundi.h"

using namespace DirectSound;

const DWORD CMcpxSlopMemoryHeap::m_dwUsageThreshold = 64;
CMcpxSlopMemoryHeap *CMcpxSlopMemoryHeap::m_pSlopMemoryHeap = NULL;

// The compiler binds a reference at start-up when its data goes to a named segment.
// Address: 0x001A5299
// Status: matching
// Symbol: _$E1
DWORD &CMcpxSlopMemoryHeap::m_dwAvailable = g_dwDirectSoundPhysicalMemorySlop;
// Address: 0x001A52A4
// Status: matching
// Symbol: _$E3
DWORD &CMcpxSlopMemoryHeap::m_dwUsed = g_dwDirectSoundPhysicalMemoryRecovered;

// Address: 0x001A4C07
// Status: matching
// DirectSound::CMcpxBufferSgeHeap::CreateMarker, inline in heap.h: the copy this object keeps.

// Address: 0x001A4C3D
// Status: matching
// DirectSound::CMcpxSlopMemoryHeap::CreateMarker, inline in heap.h: the copy this object keeps.

// Address: 0x001A4C64
// Status: matching
CMcpxBufferSgeHeap::CMcpxBufferSgeHeap(void)
{
    InitializeListHead(&m_lstRuns);
    InitializeListHead(&m_lstMarkers);
}

// Address: 0x001A5096
// Status: matching
// DirectSound::CMcpxBufferSgeHeap::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x001A50B1
// Status: matching
LPSGEHEAPRUNMARKER CMcpxBufferSgeHeap::Alloc(LPVOID pvBaseAddress, DWORD dwBufferSize)
{
    LPSGEHEAPRUNMARKER pRunMarker = NULL;
    PLIST_ENTRY pleEntry;
    LPSGEHEAPRUNMARKER pMarkerNode;
    WORD nLength;
    CIrql irql;

    // Page-align the buffer address and size.
    nLength = (WORD)COMPUTE_PAGES_SPANNED(pvBaseAddress, dwBufferSize);
    pvBaseAddress = (LPVOID)((DWORD)pvBaseAddress & ~(PAGE_SIZE - 1));

    irql.Raise();

    // Share the SGEs of a buffer that maps the same pages.
    for(pleEntry = m_lstRuns.Flink; pleEntry != &m_lstRuns; pleEntry = pleEntry->Flink)
    {
        pMarkerNode = CONTAINING_RECORD(pleEntry, SGEHEAPRUNMARKER, leListEntry);

        if(pMarkerNode->dwRefCount)
        {
            if((DWORD)pvBaseAddress == (DWORD)pMarkerNode->pvBaseAddress)
            {
                if(nLength == pMarkerNode->nLength)
                {
                    pRunMarker = pMarkerNode;
                    break;
                }
            }
        }
    }

    if(pRunMarker)
    {
        pRunMarker->dwRefCount++;
    }
    else
    {
        // The base address is stored by AllocRun before mapping, as in 4134.
        if(pRunMarker = AllocRun(pvBaseAddress, nLength))
        {
            irql.Lower();
            MapBuffer(pRunMarker->nElement, pvBaseAddress, nLength);
        }
    }

    irql.Lower();

    return pRunMarker;
}

// Address: 0x001A5140
// Status: matching
void CMcpxBufferSgeHeap::FreeRun(LPSGEHEAPRUNMARKER pRunMarker)
{
    PLIST_ENTRY pleEntry;
    LPSGEHEAPRUNMARKER pMarkerNode;

    m_nFreeElementCount += pRunMarker->nLength;

    // Coalesce with the free runs on both sides.
    while(TRUE)
    {
        if((pleEntry = pRunMarker->leListEntry.Flink) == &m_lstRuns)
        {
            break;
        }

        pMarkerNode = CONTAINING_RECORD(pleEntry, SGEHEAPRUNMARKER, leListEntry);

        if(pMarkerNode->fAllocated)
        {
            break;
        }

        pRunMarker = CoalesceRuns(pRunMarker, pMarkerNode);
    }

    while(TRUE)
    {
        if((pleEntry = pRunMarker->leListEntry.Blink) == &m_lstRuns)
        {
            break;
        }

        pMarkerNode = CONTAINING_RECORD(pleEntry, SGEHEAPRUNMARKER, leListEntry);

        if(pMarkerNode->fAllocated)
        {
            break;
        }

        pRunMarker = CoalesceRuns(pMarkerNode, pRunMarker);
    }

    if(m_pLargestFreeRunMarker)
    {
        if(pRunMarker->nLength > m_pLargestFreeRunMarker->nLength)
        {
            m_pLargestFreeRunMarker = pRunMarker;
        }
    }
    else
    {
        m_pLargestFreeRunMarker = pRunMarker;
    }
}

// Address: 0x001A4C7D
// Status: matching
CMcpxBufferSgeHeap::~CMcpxBufferSgeHeap(void)
{
    MEMFREE(m_paMarkers);
}

// Address: 0x001A4C99
// Status: matching
HRESULT CMcpxBufferSgeHeap::Initialize(WORD nLength)
{
    HRESULT hr;
    DWORD i;

    m_nFreeElementCount = nLength;

    // One extra marker for slop.
    hr = HRFROMP(m_paMarkers = MEMALLOC(SGEHEAPRUNMARKER, nLength + 1));

    // All elements are initially free: one run covers them.
    if(SUCCEEDED(hr))
    {
        m_pLargestFreeRunMarker = CreateMarker(&m_paMarkers[0], 0, nLength, &m_lstRuns);
    }

    // The remaining markers are unused.
    if(SUCCEEDED(hr))
    {
        for(i = 1; i < (DWORD)nLength + 1; i++)
        {
            InsertTailListUninit(&m_lstMarkers, &m_paMarkers[i].leListEntry);
        }
    }

    return hr;
}

// Address: 0x001A4D22
// Status: matching
LPSGEHEAPRUNMARKER CMcpxBufferSgeHeap::AllocRun(LPVOID pvBaseAddress, WORD nLength)
{
    LPSGEHEAPRUNMARKER pRunMarker = NULL;
    LPSGEHEAPRUNMARKER pMarkerNode;
    PLIST_ENTRY pleEntry;

    if(m_pLargestFreeRunMarker)
    {
        if(m_pLargestFreeRunMarker->nLength >= nLength)
        {
            // Best fit keeps fragmentation down.
            for(pleEntry = m_lstRuns.Flink; pleEntry != &m_lstRuns; pleEntry = pleEntry->Flink)
            {
                pMarkerNode = CONTAINING_RECORD(pleEntry, SGEHEAPRUNMARKER, leListEntry);

                if(!pMarkerNode->fAllocated)
                {
                    if(pMarkerNode->nLength >= nLength)
                    {
                        if(!pRunMarker)
                        {
                            pRunMarker = pMarkerNode;
                        }
                        else if(pMarkerNode->nLength < pRunMarker->nLength)
                        {
                            pRunMarker = pMarkerNode;
                        }
                    }
                }
            }

            if(pRunMarker)
            {
                if(nLength < pRunMarker->nLength)
                {
                    pleEntry = RemoveEntryList(m_lstMarkers.Flink);
                    pMarkerNode = CONTAINING_RECORD(pleEntry, SGEHEAPRUNMARKER, leListEntry);

                    CreateMarker(pMarkerNode, pRunMarker->nElement + nLength, pRunMarker->nLength - nLength, &pRunMarker->leListEntry);

                    pRunMarker->nLength = nLength;
                }

                pRunMarker->fAllocated = TRUE;
                pRunMarker->pvBaseAddress = pvBaseAddress;
            }

            if(pRunMarker)
            {
                m_nFreeElementCount -= pRunMarker->nLength;

                if(pRunMarker == m_pLargestFreeRunMarker)
                {
                    m_pLargestFreeRunMarker = NULL;

                    for(pleEntry = m_lstRuns.Flink; pleEntry != &m_lstRuns; pleEntry = pleEntry->Flink)
                    {
                        pMarkerNode = CONTAINING_RECORD(pleEntry, SGEHEAPRUNMARKER, leListEntry);

                        if(!pMarkerNode->fAllocated)
                        {
                            if(!m_pLargestFreeRunMarker)
                            {
                                m_pLargestFreeRunMarker = pMarkerNode;
                            }
                            else if(pMarkerNode->nLength > m_pLargestFreeRunMarker->nLength)
                            {
                                m_pLargestFreeRunMarker = pMarkerNode;
                            }
                        }
                    }
                }
            }
        }
    }

    return pRunMarker;
}

// Address: 0x001A4DF1
// Status: matching
LPSGEHEAPRUNMARKER CMcpxBufferSgeHeap::CoalesceRuns(LPSGEHEAPRUNMARKER pRunMarker, LPSGEHEAPRUNMARKER pNextRunMarker)
{
    pRunMarker->nLength += pNextRunMarker->nLength;

    MoveEntryTailList(&m_lstMarkers, &pNextRunMarker->leListEntry);

    return pRunMarker;
}

// Pins the buffer pages and writes one SGE per page.
// Address: 0x001A4E12
// Status: matching
void CMcpxBufferSgeHeap::MapBuffer(DWORD dwSgeIndex, LPVOID pvBaseAddress, DWORD dnLength)
{
    CIrql irql;

    MmLockUnlockBufferPages(pvBaseAddress, dnLength << PAGE_SHIFT, FALSE);

    while(dnLength--)
    {
        DWORD dwAddress;

        dwAddress = MmGetPhysicalAddress(pvBaseAddress);

        irql.Raise();

        MCPX_CHECK_VOICE_FIFO(2);
        MCPX_VOICE_WRITE(SetCurrentInBufSGE, dwSgeIndex);
        MCPX_VOICE_WRITE(SetCurrentInBufSGEOffset, dwAddress);

        irql.Lower();

        pvBaseAddress = (LPBYTE)pvBaseAddress + PAGE_SIZE;
        dwSgeIndex++;
    }
}

// Address: 0x001A4E7F
// Status: matching
void CMcpxBufferSgeHeap::UnmapBuffer(LPVOID pvBaseAddress, DWORD dnLength)
{
    MmLockUnlockBufferPages(pvBaseAddress, dnLength << PAGE_SHIFT, TRUE);
}

// Address: 0x001A4E96
// Status: matching
CMcpxSlopMemoryHeap::CMcpxSlopMemoryHeap(void)
{
    m_pSlopMemoryHeap = this;

    InitializeListHead(&m_lstEntries);
    InitializeListHead(&m_lstRuns);
}

// Address: 0x001A519A
// Status: matching
// DirectSound::CMcpxSlopMemoryHeap::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x001A51B5
// Status: matching
void CMcpxSlopMemoryHeap::Free(LPVOID pvBaseAddress)
{
    LPSLOPRUNMARKER pRunMarker = (LPSLOPRUNMARKER)pvBaseAddress - 1;
    PLIST_ENTRY pleEntry;
    LPSLOPRUNMARKER pMarkerNode;
    AutoIrql();

    m_dwUsed -= pRunMarker->nLength;

    // Flag the run free.
    pRunMarker->dwSignature = 0;

    // Coalesce with the free runs that touch it.
    while(TRUE)
    {
        if((pleEntry = pRunMarker->leListEntry.Flink) == &m_lstRuns)
        {
            break;
        }

        pMarkerNode = CONTAINING_RECORD(pleEntry, SLOPRUNMARKER, leListEntry);

        if(pMarkerNode->fAllocated)
        {
            break;
        }

        if((LPBYTE)pRunMarker + pRunMarker->nLength != (LPBYTE)pMarkerNode)
        {
            break;
        }

        pRunMarker = CoalesceRuns(pRunMarker, pMarkerNode);
    }

    while(TRUE)
    {
        if((pleEntry = pRunMarker->leListEntry.Blink) == &m_lstRuns)
        {
            break;
        }

        pMarkerNode = CONTAINING_RECORD(pleEntry, SLOPRUNMARKER, leListEntry);

        if(pMarkerNode->fAllocated)
        {
            break;
        }

        if((LPBYTE)pMarkerNode + pMarkerNode->nLength != (LPBYTE)pRunMarker)
        {
            break;
        }

        pRunMarker = CoalesceRuns(pMarkerNode, pRunMarker);
    }

    if(m_pLargestFreeRunMarker)
    {
        if(pRunMarker->nLength > m_pLargestFreeRunMarker->nLength)
        {
            m_pLargestFreeRunMarker = pRunMarker;
        }
    }
    else
    {
        m_pLargestFreeRunMarker = pRunMarker;
    }

    // Release the reference taken in Alloc.
    Release();
}

// Address: 0x001A524E
// Status: matching
void CMcpxBufferSgeHeap::Free(LPSGEHEAPRUNMARKER pRunMarker)
{
    LPVOID pvBaseAddress;
    DWORD dnLength;
    CIrql irql;

    irql.Raise();

    if(!--pRunMarker->dwRefCount)
    {
        pvBaseAddress = pRunMarker->pvBaseAddress;
        dnLength = pRunMarker->nLength;

        FreeRun(pRunMarker);

        irql.Lower();

        UnmapBuffer(pvBaseAddress, dnLength);
    }

    irql.Lower();
}

// Address: 0x001A4EBB
// Status: matching
CMcpxSlopMemoryHeap::~CMcpxSlopMemoryHeap(void)
{
    PLIST_ENTRY pleEntry;
    LPSLOPMEMENTRY pEntryNode;
    LPVOID pvBaseAddress;
    AutoIrql();

    m_pSlopMemoryHeap = NULL;

    // Free memory owned by the heap.
    while((pleEntry = RemoveEntryList(m_lstEntries.Flink)) != &m_lstEntries)
    {
        pEntryNode = CONTAINING_RECORD(pleEntry, SLOPMEMENTRY, leListEntry);
        pvBaseAddress = pEntryNode->pvBaseAddress;

        PHYSFREE(pvBaseAddress);
    }

    m_dwAvailable = 0;
    m_dwUsed = 0;
}

// Address: 0x001A4F1C
// Status: matching
BOOL CMcpxSlopMemoryHeap::AddRun(LPVOID pvBaseAddress, DWORD nLength, DWORD nUsed)
{
    DWORD nSlopLength;
    LPSLOPRUNMARKER pRunMarker;
    LPSLOPMEMENTRY pEntry;
    BOOL fOwned;
    AutoIrql();

    nSlopLength = nLength - nUsed;

    if(fOwned = (nSlopLength > sizeof(*pEntry) + sizeof(*pRunMarker) + m_dwUsageThreshold))
    {
        // The tracking entry lives in the first unused bytes.
        pEntry = (LPSLOPMEMENTRY)((LPBYTE)pvBaseAddress + nUsed);
        pEntry->pvBaseAddress = pvBaseAddress;

        InsertTailListUninit(&m_lstEntries, &pEntry->leListEntry);

        pRunMarker = CreateMarker(pEntry + 1, nSlopLength - sizeof(*pEntry), &m_lstRuns);

        if(m_pLargestFreeRunMarker)
        {
            if(pRunMarker->nLength > m_pLargestFreeRunMarker->nLength)
            {
                m_pLargestFreeRunMarker = pRunMarker;
            }
        }
        else
        {
            m_pLargestFreeRunMarker = pRunMarker;
        }

        m_dwAvailable += nLength;
    }

    return fOwned;
}

// Address: 0x001A4FA0
// Status: matching
LPVOID CMcpxSlopMemoryHeap::Alloc(DWORD nLength)
{
    LPSLOPRUNMARKER pRunMarker = NULL;
    LPSLOPRUNMARKER pMarkerNode;
    PLIST_ENTRY pleEntry;
    AutoIrql();

    nLength += sizeof(SLOPRUNMARKER);

    if(m_pLargestFreeRunMarker)
    {
        if(m_pLargestFreeRunMarker->nLength >= nLength)
        {
            for(pleEntry = m_lstRuns.Flink; pleEntry != &m_lstRuns; pleEntry = pleEntry->Flink)
            {
                pMarkerNode = CONTAINING_RECORD(pleEntry, SLOPRUNMARKER, leListEntry);

                if(!pMarkerNode->fAllocated)
                {
                    if(pMarkerNode->nLength >= nLength)
                    {
                        if(!pRunMarker)
                        {
                            pRunMarker = pMarkerNode;
                        }
                        else if(pMarkerNode->nLength < pRunMarker->nLength)
                        {
                            pRunMarker = pMarkerNode;
                        }
                    }
                }
            }

            if(pRunMarker)
            {
                if(nLength + sizeof(*pRunMarker) + m_dwUsageThreshold < pRunMarker->nLength)
                {
                    pMarkerNode = CreateMarker((LPBYTE)pRunMarker + nLength, pRunMarker->nLength - nLength, &pRunMarker->leListEntry);

                    pRunMarker->nLength = nLength;
                }

                pRunMarker->dwSignature = DSOUND_ALLOCATOR_SLOP;
            }

            if(pRunMarker)
            {
                if(pRunMarker == m_pLargestFreeRunMarker)
                {
                    m_pLargestFreeRunMarker = NULL;

                    for(pleEntry = m_lstRuns.Flink; pleEntry != &m_lstRuns; pleEntry = pleEntry->Flink)
                    {
                        pMarkerNode = CONTAINING_RECORD(pleEntry, SLOPRUNMARKER, leListEntry);

                        if(!pMarkerNode->fAllocated)
                        {
                            if(!m_pLargestFreeRunMarker)
                            {
                                m_pLargestFreeRunMarker = pMarkerNode;
                            }
                            else if(pMarkerNode->nLength > m_pLargestFreeRunMarker->nLength)
                            {
                                m_pLargestFreeRunMarker = pMarkerNode;
                            }
                        }
                    }
                }
            }

            if(pRunMarker)
            {
                m_dwUsed += pRunMarker->nLength;
            }

            // Stay alive as long as allocated memory does.
            if(pRunMarker)
            {
                AddRef();
            }
        }
    }

    return pRunMarker ? pRunMarker + 1 : NULL;
}

// Address: 0x001A507B
// Status: matching
LPSLOPRUNMARKER CMcpxSlopMemoryHeap::CoalesceRuns(LPSLOPRUNMARKER pRunMarker, LPSLOPRUNMARKER pNextRunMarker)
{
    pRunMarker->nLength += pNextRunMarker->nLength;

    RemoveEntryList(&pNextRunMarker->leListEntry);

    return pRunMarker;
}
