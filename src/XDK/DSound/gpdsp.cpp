// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
// Include: dsp
/* Copyright (C) 2001 Microsoft Corporation. All Rights Reserved.
   DirectSound global processor manager: loads the effects image into the DSP's
   scratch memory and changes the effects' state while they run. */
#include "dsoundi.h"

using namespace DirectSound;

// The global processor's default program, assembled from DefaultExec.asm.
// Address: 0x001BA0A0
static ULONG DefaultExec[] =
{
#include "DefaultExec.h"
};

// Address: 0x001A16B3
// Status: matching
CMcpxGPDspManager::CMcpxGPDspManager(void)
{
    m_pScratchDma = NULL;
    m_pDspImage = NULL;
    m_uPMemMaxSize = NV_PAPU_GPPMEM__SIZE_1;
    m_uPMemOffset = 0;

    m_dwCurrentLowestScratchOffset = MCPX_GLOBAL_PROC_SCRATCH_SIZE;
    m_dwStateSizeToCommit = 0;
}

// Address: 0x001A1995
// Status: matching
CMcpxGPDspManager::~CMcpxGPDspManager(void)
{
    DELETE(m_pScratchDma);
    DELETE(m_pDspImage);
    DELETE(m_pFxDescriptor);
}

void CMcpxDspImage::Initialize(void)
{
    m_pLoader = DefaultExec;
    m_uLoaderSize = sizeof(DefaultExec);
}

// Both objects are used before the scratch DMA's allocation is checked.
// Address: 0x001A16D2
// Status: matching
void CMcpxGPDspManager::Initialize(void)
{
    m_pDspImage = NEW(CMcpxDspImage());
    m_pDspImage->Initialize();

    m_pScratchDma = NEW(CMcpxDspScratchDma(TRUE));
    m_pScratchDma->Initialize(MCPX_HW_AC3_NUM_INPUT_PAGES + MCPX_HW_MULTIPASS_NUM_PAGES + MCPX_HW_MAX_FX_SCRATCH_PAGES);

    if(!m_pScratchDma)
    {
        return;
    }

    ULONG uOffset = 0;

    // Until an effects image comes, the default program gets the mix to system memory.
    m_pScratchDma->Copy(uOffset, m_pDspImage->GetLoader(), m_pDspImage->GetLoaderSize());
}

// Address: 0x001A19D6
// Status: matching
HRESULT CMcpxGPDspManager::DownloadEffectsImage(LPCVOID pvImageBuffer, DWORD dwImageSize, LPDSEFFECTIMAGEDESC *ppImageDesc)
{
    HRESULT hr = DS_OK;
    PHOST_TO_DSP_COMMANDBLOCK pCmdBlock;
    PHOST_TO_DSP_COMMANDBLOCK pPrivateCmdBlock;

    pCmdBlock = (PHOST_TO_DSP_COMMANDBLOCK)((LPBYTE)pvImageBuffer + DSP_COMMANDBLOCK_SCRATCHOFFSET);
    pPrivateCmdBlock = (PHOST_TO_DSP_COMMANDBLOCK)((LPBYTE)m_pScratchDma->GetScratchSpaceLinAddr() + DSP_COMMANDBLOCK_SCRATCHOFFSET);

    // The DSP polls the flags: they stay clear until the rest is in place.
    ZeroMemory(pPrivateCmdBlock, sizeof(*pPrivateCmdBlock));

    pPrivateCmdBlock->dwOffset = pCmdBlock->dwOffset;
    pPrivateCmdBlock->dwCodeLength = pCmdBlock->dwCodeLength;
    pPrivateCmdBlock->dwStateOffset = pCmdBlock->dwStateOffset;
    pPrivateCmdBlock->dwStateLength = pCmdBlock->dwStateLength;
    pPrivateCmdBlock->dwDspStatus = pCmdBlock->dwDspStatus;

    m_pScratchDma->Copy(DSP_COMMANDBLOCK_SCRATCHOFFSET + sizeof(*pCmdBlock), pCmdBlock + 1, dwImageSize - DSP_COMMANDBLOCK_SCRATCHOFFSET - sizeof(*pCmdBlock));

    hr = ParseEffectImageInfo(pvImageBuffer);

    if(FAILED(hr))
    {
        return hr;
    }

    if(ppImageDesc)
    {
        *ppImageDesc = m_pFxDescriptor;
    }

    // CommitChanges writes over the block. RestoreCommandBlock needs it as it came.
    CopyMemory(&m_InitialCmdBlock, pPrivateCmdBlock, sizeof(m_InitialCmdBlock));

    return hr;
}

// Address: 0x001A1747
// Status: matching
void CMcpxGPDspManager::RestoreCommandBlock(void)
{
    PHOST_TO_DSP_COMMANDBLOCK pCmdBlock = (PHOST_TO_DSP_COMMANDBLOCK)((LPBYTE)m_pScratchDma->GetScratchSpaceLinAddr() + DSP_COMMANDBLOCK_SCRATCHOFFSET);

    pCmdBlock->dwCommandFlags = 0;
    CopyMemory(pCmdBlock, &m_InitialCmdBlock, sizeof(m_InitialCmdBlock));
}

// Decrypts the image in scratch memory, makes the offsets of its effect maps addresses, keeps a copy of the maps
// and starts the download.
// Address: 0x001A1769
// Status: matching
HRESULT CMcpxGPDspManager::ParseEffectImageInfo(LPCVOID pvImageBuffer)
{
    DWORD dwValue;
    HRESULT hr = S_OK;
    LPDSEFFECTIMAGEDESC pDescriptor;
    UCHAR szKey[KEY_SIZE];
    int nError;
    PUCHAR pCodeBlock;
    PUCHAR pKeyBlock;
    PHOST_TO_DSP_COMMANDBLOCK pCmdBlock = (PHOST_TO_DSP_COMMANDBLOCK)((LPBYTE)m_pScratchDma->GetScratchSpaceLinAddr() + DSP_COMMANDBLOCK_SCRATCHOFFSET);

    // The description lies behind the code and the state, and the effects' keys behind the description.
    pDescriptor = (LPDSEFFECTIMAGEDESC)((LPBYTE)m_pScratchDma->GetScratchSpaceLinAddr() + DSP_COMMANDBLOCK_SCRATCHOFFSET + sizeof(*pCmdBlock) + (pCmdBlock->dwCodeLength * sizeof(DWORD)) + (pCmdBlock->dwStateLength * sizeof(DWORD)));

    DWORD dwDescriptorSize = sizeof(DSEFFECTIMAGEDESC) + sizeof(DSEFFECTMAP) * (pDescriptor->dwEffectCount - 1);

    if(m_pFxDescriptor)
    {
        DELETE(m_pFxDescriptor);
    }

    m_pFxDescriptor = (LPDSEFFECTIMAGEDESC)NEW(BYTE[dwDescriptorSize]);

    if(!m_pFxDescriptor)
    {
        return E_OUTOFMEMORY;
    }

    if(FAILED(hr = m_pScratchDma->AdjustFxScratch(pDescriptor->dwTotalScratchSize)))
    {
        return hr;
    }

    pCodeBlock = (PUCHAR)(pCmdBlock + 1);
    pKeyBlock = (PUCHAR)pDescriptor + dwDescriptorSize;

    // The keys of the effects are encrypted with the console's.
    XAudiopUtility_GenerateKey(szKey);

    nError = XAudiopUtility_Decode(szKey, pKeyBlock, KEY_SIZE * pDescriptor->dwEffectCount, pKeyBlock, FALSE);
    hr = HRESULT_FROM_WIN32(nError);

    if(FAILED(hr))
    {
        return hr;
    }

    for(ULONG i = 0; i < pDescriptor->dwEffectCount; i++)
    {
        nError = XAudiopUtility_Decode(pKeyBlock + i * KEY_SIZE, pCodeBlock, pDescriptor->aEffectMaps[i].dwCodeSize, pCodeBlock, FALSE);
        hr = HRESULT_FROM_WIN32(nError);

        if(FAILED(hr))
        {
            return hr;
        }

        pCodeBlock += pDescriptor->aEffectMaps[i].dwCodeSize;

        // The code goes to P memory behind the default program,
        dwValue = (DWORD)pDescriptor->aEffectMaps[i].lpvCodeSegment;
        dwValue -= DSP_COMMANDBLOCK_SCRATCHOFFSET + sizeof(HOST_TO_DSP_COMMANDBLOCK);
        dwValue += m_pDspImage->GetLoaderSize();
        dwValue += MCPX_REGISTER_ADDRESS(NV_PAPU_GPPMEM);
        pDescriptor->aEffectMaps[i].lpvCodeSegment = (LPVOID)dwValue;

        // Y memory is given as the DSP has it,
        dwValue = (DWORD)pDescriptor->aEffectMaps[i].lpvYMemorySegment;
        dwValue += MCPX_REGISTER_ADDRESS(NV_PAPU_GPYMEM);
        pDescriptor->aEffectMaps[i].lpvYMemorySegment = (LPVOID)dwValue;

        // the state follows the code in the image and has its own place in X memory,
        dwValue = (DWORD)pDescriptor->aEffectMaps[i].lpvStateSegment;
        dwValue -= DSP_COMMANDBLOCK_SCRATCHOFFSET + sizeof(HOST_TO_DSP_COMMANDBLOCK);
        dwValue -= pCmdBlock->dwCodeLength * sizeof(DWORD);
        dwValue += DSP_FX_STATE_XMEMORY_BASE_OFFSET;
        dwValue += MCPX_REGISTER_ADDRESS(NV_PAPU_GPXMEM);
        pDescriptor->aEffectMaps[i].lpvStateSegment = (LPVOID)dwValue;

        // and the delay lines are in memory of their own.
        dwValue = (DWORD)pDescriptor->aEffectMaps[i].lpvScratchSegment;
        dwValue += (DWORD)m_pScratchDma->GetFxScratchSpaceLinAddr();
        dwValue -= DSP_FX_DELAY_DATA_SCRATCHOFFSET;
        pDescriptor->aEffectMaps[i].lpvScratchSegment = (LPVOID)dwValue;
    }

    CopyMemory(m_pFxDescriptor, pDescriptor, dwDescriptorSize);

    pCmdBlock->dwCommandFlags = BIT_H2DCB_COMMAND_LOAD_CODE | BIT_H2DCB_COMMAND_LOAD_XRAM_STATE;

    volatile DWORD *pdwFlags = &pCmdBlock->dwCommandFlags;

    while(*pdwFlags)
    {
    }

    return S_OK;
}

// Address: 0x001A1A6F
// Status: matching
HRESULT CMcpxGPDspManager::SetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPCVOID pvData, DWORD dwDataSize, DWORD dwFlags)
{
    LPCDSEFFECTMAP pEffectMap;
    PHOST_TO_DSP_COMMANDBLOCK pCmdBlock;
    DWORD dwScratchOffset;
    LPVOID pvXramBuffer;
    HRESULT hr;

    hr = GetEffectMap(dwEffectIndex, &pEffectMap);

    if(FAILED(hr))
    {
        return hr;
    }

    pCmdBlock = (PHOST_TO_DSP_COMMANDBLOCK)((LPBYTE)m_pScratchDma->GetScratchSpaceLinAddr() + DSP_COMMANDBLOCK_SCRATCHOFFSET);

    // Back from the address in X memory that ParseEffectImageInfo made to the state's place in the image.
    dwScratchOffset = (DWORD)pEffectMap->lpvStateSegment;
    dwScratchOffset -= MCPX_REGISTER_ADDRESS(NV_PAPU_GPXMEM);
    dwScratchOffset -= DSP_FX_STATE_XMEMORY_BASE_OFFSET;
    dwScratchOffset += DSP_COMMANDBLOCK_SCRATCHOFFSET + sizeof(*pCmdBlock);
    dwScratchOffset += pCmdBlock->dwCodeLength * sizeof(DWORD);
    dwScratchOffset += dwOffset;

    m_pScratchDma->Copy(dwScratchOffset, (LPVOID)pvData, dwDataSize);

    if(dwFlags & DSFX_DEFERRED)
    {
        // CommitChanges sends one block, so a gap between two changes is part of it.
        if(m_dwCurrentLowestScratchOffset != MCPX_GLOBAL_PROC_SCRATCH_SIZE)
        {
            if((m_dwCurrentLowestScratchOffset + m_dwStateSizeToCommit) < dwScratchOffset)
            {
                dwDataSize += dwScratchOffset - (m_dwCurrentLowestScratchOffset + m_dwStateSizeToCommit);
            }
            else if(m_dwCurrentLowestScratchOffset > (dwScratchOffset + dwDataSize))
            {
                dwDataSize += m_dwCurrentLowestScratchOffset - (dwScratchOffset + dwDataSize);
            }
        }

        m_dwCurrentLowestScratchOffset = min(m_dwCurrentLowestScratchOffset, dwScratchOffset);
        m_dwStateSizeToCommit += dwDataSize;
    }
    else
    {
        pvXramBuffer = (LPBYTE)pEffectMap->lpvStateSegment + dwOffset;
        CopyMemory(pvXramBuffer, pvData, dwDataSize);
    }

    return DS_OK;
}

// Address: 0x001A1B18
// Status: matching
HRESULT CMcpxGPDspManager::GetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPVOID pvData, DWORD dwDataSize)
{
    LPCDSEFFECTMAP pEffectMap;
    LPVOID pvXramBuffer;
    HRESULT hr;

    hr = GetEffectMap(dwEffectIndex, &pEffectMap);

    if(FAILED(hr))
    {
        return hr;
    }

    pvXramBuffer = (LPBYTE)pEffectMap->lpvStateSegment + dwOffset;
    CopyMemory(pvData, pvXramBuffer, dwDataSize);

    return DS_OK;
}

// Address: 0x001A18DE
// Status: matching
HRESULT CMcpxGPDspManager::GetEffectMap(DWORD dwEffectIndex, LPCDSEFFECTMAP *ppEffectMap)
{
    LPDSEFFECTIMAGEDESC pDescriptor = m_pFxDescriptor;

    if(dwEffectIndex > pDescriptor->dwEffectCount - 1)
    {
        return DSERR_INVALIDCALL;
    }

    *ppEffectMap = &pDescriptor->aEffectMaps[dwEffectIndex];

    return DS_OK;
}

// Has the DSP load a block of changed state: the deferred one when no size is given.
// Address: 0x001A1905
// Status: matching
void CMcpxGPDspManager::CommitChanges(DWORD dwScratchOffset, DWORD dwDataSize)
{
    PHOST_TO_DSP_COMMANDBLOCK pCmdBlock;

    if(dwDataSize == 0)
    {
        dwDataSize = m_dwStateSizeToCommit;
        dwScratchOffset = m_dwCurrentLowestScratchOffset;

        if((dwScratchOffset == MCPX_GLOBAL_PROC_SCRATCH_SIZE) || (dwDataSize == 0))
        {
            return;
        }
    }

    pCmdBlock = (PHOST_TO_DSP_COMMANDBLOCK)((LPBYTE)m_pScratchDma->GetScratchSpaceLinAddr() + DSP_COMMANDBLOCK_SCRATCHOFFSET);

    // The DSP clears the flags when it has taken the last command.
    volatile DWORD *pdwFlags = &pCmdBlock->dwCommandFlags;

    while(*pdwFlags)
    {
    }

    // Words from the start of the state.
    pCmdBlock->dwOffset = dwScratchOffset / sizeof(DWORD) - (pCmdBlock->dwCodeLength + sizeof(*pCmdBlock) / sizeof(DWORD)) - (DSP_COMMANDBLOCK_SCRATCHOFFSET / sizeof(DWORD));
    pCmdBlock->dwStateOffset = dwScratchOffset;
    pCmdBlock->dwStateLength = dwDataSize / sizeof(DWORD);
    pCmdBlock->dwCommandFlags = BIT_H2DCB_COMMAND_LOAD_XRAM_STATE;

    m_dwCurrentLowestScratchOffset = MCPX_GLOBAL_PROC_SCRATCH_SIZE;
    m_dwStateSizeToCommit = 0;
}

// Address: 0x001A196A
// Status: matching
void CMcpxGPDspManager::AC3SetOutputBuffer(PMCPX_ALLOC_CONTEXT pMem, ULONG uNumOfPages)
{
    m_pScratchDma->AddPages(pMem, uNumOfPages, &m_uAC3BufferOffset);
}

// Address: 0x001A197E
// Status: matching
void CMcpxGPDspManager::SetMultipassBuffer(PMCPX_ALLOC_CONTEXT pMem, ULONG uNumOfPages)
{
    m_pScratchDma->AddPages(pMem, uNumOfPages, &m_uMultipassBufferOffset);
}
