/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound objects: the device, its voices and buffers, and their settings. */
#ifndef DSOUND_DSAPI_H
#define DSOUND_DSAPI_H

// The buffer's data was allocated by the application.
#define DSBCAPS_APPALLOCBUFFER 0x80000000

// Buffers that voices are mixed into
#define DSBCAPS_SUBMIXMASK (DSBCAPS_MIXIN | DSBCAPS_FXIN)

// Speaker configurations. With this bit the encoder's output is off whatever the encoded flags say.
#define DSSPEAKER_DISABLE_AC3 0x80000000

#define DSSPEAKER_IS_VALID(a) \
    ((DSSPEAKER_BASIC(a) <= DSSPEAKER_SURROUND) && !((a) & ~(XC_AUDIO_FLAGS_BASICMASK | DSSPEAKER_ENABLE_AC3 | DSSPEAKER_ENABLE_DTS)))
#define DSSPEAKER_IS_AC3(a) \
    (((a) & (DSSPEAKER_DISABLE_AC3 | DSSPEAKER_ENABLE_AC3)) == DSSPEAKER_ENABLE_AC3)
#define DSSPEAKER_IS_SURROUND(a) \
    ((DSSPEAKER_BASIC(a) == DSSPEAKER_SURROUND) || DSSPEAKER_IS_AC3(a))

extern BOOL g_fDirectSoundInFinalRelease;
extern RTL_CRITICAL_SECTION g_DirectSoundCriticalSection;
extern DWORD g_dwDirectSoundOverrideSpeakerConfig;

extern "C"
{
    extern const DSMIXBINS DirectSoundDefaultMixBins_Mono;
    extern const DSMIXBINS DirectSoundDefaultMixBins_Stereo;
    extern const DSMIXBINS DirectSoundDefaultMixBins_4Channel;
    extern const DSMIXBINS DirectSoundDefaultMixBins_6Channel;
    extern const DSMIXBINS DirectSoundDefaultMixBins_3D;
    extern const DSMIXBINS DirectSoundRequiredMixBins_3D;
    extern const DS3DLISTENER DirectSoundDefault3DListener;
    extern const DS3DBUFFER DirectSoundDefault3DBuffer;
    extern const DSI3DL2LISTENER DirectSoundI3DL2ListenerPreset_Default;
    extern const DSI3DL2BUFFER DirectSoundDefaultI3DL2Buffer;
}

// The API takes its lock at any level but only from a thread: a DPC goes ahead without it.
__inline BOOL DirectSoundEnterCriticalSection(void)
{
    if(KeGetCurrentIrql() != PASSIVE_LEVEL)
    {
        return FALSE;
    }

    RtlEnterCriticalSection(&g_DirectSoundCriticalSection);

    return TRUE;
}

__inline void DirectSoundLeaveCriticalSection(void)
{
    RtlLeaveCriticalSection(&g_DirectSoundCriticalSection);
}

namespace DirectSound
{
    class CAutoLock
    {
    private:
        BOOL m_fLocked;

    public:
        CAutoLock(void);
        ~CAutoLock(void);
    };

    __inline CAutoLock::CAutoLock(void)
    {
        m_fLocked = (BOOLEAN)DirectSoundEnterCriticalSection();
    }

    __inline CAutoLock::~CAutoLock(void)
    {
        if(m_fLocked)
        {
            DirectSoundLeaveCriticalSection();
        }
    }
}

#define AutoLock() \
    DirectSound::CAutoLock __AutoLock

#define ENTER_EXTERNAL_METHOD() \
    AutoLock(); \
    if(g_fDirectSoundInFinalRelease) { return DSERR_GENERIC; }

#define ENTER_EXTERNAL_METHOD_VOID() \
    AutoLock(); \
    if(g_fDirectSoundInFinalRelease) { return; }

namespace DirectSound
{
    class CMcpxAPU;
    class CMcpxVoiceClient;
    class CMcpxBuffer;
    class CDirectSoundBuffer;

    class CDirectSoundSettings : public CRefCount
    {
    public:
        DWORD m_dwSpeakerConfig;
        DSEFFECTIMAGELOC m_EffectLocations;
        BYTE m_abMixBinHeadroom[DSMIXBIN_COUNT];
        DS3DLISTENERPARAMS m_3dParams;

    public:
        CDirectSoundSettings(void);
        virtual ~CDirectSoundSettings(void);

        void SetEffectImageLocations(LPCDSEFFECTIMAGELOC pImageLoc);
    };

    class CDirectSoundVoiceSettings : public CRefCount
    {
    public:
        DWORD m_dwFlags;
        DSWAVEFORMAT m_fmt;
        LONG m_lPitch;
        LONG m_lVolume;
        DWORD m_dwHeadroom;
        DWORD m_dwMixBinCount;
        BYTE m_abMixBins[DSMIXBIN_ASSIGNMENT_MAX];
        LONG m_alMixBinVolumes[DSMIXBIN_COUNT];
        CDirectSoundBuffer *m_pMixinBuffer;
        LPDS3DSOURCEPARAMS m_p3dParams;

    public:
        CDirectSoundVoiceSettings(void);
        virtual ~CDirectSoundVoiceSettings(void);

        HRESULT Initialize(DWORD dwFlags, LPCWAVEFORMATEX pwfxFormat, LPCDSMIXBINS pMixBins);

        BOOL SetFormat(LPCWAVEFORMATEX pwfxFormat, BOOL fAllowMixBins);
        void SetVolume(LONG lVolume);
        void SetHeadroom(DWORD dwHeadroom);
        void SetMixBins(LPCDSMIXBINS pMixBins);
        void SetOutputBuffer(CDirectSoundBuffer *pMixinBuffer);
    };

    __inline void CDirectSoundVoiceSettings::SetVolume(LONG lVolume)
    {
        m_lVolume = lVolume - m_dwHeadroom;
    }

    __inline void CDirectSoundVoiceSettings::SetHeadroom(DWORD dwHeadroom)
    {
        LONG lDiff = m_dwHeadroom - dwHeadroom;

        m_dwHeadroom = dwHeadroom;
        m_lVolume += lDiff;
    }

    class CDirectSoundBufferSettings : public CDirectSoundVoiceSettings
    {
    public:
        static const WAVEFORMATEX m_wfxMixDest;

        LPVOID m_pvBufferData;
        DWORD m_dwBufferSize;
        DWORD m_dwPlayStart;
        DWORD m_dwPlayLength;
        DWORD m_dwLoopStart;
        DWORD m_dwLoopLength;
        DWORD m_dwInputMixBin;
        LPDSBPOSITIONNOTIFY m_paNotifies;
        DWORD m_dwNotifyCount;

    public:
        CDirectSoundBufferSettings(void);
        virtual ~CDirectSoundBufferSettings(void);

        HRESULT Initialize(LPCDSBUFFERDESC pdsbd);

        HRESULT SetBufferData(LPVOID pvBufferData, DWORD dwBufferSize);
        void SetPlayRegion(DWORD dwPlayStart, DWORD dwPlayLength);
        void SetLoopRegion(DWORD dwLoopStart, DWORD dwLoopLength);
        HRESULT SetNotificationPositions(DWORD dwNotifyCount, LPCDSBPOSITIONNOTIFY paNotifies);
    };

    class CDirectSound : public IDirectSound, public CRefCount
    {
        friend class CDirectSoundVoice;
        friend class CDirectSoundBuffer;

    public:
        static CDirectSound *m_pDirectSound;

    protected:
        CDirectSoundSettings *m_pSettings;
        CMcpxAPU *m_pDevice;
        LIST_ENTRY m_lst3dVoices;
        LPDIRECTSOUNDBUFFER m_apKeepAliveBuffers[DSMIXBIN_COUNT / DSMIXBIN_ASSIGNMENT_MAX];

    public:
        CDirectSound(void);
        virtual ~CDirectSound(void);

        HRESULT STDMETHODCALLTYPE Initialize(void);

        virtual DWORD STDMETHODCALLTYPE AddRef(void);
        virtual DWORD STDMETHODCALLTYPE Release(void);

        HRESULT STDMETHODCALLTYPE GetCaps(LPDSCAPS pdsc);
        HRESULT STDMETHODCALLTYPE CreateSoundBuffer(LPCDSBUFFERDESC pdsbd, LPDIRECTSOUNDBUFFER *ppBuffer, LPUNKNOWN pUnkOuter);
        HRESULT STDMETHODCALLTYPE GetSpeakerConfig(LPDWORD pdwSpeakerConfig);

        HRESULT STDMETHODCALLTYPE DownloadEffectsImage(LPCVOID pvImageBuffer, DWORD dwImageSize, LPCDSEFFECTIMAGELOC pImageLoc, LPDSEFFECTIMAGEDESC *ppImageDesc);
        HRESULT STDMETHODCALLTYPE GetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPVOID pvData, DWORD dwDataSize);
        HRESULT STDMETHODCALLTYPE SetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPCVOID pvData, DWORD dwDataSize, DWORD dwFlags);

        HRESULT STDMETHODCALLTYPE SetAllParameters(LPCDS3DLISTENER pds3dl, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetDistanceFactor(FLOAT flDistanceFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetDopplerFactor(FLOAT flDopplerFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetOrientation(FLOAT xFront, FLOAT yFront, FLOAT zFront, FLOAT xTop, FLOAT yTop, FLOAT zTop, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetPosition(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetRolloffFactor(FLOAT flRolloffFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetVelocity(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetI3DL2Listener(LPCDSI3DL2LISTENER pds3dl, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE CommitDeferredSettings(void);

        void STDMETHODCALLTYPE DoWork(void);
    };

    class CDirectSoundVoice : public CRefCount
    {
    public:
        CDirectSound *m_pDirectSound;
        CMcpxVoiceClient *m_pVoice;
        CDirectSoundVoiceSettings *m_pSettings;
        LIST_ENTRY m_le3dVoice;

    public:
        CDirectSoundVoice(CDirectSound *pDirectSound);
        virtual ~CDirectSoundVoice(void);

        void STDMETHODCALLTYPE Initialize(CMcpxVoiceClient *pVoice, CDirectSoundVoiceSettings *pSettings);

        HRESULT STDMETHODCALLTYPE SetVolume(LONG lVolume);
        HRESULT STDMETHODCALLTYPE SetFrequency(DWORD dwFrequency);
        HRESULT STDMETHODCALLTYPE SetPitch(LONG lPitch);
        HRESULT STDMETHODCALLTYPE SetLFO(LPCDSLFODESC pLFODesc);
        HRESULT STDMETHODCALLTYPE SetEG(LPCDSENVELOPEDESC pEnvelopeDesc);
        HRESULT STDMETHODCALLTYPE SetFilter(LPCDSFILTERDESC pFilterDesc);
        HRESULT STDMETHODCALLTYPE SetHeadroom(DWORD dwHeadroom);
        HRESULT STDMETHODCALLTYPE SetMixBins(LPCDSMIXBINS pMixBins);

        HRESULT STDMETHODCALLTYPE SetAllParameters(LPCDS3DBUFFER pds3db, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetConeAngles(DWORD dwInsideConeAngle, DWORD dwOutsideConeAngle, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetConeOrientation(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetConeOutsideVolume(LONG lConeOutsideVolume, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetMaxDistance(FLOAT flMaxDistance, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetMinDistance(FLOAT flMinDistance, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetMode(DWORD dwMode, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetPosition(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetVelocity(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetDistanceFactor(FLOAT flDistanceFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetDopplerFactor(FLOAT flDopplerFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetRolloffFactor(FLOAT flRolloffFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetI3DL2Source(LPCDSI3DL2BUFFER pds3db, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE CommitDeferredSettings(void);
    };

    class CDirectSoundBuffer : public IDirectSoundBuffer, public CDirectSoundVoice
    {
    public:
        CDirectSoundBufferSettings *m_pSettings;
        CMcpxBuffer *m_pBuffer;

    public:
        CDirectSoundBuffer(CDirectSound *pDirectSound);
        virtual ~CDirectSoundBuffer(void);

        HRESULT STDMETHODCALLTYPE Initialize(LPCDSBUFFERDESC pdsbd);

        virtual DWORD STDMETHODCALLTYPE AddRef(void);
        virtual DWORD STDMETHODCALLTYPE Release(void);

        HRESULT STDMETHODCALLTYPE Play(DWORD dwReserved1, DWORD dwReserved2, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE Stop(void);
        HRESULT STDMETHODCALLTYPE SetLoopRegion(DWORD dwLoopStart, DWORD dwLoopLength);
        HRESULT STDMETHODCALLTYPE GetStatus(LPDWORD pdwStatus);
        HRESULT STDMETHODCALLTYPE GetCurrentPosition(LPDWORD pdwPlayCursor, LPDWORD pdwWriteCursor);
        HRESULT STDMETHODCALLTYPE SetCurrentPosition(DWORD dwPlayCursor);
        HRESULT STDMETHODCALLTYPE SetBufferData(LPVOID pvBufferData, DWORD dwBufferBytes);
        HRESULT STDMETHODCALLTYPE Lock(DWORD dwOffset, DWORD dwBytes, LPVOID *ppvAudioPtr1, LPDWORD pdwAudioBytes1, LPVOID *ppvAudioPtr2, LPDWORD pdwAudioBytes2, DWORD dwFlags);

        HRESULT STDMETHODCALLTYPE SetVolume(LONG lVolume);
        HRESULT STDMETHODCALLTYPE SetFrequency(DWORD dwFrequency);
        HRESULT STDMETHODCALLTYPE SetLFO(LPCDSLFODESC pLFODesc);
        HRESULT STDMETHODCALLTYPE SetEG(LPCDSENVELOPEDESC pEnvelopeDesc);
        HRESULT STDMETHODCALLTYPE SetFilter(LPCDSFILTERDESC pFilterDesc);
        HRESULT STDMETHODCALLTYPE SetHeadroom(DWORD dwHeadroom);
        HRESULT STDMETHODCALLTYPE SetMixBins(LPCDSMIXBINS pMixBins);

        HRESULT STDMETHODCALLTYPE SetAllParameters(LPCDS3DBUFFER pds3db, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetConeAngles(DWORD dwInsideConeAngle, DWORD dwOutsideConeAngle, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetConeOrientation(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetConeOutsideVolume(LONG lConeOutsideVolume, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetMaxDistance(FLOAT flMaxDistance, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetMinDistance(FLOAT flMinDistance, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetMode(DWORD dwMode, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetPosition(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetVelocity(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetDistanceFactor(FLOAT flDistanceFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetDopplerFactor(FLOAT flDopplerFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetRolloffFactor(FLOAT flRolloffFactor, DWORD dwFlags);
        HRESULT STDMETHODCALLTYPE SetI3DL2Source(LPCDSI3DL2BUFFER pds3db, DWORD dwFlags);
    };

    __inline HRESULT CDirectSoundBuffer::SetVolume(LONG lVolume)
    {
        ENTER_EXTERNAL_METHOD();

        return CDirectSoundVoice::SetVolume(lVolume);
    }

    __inline HRESULT CDirectSoundBuffer::SetLFO(LPCDSLFODESC pLFODesc)
    {
        ENTER_EXTERNAL_METHOD();

        return CDirectSoundVoice::SetLFO(pLFODesc);
    }

    __inline HRESULT CDirectSoundBuffer::SetEG(LPCDSENVELOPEDESC pEnvelopeDesc)
    {
        ENTER_EXTERNAL_METHOD();

        return CDirectSoundVoice::SetEG(pEnvelopeDesc);
    }

    __inline HRESULT CDirectSoundBuffer::SetFilter(LPCDSFILTERDESC pFilterDesc)
    {
        ENTER_EXTERNAL_METHOD();

        return CDirectSoundVoice::SetFilter(pFilterDesc);
    }

    __inline HRESULT CDirectSoundBuffer::SetHeadroom(DWORD dwHeadroom)
    {
        ENTER_EXTERNAL_METHOD();

        return CDirectSoundVoice::SetHeadroom(dwHeadroom);
    }

    __inline HRESULT CDirectSoundBuffer::SetMixBins(LPCDSMIXBINS pMixBins)
    {
        ENTER_EXTERNAL_METHOD();

        return CDirectSoundVoice::SetMixBins(pMixBins);
    }
}

#endif
