/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DSP scratch memory: the window that the global or the encode processor reaches through its scatter/gather
   table. */
#ifndef DSOUND_DSPDMA_H
#define DSOUND_DSPDMA_H

namespace DirectSound
{
    class CMcpxDspScratchDma
    {
    public:
        CMcpxDspScratchDma(BOOL fGpScratch);
        ~CMcpxDspScratchDma(void);

        void Initialize(DWORD dwReservedPages);

        void Copy(ULONG uLinOffset, PVOID pSource, ULONG uSize);
        void Put(ULONG uLinOffset, ULONG dwValue);

        void AddPages(PMCPX_ALLOC_CONTEXT pContextArray, DWORD dwCount, PULONG pOffset);

        PVOID GetScratchSpaceLinAddr(void);
        PVOID GetFxScratchSpaceLinAddr(void);
        ULONG GetScratchSpacePhysAddr(void);

        HRESULT AdjustFxScratch(DWORD dwSize);

    private:
        DWORD m_dwMaxPages;
        DWORD m_dwReservedPages;
        BOOL m_fGpScratch;
        PMCPX_ALLOC_CONTEXT m_pSgeTableContext;
        PMCPX_ALLOC_CONTEXT m_pDmaBufferContext;
        MCPX_ALLOC_CONTEXT m_ctxFxScratch;
        ULONG m_uRegOffsetValidPages;
    };

    __inline void CMcpxDspScratchDma::Put(ULONG uLinOffset, ULONG dwValue)
    {
        *((PULONG)m_pDmaBufferContext->VirtualAddress + uLinOffset / sizeof(DWORD)) = dwValue;
    }

    __inline PVOID CMcpxDspScratchDma::GetScratchSpaceLinAddr(void)
    {
        return m_pDmaBufferContext->VirtualAddress;
    }

    __inline PVOID CMcpxDspScratchDma::GetFxScratchSpaceLinAddr(void)
    {
        return m_ctxFxScratch.VirtualAddress;
    }

    __inline ULONG CMcpxDspScratchDma::GetScratchSpacePhysAddr(void)
    {
        return m_pDmaBufferContext->PhysicalAddress;
    }
}

#endif
