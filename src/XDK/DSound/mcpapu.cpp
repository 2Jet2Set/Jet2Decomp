// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound MCPX APU object with its
   header helpers (CIrql and the list macros), checked against
   the 4134 XBE. Only the small functions recovered so far are defined; the
   rest of CMcpxAPU is declared where these need it. */
#include "fold_mcpapu.h"
#include "dsoundi.h"

using namespace DirectSound;

// Address: 0x001A1B52
// Status: matching
// MoveEntryTailList, inline in ntlist.h: the copy this object keeps.

// Address: 0x001A1B7C
// Status: matching
// DirectSound::CIrql::Raise, inline in drvhlp.h: the copy this object keeps.

// Address: 0x001A1BAF
// Status: matching
// DirectSound::CIrql::Lower, inline in drvhlp.h: the copy this object keeps.

// Address: 0x001A1BC6
// Status: matching
// DirectSound::CMcpxCore::SetupDSPs, inline in mcpxcore.h: the copy this object keeps.

// Address: 0x001A1BE2
// Status: matching
CMcpxAPU::CMcpxAPU(CDirectSoundSettings *pSettings)
    : CMcpxCore(pSettings),
      CHrtfListener(pSettings->m_3dParams.HrtfParams),
      CI3dl2Listener(pSettings->m_3dParams.I3dl2Params)
{
    DWORD i;

    for(i = 0; i < NUMELMS(m_alstActiveVoices); i++)
    {
        InitializeListHead(&m_alstActiveVoices[i]);
    }

    InitializeListHead(&m_lstPendingInactiveVoices);
    InitializeListHead(&m_lstDeferredCommandsHigh);
    InitializeListHead(&m_lstDeferredCommandsLow);

    m_wFree2dVoices = MCPX_HW_MAX_2D_VOICES;
    m_wFree3dVoices = MCPX_HW_MAX_3D_VOICES;
}

// Address: 0x001A2329
// Status: matching
CMcpxAPU::~CMcpxAPU(void)
{
    Terminate();

    if(m_Interrupt.ServiceRoutine)
    {
        KeDisconnectInterrupt(&m_Interrupt);
        m_Interrupt.ServiceRoutine = NULL;
    }

    KeCancelTimer(&m_tmrDeferredCommandsHigh);

    if(DpcObject == m_dpcInterrupt.Type)
    {
        KeRemoveQueueDpc(&m_dpcInterrupt);
        m_dpcInterrupt.Type = ~m_dpcInterrupt.Type;
    }

    if(DpcObject == m_dpcDeferredCommandsHigh.Type)
    {
        KeRemoveQueueDpc(&m_dpcDeferredCommandsHigh);
        m_dpcDeferredCommandsHigh.Type = ~m_dpcInterrupt.Type;
    }

    if(m_HalShutdownData.NotificationRoutine)
    {
        HalRegisterShutdownNotification(&m_HalShutdownData, FALSE);
        m_HalShutdownData.NotificationRoutine = NULL;
    }
}

// Initializes the core, the buffer heap, the DPCs, the interrupt, the shutdown
// notification and the headroom settings.
// Address: 0x001A268D
// Status: matching
HRESULT CMcpxAPU::Initialize(void)
{
    ULONG ulInterruptVector;
    KIRQL irql;
    HRESULT hr;
    DWORD i;

    hr = CMcpxCore::Initialize();

    if(SUCCEEDED(hr))
    {
        hr = m_SgeHeap.Initialize(MCPX_HW_MAX_BUFFER_PRDS - 1);
    }

    if(SUCCEEDED(hr))
    {
        KeInitializeDpc(&m_dpcInterrupt, ApuInterruptDpcRoutine, this);
        KeInitializeTimerEx(&m_tmrDeferredCommandsHigh, NotificationTimer);
        KeInitializeDpc(&m_dpcDeferredCommandsHigh, DeferredCommandDpcRoutine, this);
    }

    if(SUCCEEDED(hr))
    {
        ulInterruptVector = HalGetInterruptVector(XPCICFG_APU_IRQ, &irql);

        KeInitializeInterrupt(&m_Interrupt, ApuInterruptServiceRoutine, this, ulInterruptVector, irql, LevelSensitive, TRUE);

        if(!KeConnectInterrupt(&m_Interrupt))
        {
            hr = DSERR_GENERIC;
        }
    }

    if(SUCCEEDED(hr))
    {
        MCPX_REG_WRITE(NV_PAPU_ISTS, ~0UL);
    }

    if(SUCCEEDED(hr))
    {
        SetInterruptState(TRUE);
    }

    if(SUCCEEDED(hr))
    {
        m_HalShutdownData.NotificationRoutine = ApuShutdownNotifier;
        HalRegisterShutdownNotification(&m_HalShutdownData, TRUE);
    }

    if(SUCCEEDED(hr))
    {
        hr = SetHrtfHeadroom(0);
    }

    for(i = 0; (i < DSMIXBIN_COUNT) && SUCCEEDED(hr); i++)
    {
        hr = SetMixBinHeadroom(i);
    }

    if(SUCCEEDED(hr))
    {
        // Whether the output is surround (or Dolby Digital) encoded.
        m_fSurround = DSSPEAKER_IS_SURROUND(m_pSettings->m_dwSpeakerConfig);
    }

    return hr;
}

// Voices were deactivated and the processor is idle: shuts the APU down.
// Address: 0x001A1C8A
// Status: matching
void CMcpxAPU::Terminate(void)
{
    PLIST_ENTRY pleEntry;
    DWORD i;
    AutoIrql();

    BlockIdleHandler();

    for(i = 0; i < MCPX_VOICELIST_COUNT; i++)
    {
        for(pleEntry = m_alstActiveVoices[i].Flink; pleEntry != &m_alstActiveVoices[i]; pleEntry = pleEntry->Flink)
        {
            CONTAINING_RECORD(pleEntry, CMcpxVoiceClient, m_leActiveVoice)->DeactivateVoice(FALSE);
        }
    }

    UnblockIdleHandler();

    CMcpxCore::Reset();
}

// Takes the hardware voices of a voice client from the 2D and 3D pools.
// The free counts are WORDs and a 2D buffer takes as many
// voices as the 2D pool has left before the remainder comes from the 3D pool.
// Address: 0x001A1CED
// Status: matching
HRESULT CMcpxAPU::AllocateVoices(CMcpxVoiceClient *pVoice)
{
    WORD nVoice;
    BYTE bVoiceIndex = 0;
    BYTE bVoiceCount;
    BYTE b2dCount;
    BYTE b3dCount;
    HRESULT hr;
    AutoIrql();

    // Block the idle handler in order to lock the voice map.
    BlockIdleHandler();

    bVoiceCount = pVoice->m_bVoiceCount;

    if(pVoice->m_pSettings->m_dwFlags & DSBCAPS_CTRL3D)
    {
        b2dCount = 0;
    }
    else if(m_wFree2dVoices >= (WORD)bVoiceCount)
    {
        b2dCount = bVoiceCount;
    }
    else
    {
        b2dCount = (BYTE)m_wFree2dVoices;
    }

    b3dCount = bVoiceCount - b2dCount;

    if(m_wFree3dVoices >= (WORD)b3dCount)
    {
        m_wFree2dVoices -= (WORD)b2dCount;
        m_wFree3dVoices -= (WORD)b3dCount;

        while(b2dCount)
        {
            for(nVoice = MCPX_HW_MAX_3D_VOICES; nVoice < MCPX_HW_MAX_VOICES; nVoice++)
            {
                if(!m_apVoiceMap[nVoice])
                {
                    pVoice->m_ahVoices[bVoiceIndex++] = nVoice;
                    m_apVoiceMap[nVoice] = pVoice;
                    break;
                }
            }

            b2dCount--;
        }

        while(b3dCount)
        {
            for(nVoice = 0; nVoice < MCPX_HW_MAX_3D_VOICES; nVoice++)
            {
                if(!m_apVoiceMap[nVoice])
                {
                    pVoice->m_ahVoices[bVoiceIndex++] = nVoice;
                    m_apVoiceMap[nVoice] = pVoice;
                    break;
                }
            }

            b3dCount--;
        }

        hr = DS_OK;
    }
    else
    {
        hr = DSERR_INVALIDCALL;
    }

    // Unlock the voice map.
    UnblockIdleHandler();

    return hr;
}

// Returns the hardware voices of a voice client to their pools.
// Address: 0x001A1E01
// Status: matching
void CMcpxAPU::FreeVoices(CMcpxVoiceClient *pVoice)
{
    DWORD dwVoiceIndex;
    WORD i;
    AutoIrql();

    BlockIdleHandler();

    for(i = 0; i < pVoice->m_bVoiceCount; i++)
    {
        dwVoiceIndex = (DWORD)pVoice->m_ahVoices[i];
        pVoice->m_ahVoices[i] = MCPX_VOICE_HANDLE_INVALID;

        m_apVoiceMap[dwVoiceIndex] = NULL;

        if(dwVoiceIndex < MCPX_HW_MAX_3D_VOICES)
        {
            m_wFree3dVoices++;
        }
        else
        {
            m_wFree2dVoices++;
        }
    }

    UnblockIdleHandler();
}

DWORD CMcpxAPU::m_dwDeltaPanicCount = 0;
KINTERRUPT CMcpxAPU::m_Interrupt;

// Address: 0x001A2638
// Status: matching
BOOL CMcpxAPU::ServiceApuInterrupt(void)
{
    R_INTR rInterruptStatus;
    BOOL fServiced;

    MCPX_REG_READ(NV_PAPU_ISTS, &rInterruptStatus.uValue);

    if(fServiced = rInterruptStatus.General)
    {
        MCPX_REG_WRITE(NV_PAPU_ISTS, rInterruptStatus.uValue);

        m_arInterruptStatus[0].uValue |= rInterruptStatus.uValue;

        if(rInterruptStatus.FETrap)
        {
            HandleFETrap();
        }

        if(rInterruptStatus.DeltaPanic || rInterruptStatus.FEVoice)
        {
            KeInsertQueueDpc(&m_dpcInterrupt, NULL, NULL);
        }

        MCPX_REG_READ(NV_PAPU_ISTS, &rInterruptStatus.uValue);
    }

    return fServiced;
}

// Address: 0x001A2681
// Status: matching
BOOLEAN CMcpxAPU::ApuInterruptServiceRoutine(PKINTERRUPT pInterrupt, LPVOID pvContext)
{
    return (BOOLEAN)((CMcpxAPU *)pvContext)->ServiceApuInterrupt();
}

// Writes a changing value through the front end and waits for it to arrive in
// memory, which proves that the voice processor has caught up.
// Address: 0x001A1E74
// Status: matching
void CMcpxAPU::WaitForMagicWrite(void)
{
    static DWORD dwMagicWriteValue = 0;
    DWORD dwTimeout = 100;
    volatile DWORD *pdwMagicWrite;

    dwMagicWriteValue++;

    pdwMagicWrite = (volatile DWORD *)m_ctxMemory[MCPX_MEM_MAGICWRITE].VirtualAddress;
    *pdwMagicWrite = ~dwMagicWriteValue;

    SetPrivLockState(TRUE);

    MCPX_REG_WRITE(NV_PAPU_FEMEMADDR, m_ctxMemory[MCPX_MEM_MAGICWRITE].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_FEMEMDATA, dwMagicWriteValue);

    SetPrivLockState(FALSE);

    while(*pdwMagicWrite != dwMagicWriteValue)
    {
        if(!dwTimeout--)
        {
            break;
        }

        KeStallExecutionProcessor(1);
    }
}

// Address: 0x001A23CD
// Status: matching
void CMcpxAPU::ServiceApuInterruptDpc(void)
{
    while(TRUE)
    {
        KeSynchronizeExecution(&m_Interrupt, GetInterruptStatusCallback, this);

        if(!m_arInterruptStatus[1].General)
        {
            break;
        }

        if(m_arInterruptStatus[1].DeltaPanic)
        {
            HandleDeltaPanic();
        }

        if(m_arInterruptStatus[1].FEVoice)
        {
            ServiceVoiceInterrupt();
        }

        m_arInterruptStatus[1].uValue = 0;
    }
}

// Services every active voice, then the voices that went idle. 4134 takes the
// idle handler lock once for the whole pass.
// Address: 0x001A1ED7
// Status: matching
void CMcpxAPU::ServiceVoiceInterrupt(void)
{
    PLIST_ENTRY pleEntry;
    CMcpxVoiceClient *pClient;
    DWORD dwVoiceList;

    WaitForMagicWrite();

    BlockIdleHandler();

    for(dwVoiceList = 0; dwVoiceList < MCPX_VOICELIST_COUNT; dwVoiceList++)
    {
        for(pleEntry = m_alstActiveVoices[dwVoiceList].Flink; pleEntry != &m_alstActiveVoices[dwVoiceList]; pleEntry = pleEntry->Flink)
        {
            pClient = CONTAINING_RECORD(pleEntry, CMcpxVoiceClient, m_leActiveVoice);
            pClient->ServiceVoiceInterrupt();
        }
    }

    while((pleEntry = RemoveEntryList(m_lstPendingInactiveVoices.Flink)) != &m_lstPendingInactiveVoices)
    {
        pClient = CONTAINING_RECORD(pleEntry, CMcpxVoiceClient, m_lePendingInactiveVoice);
        pClient->ServiceVoiceInterrupt();
    }

    UnblockIdleHandler();
}

// Moves the interrupt status accumulated by the ISR into the second status word;
// runs synchronized with the interrupt.
// Address: 0x001A1F31
// Status: matching
BOOLEAN CMcpxAPU::GetInterruptStatusCallback(LPVOID pvContext)
{
    CMcpxAPU *pThis = (CMcpxAPU *)pvContext;

    pThis->m_arInterruptStatus[1].uValue |= InterlockedExchange((PLONG)&pThis->m_arInterruptStatus[0].uValue, 0);

    return TRUE;
}

// Address: 0x001A25AA
// Status: matching
void CMcpxAPU::HandleFETrap(void)
{
    R_FE_CONTROL rFeControl;
    DWORD dwParam;
    DWORD dwMethod;

    MCPX_REG_READ(NV_PAPU_FECTL, &rFeControl.uValue);
    MCPX_REG_READ(NV_PAPU_FEDECMETH, &dwMethod);
    MCPX_REG_READ(NV_PAPU_FEDECPARAM, &dwParam);

    if(NV_PAPU_FECTL_TRAPREASON_REQUESTED == rFeControl.TrapReason)
    {
        HandleSoftwareMethod(dwMethod & 0xFFFF, dwParam);
    }

    SetFrontEndState(MCPX_FE_STATE_HALTED);
    SetFrontEndState(MCPX_FE_STATE_FREE_RUNNING);
}

// Restarts the DSPs after a delta panic: takes the pending command from the global processor, resets both and has
// the effects' code and state loaded again.
// Address: 0x001A1F5D
// Status: matching
void CMcpxAPU::HandleDeltaPanic(void)
{
    BOOL fIdle;
    PHOST_TO_DSP_COMMANDBLOCK pCmdBlock;

    m_dwDeltaPanicCount++;

    fIdle = IdleVoiceProcessor(TRUE);

    SetInterruptState(FALSE);

    m_Ac97.m_apChannels[AC97_CHANNELTYPE_ANALOG]->Reset();
    m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->Reset();

    ResetGlobalCounters();

    pCmdBlock = (PHOST_TO_DSP_COMMANDBLOCK)((LPBYTE)m_ctxMemory[MCPX_MEM_GPSCRATCH].VirtualAddress + DSP_COMMANDBLOCK_SCRATCHOFFSET);
    pCmdBlock->dwCommandFlags = 0;
    pCmdBlock->dwOffset = 0;
    MCPX_REG_WRITE(NV_PAPU_GPRST, 0);
    MCPX_REG_WRITE(NV_PAPU_EPRST, 0);

    SetupDSPs();

    m_pGpDspManager->RestoreCommandBlock();

    pCmdBlock->dwCommandFlags = BIT_H2DCB_COMMAND_LOAD_CODE | BIT_H2DCB_COMMAND_LOAD_XRAM_STATE;

    m_arInterruptStatus[0].DeltaPanic = FALSE;
    m_arInterruptStatus[1].DeltaPanic = FALSE;

    SetInterruptState(TRUE);

    m_Ac97.m_apChannels[AC97_CHANNELTYPE_ANALOG]->Run();
    m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->Run();

    if(fIdle)
    {
        IdleVoiceProcessor(FALSE);
    }
}

// Address: 0x001A24BE
// Status: matching
void CMcpxAPU::HandleSoftwareMethod(DWORD dwMethod, DWORD dwParam)
{
    switch(dwMethod)
    {
        case MCPX_SOFTWAREMETHOD_IDLEVOICE:
            HandleIdleVoice(dwParam);
            break;

        default:
            break;
    }
}

// Address: 0x001A241F
// Status: matching
void CMcpxAPU::HandleIdleVoice(DWORD dwIdleVoice)
{
    DWORD dwVoiceFormat;

    if(dwIdleVoice < MCPX_HW_MAX_VOICES)
    {
        if(!m_dwVoiceMapLock)
        {
            dwVoiceFormat = MCPX_VOICE_STRUCT(dwIdleVoice, NV_PAVS_VOICE_CFG_FMT);

            if(!MCPX_GET_REG_VALUE(dwVoiceFormat, NV1BA0_PIO_SET_VOICE_CFG_FMT_PERSIST))
            {
                RemoveIdleVoice(dwIdleVoice);
            }
        }
    }
}

// Removes the voice a software method reported as idle from its voice list.
// Address: 0x001A200D
// Status: matching
void CMcpxAPU::RemoveIdleVoice(DWORD dwIdleVoice)
{
    CMcpxVoiceClient *pClient = m_apVoiceMap[dwIdleVoice];

    if(dwIdleVoice == (DWORD)pClient->m_ahVoices[pClient->m_bVoiceCount - 1])
    {
        if(!IsListEmpty(&pClient->m_leActiveVoice))
        {
            pClient->RemoveIdleVoice();
        }
    }
}

// Pushes the 3D listener's changes into the listener state and the I3DL2 reverb.
// Address: 0x001A2034
// Status: matching
DWORD CMcpxAPU::Commit3dSettings(void)
{
    static const DWORD dwStateOffset = FIELD_OFFSET(DSFX_I3DL2REVERB_PARAMS, State.dwFlags);
    static const DWORD dwParamOffset = FIELD_OFFSET(DSFX_I3DL2REVERB_PARAMS, dwReflectionsInputDelay);
    DWORD dwParameterMask;

    dwParameterMask = m_pSettings->m_3dParams.dwParameterMask;

    CHrtfListener::Calculate3d(dwParameterMask);

    if((dwParameterMask & MCPX_3DCALC_I3DL2LISTENER) && (DSFX_IMAGELOC_UNUSED != m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex))
    {
        if(SUCCEEDED(m_pGpDspManager->GetEffectData(m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex, 0, &m_I3dl2Data, dwParamOffset)))
        {
            CI3dl2Listener::Initialize();
            CI3dl2Listener::CalculateI3dl2();

            m_I3dl2Data.State.dwFlags |= 4;

            m_pGpDspManager->SetEffectData(m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex, dwStateOffset, &m_I3dl2Data.State.dwFlags, sizeof(m_I3dl2Data.State.dwFlags), DSFX_DEFERRED);
            m_pGpDspManager->SetEffectData(m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex, dwParamOffset, (LPBYTE)&m_I3dl2Data + dwParamOffset, sizeof(m_I3dl2Data) - dwParamOffset, DSFX_DEFERRED);
            m_pGpDspManager->CommitChanges(0, 0);
        }
    }

    return dwParameterMask;
}

// Address: 0x001A25F1
// Status: matching
BOOL CMcpxAPU::ScheduleDeferredCommand(LPMCPX_DEFERRED_COMMAND pCmd)
{
    BOOL fScheduled;
    AutoIrql();

    if(pCmd->dwFlags & MCPX_DEFERREDCMDF_LOWPRIORITY)
    {
        fScheduled = ScheduleDeferredCommandLow(pCmd);
    }
    else
    {
        fScheduled = ScheduleDeferredCommandHigh(pCmd);
    }

    if(fScheduled)
    {
        pCmd->dwFlags |= MCPX_DEFERREDCMDF_SCHEDULED;
    }

    return fScheduled;
}

// Address: 0x001A24D4
// Status: matching
BOOL CMcpxAPU::ScheduleDeferredCommandHigh(LPMCPX_DEFERRED_COMMAND pCmd)
{
    REFERENCE_TIME rtCurrentTime;
    PLIST_ENTRY pleNextEntry;
    BOOL fScheduled;

    if(pCmd->rtTimestamp)
    {
        KeQuerySystemTime((PLARGE_INTEGER)&rtCurrentTime);

        if(pCmd->rtTimestamp <= 0)
        {
            pCmd->rtTimestamp = rtCurrentTime - pCmd->rtTimestamp;
        }

        if(fScheduled = (pCmd->rtTimestamp > rtCurrentTime))
        {
            if(pCmd->dwFlags & MCPX_DEFERREDCMDF_SCHEDULED)
            {
                RemoveDeferredCommand(pCmd);
            }

            for(pleNextEntry = m_lstDeferredCommandsHigh.Flink; pleNextEntry != &m_lstDeferredCommandsHigh; pleNextEntry = pleNextEntry->Flink)
            {
                if(CONTAINING_RECORD(pleNextEntry, MCPX_DEFERRED_COMMAND, leListEntry)->rtTimestamp > pCmd->rtTimestamp)
                {
                    break;
                }
            }

            InsertTailList(pleNextEntry, &pCmd->leListEntry);

            if(&pCmd->leListEntry == m_lstDeferredCommandsHigh.Flink)
            {
                KeSetTimer(&m_tmrDeferredCommandsHigh, *(PLARGE_INTEGER)&pCmd->rtTimestamp, &m_dpcDeferredCommandsHigh);
            }
        }
    }
    else
    {
        fScheduled = FALSE;
    }

    return fScheduled;
}

// Address: 0x001A20E4
// Status: matching
BOOL CMcpxAPU::ScheduleDeferredCommandLow(LPMCPX_DEFERRED_COMMAND pCmd)
{
    if(!(pCmd->dwFlags & MCPX_DEFERREDCMDF_SCHEDULED))
    {
        InsertTailList(&m_lstDeferredCommandsLow, &pCmd->leListEntry);
    }

    return TRUE;
}

// Address: 0x001A2453
// Status: matching
void CMcpxAPU::RemoveDeferredCommand(LPMCPX_DEFERRED_COMMAND pCmd)
{
    AutoIrql();

    if(pCmd->dwFlags & MCPX_DEFERREDCMDF_SCHEDULED)
    {
        if(pCmd->dwFlags & MCPX_DEFERREDCMDF_LOWPRIORITY)
        {
            RemoveEntryList(&pCmd->leListEntry);
        }
        else
        {
            RemoveDeferredCommandHigh(pCmd);
        }
    }

    pCmd->dwFlags &= ~MCPX_DEFERREDCMDF_SCHEDULED;
}


// Address: 0x001A24A3
// Status: matching
// CMcpxAPU's scalar deleting destructor, generated with the vtable from the virtual
// destructor below.

// Address: 0x0014B774
// Symbol: ??_ECMcpxAPU@DirectSound@@W7AEPAXI@Z
// Status: matching
// Deleting-destructor adjustor thunk of the secondary vtable at 0x001E0E18 (this - 8),
// generated with the vtable; the linker places thunks apart from the object's code.

// Address: 0x001A2497
// Status: matching
void CMcpxAPU::ApuInterruptDpcRoutine(PKDPC pDpc, LPVOID pvDeferredContext, LPVOID pvSystemContext1, LPVOID pvSystemContext2)
{
    ((CMcpxAPU *)pvDeferredContext)->ServiceApuInterruptDpc();
}

// Address: 0x001A2109
// Status: matching
void CMcpxAPU::RemoveDeferredCommandHigh(LPMCPX_DEFERRED_COMMAND pCmd)
{
    BOOL fListHead;

    fListHead = (&pCmd->leListEntry == m_lstDeferredCommandsHigh.Flink);

    RemoveEntryList(&pCmd->leListEntry);

    if(IsListEmpty(&m_lstDeferredCommandsHigh))
    {
        KeCancelTimer(&m_tmrDeferredCommandsHigh);
        KeRemoveQueueDpc(&m_dpcDeferredCommandsHigh);
    }
    else if(fListHead)
    {
        KeSetTimer(&m_tmrDeferredCommandsHigh, *(PLARGE_INTEGER)&CONTAINING_RECORD(m_lstDeferredCommandsHigh.Flink, MCPX_DEFERRED_COMMAND, leListEntry)->rtTimestamp, &m_dpcDeferredCommandsHigh);
    }
}

// Runs the timed commands that have come due and rearms the timer for the next.
// Address: 0x001A216B
// Status: matching
void CMcpxAPU::ServiceDeferredCommandsHigh(void)
{
    LPMCPX_DEFERRED_COMMAND pCmd;
    REFERENCE_TIME rtCurrentTime;
    AutoIrql();

    while(!IsListEmpty(&m_lstDeferredCommandsHigh))
    {
        pCmd = CONTAINING_RECORD(m_lstDeferredCommandsHigh.Flink, MCPX_DEFERRED_COMMAND, leListEntry);

        KeQuerySystemTime((PLARGE_INTEGER)&rtCurrentTime);

        if(pCmd->rtTimestamp <= rtCurrentTime)
        {
            pCmd->dwFlags &= ~MCPX_DEFERREDCMDF_SCHEDULED;
            RemoveEntryList(&pCmd->leListEntry);
            pCmd->pVoice->ServiceDeferredCommand(pCmd->dwCommand, pCmd->dwContext);
        }
        else
        {
            KeSetTimer(&m_tmrDeferredCommandsHigh, *(PLARGE_INTEGER)&pCmd->rtTimestamp, &m_dpcDeferredCommandsHigh);
            break;
        }
    }
}

// Address: 0x001A21ED
// Status: matching
void CMcpxAPU::ServiceDeferredCommandsLow(void)
{
    LIST_ENTRY lstCommands;
    PLIST_ENTRY pleEntry;
    LPMCPX_DEFERRED_COMMAND pCmd;
    CIrql irql;

    InitializeListHead(&lstCommands);

    irql.Raise();

    while(!IsListEmpty(&m_lstDeferredCommandsLow))
    {
        MoveEntryTailList(&lstCommands, m_lstDeferredCommandsLow.Flink);
    }

    while((pleEntry = RemoveEntryList(lstCommands.Flink)) != &lstCommands)
    {
        pCmd = CONTAINING_RECORD(pleEntry, MCPX_DEFERRED_COMMAND, leListEntry);

        // 4134 runs the command before it looks at the persist flag.
        irql.Lower();
        pCmd->pVoice->ServiceDeferredCommand(pCmd->dwCommand, pCmd->dwContext);
        irql.Raise();

        if((pCmd->dwFlags & (MCPX_DEFERREDCMDF_SCHEDULED | MCPX_DEFERREDCMDF_PERSIST)) == (MCPX_DEFERREDCMDF_SCHEDULED | MCPX_DEFERREDCMDF_PERSIST))
        {
            InsertTailList(&m_lstDeferredCommandsLow, pleEntry);
        }
        else
        {
            pCmd->dwFlags &= ~MCPX_DEFERREDCMDF_SCHEDULED;
        }
    }

    irql.Lower();
}

// Waits for room in the voice FIFO, then programs the HRTF headroom.
// Address: 0x001A2285
// Status: matching
HRESULT CMcpxAPU::SetHrtfHeadroom(DWORD dwHeadroom)
{
    AutoIrql();

    MCPX_CHECK_VOICE_FIFO(1);

    MCPX_VOICE_WRITE(SetHRTFHeadroom, dwHeadroom & 7);

    return DS_OK;
}

// Address: 0x001A22BC
// Status: matching
HRESULT CMcpxAPU::SetMixBinHeadroom(DWORD dwMixBin)
{
    AutoIrql();

    MCPX_CHECK_VOICE_FIFO(1);

    MCPX_VOICE_WRITE(SetSubMixHeadroom[dwMixBin], m_pSettings->m_abMixBinHeadroom[dwMixBin] & 7);

    return DS_OK;
}

// Address: 0x001A2301
// Status: matching
void CMcpxAPU::DeferredCommandDpcRoutine(PKDPC pDpc, LPVOID pvDeferredContext, LPVOID pvSystemContext1, LPVOID pvSystemContext2)
{
    ((CMcpxAPU *)pvDeferredContext)->ServiceDeferredCommandsHigh();
}

// Address: 0x001A230D
// Status: matching
void CMcpxAPU::ApuShutdownNotifier(PHAL_SHUTDOWN_REGISTRATION pHalShutdownData)
{
    CMcpxAPU *pThis = CONTAINING_RECORD(pHalShutdownData, CMcpxAPU, m_HalShutdownData);

    g_fDirectSoundInFinalRelease = TRUE;

    pThis->Terminate();
}
