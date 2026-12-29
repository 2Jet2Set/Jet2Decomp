// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound MCPX buffer object, checked
   against the 4134 XBE. */
#include "dsoundi.h"

using namespace DirectSound;

// Address: 0x001A4003
// Status: matching
// DirectSound::CMcpxNotifier::GetStatus, inline in mcpxcore.h: the copy this object keeps.

// Address: 0x001A4021
// Status: matching
// DirectSound::CMcpxVoiceClient::BytesToSamples, inline in mcpvoice.h: the copy this object keeps.

// Address: 0x001A403A
// Status: matching
BOOL CMcpxBuffer::ScheduleDeferredCommand(DWORD dwCommand, REFERENCE_TIME rtTimeStamp, DWORD dwContext)
{
    LPMCPX_DEFERRED_COMMAND pCmd = &m_aDeferredCommands[dwCommand];

    pCmd->rtTimestamp = rtTimeStamp;
    pCmd->dwContext = dwContext;

    return m_pMcpxApu->ScheduleDeferredCommand(pCmd);
}

// Address: 0x001A4069
// Status: matching
void CMcpxBuffer::RemoveDeferredCommand(DWORD dwCommand)
{
    m_pMcpxApu->RemoveDeferredCommand(&m_aDeferredCommands[dwCommand]);
}

// Address: 0x001A4989
// Status: matching
HRESULT CMcpxBuffer::SetLoopRegion(void)
{
    HRESULT hr = DS_OK;

    if((m_dwStatus & MCPX_VOICESTATUS_ACTIVEMASK) == MCPX_VOICESTATUS_ACTIVEMASK)
    {
        hr = Play((m_dwStatus & MCPX_VOICESTATUS_LOOPING) ? DSBPLAY_LOOPING : 0);
    }

    return hr;
}

// Address: 0x001A49A7
// Status: matching
HRESULT CMcpxBuffer::SetCurrentPosition(DWORD dwPlayCursor)
{
    HRESULT hr = S_OK;
    DWORD dwState;
    CIrql irql;
    DWORD i;

    if((m_dwStatus & MCPX_VOICESTATUS_ACTIVEMASK) == MCPX_VOICESTATUS_ACTIVEMASK)
    {
        do
        {
            MCPX_VOICE_STRUCT_READ(m_ahVoices[m_bVoiceCount - 1], NV_PAVS_VOICE_PAR_STATE, &dwState);
        }
        while(MCPX_GET_REG_VALUE(dwState, NV_PAVS_VOICE_PAR_STATE_NEW_VOICE));

        if((m_dwStatus & MCPX_VOICESTATUS_LOOPINGMASK) == MCPX_VOICESTATUS_LOOPINGMASK)
        {
            if(dwPlayCursor >= m_pSettings->m_dwLoopStart + m_pSettings->m_dwLoopLength)
            {
                hr = Play(0);
            }
        }

        if(SUCCEEDED(hr))
        {
            dwPlayCursor = BytesToSamples(dwPlayCursor);

            irql.Raise();

            MCPX_CHECK_VOICE_FIFO(2 * m_bVoiceCount);

            for(i = 0; i < m_bVoiceCount; i++)
            {
                MCPX_VOICE_WRITE(SetCurrentVoice, m_ahVoices[i]);
                MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_ON);
                MCPX_VOICE_WRITE(SetVoiceBufCBO, dwPlayCursor);
                MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_OFF);
            }

            irql.Lower();
        }
    }
    else
    {
        m_dwCachedPlayCursor = dwPlayCursor;
    }

    OnPositionDelta();

    return hr;
}

// Address: 0x001A4A9B
// Status: matching
void CMcpxBuffer::ServiceDeferredCommand(DWORD dwCommand, DWORD dwContext)
{
    switch(dwCommand)
    {
        case MCPX_DEFERREDCMD_BUFFER_RELEASERESOURCES:
            ReleaseBufferResources();
            break;

        case MCPX_DEFERREDCMD_BUFFER_POSITIONDELTA:
            OnPositionDelta();
            break;

        case MCPX_DEFERREDCMD_BUFFER_PLAY:
            Play(dwContext);
            break;

        case MCPX_DEFERREDCMD_BUFFER_STOP:
            Stop(dwContext);
            break;
    }
}

// Address: 0x001A4594
// Status: matching
CMcpxBuffer::CMcpxBuffer(CMcpxAPU *pMcpxApu, CDirectSoundBufferSettings *pSettings)
    : CMcpxVoiceClient(pMcpxApu, pSettings)
{
    DWORD i;

    m_pSettings = ADDREF(pSettings);

    for(i = 0; i < NUMELMS(m_aDeferredCommands); i++)
    {
        InitializeListHead(&m_aDeferredCommands[i].leListEntry);
        m_aDeferredCommands[i].pVoice = this;
        m_aDeferredCommands[i].dwCommand = i;
    }

    for(i = 0; i < MCPX_DEFERREDCMD_BUFFER_PLAY; i++)
    {
        m_aDeferredCommands[i].dwFlags |= MCPX_DEFERREDCMDF_LOWPRIORITY;
    }

    m_aDeferredCommands[MCPX_DEFERREDCMD_BUFFER_POSITIONDELTA].dwFlags |= MCPX_DEFERREDCMDF_PERSIST;
}

// Points an effects-input buffer at its slice of the multipass buffer.
// Address: 0x001A45F4
// Status: matching
void CMcpxBuffer::MapEffectsBuffer(void)
{
    LPVOID pvBufferData;
    DWORD dwBufferSize;

    if(!(m_dwStatus & MCPX_VOICESTATUS_BUFFERMAPPED))
    {
        m_dwStatus |= MCPX_VOICESTATUS_BUFFERMAPPED;

        dwBufferSize = SamplesToBytes(MCPX_HW_FRAME_SIZE_SAMPLES);
        pvBufferData = (LPBYTE)m_pMcpxApu->m_ctxMemory[MCPX_MEM_GPMULTIPASS].VirtualAddress + ((m_pSettings->m_dwInputMixBin - DSMIXBIN_FXSEND_0) * dwBufferSize);

        m_pSettings->SetBufferData(pvBufferData, dwBufferSize);

        MapBuffer(m_pSettings->m_dwPlayStart);
    }
}

// Computes the buffer base address register from the SGE heap entry and a byte
// offset into the buffer.
// Address: 0x001A4083
// Status: matching
void CMcpxBuffer::MapBuffer(DWORD dwOffset)
{
    DWORD dwSgeIndex;
    AutoIrql();

    if(m_pSettings->m_dwFlags & DSBCAPS_FXIN)
    {
        dwOffset = (DWORD)m_pSettings->m_pvBufferData & (PAGE_SIZE - 1);
        dwSgeIndex = MCPX_HW_MAX_BUFFER_PRDS - 1;
    }
    else
    {
        dwSgeIndex = m_pSgeHeapEntry->nElement;
        dwOffset += (DWORD)m_pSettings->m_pvBufferData & (PAGE_SIZE - 1);
        dwSgeIndex += dwOffset >> PAGE_SHIFT;
        dwOffset &= (PAGE_SIZE - 1);
    }

    m_dwBufferBase = (dwSgeIndex << PAGE_SHIFT) | dwOffset;
}

// Address: 0x001A476C
// Status: matching
void CMcpxBuffer::UnmapBuffer(void)
{
    Stop(0);
    WaitForVoiceOff();

    if(m_dwStatus & MCPX_VOICESTATUS_BUFFERMAPPED)
    {
        m_dwStatus &= ~MCPX_VOICESTATUS_BUFFERMAPPED;

        if(m_pSgeHeapEntry)
        {
            m_pMcpxApu->m_SgeHeap.Free(m_pSgeHeapEntry);
            m_pSgeHeapEntry = NULL;
        }
    }
}

// Address: 0x001A47AD
// Status: matching
void CMcpxBuffer::ReleaseBufferResources(void)
{
    DWORD i;

    Stop(0);
    WaitForVoiceOff();

    for(i = 0; i < MCPX_DEFERREDCMD_BUFFER_PLAY; i++)
    {
        RemoveDeferredCommand(i);
    }

    UnmapBuffer();

    m_dwStatus &= MCPX_VOICESTATUS_DEACTIVATEMASK;

    ReleaseVoiceResources();
}

// Address: 0x001A47E4
// Status: matching
HRESULT CMcpxBuffer::MapInputBuffer(void)
{
    HRESULT hr = DS_OK;

    if(!(m_dwStatus & MCPX_VOICESTATUS_BUFFERMAPPED))
    {
        m_dwStatus |= MCPX_VOICESTATUS_BUFFERMAPPED;

        if(!(m_pSgeHeapEntry = m_pMcpxApu->m_SgeHeap.Alloc(m_pSettings->m_pvBufferData, m_pSettings->m_dwBufferSize)))
        {
            hr = E_OUTOFMEMORY;
        }

        if(SUCCEEDED(hr))
        {
            MapBuffer(m_pSettings->m_dwPlayStart);
        }

        if(FAILED(hr))
        {
            UnmapBuffer();
        }
    }

    return hr;
}

// Address: 0x001A464B
// Status: matching
void CMcpxBuffer::OnPositionDelta(void)
{
    DWORD dwStartPosition;
    DWORD dwPlayCursor;
    DWORD dwEndPosition;
    HRESULT hr;

    if(m_pSettings->m_dwNotifyCount)
    {
        if(MCPX_GET_REG_VALUE(m_RegCache.CfgFMT, NV1BA0_PIO_SET_VOICE_CFG_FMT_LOOP))
        {
            dwStartPosition = m_pSettings->m_dwLoopStart;
            dwEndPosition = m_pSettings->m_dwLoopStart + m_pSettings->m_dwLoopLength;
        }
        else
        {
            dwStartPosition = 0;
            dwEndPosition = m_pSettings->m_dwPlayLength;
        }

        hr = GetCurrentPosition(&dwPlayCursor, NULL);

        if((dwPlayCursor > m_dwLastNotifyPosition) || (m_dwLastNotifyPosition > dwEndPosition))
        {
            NotifyToPosition(dwPlayCursor, TRUE);
        }
        else if(dwPlayCursor < m_dwLastNotifyPosition)
        {
            NotifyToPosition(dwEndPosition, TRUE);

            m_dwNextNotifyIndex = 0;

            NotifyToPosition(dwStartPosition, FALSE);
            NotifyToPosition(dwPlayCursor, TRUE);
        }

        if(!(m_dwStatus & (MCPX_VOICESTATUS_ACTIVE | MCPX_VOICESTATUS_VOICEOFF)))
        {
            RemoveDeferredCommand(MCPX_DEFERREDCMD_BUFFER_POSITIONDELTA);
            NotifyStop();
        }
    }
}

// Address: 0x001A4851
// Status: matching
CMcpxBuffer::~CMcpxBuffer(void)
{
    DWORD i;

    ReleaseBufferResources();

    for(i = 0; i < NUMELMS(m_aDeferredCommands); i++)
    {
        RemoveDeferredCommand(i);
    }

    RELEASE(m_pSettings);
}

// Address: 0x001A488E
// Status: matching
HRESULT CMcpxBuffer::ReleaseBufferData(BOOL fChanging)
{
    if(!fChanging && (m_pSettings->m_dwFlags & DSBCAPS_LOCDEFER))
    {
        ReleaseBufferResources();
    }
    else
    {
        UnmapBuffer();
    }

    m_dwCachedPlayCursor = 0;

    return DS_OK;
}

// Address: 0x001A4AD2
// Status: matching
// DirectSound::CMcpxBuffer::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x001A40F5
// Status: matching
void CMcpxBuffer::PlayFromCurrent(DWORD dwFlags)
{
    DWORD dwLoopBackOffset;
    DWORD dwEndBufferOffset;
    DWORD dwIncrement;
    CIrql irql;
    HRESULT hr;
    DWORD i;
    CDirectSoundBufferSettings *pSettings;
    DWORD dwLoopStart;

    irql.Raise();

    pSettings = m_pSettings;

    if(dwFlags & DSBPLAY_LOOPING)
    {
        m_RegCache.CfgFMT = MCPX_SET_REG_VALUE(m_RegCache.CfgFMT, NV1BA0_PIO_SET_VOICE_CFG_FMT_LOOP_ON, NV1BA0_PIO_SET_VOICE_CFG_FMT_LOOP);
        dwLoopStart = pSettings->m_dwLoopStart;
        dwLoopBackOffset = BytesToSamples(dwLoopStart);
        dwEndBufferOffset = BytesToSamples(dwLoopStart + pSettings->m_dwLoopLength);
        m_dwStatus |= MCPX_VOICESTATUS_LOOPING;
    }
    else
    {
        m_RegCache.CfgFMT = MCPX_SET_REG_VALUE(m_RegCache.CfgFMT, NV1BA0_PIO_SET_VOICE_CFG_FMT_LOOP_OFF, NV1BA0_PIO_SET_VOICE_CFG_FMT_LOOP);
        dwLoopBackOffset = 0;
        dwEndBufferOffset = BytesToSamples(pSettings->m_dwPlayLength);
        m_dwStatus &= ~MCPX_VOICESTATUS_LOOPING;
    }

    dwEndBufferOffset--;

    dwIncrement = pSettings->m_fmt.wBitsPerSample * 2 / 8;

    MCPX_CHECK_VOICE_FIFO(7 * m_bVoiceCount);

    for(i = 0; i < m_bVoiceCount; i++)
    {
        MCPX_VOICE_WRITE(SetCurrentVoice, m_ahVoices[i]);
        MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_ON);
        MCPX_VOICE_WRITE(SetVoiceCfgFMT, GetVoiceCfgFMT(i));
        MCPX_VOICE_WRITE(SetVoiceCfgBufBase, m_dwBufferBase + (dwIncrement * i));
        MCPX_VOICE_WRITE(SetVoiceCfgBufEBO, dwEndBufferOffset);
        MCPX_VOICE_WRITE(SetVoiceCfgBufLBO, dwLoopBackOffset);
        MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_OFF);
    }

    irql.Lower();

    ActivateVoice();

    RemoveDeferredCommand(MCPX_DEFERREDCMD_BUFFER_RELEASERESOURCES);
}

// Address: 0x001A4212
// Status: matching
void CMcpxBuffer::PlayFromPosition(DWORD dwPosition, DWORD dwFlags)
{
    MCPX_VOICE_VOLUME Volume;
    DWORD dwState;
    CIrql irql;
    DWORD i;

    memset(&Volume, 0xFF, sizeof(Volume));

    irql.Raise();

    m_RegCache.CfgFMT = MCPX_SET_REG_VALUE(m_RegCache.CfgFMT, NV1BA0_PIO_SET_VOICE_CFG_FMT_LOOP_ON, NV1BA0_PIO_SET_VOICE_CFG_FMT_LOOP);

    MCPX_CHECK_VOICE_FIFO(10 * m_bVoiceCount);

    for(i = 0; i < m_bVoiceCount; i++)
    {
        MCPX_VOICE_WRITE(SetCurrentVoice, m_ahVoices[i]);
        MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_ON);
        MCPX_VOICE_WRITE(SetVoiceCfgFMT, GetVoiceCfgFMT(i));
        MCPX_VOICE_WRITE(SetVoiceTarVOLA, Volume.TarVOLA[i]);
        MCPX_VOICE_WRITE(SetVoiceTarVOLB, Volume.TarVOLB[i]);
        MCPX_VOICE_WRITE(SetVoiceTarVOLC, Volume.TarVOLC[i]);
        MCPX_VOICE_WRITE(SetVoiceCfgBufBase, m_dwBufferBase);
        MCPX_VOICE_WRITE(SetVoiceCfgBufEBO, MCPX_HW_FRAME_SIZE_SAMPLES);
        MCPX_VOICE_WRITE(SetVoiceCfgBufLBO, 0);
        MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_OFF);
    }

    irql.Lower();

    ActivateVoice();

    do
    {
        MCPX_VOICE_STRUCT_READ(m_ahVoices[m_bVoiceCount - 1], NV_PAVS_VOICE_PAR_STATE, &dwState);
    }
    while(MCPX_GET_REG_VALUE(dwState, NV_PAVS_VOICE_PAR_STATE_NEW_VOICE));

    PlayFromCurrent(dwFlags);

    irql.Raise();

    ConvertVolumeValues(&Volume);

    dwPosition = BytesToSamples(dwPosition);

    MCPX_CHECK_VOICE_FIFO(7 * m_bVoiceCount);

    for(i = 0; i < m_bVoiceCount; i++)
    {
        MCPX_VOICE_WRITE(SetCurrentVoice, m_ahVoices[i]);
        MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_ON);
        MCPX_VOICE_WRITE(SetVoiceTarVOLA, Volume.TarVOLA[i]);
        MCPX_VOICE_WRITE(SetVoiceTarVOLB, Volume.TarVOLB[i]);
        MCPX_VOICE_WRITE(SetVoiceTarVOLC, Volume.TarVOLC[i]);
        MCPX_VOICE_WRITE(SetVoiceBufCBO, dwPosition);
        MCPX_VOICE_WRITE(VoiceLock, NV1BA0_PIO_VOICE_LOCK_PARAMETER_OFF);
    }

    irql.Lower();
}

// Address: 0x001A4391
// Status: matching
HRESULT CMcpxBuffer::GetStatus(LPDWORD pdwStatus)
{
    AutoIrql();

    *pdwStatus = 0;

    if(m_dwStatus & MCPX_VOICESTATUS_ALLOCATED)
    {
        if(m_dwStatus & (MCPX_VOICESTATUS_ACTIVE | MCPX_VOICESTATUS_VOICEOFF))
        {
            *pdwStatus |= DSBSTATUS_PLAYING;

            if(m_dwStatus & MCPX_VOICESTATUS_LOOPING)
            {
                *pdwStatus |= DSBSTATUS_LOOPING;
            }
        }
    }

    return DS_OK;
}

// Address: 0x001A43DA
// Status: matching
HRESULT CMcpxBuffer::GetCurrentPosition(LPDWORD pdwPlayCursor, LPDWORD pdwWriteCursor)
{
    DWORD dwPlayCursor;
    DWORD dwFrameSize;
    AutoIrql();

    if((m_dwStatus & MCPX_VOICESTATUS_ACTIVEMASK) == MCPX_VOICESTATUS_ACTIVEMASK)
    {
        dwPlayCursor = GetSslPosition();

        if(pdwPlayCursor)
        {
            *pdwPlayCursor = dwPlayCursor;
        }

        if(pdwWriteCursor)
        {
            dwFrameSize = SamplesToBytes(MCPX_HW_FRAME_SIZE_SAMPLES);

            if(dwFrameSize < m_pSettings->m_fmt.nBlockAlign)
            {
                dwFrameSize = m_pSettings->m_fmt.nBlockAlign;
            }

            *pdwWriteCursor = dwPlayCursor + dwFrameSize;

            if((m_dwStatus & MCPX_VOICESTATUS_LOOPING) && (dwPlayCursor >= m_pSettings->m_dwLoopStart) && (dwPlayCursor < m_pSettings->m_dwLoopStart + m_pSettings->m_dwLoopLength))
            {
                *pdwWriteCursor %= m_pSettings->m_dwLoopLength;
                *pdwWriteCursor += m_pSettings->m_dwLoopStart;
            }
            else
            {
                *pdwWriteCursor %= m_pSettings->m_dwBufferSize;
            }
        }
    }
    else
    {
        if(pdwPlayCursor)
        {
            *pdwPlayCursor = m_dwCachedPlayCursor;
        }

        if(pdwWriteCursor)
        {
            *pdwWriteCursor = m_dwCachedPlayCursor;
        }
    }

    return S_OK;
}

// Address: 0x001A44B3
// Status: matching
BOOL CMcpxBuffer::ServiceVoiceInterrupt(void)
{
    BOOL fHandled;

    if(fHandled = m_Notifier.GetStatus(MCPX_NOTIFIER_VOICE_OFF))
    {
        m_Notifier.SetStatus(MCPX_NOTIFIER_VOICE_OFF, FALSE);

        DeactivateVoice(FALSE);

        if(m_pSettings->m_dwFlags & DSBCAPS_LOCDEFER)
        {
            ScheduleDeferredCommand(MCPX_DEFERREDCMD_BUFFER_RELEASERESOURCES, 0, 0);
        }
    }

    return fHandled;
}

// Signals the notification events that lie before the given position.
// Address: 0x001A44F9
// Status: matching
void CMcpxBuffer::NotifyToPosition(DWORD dwPlayCursor, BOOL fSignal)
{
    while(m_dwNextNotifyIndex < m_pSettings->m_dwNotifyCount)
    {
        if(DSBPN_OFFSETSTOP == m_pSettings->m_paNotifies[m_dwNextNotifyIndex].dwOffset)
        {
            break;
        }
        else if(m_pSettings->m_paNotifies[m_dwNextNotifyIndex].dwOffset >= dwPlayCursor)
        {
            break;
        }

        if(fSignal)
        {
            NtSetEvent(m_pSettings->m_paNotifies[m_dwNextNotifyIndex].hEventNotify, NULL);
        }

        m_dwNextNotifyIndex++;
    }

    m_dwLastNotifyPosition = dwPlayCursor;
}

// Signals the notifications set at the end of the buffer.
// Address: 0x001A455A
// Status: matching
void CMcpxBuffer::NotifyStop(void)
{
    DWORD i;

    for(i = m_pSettings->m_dwNotifyCount; i > 0; i--)
    {
        if(DSBPN_OFFSETSTOP != m_pSettings->m_paNotifies[i - 1].dwOffset)
        {
            break;
        }

        NtSetEvent(m_pSettings->m_paNotifies[i - 1].hEventNotify, NULL);
    }
}

// Address: 0x001A46F0
// Status: matching
HRESULT CMcpxBuffer::Stop(DWORD dwFlags)
{
    HRESULT hr = S_OK;

    if((m_dwStatus & MCPX_VOICESTATUS_ACTIVEMASK) == MCPX_VOICESTATUS_ACTIVEMASK)
    {
        if(dwFlags & DSBSTOPEX_ENVELOPE)
        {
            if(!(m_dwStatus & MCPX_VOICESTATUS_NOTEOFF))
            {
                if(dwFlags & DSBSTOPEX_RELEASEWAVEFORM)
                {
                    if((m_dwStatus & MCPX_VOICESTATUS_LOOPINGMASK) == MCPX_VOICESTATUS_LOOPINGMASK)
                    {
                        hr = Play(0);
                    }
                }

                if(SUCCEEDED(hr))
                {
                    ReleaseVoice();
                }
            }
        }
        else
        {
            if(!(m_pSettings->m_dwFlags & DSBCAPS_SUBMIXMASK))
            {
                GetCurrentPosition(&m_dwCachedPlayCursor, NULL);
            }

            DeactivateVoice(FALSE);
            OnPositionDelta();
        }
    }

    return hr;
}

// Address: 0x001A4AED
// Status: matching
HRESULT CMcpxBuffer::Initialize(void)
{
    HRESULT hr;

    hr = CMcpxVoiceClient::Initialize(FALSE);

    if(SUCCEEDED(hr) && !(m_pSettings->m_dwFlags & DSBCAPS_LOCDEFER))
    {
        hr = AllocateBufferResources();
    }

    return hr;
}

// Address: 0x001A4B11
// Status: matching
HRESULT CMcpxBuffer::SetBufferData(void)
{
    HRESULT hr = DS_OK;

    m_dwCachedPlayCursor = 0;

    if(!(m_pSettings->m_dwFlags & DSBCAPS_LOCDEFER))
    {
        hr = AllocateBufferResources();
    }

    return hr;
}

// Address: 0x001A48BF
// Status: matching
HRESULT CMcpxBuffer::AllocateBufferResources(void)
{
    HRESULT hr;

    hr = AllocateVoiceResources();

    if(SUCCEEDED(hr) && !(m_pSettings->m_dwFlags & DSBCAPS_MIXIN))
    {
        if(m_pSettings->m_dwFlags & DSBCAPS_FXIN)
        {
            MapEffectsBuffer();
        }
        else if(m_pSettings->m_pvBufferData && m_pSettings->m_dwBufferSize)
        {
            hr = MapInputBuffer();
        }
    }

    return hr;
}

// Address: 0x001A490D
// Status: matching
HRESULT CMcpxBuffer::Play(DWORD dwFlags)
{
    DWORD dwCurrentBufferOffset;
    HRESULT hr;

    hr = AllocateBufferResources();

    if(SUCCEEDED(hr))
    {
        if(m_pSettings->m_dwFlags & DSBCAPS_MIXIN)
        {
            ActivateVoice();
        }
        else
        {
            if(!(dwFlags & DSBPLAY_FROMSTART) && !(m_dwStatus & MCPX_VOICESTATUS_ACTIVE))
            {
                dwCurrentBufferOffset = m_dwCachedPlayCursor;
            }
            else
            {
                dwCurrentBufferOffset = 0;
            }

            m_dwCachedPlayCursor = 0;

            if(dwCurrentBufferOffset)
            {
                PlayFromPosition(dwCurrentBufferOffset, dwFlags);
            }
            else
            {
                PlayFromCurrent(dwFlags);
            }

            if(m_pSettings->m_dwNotifyCount)
            {
                ScheduleDeferredCommand(1, 0, 0);
            }
        }
    }

    return hr;
}
