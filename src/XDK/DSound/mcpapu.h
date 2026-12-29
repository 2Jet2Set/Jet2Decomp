/* The audio processor as the API objects see it: the hardware's voices, the buffer heap, the 3D listener, the
   interrupt and the commands that wait for a time or for DirectSoundDoWork. */
#ifndef DSOUND_MCPAPU_H
#define DSOUND_MCPAPU_H

typedef LONGLONG REFERENCE_TIME, *LPREFERENCE_TIME;

typedef WORD MCPX_VOICE_HANDLE;

#define MCPX_VOICE_HANDLE_INVALID ((MCPX_VOICE_HANDLE)~0UL)

// The hardware's lists of active voices
enum
{
    MCPX_VOICELIST_2D,
    MCPX_VOICELIST_3D,
    MCPX_VOICELIST_MP,
    MCPX_VOICELIST_COUNT,
    MCPX_VOICELIST_INVALID = 0xFF
};

// The front end hands this method to the software when a voice has ended.
#define MCPX_SOFTWAREMETHOD_IDLEVOICE 0x8000

// CMcpxAPU::m_dwState
#define MCPX_APUSTATE_EFFECTSLOADED 0x00000001

#define MCPX_DEFERREDCMDF_LOWPRIORITY 0x00000001
#define MCPX_DEFERREDCMDF_SCHEDULED 0x00000002
#define MCPX_DEFERREDCMDF_PERSIST 0x00000004

namespace DirectSound
{
    class CMcpxVoiceClient;
}

typedef struct MCPX_DEFERRED_COMMAND
{
    LIST_ENTRY leListEntry;
    DWORD dwFlags;
    DirectSound::CMcpxVoiceClient *pVoice;
    DWORD dwCommand;
    DWORD dwContext;
    REFERENCE_TIME rtTimestamp;
} MCPX_DEFERRED_COMMAND, *LPMCPX_DEFERRED_COMMAND;

namespace DirectSound
{
    class CMcpxAPU : public CRefCount, public CMcpxCore, protected CHrtfListener, protected CI3dl2Listener
    {
        friend class CMcpxVoiceClient;

    public:
        WORD m_wFree2dVoices;
        WORD m_wFree3dVoices;
        LIST_ENTRY m_lst3dVoices;
        CMcpxBufferSgeHeap m_SgeHeap;
        DWORD m_dwState;

    protected:
        volatile DWORD m_dwVoiceMapLock;
        CMcpxVoiceClient *m_apVoiceMap[MCPX_HW_MAX_VOICES];
        LIST_ENTRY m_alstActiveVoices[MCPX_VOICELIST_COUNT];
        LIST_ENTRY m_lstPendingInactiveVoices;
        LIST_ENTRY m_lstDeferredCommandsHigh;
        LIST_ENTRY m_lstDeferredCommandsLow;
        R_INTR m_arInterruptStatus[2];
        KDPC m_dpcInterrupt;
        static KINTERRUPT m_Interrupt;
        KTIMER m_tmrDeferredCommandsHigh;
        KDPC m_dpcDeferredCommandsHigh;
        HAL_SHUTDOWN_REGISTRATION m_HalShutdownData;

    private:
        static DWORD m_dwDeltaPanicCount;

    public:
        CMcpxAPU(CDirectSoundSettings *pSettings);
        virtual ~CMcpxAPU(void);

        HRESULT Initialize(void);
        HRESULT GetCaps(LPDWORD pdwFree2dVoices, LPDWORD pdwFree3dVoices, LPDWORD pdwFreeBufferSges);

        DWORD Commit3dSettings(void);

        HRESULT DownloadEffectsImage(LPCVOID pvImageBuffer, DWORD dwImageSize, LPDSEFFECTIMAGEDESC *ppImageDesc);
        HRESULT SetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPCVOID pvData, DWORD dwDataSize, DWORD dwFlags);
        HRESULT GetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPVOID pvData, DWORD dwDataSize);

        HRESULT SetHrtfHeadroom(DWORD dwHeadroom);
        HRESULT SetMixBinHeadroom(DWORD dwMixBin);

        HRESULT AllocateVoices(CMcpxVoiceClient *pVoice);
        void FreeVoices(CMcpxVoiceClient *pVoice);

        void BlockIdleHandler(void);
        void UnblockIdleHandler(void);

        BOOL ScheduleDeferredCommand(LPMCPX_DEFERRED_COMMAND pCmd);
        void RemoveDeferredCommand(LPMCPX_DEFERRED_COMMAND pCmd);

        void DoWork(void);

    protected:
        void Terminate(void);

        BOOL ServiceApuInterrupt(void);
        void ServiceApuInterruptDpc(void);
        void ServiceVoiceInterrupt(void);
        void WaitForMagicWrite(void);
        void HandleFETrap(void);
        void HandleDeltaPanic(void);
        void HandleSoftwareMethod(DWORD dwMethod, DWORD dwParam);
        void HandleIdleVoice(DWORD dwIdleVoice);
        void RemoveIdleVoice(DWORD dwIdleVoice);

        BOOL ScheduleDeferredCommandHigh(LPMCPX_DEFERRED_COMMAND pCmd);
        BOOL ScheduleDeferredCommandLow(LPMCPX_DEFERRED_COMMAND pCmd);
        void ServiceDeferredCommandsHigh(void);
        void ServiceDeferredCommandsLow(void);
        void RemoveDeferredCommandHigh(LPMCPX_DEFERRED_COMMAND pCmd);

    private:
        static BOOLEAN ApuInterruptServiceRoutine(PKINTERRUPT pInterrupt, LPVOID pvContext);
        static void ApuInterruptDpcRoutine(PKDPC pDpc, LPVOID pvDeferredContext, LPVOID pvSystemContext1, LPVOID pvSystemContext2);
        static BOOLEAN GetInterruptStatusCallback(LPVOID pvContext);
        static void DeferredCommandDpcRoutine(PKDPC pDpc, LPVOID pvDeferredContext, LPVOID pvSystemContext1, LPVOID pvSystemContext2);
        static void ApuShutdownNotifier(PHAL_SHUTDOWN_REGISTRATION pHalShutdownData);
    };

    // The free voices and scatter/gather entries.
    __inline HRESULT CMcpxAPU::GetCaps(LPDWORD pdwFree2dVoices, LPDWORD pdwFree3dVoices, LPDWORD pdwFreeBufferSges)
    {
        if(pdwFree2dVoices)
        {
            *pdwFree2dVoices = m_wFree2dVoices;
        }

        if(pdwFree3dVoices)
        {
            *pdwFree3dVoices = m_wFree3dVoices;
        }

        if(pdwFreeBufferSges)
        {
            *pdwFreeBufferSges = m_SgeHeap.GetFreeElementCount();
        }

        return DS_OK;
    }

    __inline HRESULT CMcpxAPU::DownloadEffectsImage(LPCVOID pvImageBuffer, DWORD dwImageSize, LPDSEFFECTIMAGEDESC *ppImageDesc)
    {
        HRESULT hr;

        hr = m_pGpDspManager->DownloadEffectsImage(pvImageBuffer, dwImageSize, ppImageDesc);

        if(SUCCEEDED(hr))
        {
            m_dwState |= MCPX_APUSTATE_EFFECTSLOADED;
        }
        else
        {
            m_dwState &= ~MCPX_APUSTATE_EFFECTSLOADED;
        }

        return hr;
    }

    __inline HRESULT CMcpxAPU::SetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPCVOID pvData, DWORD dwDataSize, DWORD dwFlags)
    {
        return m_pGpDspManager->SetEffectData(dwEffectIndex, dwOffset, pvData, dwDataSize, dwFlags);
    }

    __inline HRESULT CMcpxAPU::GetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPVOID pvData, DWORD dwDataSize)
    {
        return m_pGpDspManager->GetEffectData(dwEffectIndex, dwOffset, pvData, dwDataSize);
    }

    // While the lock is held, an idle voice stays in the voice map.
    __inline void CMcpxAPU::BlockIdleHandler(void)
    {
        m_dwVoiceMapLock += 1;
    }

    __inline void CMcpxAPU::UnblockIdleHandler(void)
    {
        m_dwVoiceMapLock -= 1;
    }

    __inline void CMcpxAPU::DoWork(void)
    {
        ServiceDeferredCommandsLow();
    }
}

#endif
