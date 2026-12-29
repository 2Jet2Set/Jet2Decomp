/* The core of the audio processor: its memory, its front end, setup engine and DSPs, and the notifiers the
   hardware reports through. */
#ifndef DSOUND_MCPXCORE_H
#define DSOUND_MCPXCORE_H

typedef struct MCPX_ALLOC_CONTEXT
{
    PVOID VirtualAddress;
    ULONG PhysicalAddress;
    ULONG Size;
    BOOL fOwned;
} MCPX_ALLOC_CONTEXT, *PMCPX_ALLOC_CONTEXT;

// The core's allocations, as indices of m_ctxMemory
enum
{
    MCPX_MEM_GPOUTPUT,
    MCPX_MEM_EPOUTPUT,
    MCPX_MEM_MAGICWRITE,
    MCPX_MEM_VOICE,
    MCPX_MEM_NOTIFIERS,
    MCPX_MEM_INPUTSGE,
    MCPX_MEM_INPUTPRD,
    MCPX_MEM_HRTFTARGET,
    MCPX_MEM_HRTFCURRENT,
    MCPX_MEM_GPOUTPUTSGE,
    MCPX_MEM_EPOUTPUTSGE,
    MCPX_MEM_GPMULTIPASS,
    MCPX_MEM_GPSCRATCH,
    MCPX_MEM_GPSCRATCHSGE,
    MCPX_MEM_EPSCRATCH,
    MCPX_MEM_EPSCRATCHSGE,
    MCPX_MEM_COUNT
};

typedef enum
{
    MCPX_FE_STATE_HALTED,
    MCPX_FE_STATE_FREE_RUNNING,
    MCPX_FE_STATE_ISO,
    MCPX_FE_STATE_NON_ISO
} MCPX_FE_STATE;

typedef enum
{
    MCPX_SE_STATE_OFF,
    MCPX_SE_STATE_AC_SYNC,
    MCPX_SE_STATE_SW,
    MCPX_SE_STATE_FREE_RUNNING,
    MCPX_SE_STATE_ISO,
    MCPX_SE_STATE_NON_ISO
} MCPX_SE_STATE;

// Status byte of a notifier
#define MCPX_NOTIFIER_STATUS_DONE 0x01
#define MCPX_NOTIFIER_STATUS_IDLE 0x80

// The first notifiers belong to the core; four follow for each voice.
#define MCPX_NOTIFIER_BASE_OFFSET 2

enum
{
    MCPX_NOTIFIER_SSLA_DONE,
    MCPX_NOTIFIER_SSLB_DONE,
    MCPX_NOTIFIER_SSLA_GETPOS,
    MCPX_NOTIFIER_VOICE_OFF,
    MCPX_NOTIFIER_COUNT
};

namespace DirectSound
{
    class CMcpxGPDspManager;
    class CMcpxEPDspManager;

    class CMcpxCore
    {
    public:
        static const DWORD m_adwGPOutputBufferSizes[1];
        static const DWORD m_adwEPOutputBufferSizes[2];
        static MCPX_ALLOC_CONTEXT m_ctxMemory[MCPX_MEM_COUNT];

        CDirectSoundSettings *m_pSettings;

    protected:
        CMcpxSlopMemoryHeap *m_pSlopMemoryHeap;
        CMcpxGPDspManager *m_pGpDspManager;
        CMcpxEPDspManager *m_pEpDspManager;
        CAc97Device m_Ac97;

    public:
        CMcpxCore(CDirectSoundSettings *pSettings);
        virtual ~CMcpxCore(void);

        HRESULT Initialize(void);
        BOOL IdleVoiceProcessor(BOOL fIdle);

        static DWORD GetPhysicalMemoryProperties(LPVOID pvBuffer, DWORD dwBufferSize, LPDWORD pdwPageOffset, LPDWORD pdwContiguousLength);
        static DWORD MapTransfer(LPVOID *ppvBuffer, LPDWORD pdwBufferSize, LPDWORD pdwBytesMapped);
        static HRESULT AllocateContext(PMCPX_ALLOC_CONTEXT pContext, DWORD dwAlignment, DWORD dwFlags);

    protected:
        void Reset(void);

        void SetInterruptState(BOOL fEnabled);
        void SetPrivLockState(BOOL fLocked);
        void SetFrontEndState(MCPX_FE_STATE nState);
        void SetSetupEngineState(MCPX_SE_STATE nState);
        void ResetGlobalCounters(void);

        HRESULT AllocateApuMemory(void);
        void SetupFrontEndProcessor(void);
        void SetupVoiceProcessor(void);
        void SetupDSPs(void);
        void SetupGlobalProcessor(void);
        void SetupEncodeProcessor(void);
        HRESULT SetupAc97(void);
    };

    // Programs the global and encode processors and gives them time to start.
    __inline void CMcpxCore::SetupDSPs(void)
    {
        SetupGlobalProcessor();
        SetupEncodeProcessor();

        KeStallExecutionProcessor(10 * 1000);
    }

    class CMcpxNotifier
    {
    private:
        volatile MCPX_HW_NOTIFICATION *m_paNotifier;
        DWORD m_dwNotifierCount;

    public:
        CMcpxNotifier(void);

        void Initialize(DWORD dwBaseNotifierIndex, DWORD dwNotifierCount);
        void Free(void);

        BOOL GetStatus(DWORD dwNotifierIndex);
        void SetStatus(DWORD dwNotifierIndex, BOOL fSignaled);
        void Reset(void);
    };

    __inline CMcpxNotifier::CMcpxNotifier(void)
    {
        Free();
    }

    __inline void CMcpxNotifier::Initialize(DWORD dwBaseNotifierIndex, DWORD dwNotifierCount)
    {
        m_paNotifier = (PMCPX_HW_NOTIFICATION)CMcpxCore::m_ctxMemory[MCPX_MEM_NOTIFIERS].VirtualAddress + dwBaseNotifierIndex;
        m_dwNotifierCount = dwNotifierCount;

        Reset();
    }

    __inline void CMcpxNotifier::Free(void)
    {
        m_paNotifier = NULL;
        m_dwNotifierCount = 0;
    }

    __inline BOOL CMcpxNotifier::GetStatus(DWORD dwNotifierIndex)
    {
        switch(m_paNotifier[dwNotifierIndex].Status)
        {
            case MCPX_NOTIFIER_STATUS_DONE:
                return TRUE;

            case MCPX_NOTIFIER_STATUS_IDLE:
                return FALSE;

            default:
                return FALSE;
        }
    }

    __inline void CMcpxNotifier::SetStatus(DWORD dwNotifierIndex, BOOL fSignaled)
    {
        m_paNotifier[dwNotifierIndex].Status = fSignaled ? MCPX_NOTIFIER_STATUS_DONE : MCPX_NOTIFIER_STATUS_IDLE;
    }

    __inline void CMcpxNotifier::Reset(void)
    {
        DWORD dwNotifierIndex;

        for(dwNotifierIndex = 0; dwNotifierIndex < m_dwNotifierCount; dwNotifierIndex++)
        {
            m_paNotifier[dwNotifierIndex].Status = MCPX_NOTIFIER_STATUS_IDLE;
        }
    }
}

#endif
