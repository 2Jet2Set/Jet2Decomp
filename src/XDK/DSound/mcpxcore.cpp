// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* The core of the audio processor: it allocates the memory the hardware works in, programs the front end, the
   voice processor and the global and encode processors, starts the AC'97 device and shuts it all down again.
   It also switches the states of the front end and the setup engine and waits for the voice processor. */
#include "dsoundi.h"

// Fields of registers and methods
#define NV_PAVS_VOICE_TAR_PITCH_LINK_NEXT_VOICE_HANDLE 15:0
#define NV1BA0_PIO_SET_HRTF_SUBMIXES_M0_BIN 4:0
#define NV1BA0_PIO_SET_HRTF_SUBMIXES_M1_BIN 12:8
#define NV1BA0_PIO_SET_HRTF_SUBMIXES_M2_BIN 20:16
#define NV1BA0_PIO_SET_HRTF_SUBMIXES_M3_BIN 28:24

using namespace DirectSound;

// Address: 0x001A5D51
// Status: matching
CMcpxCore::CMcpxCore(CDirectSoundSettings *pSettings)
{
    m_pSettings = ADDREF(pSettings);
}

// Address: 0x001A5D74
// Status: matching
CMcpxCore::~CMcpxCore(void)
{
    DWORD i;

    DELETE(m_pGpDspManager);
    DELETE(m_pEpDspManager);

    for(i = 0; i < MCPX_MEM_COUNT; i++)
    {
        if(m_ctxMemory[i].fOwned)
        {
            PHYSFREE(m_ctxMemory[i].VirtualAddress);
        }
        else
        {
            m_ctxMemory[i].VirtualAddress = NULL;
        }

        m_ctxMemory[i].PhysicalAddress = 0;
        m_ctxMemory[i].Size = 0;
    }

    RELEASE(m_pSettings);
    RELEASE(m_pSlopMemoryHeap);
}

// Address: 0x001A61E0
// Status: matching
HRESULT CMcpxCore::Initialize(void)
{
    HRESULT hr;

    Reset();

    hr = AllocateApuMemory();

    if(SUCCEEDED(hr))
    {
        SetupFrontEndProcessor();
        SetupVoiceProcessor();

        hr = SetupAc97();
    }

    if(SUCCEEDED(hr))
    {
        SetupDSPs();
        SetSetupEngineState(MCPX_SE_STATE_AC_SYNC);

        m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->Run();
        m_Ac97.m_apChannels[AC97_CHANNELTYPE_ANALOG]->Run();
    }

    return hr;
}

// Address: 0x001A6160
// Status: matching
void CMcpxCore::Reset(void)
{
    m_Ac97.Terminate();

    IdleVoiceProcessor(TRUE);

    SetInterruptState(FALSE);
    SetPrivLockState(TRUE);
    SetFrontEndState(MCPX_FE_STATE_HALTED);
    SetSetupEngineState(MCPX_SE_STATE_OFF);

    // Empties the voice lists.
    MCPX_REG_WRITE(NV_PAPU_TVL2D, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_TVL3D, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_TVLMP, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_CVL2D, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_CVL3D, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_CVLMP, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_NVL2D, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_NVL3D, NV_PAPU_FECV_VALUE_NULL);
    MCPX_REG_WRITE(NV_PAPU_NVLMP, NV_PAPU_FECV_VALUE_NULL);

    MCPX_REG_WRITE(NV_PAPU_GPRST, 0);
    MCPX_REG_WRITE(NV_PAPU_EPRST, 1);
}

// Address: 0x001A5E19
// Status: matching
void CMcpxCore::SetupFrontEndProcessor(void)
{
    R_INTR InterruptEnable;
    R_FE_CONTROL Control;

    InterruptEnable.uValue = 0;
    InterruptEnable.General = NV_PAPU_IEN_GINTEN_DISABLED;
    InterruptEnable.DeltaWarning = NV_PAPU_IEN_DWINTEN_ENABLED;
    InterruptEnable.DeltaPanic = NV_PAPU_IEN_DPINTEN_ENABLED;
    InterruptEnable.FETrap = NV_PAPU_IEN_FETINTEN_ENABLED;
    InterruptEnable.FENotify = NV_PAPU_IEN_FENINTEN_ENABLED;
    InterruptEnable.FEVoice = NV_PAPU_IEN_FEVINTEN_ENABLED;
    InterruptEnable.FEMethodOverFlow = NV_PAPU_IEN_FEOINTEN_ENABLED;
    InterruptEnable.GPMailbox = NV_PAPU_IEN_GPMINTEN_DISABLED;
    InterruptEnable.GPNotify = NV_PAPU_IEN_GPNINTEN_ENABLED;
    InterruptEnable.EPMailbox = NV_PAPU_IEN_EPMINTEN_DISABLED;
    InterruptEnable.EPNotify = NV_PAPU_IEN_EPNINTEN_ENABLED;
    MCPX_REG_WRITE(NV_PAPU_IEN, InterruptEnable.uValue);

    Control.uValue = 0;
    Control.TrapOnNotifier = NV_PAPU_FECTL_FENINT_ENABLED;
    Control.Mode = NV_PAPU_FECTL_FEMETHMODE_HALTED;
    MCPX_REG_WRITE(NV_PAPU_FECTL, Control.uValue);

    MCPX_REG_WRITE(NV_PAPU_SECTL, 0);
    MCPX_REG_WRITE(NV_PAPU_FETFORCE0, 0);
    MCPX_REG_WRITE(NV_PAPU_FETFORCE1, MCPX_MAKE_REG_VALUE(1, NV_PAPU_FETFORCE1_SE2FE_IDLE_VOICE));
    MCPX_REG_WRITE(NV_PAPU_FETIGNORE0, MCPX_MAKE_REG_VALUE(1, NV_PAPU_FETIGNORE0_VOICE_ON) |
                                       MCPX_MAKE_REG_VALUE(1, NV_PAPU_FETIGNORE0_SET_VOICE_TAR_HRTF));
    MCPX_REG_WRITE(NV_PAPU_FETIGNORE1, 0);

    ResetGlobalCounters();

    MCPX_REG_WRITE(NV_PAPU_FEMAXV, MCPX_HW_MAX_VOICES - 1);
    MCPX_REG_WRITE(NV_PAPU_FEMAXTV, MCPX_HW_MAX_3D_VOICES - 1);
    MCPX_REG_WRITE(NV_PAPU_FEMAXHT, MCPX_HW_MAX_3D_VOICES * MCPX_HW_3DFILTERS_PER_VOICE - 1);
    MCPX_REG_WRITE(NV_PAPU_FEMAXSESSL, MCPX_HW_MAX_SSL_PRDS - 1);
    MCPX_REG_WRITE(NV_PAPU_FEMAXSESGE, MCPX_HW_MAX_BUFFER_PRDS - 1);
    MCPX_REG_WRITE(NV_PAPU_FEMAXMB, MCPX_HW_MAX_SUBMIX_BINS);
    MCPX_REG_WRITE(NV_PAPU_FESESSLCTXPA, 0);
    MCPX_REG_WRITE(NV_PAPU_FESESSLMAXOFF, MCPX_MAX_VALID_ADDRESS);
    MCPX_REG_WRITE(NV_PAPU_FESESGECTXPA, 0);
    MCPX_REG_WRITE(NV_PAPU_FESESGEMAXOFF, MCPX_MAX_VALID_ADDRESS);
    MCPX_REG_WRITE(NV_PAPU_FEGPSGECTXPA, 0);
    MCPX_REG_WRITE(NV_PAPU_FEGPSGEMAXOFF, MCPX_MAX_VALID_ADDRESS);

    SetPrivLockState(FALSE);
    SetFrontEndState(MCPX_FE_STATE_FREE_RUNNING);
    SetFrontEndState(MCPX_FE_STATE_ISO);
    SetSetupEngineState(MCPX_SE_STATE_ISO);
}

MCPX_ALLOC_CONTEXT CMcpxCore::m_ctxMemory[MCPX_MEM_COUNT];

const DWORD CMcpxCore::m_adwGPOutputBufferSizes[1] =
{
    0x2000
};
const DWORD CMcpxCore::m_adwEPOutputBufferSizes[2] =
{
    0x2000,
    0x4000
};

// Address: 0x001A5EE4
// Status: matching
HRESULT CMcpxCore::AllocateApuMemory(void)
{
    struct
    {
        DWORD dwSize;
        DWORD dwAlignment;
    } aMemory[MCPX_MEM_COUNT];
    DWORD dwEPOutputSize;
    HRESULT hr = S_OK;
    DWORD i;

    aMemory[MCPX_MEM_GPOUTPUT].dwSize = m_adwGPOutputBufferSizes[0];
    aMemory[MCPX_MEM_GPOUTPUT].dwAlignment = PAGE_SIZE;

    dwEPOutputSize = 0;

    for(i = 0; i < NUMELMS(m_adwEPOutputBufferSizes); i++)
    {
        dwEPOutputSize += m_adwEPOutputBufferSizes[i];
    }

    aMemory[MCPX_MEM_EPOUTPUT].dwSize = dwEPOutputSize;
    aMemory[MCPX_MEM_EPOUTPUT].dwAlignment = PAGE_SIZE;
    aMemory[MCPX_MEM_MAGICWRITE].dwSize = sizeof(DWORD);
    aMemory[MCPX_MEM_MAGICWRITE].dwAlignment = PAGE_SIZE;
    aMemory[MCPX_MEM_VOICE].dwSize = MCPX_HW_MAX_VOICES * NV_PAVS_SIZE;
    aMemory[MCPX_MEM_VOICE].dwAlignment = 0x8000;
    aMemory[MCPX_MEM_NOTIFIERS].dwSize = MCPX_HW_MAX_NOTIFIERS * MCPX_HW_NOTIFICATION_SIZE;
    aMemory[MCPX_MEM_NOTIFIERS].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_INPUTSGE].dwSize = MCPX_HW_MAX_BUFFER_PRDS * NV_PSGE_SIZE;
    aMemory[MCPX_MEM_INPUTSGE].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_INPUTPRD].dwSize = MCPX_HW_MAX_SSL_PRDS * NV_PSGE_SIZE;
    aMemory[MCPX_MEM_INPUTPRD].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_HRTFTARGET].dwSize = MCPX_HW_MAX_3D_VOICES * MCPX_HW_3DFILTERS_PER_VOICE * NV_PAHRTFT_SIZE;
    aMemory[MCPX_MEM_HRTFTARGET].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_HRTFCURRENT].dwSize = MCPX_HW_MAX_VOICES * NV_PAHRTFC_SIZE;
    aMemory[MCPX_MEM_HRTFCURRENT].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_GPOUTPUTSGE].dwSize = m_adwGPOutputBufferSizes[0] / PAGE_SIZE * NV_PSGE_SIZE;
    aMemory[MCPX_MEM_GPOUTPUTSGE].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_EPOUTPUTSGE].dwSize = dwEPOutputSize / PAGE_SIZE * NV_PSGE_SIZE;
    aMemory[MCPX_MEM_EPOUTPUTSGE].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_GPMULTIPASS].dwSize = MCPX_HW_MULTIPASS_NUM_PAGES * PAGE_SIZE;
    aMemory[MCPX_MEM_GPMULTIPASS].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_GPSCRATCH].dwSize = DSP_FX_DELAY_DATA_SCRATCHOFFSET;
    aMemory[MCPX_MEM_GPSCRATCH].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_GPSCRATCHSGE].dwSize = (DSP_FX_DELAY_DATA_SCRATCHOFFSET / PAGE_SIZE + MCPX_HW_MAX_FX_SCRATCH_PAGES) * NV_PSGE_SIZE;
    aMemory[MCPX_MEM_GPSCRATCHSGE].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_EPSCRATCH].dwSize = (CMcpxEPDspManager::AC3GetTotalScratchSize() / PAGE_SIZE + 4) * PAGE_SIZE;
    aMemory[MCPX_MEM_EPSCRATCH].dwAlignment = 0x4000;
    aMemory[MCPX_MEM_EPSCRATCHSGE].dwSize = aMemory[MCPX_MEM_EPSCRATCH].dwSize / PAGE_SIZE * NV_PSGE_SIZE;
    aMemory[MCPX_MEM_EPSCRATCHSGE].dwAlignment = 0x4000;

    if(CMcpxSlopMemoryHeap::m_pSlopMemoryHeap)
    {
        m_pSlopMemoryHeap = ADDREF(CMcpxSlopMemoryHeap::m_pSlopMemoryHeap);
    }
    else
    {
        m_pSlopMemoryHeap = NEW(CMcpxSlopMemoryHeap);
        hr = HRFROMP(m_pSlopMemoryHeap);
    }

    for(i = 0; i < MCPX_MEM_COUNT && SUCCEEDED(hr); i++)
    {
        m_ctxMemory[i].Size = aMemory[i].dwSize;

        hr = AllocateContext(&m_ctxMemory[i], aMemory[i].dwAlignment, PAGE_READWRITE);

        if(SUCCEEDED(hr))
        {
            // The slop heap takes the end of the last page; an allocation it does not take stays ours.
            m_ctxMemory[i].fOwned = !m_pSlopMemoryHeap->AddRun(m_ctxMemory[i].VirtualAddress,
                (m_ctxMemory[i].Size + PAGE_SIZE - 1) / PAGE_SIZE * PAGE_SIZE, m_ctxMemory[i].Size);
        }
    }

    return hr;
}

// Address: 0x001A6064
// Status: matching
BOOL CMcpxCore::IdleVoiceProcessor(BOOL fIdle)
{
    DWORD dwTimeout = MCPX_HW_FRAME_LENGTH_US;
    CMcpxNotifier Notifier;
    CIrql irql;

    irql.Raise();

    if(fIdle)
    {
        R_FE_CONTROL Control;
        R_SE_CONTROL SetupControl;

        MCPX_REG_READ(NV_PAPU_FECTL, &Control.uValue);
        fIdle = FALSE;

        if(NV_PAPU_FECTL_FEMETHMODE_FREE_RUNNING == Control.Mode)
        {
            MCPX_REG_READ(NV_PAPU_SECTL, &SetupControl.uValue);

            if(NV_PAPU_SECTL_XCNTMODE_OFF != SetupControl.GSCUpdate)
            {
                fIdle = TRUE;

                MCPX_CHECK_VOICE_FIFO(1);
                MCPX_VOICE_WRITE(SetProcessorMode, 0);

                if(m_ctxMemory[MCPX_MEM_NOTIFIERS].VirtualAddress)
                {
                    Notifier.Initialize(0, 1);

                    // The voice processor reports through the first notifier when it is done.
                    MCPX_VOICE_WRITE(Synchronize, 2);

                    while(!Notifier.GetStatus(0))
                    {
                        KeStallExecutionProcessor(1);

                        if(!dwTimeout--)
                        {
                            break;
                        }
                    }

                    Notifier.Reset();
                }
                else
                {
                    KeStallExecutionProcessor(dwTimeout);
                }
            }
        }
    }
    else
    {
        MCPX_CHECK_VOICE_FIFO(1);
        MCPX_VOICE_WRITE(SetProcessorMode, 1);
    }

    irql.Lower();

    return fIdle;
}

// Address: 0x001A6145
// Status: matching
// DirectSound::CMcpxCore::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x001A5671
// Status: matching
void CMcpxCore::SetupVoiceProcessor(void)
{
    DWORD i;

    MCPX_CHECK_VOICE_FIFO(8);

    // Links every voice to itself.
    for(i = 0; i < MCPX_HW_MAX_VOICES; i++)
    {
        *(DWORD *)((BYTE *)m_ctxMemory[MCPX_MEM_VOICE].VirtualAddress + i * NV_PAVS_SIZE + NV_PAVS_VOICE_TAR_PITCH_LINK) =
            MCPX_MAKE_REG_VALUE(i, NV_PAVS_VOICE_TAR_PITCH_LINK_NEXT_VOICE_HANDLE);
    }

    MCPX_REG_WRITE(NV_PAPU_VPVADDR, m_ctxMemory[MCPX_MEM_VOICE].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_VPHTADDR, m_ctxMemory[MCPX_MEM_HRTFTARGET].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_VPHCADDR, m_ctxMemory[MCPX_MEM_HRTFCURRENT].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_VPSGEADDR, m_ctxMemory[MCPX_MEM_INPUTSGE].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_VPSSLADDR, m_ctxMemory[MCPX_MEM_INPUTPRD].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_FENADDR, m_ctxMemory[MCPX_MEM_NOTIFIERS].PhysicalAddress);

    MCPX_VOICE_WRITE(SetPitchTracking, MCPX_HW_DEFAULT_TRACKING);
    MCPX_VOICE_WRITE(SetFilterTracking, MCPX_HW_DEFAULT_TRACKING);
    MCPX_VOICE_WRITE(SetVolumeTracking, MCPX_HW_DEFAULT_TRACKING);
    MCPX_VOICE_WRITE(SetHRTFTracking, MCPX_HW_DEFAULT_TRACKING);
    MCPX_VOICE_WRITE(SetITDTracking, MCPX_HW_DEFAULT_TRACKING);
    MCPX_VOICE_WRITE(SetCurrentInBufSGE, MCPX_HW_MAX_BUFFER_PRDS - 1);
    MCPX_VOICE_WRITE(SetCurrentInBufSGEOffset, m_ctxMemory[MCPX_MEM_GPMULTIPASS].PhysicalAddress);
    MCPX_VOICE_WRITE(SetHRTFSubmixes,
        MCPX_MAKE_REG_VALUE(DirectSoundRequiredMixBins_3D.lpMixBinVolumePairs[0].dwMixBin, NV1BA0_PIO_SET_HRTF_SUBMIXES_M0_BIN) |
        MCPX_MAKE_REG_VALUE(DirectSoundRequiredMixBins_3D.lpMixBinVolumePairs[1].dwMixBin, NV1BA0_PIO_SET_HRTF_SUBMIXES_M1_BIN) |
        MCPX_MAKE_REG_VALUE(DirectSoundRequiredMixBins_3D.lpMixBinVolumePairs[2].dwMixBin, NV1BA0_PIO_SET_HRTF_SUBMIXES_M2_BIN) |
        MCPX_MAKE_REG_VALUE(DirectSoundRequiredMixBins_3D.lpMixBinVolumePairs[3].dwMixBin, NV1BA0_PIO_SET_HRTF_SUBMIXES_M3_BIN));
}

// Address: 0x001A5742
// Status: matching
void CMcpxCore::SetupGlobalProcessor(void)
{
    R_GP_CONTROL Control;
    PMCP1_PRD pPrd;
    DWORD dwMaxSGE;
    DWORD dwPosition;
    DWORD dwPage;
    DWORD i;
    DWORD j;

    MCPX_REG_WRITE(NV_PAPU_GPFADDR, m_ctxMemory[MCPX_MEM_GPOUTPUTSGE].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_GPGET, 0);
    MCPX_REG_WRITE(NV_PAPU_GPPUT, 0);
    dwMaxSGE = m_ctxMemory[MCPX_MEM_GPOUTPUT].Size / PAGE_SIZE - 1;
    MCPX_REG_WRITE(NV_PAPU_GPFMAXSGE, dwMaxSGE);
    MCPX_REG_WRITE(NV_PAPU_FEMAXGPSGE, dwMaxSGE);
    MCPX_REG_WRITE(NV_PAPU_GPOFBASE0, 0);
    MCPX_REG_WRITE(NV_PAPU_GPOFEND0, m_adwGPOutputBufferSizes[0]);

    // Maps the output buffer, page by page, and tells the voice processor where it is.
    pPrd = (PMCP1_PRD)m_ctxMemory[MCPX_MEM_GPOUTPUTSGE].VirtualAddress;
    dwPage = 0;

    for(i = 0; i < NUMELMS(m_adwGPOutputBufferSizes); i++)
    {
        for(j = 0; j < m_adwGPOutputBufferSizes[i] / PAGE_SIZE; j++)
        {
            DWORD dwAddress = m_ctxMemory[MCPX_MEM_GPOUTPUT].PhysicalAddress + (dwPage + j) * PAGE_SIZE;

            MCPX_CHECK_VOICE_FIFO(2);
            MCPX_VOICE_WRITE(SetCurrentOutBufSGE, dwPage + j);
            MCPX_VOICE_WRITE(SetOutBufSGEOffset, dwAddress);

            pPrd[dwPage + j].uAddr = dwAddress;
            pPrd[dwPage + j].uControl = 0;
        }

        MCPX_CHECK_VOICE_FIFO(2);
        MCPX_VOICE_WRITE(SetOutBuf[i].BA, dwPage * PAGE_SIZE);
        MCPX_VOICE_WRITE(SetOutBuf[i].Len, m_adwGPOutputBufferSizes[i]);

        dwPage += j;
    }

    if(!m_pGpDspManager)
    {
        m_pGpDspManager = NEW(CMcpxGPDspManager);
        m_pGpDspManager->Initialize();
    }

    MCPX_REG_WRITE(NV_PAPU_GPRST, 1);

    // (original defect) Only two fields of the value are set.
    Control.Idle = 1;
    Control.IntrNotify = 0;
    MCPX_REG_WRITE(NV_PAPU_GPIDRDY, Control.uValue);
    MCPX_REG_WRITE(NV_PAPU_GPISTS, 0xFF);

    MCPX_REG_READ(NV_PAPU_GPOFBASE0, &dwPosition);
    MCPX_REG_WRITE(NV_PAPU_GPOFBASE0 + 0x08, dwPosition);
    MCPX_REG_READ(NV_PAPU_GPOFBASE0 + 0x10, &dwPosition);
    MCPX_REG_WRITE(NV_PAPU_GPOFBASE0 + 0x18, dwPosition);
    MCPX_REG_READ(NV_PAPU_GPOFBASE0 + 0x20, &dwPosition);
    MCPX_REG_WRITE(NV_PAPU_GPOFBASE0 + 0x28, dwPosition);
    MCPX_REG_READ(NV_PAPU_GPOFBASE0 + 0x30, &dwPosition);
    MCPX_REG_WRITE(NV_PAPU_GPOFBASE0 + 0x38, dwPosition);

    MCPX_REG_WRITE(NV_PAPU_GPRST, 3);
}

// Address: 0x001A586B
// Status: matching
void CMcpxCore::SetupEncodeProcessor(void)
{
    BOOL fCreate;
    PMCP1_PRD pPrd;
    DWORD dwPage;
    DWORD i;
    DWORD j;

    MCPX_REG_WRITE(NV_PAPU_EPRST, 1);

    fCreate = !m_pEpDspManager;

    if(fCreate)
    {
        m_pEpDspManager = NEW(CMcpxEPDspManager);
        m_pEpDspManager->Initialize(m_pGpDspManager);
    }

    MCPX_REG_WRITE(NV_PAPU_EPFADDR, m_ctxMemory[MCPX_MEM_EPOUTPUTSGE].PhysicalAddress);
    MCPX_REG_WRITE(NV_PAPU_EPGET, 0);
    MCPX_REG_WRITE(NV_PAPU_EPPUT, 0);
    MCPX_REG_WRITE(NV_PAPU_EPFMAXSGE, m_ctxMemory[MCPX_MEM_EPOUTPUT].Size / PAGE_SIZE - 1);

    // Maps the output buffers, which lie one behind another, and tells the processor where each is.
    pPrd = (PMCP1_PRD)m_ctxMemory[MCPX_MEM_EPOUTPUTSGE].VirtualAddress;
    dwPage = 0;

    for(i = 0; i < NUMELMS(m_adwEPOutputBufferSizes); i++)
    {
        for(j = 0; j < m_adwEPOutputBufferSizes[i] / PAGE_SIZE; j++)
        {
            pPrd[dwPage + j].uAddr = m_ctxMemory[MCPX_MEM_EPOUTPUT].PhysicalAddress + (dwPage + j) * PAGE_SIZE;
            pPrd[dwPage + j].uControl = 0;
        }

        MCPX_REG_WRITE(NV_PAPU_EPOFBASE0 + i * 0x10, dwPage * PAGE_SIZE);
        MCPX_REG_WRITE(NV_PAPU_EPOFEND0 + i * 0x10, dwPage * PAGE_SIZE + m_adwEPOutputBufferSizes[i]);

        dwPage += j;
    }

    if(fCreate)
    {
        m_pEpDspManager->AC3SetAnalogOutput(0, m_adwEPOutputBufferSizes[0]);
        m_pEpDspManager->AC3SetDigitalOutput(1, m_adwEPOutputBufferSizes[1]);
        m_pGpDspManager->SetMultipassBuffer(&m_ctxMemory[MCPX_MEM_GPMULTIPASS], MCPX_HW_MULTIPASS_NUM_PAGES);

        if(!DSSPEAKER_IS_SURROUND(m_pSettings->m_dwSpeakerConfig))
        {
            DOLBY_CONFIG_TABLE *pConfig = m_pEpDspManager->GetDolbyConfigTable();

            pConfig->do_surround_encode = 0;
            pConfig->do_game_encode = 0;
            pConfig->do_downmix_encode = DSSPEAKER_BASIC(m_pSettings->m_dwSpeakerConfig) == DSSPEAKER_MONO ? 1 : 2;
        }
    }

    MCPX_REG_WRITE(NV_PAPU_EPDCFG, 0);
    MCPX_REG_WRITE(NV_PAPU_EPIDRDY, 1);
    MCPX_REG_WRITE(NV_PAPU_EPISTS, 0xFFFFFFFF);
    MCPX_REG_WRITE(NV_PAPU_EPRST, 3);
}

// Address: 0x001A59F3
// Status: matching
HRESULT CMcpxCore::SetupAc97(void)
{
    DWORD dwAddress = m_ctxMemory[MCPX_MEM_EPOUTPUT].PhysicalAddress;
    HRESULT hr;

    hr = m_Ac97.Initialize(AC97_OBJECTF_DIRECTISR);

    if(SUCCEEDED(hr))
    {
        hr = m_Ac97.CreateChannel(AC97_CHANNELTYPE_ANALOG);
    }

    if(SUCCEEDED(hr))
    {
        hr = m_Ac97.m_apChannels[AC97_CHANNELTYPE_ANALOG]->Initialize();
    }

    if(SUCCEEDED(hr))
    {
        m_Ac97.m_apChannels[AC97_CHANNELTYPE_ANALOG]->AttachPacket(dwAddress, m_adwEPOutputBufferSizes[0]);

        hr = m_Ac97.CreateChannel(AC97_CHANNELTYPE_DIGITAL);
    }

    if(SUCCEEDED(hr))
    {
        hr = m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->Initialize();
    }

    if(SUCCEEDED(hr))
    {
        if(DSSPEAKER_IS_AC3(m_pSettings->m_dwSpeakerConfig))
        {
            m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->AttachPacket(dwAddress + m_adwEPOutputBufferSizes[0],
                m_adwEPOutputBufferSizes[1]);
            m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->SetMode(DSAC97_MODE_ENCODED);
        }
        else
        {
            m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->AttachPacket(dwAddress, m_adwEPOutputBufferSizes[0]);
            m_Ac97.m_apChannels[AC97_CHANNELTYPE_DIGITAL]->SetMode(DSAC97_MODE_PCM);
        }
    }

    return hr;
}

// Address: 0x001A5AB9
// Status: matching
void CMcpxCore::SetInterruptState(BOOL fEnabled)
{
    CAutoIrql irql;
    R_INTR InterruptEnable;

    MCPX_REG_READ(NV_PAPU_IEN, &InterruptEnable.uValue);
    InterruptEnable.General = fEnabled != 0;
    MCPX_REG_WRITE(NV_PAPU_IEN, InterruptEnable.uValue);
}

// Address: 0x001A5AF0
// Status: matching
void CMcpxCore::SetPrivLockState(BOOL fLocked)
{
    CAutoIrql irql;
    DWORD dwValue;

    MCPX_REG_READ(NV_PAPU_FEPRIVLOCK, &dwValue);
    MCPX_REG_WRITE(NV_PAPU_FEPRIVLOCK, MCPX_SET_REG_VALUE(dwValue, fLocked != 0, NV_PAPU_FEPRIVLOCK_VALUE));
}

// Address: 0x001A5B27
// Status: matching
void CMcpxCore::SetFrontEndState(MCPX_FE_STATE nState)
{
    CAutoIrql irql;
    R_FE_CONTROL Control;

    MCPX_REG_READ(NV_PAPU_FECTL, &Control.uValue);

    switch(nState)
    {
        case MCPX_FE_STATE_HALTED:
            Control.Mode = NV_PAPU_FECTL_FEMETHMODE_HALTED;
            break;

        case MCPX_FE_STATE_FREE_RUNNING:
            Control.Mode = NV_PAPU_FECTL_FEMETHMODE_FREE_RUNNING;
            break;

        case MCPX_FE_STATE_ISO:
            Control.NotifyISO = NV_PAPU_FECTL_FENTYP_ISO;
            Control.ReadISO = NV_PAPU_FECTL_FEMRTYP_ISO;
            Control.WriteISO = NV_PAPU_FECTL_FEMWTYP_ISO;
            Control.PIOClass = NV_PAPU_FECTL_FEPIOCLASS_ISO;
            break;

        case MCPX_FE_STATE_NON_ISO:
            Control.NotifyISO = NV_PAPU_FECTL_FENTYP_NON_ISO;
            Control.ReadISO = NV_PAPU_FECTL_FEMRTYP_NON_ISO;
            Control.WriteISO = NV_PAPU_FECTL_FEMWTYP_NON_ISO;
            Control.PIOClass = NV_PAPU_FECTL_FEPIOCLASS_NON_ISO;
            break;
    }

    MCPX_REG_WRITE(NV_PAPU_FECTL, Control.uValue);
}

// Address: 0x001A5B82
// Status: matching
void CMcpxCore::SetSetupEngineState(MCPX_SE_STATE nState)
{
    CAutoIrql irql;
    R_SE_CONTROL Control;

    MCPX_REG_READ(NV_PAPU_SECTL, &Control.uValue);

    switch(nState)
    {
        case MCPX_SE_STATE_OFF:
            Control.GSCUpdate = NV_PAPU_SECTL_XCNTMODE_OFF;
            break;

        case MCPX_SE_STATE_AC_SYNC:
            Control.GSCUpdate = NV_PAPU_SECTL_XCNTMODE_AC_SYNC;
            break;

        case MCPX_SE_STATE_SW:
            Control.GSCUpdate = NV_PAPU_SECTL_XCNTMODE_SW;
            break;

        case MCPX_SE_STATE_FREE_RUNNING:
            Control.GSCUpdate = NV_PAPU_SECTL_XCNTMODE_FREE_RUNNING;
            break;

        case MCPX_SE_STATE_ISO:
            Control.ReadISO = NV_PAPU_SECTL_SEPRTYP_ISO;
            Control.WriteISO = NV_PAPU_SECTL_SEPWTYP_ISO;
            Control.SampleReadISO = NV_PAPU_SECTL_SESRTYP_ISO;
            break;

        case MCPX_SE_STATE_NON_ISO:
            Control.ReadISO = NV_PAPU_SECTL_SEPRTYP_NON_ISO;
            Control.WriteISO = NV_PAPU_SECTL_SEPWTYP_NON_ISO;
            Control.SampleReadISO = NV_PAPU_SECTL_SESRTYP_NON_ISO;
            break;
    }

    MCPX_REG_WRITE(NV_PAPU_SECTL, Control.uValue);
}

// Address: 0x001A5BE4
// Status: matching
DWORD CMcpxCore::GetPhysicalMemoryProperties(LPVOID pvBuffer, DWORD dwBufferSize, LPDWORD pdwPageOffset, LPDWORD pdwContiguousLength)
{
    DWORD dwAddress = MmGetPhysicalAddress(pvBuffer);
    DWORD dwPageOffset = BYTE_OFFSET(pvBuffer);
    DWORD dwLength;

    if(pdwPageOffset)
    {
        *pdwPageOffset = dwPageOffset;
    }

    if(pdwContiguousLength)
    {
        for(dwLength = PAGE_SIZE - dwPageOffset; dwLength < dwBufferSize; dwLength += PAGE_SIZE)
        {
            if(dwAddress + dwLength != MmGetPhysicalAddress((LPBYTE)pvBuffer + dwLength))
            {
                break;
            }
        }

        *pdwContiguousLength = min(dwLength, dwBufferSize);
    }

    return dwAddress;
}

// Address: 0x001A5C5B
// Status: matching
DWORD CMcpxCore::MapTransfer(LPVOID *ppvBuffer, LPDWORD pdwBufferSize, LPDWORD pdwBytesMapped)
{
    DWORD dwAddress;
    DWORD dwPageOffset;
    DWORD dwLength;

    dwAddress = GetPhysicalMemoryProperties(*ppvBuffer, *pdwBufferSize, &dwPageOffset, NULL);
    dwLength = min(PAGE_SIZE - dwPageOffset, *pdwBufferSize);

    *ppvBuffer = (LPBYTE)*ppvBuffer + dwLength;
    *pdwBufferSize -= dwLength;

    if(pdwBytesMapped)
    {
        *pdwBytesMapped = dwLength;
    }

    return dwAddress;
}

// Address: 0x001A5C98
// Status: matching
HRESULT CMcpxCore::AllocateContext(PMCPX_ALLOC_CONTEXT pContext, DWORD dwAlignment, DWORD dwFlags)
{
    HRESULT hr;

    pContext->VirtualAddress = PHYSALLOC(VOID, pContext->Size, dwAlignment, dwFlags);
    hr = HRFROMP(pContext->VirtualAddress);

    if(SUCCEEDED(hr))
    {
        pContext->PhysicalAddress = MmGetPhysicalAddress(pContext->VirtualAddress);
    }

    return hr;
}

// Address: 0x001A5CD7
// Status: matching
void CMcpxCore::ResetGlobalCounters(void)
{
    static const DWORD dwDelta = m_adwGPOutputBufferSizes[0] / sizeof(DWORD);

    MCPX_REG_WRITE(NV_PAPU_IGSCNT, dwDelta);
    MCPX_REG_WRITE(NV_PAPU_XGSCNT, 0);
    MCPX_REG_WRITE(NV_PAPU_DGSCNT, dwDelta);
    MCPX_REG_WRITE(NV_PAPU_WGSCNT, dwDelta / 2);
    MCPX_REG_WRITE(NV_PAPU_RGSCNT, dwDelta - 1);
    MCPX_REG_WRITE(NV_PAPU_PGSCNT, 0);
    MCPX_REG_WRITE(NV_PAPU_EGSCNT, AC3_NUM_CHANNELS * AC3_FRAME_SIZE);
    MCPX_REG_WRITE(NV_PAPU_DEGSCNT, MCPX_HW_EP_STEP_SIZE);
    MCPX_REG_WRITE(NV_PAPU_ECNTSTP, MCPX_HW_EP_STEP_SIZE);
    MCPX_REG_WRITE(NV_PAPU_EPOFCUR0, AC3_NUM_CHANNELS * AC3_FRAME_SIZE);
    MCPX_REG_WRITE(NV_PAPU_EPOFCUR1, 0x3800);
}
