// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound DSP scratch DMA window, checked
   against the 4134 XBE. The scratch queue class (CMcpxDspScratchQ) is not in
   the XBE. */
#include "dsoundi.h"

using namespace DirectSound;

// Address: 0x001A52AF
// Status: matching
CMcpxDspScratchDma::CMcpxDspScratchDma(BOOL fGpScratch)
{
    m_dwMaxPages = 0;
    m_fGpScratch = fGpScratch;

    ZeroMemory(&m_ctxFxScratch, sizeof(m_ctxFxScratch));
}

// Address: 0x001A52C9
// Status: matching
CMcpxDspScratchDma::~CMcpxDspScratchDma()
{
    if(m_ctxFxScratch.VirtualAddress && m_ctxFxScratch.Size)
    {
        MmLockUnlockBufferPages(m_ctxFxScratch.VirtualAddress, m_ctxFxScratch.Size, TRUE);
        POOLFREE(m_ctxFxScratch.VirtualAddress);
    }
}

// Address: 0x001A52F7
// Status: matching
void CMcpxDspScratchDma::Initialize(DWORD dwReservedPages)
{
    ULONG index = (m_fGpScratch == TRUE) ? (index = MCPX_MEM_GPSCRATCH) : (MCPX_MEM_EPSCRATCH);

    m_pDmaBufferContext = &CMcpxCore::m_ctxMemory[index];
    m_pSgeTableContext = &CMcpxCore::m_ctxMemory[index + 1];

    m_dwMaxPages = (USHORT)(m_pSgeTableContext->Size / NV_PSGE_SIZE);
    m_dwReservedPages = dwReservedPages;

    MCP1_PRD *pPrd = (MCP1_PRD *)m_pSgeTableContext->VirtualAddress;
    ULONG bytesRemaining = m_pDmaBufferContext->Size;
    ULONG bytesMapped = 0;
    PVOID currentVa = m_pDmaBufferContext->VirtualAddress;

    for(ULONG i = 0; i < m_dwMaxPages - dwReservedPages; i++)
    {
        pPrd[i].uAddr = CMcpxCore::MapTransfer(&currentVa, &bytesRemaining, &bytesMapped);
        pPrd[i].uControl = 0;
    }

    if(m_fGpScratch)
    {
        MCPX_REG_WRITE(NV_PAPU_GPSADDR, m_pSgeTableContext->PhysicalAddress);
        MCPX_REG_WRITE(NV_PAPU_GPSMAXSGE, m_dwMaxPages - m_dwReservedPages);
    }
    else
    {
        MCPX_REG_WRITE(NV_PAPU_EPSADDR, m_pSgeTableContext->PhysicalAddress);
        MCPX_REG_WRITE(NV_PAPU_EPSMAXSGE, m_dwMaxPages);
    }
}

// Address: 0x001A53AA
// Status: matching
void CMcpxDspScratchDma::AddPages(PMCPX_ALLOC_CONTEXT pContextArray, DWORD dwCount, PULONG pOffset)
{
    DWORD dwPageIndex = m_dwMaxPages - m_dwReservedPages;
    ULONG i;

    m_dwReservedPages -= dwCount;

    MCP1_PRD *pPrd = (MCP1_PRD *)CMcpxCore::m_ctxMemory[MCPX_MEM_GPSCRATCHSGE].VirtualAddress;

    for(i = 0; i < dwCount; i++)
    {
        pPrd[dwPageIndex + i].uAddr = pContextArray[i].PhysicalAddress;
        pPrd[dwPageIndex + i].uControl = 0;
    }

    MCPX_REG_WRITE(NV_PAPU_GPSMAXSGE, m_dwMaxPages - m_dwReservedPages);

    *pOffset = dwPageIndex * PAGE_SIZE;
}

// Address: 0x001A53FC
// Status: matching
void CMcpxDspScratchDma::Copy(ULONG uLinOffset, void *pSource, ULONG uSize)
{
    PUCHAR pDest = (PUCHAR)m_pDmaBufferContext->VirtualAddress + uLinOffset;

    CopyMemory(pDest, pSource, uSize);
}

// Address: 0x001A5424
// Status: matching
HRESULT CMcpxDspScratchDma::AdjustFxScratch(DWORD dwSize)
{
    MCPX_ALLOC_CONTEXT ctx;
    ULONG offset, i;
    DWORD dwPageIndex = m_dwMaxPages - m_dwReservedPages;
    MCP1_PRD *pPrd = (MCP1_PRD *)CMcpxCore::m_ctxMemory[MCPX_MEM_GPSCRATCHSGE].VirtualAddress;
    DWORD dwCount = dwSize / PAGE_SIZE;

    if(dwCount > m_dwReservedPages)
    {
        return E_OUTOFMEMORY;
    }

    ctx.Size = 0;

    if(m_ctxFxScratch.Size < dwSize)
    {
        CopyMemory(&ctx, &m_ctxFxScratch, sizeof(m_ctxFxScratch));

        m_ctxFxScratch.Size = dwSize;
        m_ctxFxScratch.VirtualAddress = POOLALLOC(BYTE, m_ctxFxScratch.Size);

        if(m_ctxFxScratch.VirtualAddress == NULL)
        {
            return E_OUTOFMEMORY;
        }

        MmLockUnlockBufferPages(m_ctxFxScratch.VirtualAddress, dwSize, FALSE);
    }
    else
    {
        return S_OK;
    }

    for(i = 0; i < dwCount; i++)
    {
        pPrd[dwPageIndex + i].uAddr = MmGetPhysicalAddress(i * PAGE_SIZE + (PUCHAR)m_ctxFxScratch.VirtualAddress);
        pPrd[dwPageIndex + i].uControl = 0;
    }

    MCPX_REG_WRITE(NV_PAPU_GPSMAXSGE, m_dwMaxPages - m_dwReservedPages + dwCount);

    if(ctx.Size)
    {
        MmLockUnlockBufferPages(ctx.VirtualAddress, ctx.Size, TRUE);
        POOLFREE(ctx.VirtualAddress);
    }

    return S_OK;
}
