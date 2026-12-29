/* Heaps of the audio processor's memory: the scatter/gather entries that map buffers, and the slop, the unused
   ends of the pages of physical allocations. */
#ifndef DSOUND_HEAP_H
#define DSOUND_HEAP_H

// A run of scatter/gather entries
typedef struct SGEHEAPRUNMARKER
{
    LIST_ENTRY leListEntry;
    WORD nElement;
    WORD nLength;

    union
    {
        DWORD dwRefCount;
        BOOL fAllocated;
    };

    LPVOID pvBaseAddress;
} SGEHEAPRUNMARKER, *LPSGEHEAPRUNMARKER;

// A piece of memory the slop heap has taken over
typedef struct SLOPMEMENTRY
{
    LIST_ENTRY leListEntry;
    LPVOID pvBaseAddress;
} SLOPMEMENTRY, *LPSLOPMEMENTRY;

// A run of slop memory. The signature is an allocator tag: it stands right in front of the block.
typedef struct SLOPRUNMARKER
{
    LIST_ENTRY leListEntry;
    DWORD nLength;

    union
    {
        DWORD dwSignature;
        BOOL fAllocated;
    };
} SLOPRUNMARKER, *LPSLOPRUNMARKER;

namespace DirectSound
{
    class CMcpxBufferSgeHeap
    {
    protected:
        LIST_ENTRY m_lstRuns;
        LIST_ENTRY m_lstMarkers;
        LPSGEHEAPRUNMARKER m_paMarkers;
        DWORD m_nFreeElementCount;
        LPSGEHEAPRUNMARKER m_pLargestFreeRunMarker;

    public:
        CMcpxBufferSgeHeap(void);
        virtual ~CMcpxBufferSgeHeap(void);

        HRESULT Initialize(WORD nElementCount);
        LPSGEHEAPRUNMARKER Alloc(LPVOID pvBuffer, DWORD dwBufferSize);
        void Free(LPSGEHEAPRUNMARKER pMarker);
        DWORD GetFreeElementCount(void);

    protected:
        LPSGEHEAPRUNMARKER AllocRun(LPVOID pvBaseAddress, WORD nElementCount);
        void FreeRun(LPSGEHEAPRUNMARKER pMarker);
        LPSGEHEAPRUNMARKER CoalesceRuns(LPSGEHEAPRUNMARKER pMarker, LPSGEHEAPRUNMARKER pNextMarker);
        LPSGEHEAPRUNMARKER CreateMarker(LPSGEHEAPRUNMARKER pMarker, WORD nElement, WORD nLength, PLIST_ENTRY plePrevEntry);
        static void MapBuffer(DWORD dwSgeIndex, LPVOID pvBaseAddress, DWORD dwLength);
        static void UnmapBuffer(LPVOID pvBaseAddress, DWORD dwLength);
    };

    __inline DWORD CMcpxBufferSgeHeap::GetFreeElementCount(void)
    {
        return m_nFreeElementCount;
    }

    __inline LPSGEHEAPRUNMARKER CMcpxBufferSgeHeap::CreateMarker(LPSGEHEAPRUNMARKER pMarker, WORD nElement, WORD nLength, PLIST_ENTRY plePrevEntry)
    {
        InsertHeadListUninit(plePrevEntry, &pMarker->leListEntry);

        pMarker->nElement = nElement;
        pMarker->nLength = nLength;
        pMarker->dwRefCount = 0;
        pMarker->pvBaseAddress = NULL;

        return pMarker;
    }

    class CMcpxSlopMemoryHeap : public CRefCount
    {
    public:
        static const DWORD m_dwUsageThreshold;
        static CMcpxSlopMemoryHeap *m_pSlopMemoryHeap;
        static DWORD &m_dwAvailable;
        static DWORD &m_dwUsed;

    protected:
        LIST_ENTRY m_lstEntries;
        LIST_ENTRY m_lstRuns;
        LPSLOPRUNMARKER m_pLargestFreeRunMarker;

    public:
        CMcpxSlopMemoryHeap(void);
        virtual ~CMcpxSlopMemoryHeap(void);

        BOOL AddRun(LPVOID pvBaseAddress, DWORD dwLength, DWORD dwUsed);
        LPVOID Alloc(DWORD dwLength);
        void Free(LPVOID pvBuffer);

    protected:
        LPSLOPRUNMARKER CoalesceRuns(LPSLOPRUNMARKER pMarker, LPSLOPRUNMARKER pNextMarker);
        LPSLOPRUNMARKER CreateMarker(LPVOID pvBaseAddress, DWORD nLength, PLIST_ENTRY plePrevEntry);
    };

    __inline LPSLOPRUNMARKER CMcpxSlopMemoryHeap::CreateMarker(LPVOID pvBaseAddress, DWORD nLength, PLIST_ENTRY plePrevEntry)
    {
        LPSLOPRUNMARKER pRunMarker = (LPSLOPRUNMARKER)pvBaseAddress;

        InsertHeadListUninit(plePrevEntry, &pRunMarker->leListEntry);

        pRunMarker->nLength = nLength;
        pRunMarker->dwSignature = 0;

        return pRunMarker;
    }
}

#endif
