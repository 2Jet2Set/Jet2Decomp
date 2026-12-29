/* Voice base object: up to three hardware voices that play one buffer, and what they were last programmed
   with. */
#ifndef DSOUND_MCPVOICE_H
#define DSOUND_MCPVOICE_H

#define MCPX_BASEFREQ 48000

// CMcpxVoiceClient::m_dwStatus
#define MCPX_VOICESTATUS_ALLOCATED 0x0001
#define MCPX_VOICESTATUS_ACTIVE 0x0002
#define MCPX_VOICESTATUS_NOTEOFF 0x0008
#define MCPX_VOICESTATUS_PERSIST 0x0010
#define MCPX_VOICESTATUS_BUFFERMAPPED 0x0100
#define MCPX_VOICESTATUS_LOOPING 0x0200
#define MCPX_VOICESTATUS_VOICEOFF 0x8000

#define MCPX_VOICESTATUS_ALLPAUSEDMASK 0x0404
#define MCPX_VOICESTATUS_ACTIVEMASK (MCPX_VOICESTATUS_ALLOCATED | MCPX_VOICESTATUS_ACTIVE)
#define MCPX_VOICESTATUS_LOOPINGMASK (MCPX_VOICESTATUS_ACTIVEMASK | MCPX_VOICESTATUS_LOOPING)
#define MCPX_VOICESTATUS_DEACTIVATEMASK (MCPX_VOICESTATUS_ALLOCATED | MCPX_VOICESTATUS_BUFFERMAPPED | MCPX_VOICESTATUS_PERSIST)

// What a 3D recalculation changed
#define MCPX_3DCHANGE_VOLUME 0x00000001
#define MCPX_3DCHANGE_PITCH 0x00000002
#define MCPX_3DCHANGE_HRTFFILTER 0x00000004
#define MCPX_3DCHANGE_I3DL2FILTER 0x00000008
#define MCPX_3DCHANGE_ALL 0x0000000F

// A register of a voice's structure in memory
#define MCPX_VOICE_STRUCT(voice_index, reg) \
    (*(volatile DWORD *)((DWORD)CMcpxCore::m_ctxMemory[MCPX_MEM_VOICE].VirtualAddress + ((DWORD)(voice_index) * NV_PAVS_SIZE) + (reg)))
#define MCPX_VOICE_STRUCT_READ(voice_index, reg, value) \
    { *(value) = MCPX_VOICE_STRUCT(voice_index, reg); }

typedef struct MCPX_VOICE_REGCACHE
{
    DWORD CfgFMT;
    DWORD CfgMISC;
    DWORD CfgENV0;
    DWORD CfgENVA;
    DWORD CfgENV1;
    DWORD CfgENVF;
    DWORD CfgLFODLY;
    DWORD LFOENV;
    DWORD LFOMOD;
    DWORD TarFCA;
    DWORD TarFCB;
    DWORD VoiceOn;
} MCPX_VOICE_REGCACHE, *LPMCPX_VOICE_REGCACHE;

typedef struct MCPX_VOICE_VOLUME
{
    DWORD TarVOLA[3];
    DWORD TarVOLB[3];
    DWORD TarVOLC[3];
} MCPX_VOICE_VOLUME, *LPMCPX_VOICE_VOLUME;

namespace DirectSound
{
    class CMcpxVoiceNotifier : public CMcpxNotifier
    {
    public:
        void Initialize(MCPX_VOICE_HANDLE hVoice);
    };

    __inline void CMcpxVoiceNotifier::Initialize(MCPX_VOICE_HANDLE hVoice)
    {
        CMcpxNotifier::Initialize(MCPX_NOTIFIER_BASE_OFFSET + ((DWORD)hVoice * MCPX_NOTIFIER_COUNT), MCPX_NOTIFIER_COUNT);
    }

    class CMcpxVoiceClient : public CRefCount
    {
        friend class CMcpxAPU;

    protected:
        CMcpxAPU *m_pMcpxApu;
        MCPX_VOICE_HANDLE m_ahVoices[3];
        volatile WORD m_dwStatus;
        MCPX_VOICE_REGCACHE m_RegCache;
        LIST_ENTRY m_lstSourceVoices;
        LIST_ENTRY m_leActiveVoice;
        LIST_ENTRY m_lePendingInactiveVoice;
        LIST_ENTRY m_leSourceVoice;
        BYTE m_bVoiceCount;
        BYTE m_bVoiceList;
        BYTE m_bAvailable3dFilter;
        BYTE m_bAlign0;
        CMcpxVoiceNotifier m_Notifier;
        CHrtfSource *m_pHrtfSource;
        CI3dl2Source *m_pI3dl2Source;

    private:
        CDirectSoundVoiceSettings *m_pSettings;
        DWORD m_dw3dMode;

    public:
        CMcpxVoiceClient(CMcpxAPU *pMcpxApu, CDirectSoundVoiceSettings *pSettings);
        virtual ~CMcpxVoiceClient(void);

        virtual HRESULT Initialize(BOOL fStream);

        virtual HRESULT SetFormat(void);
        HRESULT SetMixBins(void);
        HRESULT SetVolume(void);
        HRESULT SetPitch(void);
        HRESULT SetLFO(LPCDSLFODESC pLfoDesc);
        HRESULT SetEG(LPCDSENVELOPEDESC pEnvelopeDesc);
        HRESULT SetFilter(LPCDSFILTERDESC pFilterDesc);
        HRESULT DisconnectVoice(void);

        DWORD Commit3dSettings(void);

    protected:
        void ActivateVoice(void);
        void DeactivateVoice(BOOL fBlock);
        void ReleaseVoice(void);
        void WaitForVoiceOff(void);

        void ConvertMixBinValues(LPDWORD pdwVBin, LPDWORD pdwVoiceFormat);
        void ConvertVolumeValues(LPMCPX_VOICE_VOLUME pVolume);
        void ConvertPitchValue(LPDWORD pdwPitch);

        DWORD GetVoiceCfgFMT(DWORD dwVoiceIndex);

        HRESULT AllocateVoiceResources(void);
        void ReleaseVoiceResources(void);

        void Apply3dSettings(DWORD dwChangeMask);
        void LoadHrtfFilter(void);

        DWORD BytesToSamples(DWORD dwBytes);
        DWORD SamplesToBytes(DWORD dwSamples);

        DWORD GetSslPosition(void);
        CMcpxBuffer *GetSubMixDestination(void);

        virtual BOOL ServiceVoiceInterrupt(void) = 0;
        virtual void ServiceDeferredCommand(DWORD dwCommand, DWORD dwContext) = 0;

    private:
        void CacheMultiLfo(LPCDSLFODESC pLfoDesc);
        void CachePitchLfo(LPCDSLFODESC pLfoDesc);
        void CacheMultiEg(LPCDSENVELOPEDESC pEnvelopeDesc);
        void CacheAmplitudeEg(LPCDSENVELOPEDESC pEnvelopeDesc);

        void GetAntecedentVoice(LPBYTE pbVoiceList, CMcpxVoiceClient **ppAntecedentVoice);
        void RemoveIdleVoice(void);
    };

    // The format of the voice at an index: all but the first are linked to the one ahead.
    __inline DWORD CMcpxVoiceClient::GetVoiceCfgFMT(DWORD dwVoiceIndex)
    {
        DWORD dwCfgFMT = m_RegCache.CfgFMT;

        if(dwVoiceIndex)
        {
            dwCfgFMT |= MCPX_MAKE_REG_VALUE(NV_PAVS_VOICE_CFG_FMT_LINKED_VOICE_ON, NV1BA0_PIO_SET_VOICE_CFG_FMT_LINKED_VOICE);
        }

        return dwCfgFMT;
    }

    __inline DWORD CMcpxVoiceClient::BytesToSamples(DWORD dwBytes)
    {
        if(WAVE_FORMAT_XBOX_ADPCM == m_pSettings->m_fmt.wFormatTag)
        {
            return (dwBytes / m_pSettings->m_fmt.nBlockAlign) * XBOX_ADPCM_SAMPLES_PER_BLOCK;
        }
        else
        {
            return dwBytes / m_pSettings->m_fmt.nBlockAlign;
        }
    }

    __inline DWORD CMcpxVoiceClient::SamplesToBytes(DWORD dwSamples)
    {
        if(WAVE_FORMAT_XBOX_ADPCM == m_pSettings->m_fmt.wFormatTag)
        {
            return (dwSamples / XBOX_ADPCM_SAMPLES_PER_BLOCK) * m_pSettings->m_fmt.nBlockAlign;
        }
        else
        {
            return dwSamples * m_pSettings->m_fmt.nBlockAlign;
        }
    }

    __inline CMcpxBuffer *CMcpxVoiceClient::GetSubMixDestination(void)
    {
        if(!m_pSettings->m_pMixinBuffer)
        {
            return NULL;
        }

        return m_pSettings->m_pMixinBuffer->m_pBuffer;
    }
}

#endif
