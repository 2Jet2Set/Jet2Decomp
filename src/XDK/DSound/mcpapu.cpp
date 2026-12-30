// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* The audio processor as the API objects see it: it hands out the hardware voices, takes the interrupt and the
   front end's traps, restarts a processor that fell behind, commits the listener's 3D settings and keeps the
   commands that wait for a time or for DirectSoundDoWork. */
#include "fold_mcpapu.h"
#include "dsoundi.h"

// The processor's interrupt line
#define MCPX_APU_IRQ 5

// How long the processor is given to write the magic value back
#define MCPX_MAGICWRITE_TIMEOUT_US 100

// Fields of registers and methods
#define NV_PAPU_FEDECMETH_METH 15:0
#define NV1BA0_PIO_SET_HRTF_HEADROOM_AMOUNT 2:0
#define NV1BA0_PIO_SET_SUBMIX_HEADROOM_AMOUNT 2:0

// Set in the reverb's state flags when new parameters are written to it
#define I3DL2REVERB_STATEF_UPDATE 0x00000004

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

    for(i = 0; i < MCPX_VOICELIST_COUNT; i++)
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

    // A DPC that was set up is taken off its queue and its type spoiled.
    if(DpcObject == m_dpcInterrupt.Type)
    {
        KeRemoveQueueDpc(&m_dpcInterrupt);
        m_dpcInterrupt.Type = ~m_dpcInterrupt.Type;
    }

    if(DpcObject == m_dpcDeferredCommandsHigh.Type)
    {
        KeRemoveQueueDpc(&m_dpcDeferredCommandsHigh);
        m_dpcDeferredCommandsHigh.Type = ~m_dpcInterrupt.Type;     // (original defect) the other DPC's type
    }

    if(m_HalShutdownData.NotificationRoutine)
    {
        HalRegisterShutdownNotification(&m_HalShutdownData, FALSE);
        m_HalShutdownData.NotificationRoutine = NULL;
    }
}

// Address: 0x001A268D
// Status: matching
HRESULT CMcpxAPU::Initialize(void)
{
    HRESULT hr;
    DWORD i;

    hr = CMcpxCore::Initialize();

    if(SUCCEEDED(hr))
    {
        hr = m_SgeHeap.Initialize(MCPX_HW_MAX_BUFFER_PRDS - 1);
    }

    if(SUCCEEDED(hr))
    {
        ULONG ulVector;
        KIRQL irql;

        KeInitializeDpc(&m_dpcInterrupt, ApuInterruptDpcRoutine, this);
        KeInitializeTimer(&m_tmrDeferredCommandsHigh);
        KeInitializeDpc(&m_dpcDeferredCommandsHigh, DeferredCommandDpcRoutine, this);

        ulVector = HalGetInterruptVector(MCPX_APU_IRQ, &irql);
        KeInitializeInterrupt(&m_Interrupt, ApuInterruptServiceRoutine, this, ulVector, irql, LevelSensitive, TRUE);

        if(!KeConnectInterrupt(&m_Interrupt))
        {
            hr = E_FAIL;
        }
    }

    if(SUCCEEDED(hr))
    {
        MCPX_REG_WRITE(NV_PAPU_ISTS, 0xFFFFFFFF);
        SetInterruptState(TRUE);

        m_HalShutdownData.NotificationRoutine = ApuShutdownNotifier;
        HalRegisterShutdownNotification(&m_HalShutdownData, TRUE);

        hr = SetHrtfHeadroom(0);
    }

    for(i = 0; i < DSMIXBIN_COUNT && SUCCEEDED(hr); i++)
    {
        hr = SetMixBinHeadroom(i);
    }

    if(SUCCEEDED(hr))
    {
        m_fSurround = DSSPEAKER_IS_SURROUND(m_pSettings->m_dwSpeakerConfig);
    }

    return hr;
}

// Address: 0x001A1C8A
// Status: matching
void CMcpxAPU::Terminate(void)
{
    CAutoIrql irql;
    PLIST_ENTRY pleEntry;
    DWORD i;

    BlockIdleHandler();

    for(i = 0; i < MCPX_VOICELIST_COUNT; i++)
    {
        for(pleEntry = m_alstActiveVoices[i].Flink; pleEntry != &m_alstActiveVoices[i]; pleEntry = pleEntry->Flink)
        {
            CONTAINING_RECORD(pleEntry, CMcpxVoiceClient, m_leActiveVoice)->DeactivateVoice(FALSE);
        }
    }

    UnblockIdleHandler();

    Reset();
}

// Address: 0x001A1CED
// Status: matching
HRESULT CMcpxAPU::AllocateVoices(CMcpxVoiceClient *pVoice)
{
    BYTE nVoice = 0;
    CAutoIrql irql;
    HRESULT hr;
    BYTE nVoiceCount;
    BYTE n2dVoices;
    BYTE n3dVoices;
    BYTE i;
    MCPX_VOICE_HANDLE hVoice;

    BlockIdleHandler();

    nVoiceCount = pVoice->m_bVoiceCount;

    // A 3D voice needs hardware voices of the 3D range; any other takes 2D voices first.
    if(pVoice->m_pSettings->m_dwFlags & DSBCAPS_CTRL3D)
    {
        n2dVoices = 0;
    }
    else if(m_wFree2dVoices >= nVoiceCount)
    {
        n2dVoices = nVoiceCount;
    }
    else
    {
        n2dVoices = (BYTE)m_wFree2dVoices;
    }

    n3dVoices = nVoiceCount - n2dVoices;

    if(m_wFree3dVoices >= n3dVoices)
    {
        m_wFree2dVoices -= n2dVoices;
        m_wFree3dVoices -= n3dVoices;

        for(i = n2dVoices; i; i--)
        {
            for(hVoice = MCPX_HW_MAX_3D_VOICES; hVoice < MCPX_HW_MAX_VOICES; hVoice++)
            {
                if(!m_apVoiceMap[hVoice])
                {
                    pVoice->m_ahVoices[nVoice++] = hVoice;
                    m_apVoiceMap[hVoice] = pVoice;
                    break;
                }
            }
        }

        for(i = n3dVoices; i; i--)
        {
            for(hVoice = 0; hVoice < MCPX_HW_MAX_3D_VOICES; hVoice++)
            {
                if(!m_apVoiceMap[hVoice])
                {
                    pVoice->m_ahVoices[nVoice++] = hVoice;
                    m_apVoiceMap[hVoice] = pVoice;
                    break;
                }
            }
        }

        hr = DS_OK;
    }
    else
    {
        hr = DSERR_INVALIDCALL;
    }

    UnblockIdleHandler();

    return hr;
}

// Address: 0x001A1E01
// Status: matching
void CMcpxAPU::FreeVoices(CMcpxVoiceClient *pVoice)
{
    CAutoIrql irql;
    DWORD dwVoice;
    WORD i;

    BlockIdleHandler();

    for(i = 0; i < pVoice->m_bVoiceCount; i++)
    {
        dwVoice = pVoice->m_ahVoices[i];
        pVoice->m_ahVoices[i] = MCPX_VOICE_HANDLE_INVALID;
        m_apVoiceMap[dwVoice] = NULL;

        if(dwVoice < MCPX_HW_MAX_3D_VOICES)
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
    R_INTR InterruptStatus;
    BOOL fOurs;

    MCPX_REG_READ(NV_PAPU_ISTS, &InterruptStatus.uValue);
    fOurs = InterruptStatus.General;

    if(fOurs)
    {
        MCPX_REG_WRITE(NV_PAPU_ISTS, InterruptStatus.uValue);
        m_arInterruptStatus[0].uValue |= InterruptStatus.uValue;

        // The trap is answered at once; the rest waits for the DPC.
        if(InterruptStatus.FETrap)
        {
            HandleFETrap();
        }

        if(InterruptStatus.DeltaPanic || InterruptStatus.FEVoice)
        {
            KeInsertQueueDpc(&m_dpcInterrupt, NULL, NULL);
        }

        MCPX_REG_READ(NV_PAPU_ISTS, &InterruptStatus.uValue);
    }

    return fOurs;
}

// Address: 0x001A2681
// Status: matching
BOOLEAN CMcpxAPU::ApuInterruptServiceRoutine(PKINTERRUPT pInterrupt, LPVOID pvContext)
{
    return ((CMcpxAPU *)pvContext)->ServiceApuInterrupt();
}

// Address: 0x001A1E74
// Status: matching
void CMcpxAPU::WaitForMagicWrite(void)
{
    static DWORD dwMagicValue = 0;
    volatile DWORD *pdwMagic = (volatile DWORD *)m_ctxMemory[MCPX_MEM_MAGICWRITE].VirtualAddress;
    DWORD dwTimeout = MCPX_MAGICWRITE_TIMEOUT_US;

    dwMagicValue++;
    *pdwMagic = ~dwMagicValue;

    // The front end writes the value back once it has worked through what was given to it before.
    SetPrivLockState(TRUE);
    MCPX_REG_WRITE(NV_PAPU_FEMEMADDR, m_ctxMemory[MCPX_MEM_MAGICWRITE].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_FEMEMDATA, dwMagicValue);
    SetPrivLockState(FALSE);

    while(*pdwMagic != dwMagicValue)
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
    for(;;)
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

// Address: 0x001A1ED7
// Status: matching
void CMcpxAPU::ServiceVoiceInterrupt(void)
{
    PLIST_ENTRY pleEntry;
    DWORD i;

    WaitForMagicWrite();

    BlockIdleHandler();

    for(i = 0; i < MCPX_VOICELIST_COUNT; i++)
    {
        for(pleEntry = m_alstActiveVoices[i].Flink; pleEntry != &m_alstActiveVoices[i]; pleEntry = pleEntry->Flink)
        {
            CONTAINING_RECORD(pleEntry, CMcpxVoiceClient, m_leActiveVoice)->ServiceVoiceInterrupt();
        }
    }

    while((pleEntry = RemoveEntryList(m_lstPendingInactiveVoices.Flink)) != &m_lstPendingInactiveVoices)
    {
        CONTAINING_RECORD(pleEntry, CMcpxVoiceClient, m_lePendingInactiveVoice)->ServiceVoiceInterrupt();
    }

    UnblockIdleHandler();
}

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
    R_FE_CONTROL Control;
    DWORD dwMethod;
    DWORD dwParam;

    MCPX_REG_READ(NV_PAPU_FECTL, &Control.uValue);
    MCPX_REG_READ(NV_PAPU_FEDECMETH, &dwMethod);
    MCPX_REG_READ(NV_PAPU_FEDECPARAM, &dwParam);

    if(NV_PAPU_FECTL_TRAPREASON_REQUESTED == Control.TrapReason)
    {
        HandleSoftwareMethod(MCPX_GET_REG_VALUE(dwMethod, NV_PAPU_FEDECMETH_METH), dwParam);
    }

    SetFrontEndState(MCPX_FE_STATE_HALTED);
    SetFrontEndState(MCPX_FE_STATE_FREE_RUNNING);
}

// Address: 0x001A1F5D
// Status: matching
void CMcpxAPU::HandleDeltaPanic(void)
{
    PHOST_TO_DSP_COMMANDBLOCK pCommandBlock;
    BOOL fIdled;

    m_dwDeltaPanicCount++;

    fIdled = IdleVoiceProcessor(TRUE);
    SetInterruptState(FALSE);

    m_Ac97.m_apChannels[AC97_CHANNELTYPE_ANALOG]->Reset();
    m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->Reset();
    ResetGlobalCounters();

    // Restarts the DSPs with the effects' code and state loaded anew.
    pCommandBlock = (PHOST_TO_DSP_COMMANDBLOCK)((BYTE *)m_ctxMemory[MCPX_MEM_GPSCRATCH].VirtualAddress +
        DSP_COMMANDBLOCK_SCRATCHOFFSET);
    pCommandBlock->dwCommandFlags = 0;
    pCommandBlock->dwOffset = 0;

    MCPX_REG_WRITE(NV_PAPU_GPRST, 0);
    MCPX_REG_WRITE(NV_PAPU_EPRST, 0);

    SetupDSPs();
    m_pGpDspManager->RestoreCommandBlock();

    pCommandBlock->dwCommandFlags = BIT_H2DCB_COMMAND_LOAD_CODE | BIT_H2DCB_COMMAND_LOAD_XRAM_STATE;

    m_arInterruptStatus[0].DeltaPanic = 0;
    m_arInterruptStatus[1].DeltaPanic = 0;

    SetInterruptState(TRUE);

    m_Ac97.m_apChannels[AC97_CHANNELTYPE_ANALOG]->Run();
    m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->Run();

    if(fIdled)
    {
        IdleVoiceProcessor(FALSE);
    }
}

// Address: 0x001A24BE
// Status: matching
void CMcpxAPU::HandleSoftwareMethod(DWORD dwMethod, DWORD dwParam)
{
    if(MCPX_SOFTWAREMETHOD_IDLEVOICE == dwMethod)
    {
        HandleIdleVoice(dwParam);
    }
}

// Address: 0x001A241F
// Status: matching
void CMcpxAPU::HandleIdleVoice(DWORD dwIdleVoice)
{
    DWORD dwFormat;

    if(dwIdleVoice < MCPX_HW_MAX_VOICES && !m_dwVoiceMapLock)
    {
        MCPX_VOICE_STRUCT_READ(dwIdleVoice, NV_PAVS_VOICE_CFG_FMT, &dwFormat);

        if(!MCPX_GET_REG_VALUE(dwFormat, NV1BA0_PIO_SET_VOICE_CFG_FMT_PERSIST))
        {
            RemoveIdleVoice(dwIdleVoice);
        }
    }
}

// Address: 0x001A200D
// Status: matching
void CMcpxAPU::RemoveIdleVoice(DWORD dwIdleVoice)
{
    CMcpxVoiceClient *pVoice = m_apVoiceMap[dwIdleVoice];

    // The last of a voice's hardware voices ends it.
    if(dwIdleVoice == pVoice->m_ahVoices[pVoice->m_bVoiceCount - 1])
    {
        if(!IsListEmpty(&pVoice->m_leActiveVoice))
        {
            pVoice->RemoveIdleVoice();
        }
    }
}

// Address: 0x001A2034
// Status: matching
DWORD CMcpxAPU::Commit3dSettings(void)
{
    DWORD dwParameterMask = m_pSettings->m_3dParams.dwParameterMask;
    DWORD dwEffectIndex;

    CHrtfListener::Calculate3d(dwParameterMask);

    if(dwParameterMask & MCPX_3DCALC_I3DL2LISTENER)
    {
        dwEffectIndex = m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex;

        if(dwEffectIndex != DSFX_IMAGELOC_UNUSED)
        {
            if(SUCCEEDED(m_pGpDspManager->GetEffectData(dwEffectIndex, 0, &m_I3dl2Data,
                FIELD_OFFSET(DSFX_I3DL2REVERB_PARAMS, dwReflectionsInputDelay))))
            {
                CI3dl2Listener::Initialize();
                CalculateI3dl2();

                m_I3dl2Data.State.dwFlags |= I3DL2REVERB_STATEF_UPDATE;

                m_pGpDspManager->SetEffectData(m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex,
                    FIELD_OFFSET(DSFX_I3DL2REVERB_PARAMS, State.dwFlags), &m_I3dl2Data.State.dwFlags,
                    sizeof(m_I3dl2Data.State.dwFlags), DSFX_DEFERRED);
                m_pGpDspManager->SetEffectData(m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex,
                    FIELD_OFFSET(DSFX_I3DL2REVERB_PARAMS, dwReflectionsInputDelay), m_I3dl2Data.dwReflectionsInputDelay,
                    sizeof(m_I3dl2Data) - FIELD_OFFSET(DSFX_I3DL2REVERB_PARAMS, dwReflectionsInputDelay), DSFX_DEFERRED);
                m_pGpDspManager->CommitChanges(0, 0);
            }
        }
    }

    return dwParameterMask;
}

// Address: 0x001A25F1
// Status: matching
BOOL CMcpxAPU::ScheduleDeferredCommand(LPMCPX_DEFERRED_COMMAND pCmd)
{
    CAutoIrql irql;
    BOOL fScheduled;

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
    REFERENCE_TIME rtNow;
    PLIST_ENTRY pleEntry;
    BOOL fScheduled;

    if(pCmd->rtTimestamp)
    {
        KeQuerySystemTime((PLARGE_INTEGER)&rtNow);

        // A negative time stamp counts from now.
        if(pCmd->rtTimestamp <= 0)
        {
            pCmd->rtTimestamp = rtNow - pCmd->rtTimestamp;
        }

        if(pCmd->rtTimestamp > rtNow)
        {
            fScheduled = TRUE;

            if(pCmd->dwFlags & MCPX_DEFERREDCMDF_SCHEDULED)
            {
                RemoveDeferredCommand(pCmd);
            }

            for(pleEntry = m_lstDeferredCommandsHigh.Flink; pleEntry != &m_lstDeferredCommandsHigh; pleEntry = pleEntry->Flink)
            {
                if(CONTAINING_RECORD(pleEntry, MCPX_DEFERRED_COMMAND, leListEntry)->rtTimestamp > pCmd->rtTimestamp)
                {
                    break;
                }
            }

            InsertTailList(pleEntry, &pCmd->leListEntry);

            if(&pCmd->leListEntry == m_lstDeferredCommandsHigh.Flink)
            {
                KeSetTimer(&m_tmrDeferredCommandsHigh, *(PLARGE_INTEGER)&pCmd->rtTimestamp, &m_dpcDeferredCommandsHigh);
            }
        }
        else
        {
            fScheduled = FALSE;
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
    CAutoIrql irql;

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
// The scalar deleting destructor, generated with the vtable.

// Address: 0x0014B774
// Symbol: ??_ECMcpxAPU@DirectSound@@W7AEPAXI@Z
// Status: matching
// The deleting destructor as the second base class calls it, generated with the vtable.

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
    BOOL fFirst = &pCmd->leListEntry == m_lstDeferredCommandsHigh.Flink;

    RemoveEntryList(&pCmd->leListEntry);

    // The timer runs for the first command of the list.
    if(IsListEmpty(&m_lstDeferredCommandsHigh))
    {
        KeCancelTimer(&m_tmrDeferredCommandsHigh);
        KeRemoveQueueDpc(&m_dpcDeferredCommandsHigh);
    }
    else if(fFirst)
    {
        pCmd = CONTAINING_RECORD(m_lstDeferredCommandsHigh.Flink, MCPX_DEFERRED_COMMAND, leListEntry);
        KeSetTimer(&m_tmrDeferredCommandsHigh, *(PLARGE_INTEGER)&pCmd->rtTimestamp, &m_dpcDeferredCommandsHigh);
    }
}

// Address: 0x001A216B
// Status: matching
void CMcpxAPU::ServiceDeferredCommandsHigh(void)
{
    CAutoIrql irql;
    LPMCPX_DEFERRED_COMMAND pCmd;
    REFERENCE_TIME rtNow;

    while(!IsListEmpty(&m_lstDeferredCommandsHigh))
    {
        pCmd = CONTAINING_RECORD(m_lstDeferredCommandsHigh.Flink, MCPX_DEFERRED_COMMAND, leListEntry);

        KeQuerySystemTime((PLARGE_INTEGER)&rtNow);

        if(pCmd->rtTimestamp > rtNow)
        {
            KeSetTimer(&m_tmrDeferredCommandsHigh, *(PLARGE_INTEGER)&pCmd->rtTimestamp, &m_dpcDeferredCommandsHigh);
            break;
        }

        pCmd->dwFlags &= ~MCPX_DEFERREDCMDF_SCHEDULED;
        RemoveEntryList(&pCmd->leListEntry);

        pCmd->pVoice->ServiceDeferredCommand(pCmd->dwCommand, pCmd->dwContext);
    }
}

// Address: 0x001A21ED
// Status: matching
void CMcpxAPU::ServiceDeferredCommandsLow(void)
{
    CIrql irql;
    LIST_ENTRY lstCommands;
    PLIST_ENTRY pleEntry;
    LPMCPX_DEFERRED_COMMAND pCmd;

    InitializeListHead(&lstCommands);

    irql.Raise();

    // The commands move to a list of their own, so that one scheduled again waits for the next call.
    while(!IsListEmpty(&m_lstDeferredCommandsLow))
    {
        MoveEntryTailList(&lstCommands, m_lstDeferredCommandsLow.Flink);
    }

    while((pleEntry = RemoveEntryList(lstCommands.Flink)) != &lstCommands)
    {
        pCmd = CONTAINING_RECORD(pleEntry, MCPX_DEFERRED_COMMAND, leListEntry);

        irql.Lower();
        pCmd->pVoice->ServiceDeferredCommand(pCmd->dwCommand, pCmd->dwContext);
        irql.Raise();

        if((MCPX_DEFERREDCMDF_SCHEDULED | MCPX_DEFERREDCMDF_PERSIST) ==
            (pCmd->dwFlags & (MCPX_DEFERREDCMDF_SCHEDULED | MCPX_DEFERREDCMDF_PERSIST)))
        {
            InsertTailList(&m_lstDeferredCommandsLow, &pCmd->leListEntry);
        }
        else
        {
            pCmd->dwFlags &= ~MCPX_DEFERREDCMDF_SCHEDULED;
        }
    }

    irql.Lower();
}

// Address: 0x001A2285
// Status: matching
HRESULT CMcpxAPU::SetHrtfHeadroom(DWORD dwHeadroom)
{
    CAutoIrql irql;

    MCPX_CHECK_VOICE_FIFO(1);
    MCPX_VOICE_WRITE(SetHRTFHeadroom, MCPX_MAKE_REG_VALUE(dwHeadroom, NV1BA0_PIO_SET_HRTF_HEADROOM_AMOUNT));

    return DS_OK;
}

// Address: 0x001A22BC
// Status: matching
HRESULT CMcpxAPU::SetMixBinHeadroom(DWORD dwMixBin)
{
    CAutoIrql irql;

    MCPX_CHECK_VOICE_FIFO(1);
    MCPX_VOICE_WRITE(SetSubMixHeadroom[dwMixBin],
        MCPX_MAKE_REG_VALUE(m_pSettings->m_abMixBinHeadroom[dwMixBin], NV1BA0_PIO_SET_SUBMIX_HEADROOM_AMOUNT));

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
