// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound API objects and entry points. CDirectSoundVoiceSettings::SetFormat
   indexes the mixbin pair array after incrementing the count, so its shift reads
   the next, uninitialized entry. */
#include "dsoundi.h"

using namespace DirectSound;

#define MCPX_ONEOVERBASEFREQ (1.0f / 48000.0f)

CDirectSound *CDirectSound::m_pDirectSound;

// Address: 0x001BA048
DWORD g_dwDirectSoundOverrideSpeakerConfig = ~0UL;

// Address: 0x001BA04C
BOOL g_fDirectSoundInFinalRelease = FALSE;

// Address: 0x001BA050
RTL_CRITICAL_SECTION g_DirectSoundCriticalSection =
{
    // A synchronization event of four DWORDs, not signaled, nobody waiting
    { MAKELONG(1, 4), 0, (ULONG_PTR)&g_DirectSoundCriticalSection.Synchronization.RawEvent[2], (ULONG_PTR)&g_DirectSoundCriticalSection.Synchronization.RawEvent[2] },
    -1,
    0,
    0
};

// Address: 0x001BA06C
DWORD g_dwDirectSoundPoolMemoryUsage = 0;

// Address: 0x001BA070
DWORD g_dwDirectSoundPhysicalMemoryUsage = 0;

// Address: 0x001BA074
DWORD g_dwDirectSoundPhysicalMemorySlop = 0;

// Address: 0x001BA078
DWORD g_dwDirectSoundPhysicalMemoryRecovered = 0;

// Address: 0x001BA07C
DWORD CFpState::m_dwRefCount = 0;
KFLOATING_SAVE CFpState::m_fps;

HRESULT DirectSoundCreateInternal(CDirectSound **ppDirectSound);

// Address: 0x0019E340
// Status: matching
// RemoveEntryList, inline in ntlist.h: the copy this object keeps.

// Address: 0x0019E35F
// Status: matching
// DirectSound::Math::lsb, static in dsmath.h: the copy this object keeps.

// Address: 0x0019E363
// Symbol: ??2@YAPAXI@Z
// Status: matching
// operator new, static in memmgr.h: the copy this object keeps.

// Address: 0x0019E374
// Status: matching
// DirectSound::CFpState::Save, inline in drvhlp.h: the copy this object keeps.

// Address: 0x0019E399
// Status: matching
// DirectSound::CFpState::Restore, inline in drvhlp.h: the copy this object keeps.

// Address: 0x0019E3B7
// Status: matching
// DirectSound::CRefCount::AddRef, inline in refcount.h: the copy this object keeps.

// Address: 0x0019E3C4
// Status: matching
// DirectSound::CRefCount::Release, inline in refcount.h: the copy this object keeps.

// Address: 0x0019E3E7
// Status: matching
// DirectSound::CHrtfSource::SetAlgorithm_FullHrtf, inline in hrtf.h: the copy this object keeps.

// Address: 0x0019E438
// Status: matching
// DirectSoundEnterCriticalSection, inline in dsapi.h: the copy this object keeps.

// Address: 0x0019E456
// Status: matching
// DirectSound::CMcpxAPU::GetCaps, inline in mcpapu.h: the copy this object keeps.

// Address: 0x0019E48D
// Status: matching
// DirectSound::CMcpxAPU::DownloadEffectsImage, inline in mcpapu.h: the copy this object keeps.

// Address: 0x0019EE50
// Status: matching
// DirectSound::CDirectSoundBuffer::SetVolume, inline in dsapi.h: the copy this object keeps.

// Address: 0x0019EE9E
// Status: matching
// DirectSound::CDirectSoundBuffer::SetLFO, inline in dsapi.h: the copy this object keeps.

// Address: 0x0019EEEC
// Status: matching
// DirectSound::CDirectSoundBuffer::SetEG, inline in dsapi.h: the copy this object keeps.

// Address: 0x0019EF3A
// Status: matching
// DirectSound::CDirectSoundBuffer::SetFilter, inline in dsapi.h: the copy this object keeps.

// Address: 0x0019EF88
// Status: matching
// DirectSound::CDirectSoundBuffer::SetHeadroom, inline in dsapi.h: the copy this object keeps.

// Address: 0x0019EFD6
// Status: matching
// DirectSound::CDirectSoundBuffer::SetMixBins, inline in dsapi.h: the copy this object keeps.

// Address: 0x0019E4BC
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetCooperativeLevel(LPDIRECTSOUND pDirectSound, HWND hWnd, DWORD dwLevel)
{
    return DS_OK;
}

// Address: 0x0019E4C1
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_Compact(LPDIRECTSOUND pDirectSound)
{
    return DS_OK;
}

// Not in the image: unused, dropped by /OPT:REF (in dsound's dsapi.obj).
extern "C" HRESULT __stdcall IDirectSound_QueryInterface(LPDIRECTSOUND pDirectSound, REFIID iid, LPVOID *ppvInterface)
{
    IDirectSound_AddRef(pDirectSound);

    *ppvInterface = pDirectSound;

    return S_OK;
}

// Address: 0x0019E4C6
// Status: matching
extern "C" ULONG __stdcall IDirectSound_AddRef(LPDIRECTSOUND pDirectSound)
{
    return ((CDirectSound *)pDirectSound)->AddRef();
}

// Address: 0x0019E4DC
// Status: matching
extern "C" ULONG __stdcall IDirectSound_Release(LPDIRECTSOUND pDirectSound)
{
    return ((CDirectSound *)pDirectSound)->Release();
}

// Address: 0x0019F024
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_GetCaps(LPDIRECTSOUND pDirectSound, LPDSCAPS pdsc)
{
    return ((CDirectSound *)pDirectSound)->GetCaps(pdsc);
}

// Address: 0x001A0BE2
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_CreateSoundBuffer(LPDIRECTSOUND pDirectSound, LPCDSBUFFERDESC pdsbd, LPDIRECTSOUNDBUFFER *ppBuffer, LPUNKNOWN pUnkOuter)
{
    return ((CDirectSound *)pDirectSound)->CreateSoundBuffer(pdsbd, ppBuffer, pUnkOuter);
}

// Address: 0x0019F040
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_GetSpeakerConfig(LPDIRECTSOUND pDirectSound, LPDWORD pdwSpeakerConfig)
{
    return ((CDirectSound *)pDirectSound)->GetSpeakerConfig(pdwSpeakerConfig);
}

// Address: 0x0019F40D
// Status: matching
// DirectSound::CDirectSoundVoice::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0019F05C
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_DownloadEffectsImage(LPDIRECTSOUND pDirectSound, LPCVOID pvImageBuffer, DWORD dwImageSize, LPCDSEFFECTIMAGELOC pImageLoc, LPDSEFFECTIMAGEDESC *ppImageDesc)
{
    return ((CDirectSound *)pDirectSound)->DownloadEffectsImage(pvImageBuffer, dwImageSize, pImageLoc, ppImageDesc);
}

// Address: 0x0019F083
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_GetEffectData(LPDIRECTSOUND pDirectSound, DWORD dwEffectIndex, DWORD dwOffset, LPVOID pvData, DWORD dwDataSize)
{
    return ((CDirectSound *)pDirectSound)->GetEffectData(dwEffectIndex, dwOffset, pvData, dwDataSize);
}

// Address: 0x0019F0AA
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetEffectData(LPDIRECTSOUND pDirectSound, DWORD dwEffectIndex, DWORD dwOffset, LPCVOID pvData, DWORD dwDataSize, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetEffectData(dwEffectIndex, dwOffset, pvData, dwDataSize, dwFlags);
}

// Address: 0x001A081E
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetAllParameters(LPDIRECTSOUND pDirectSound, LPCDS3DLISTENER pds3dl, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetAllParameters(pds3dl, dwFlags);
}

// Address: 0x001A083E
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetDistanceFactor(LPDIRECTSOUND pDirectSound, FLOAT flDistanceFactor, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetDistanceFactor(flDistanceFactor, dwFlags);
}

// Address: 0x001A0862
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetDopplerFactor(LPDIRECTSOUND pDirectSound, FLOAT flDopplerFactor, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetDopplerFactor(flDopplerFactor, dwFlags);
}

// Address: 0x001A0886
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetOrientation(LPDIRECTSOUND pDirectSound, FLOAT xFront, FLOAT yFront, FLOAT zFront, FLOAT xTop, FLOAT yTop, FLOAT zTop, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetOrientation(xFront, yFront, zFront, xTop, yTop, zTop, dwFlags);
}

// Address: 0x001A08D0
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetPosition(LPDIRECTSOUND pDirectSound, FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetPosition(x, y, z, dwFlags);
}

// Address: 0x001A0905
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetRolloffFactor(LPDIRECTSOUND pDirectSound, FLOAT flRolloffFactor, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetRolloffFactor(flRolloffFactor, dwFlags);
}

// Address: 0x001A0929
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetVelocity(LPDIRECTSOUND pDirectSound, FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetVelocity(x, y, z, dwFlags);
}

// Address: 0x0019FE28
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_CommitDeferredSettings(LPDIRECTSOUND pDirectSound)
{
    return ((CDirectSound *)pDirectSound)->CommitDeferredSettings();
}

// Address: 0x001A095E
// Status: matching
extern "C" HRESULT __stdcall IDirectSound_SetI3DL2Listener(LPDIRECTSOUND pDirectSound, LPCDSI3DL2LISTENER pProperties, DWORD dwFlags)
{
    return ((CDirectSound *)pDirectSound)->SetI3DL2Listener(pProperties, dwFlags);
}

// Address: 0x0019E4F2
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_Unlock(LPDIRECTSOUNDBUFFER pBuffer, LPVOID pvLock1, DWORD dwLockSize1, LPVOID pvLock2, DWORD dwLockSize2)
{
    return DS_OK;
}

// Address: 0x0019E4F7
// Status: matching
extern "C" ULONG __stdcall IDirectSoundBuffer_AddRef(LPDIRECTSOUNDBUFFER pBuffer)
{
    return ((CDirectSoundBuffer *)pBuffer)->AddRef();
}

// Address: 0x0019E50D
// Status: matching
extern "C" ULONG __stdcall IDirectSoundBuffer_Release(LPDIRECTSOUNDBUFFER pBuffer)
{
    return ((CDirectSoundBuffer *)pBuffer)->Release();
}

// DirectSoundUseFullHRTF: sets up the 3D filter loader to use the full HRTF table. The retail library has
// no check that an algorithm was already set.
// Address: 0x0019E523
// Status: matching
extern "C" void __stdcall DirectSoundUseFullHRTF(void)
{
    AutoLock();

    CHrtfSource::SetAlgorithm_FullHrtf();
}

// Address: 0x0019FE40
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetFrequency(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwFrequency)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetFrequency(dwFrequency);
}

// Address: 0x0019F0D4
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetVolume(LPDIRECTSOUNDBUFFER pBuffer, LONG lVolume)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetVolume(lVolume);
}

// Address: 0x0019F0F0
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetLFO(LPDIRECTSOUNDBUFFER pBuffer, LPCDSLFODESC pLFODesc)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetLFO(pLFODesc);
}

// Address: 0x0019F10C
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetEG(LPDIRECTSOUNDBUFFER pBuffer, LPCDSENVELOPEDESC pEnvelopeDesc)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetEG(pEnvelopeDesc);
}

// Address: 0x0019F128
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetFilter(LPDIRECTSOUNDBUFFER pBuffer, LPCDSFILTERDESC pFilter)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetFilter(pFilter);
}

// Address: 0x0019F144
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetHeadroom(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwHeadroom)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetHeadroom(dwHeadroom);
}

// Address: 0x0019F160
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetMixBins(LPDIRECTSOUNDBUFFER pBuffer, LPCDSMIXBINS pMixBins)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetMixBins(pMixBins);
}

// Address: 0x0019FE5C
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetAllParameters(LPDIRECTSOUNDBUFFER pBuffer, LPCDS3DBUFFER pds3db, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetAllParameters(pds3db, dwFlags);
}

// Address: 0x0019FE7C
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetConeAngles(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwInsideConeAngle, DWORD dwOutsideConeAngle, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetConeAngles(dwInsideConeAngle, dwOutsideConeAngle, dwFlags);
}

// Address: 0x0019FEA0
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetConeOrientation(LPDIRECTSOUNDBUFFER pBuffer, FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetConeOrientation(x, y, z, dwFlags);
}

// Address: 0x0019FED5
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetConeOutsideVolume(LPDIRECTSOUNDBUFFER pBuffer, LONG lConeOutsideVolume, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetConeOutsideVolume(lConeOutsideVolume, dwFlags);
}

// Address: 0x0019FEF5
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetMaxDistance(LPDIRECTSOUNDBUFFER pBuffer, FLOAT flMaxDistance, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetMaxDistance(flMaxDistance, dwFlags);
}

// Address: 0x0019FF19
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetMinDistance(LPDIRECTSOUNDBUFFER pBuffer, FLOAT flMinDistance, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetMinDistance(flMinDistance, dwFlags);
}

// Address: 0x0019FF3D
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetMode(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwMode, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetMode(dwMode, dwFlags);
}

// Address: 0x0019FF5D
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetPosition(LPDIRECTSOUNDBUFFER pBuffer, FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetPosition(x, y, z, dwFlags);
}

// Address: 0x0019FF92
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetVelocity(LPDIRECTSOUNDBUFFER pBuffer, FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetVelocity(x, y, z, dwFlags);
}

// Address: 0x0019FFC7
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetDistanceFactor(LPDIRECTSOUNDBUFFER pBuffer, FLOAT flDistanceFactor, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetDistanceFactor(flDistanceFactor, dwFlags);
}

// Address: 0x0019FFEB
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetDopplerFactor(LPDIRECTSOUNDBUFFER pBuffer, FLOAT flDopplerFactor, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetDopplerFactor(flDopplerFactor, dwFlags);
}

// Address: 0x001A000F
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetRolloffFactor(LPDIRECTSOUNDBUFFER pBuffer, FLOAT flRolloffFactor, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetRolloffFactor(flRolloffFactor, dwFlags);
}

// Address: 0x001A0033
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetI3DL2Source(LPDIRECTSOUNDBUFFER pBuffer, LPCDSI3DL2BUFFER pds3db, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetI3DL2Source(pds3db, dwFlags);
}

// Address: 0x0019F17C
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_Play(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwReserved1, DWORD dwReserved2, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->Play(dwReserved1, dwReserved2, dwFlags);
}

// Address: 0x0019F1A0
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_Stop(LPDIRECTSOUNDBUFFER pBuffer)
{
    return ((CDirectSoundBuffer *)pBuffer)->Stop();
}

// Address: 0x0019F1B8
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetLoopRegion(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwLoopStart, DWORD dwLoopLength)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetLoopRegion(dwLoopStart, dwLoopLength);
}

// Address: 0x0019F1D8
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_GetStatus(LPDIRECTSOUNDBUFFER pBuffer, LPDWORD pdwStatus)
{
    return ((CDirectSoundBuffer *)pBuffer)->GetStatus(pdwStatus);
}

// Address: 0x0019F1F4
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_GetCurrentPosition(LPDIRECTSOUNDBUFFER pBuffer, LPDWORD pdwPlayCursor, LPDWORD pdwWriteCursor)
{
    return ((CDirectSoundBuffer *)pBuffer)->GetCurrentPosition(pdwPlayCursor, pdwWriteCursor);
}

// Address: 0x0019F214
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetCurrentPosition(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwPlayCursor)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetCurrentPosition(dwPlayCursor);
}

// Address: 0x001A097E
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_SetBufferData(LPDIRECTSOUNDBUFFER pBuffer, LPVOID pvBufferData, DWORD dwBufferBytes)
{
    return ((CDirectSoundBuffer *)pBuffer)->SetBufferData(pvBufferData, dwBufferBytes);
}

// Address: 0x001A099E
// Status: matching
// DirectSound::CDirectSoundVoiceSettings::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0019F230
// Status: matching
extern "C" HRESULT __stdcall IDirectSoundBuffer_Lock(LPDIRECTSOUNDBUFFER pBuffer, DWORD dwOffset, DWORD dwBytes, LPVOID *ppvAudioPtr1, LPDWORD pdwAudioBytes1, LPVOID *ppvAudioPtr2, LPDWORD pdwAudioBytes2, DWORD dwFlags)
{
    return ((CDirectSoundBuffer *)pBuffer)->Lock(dwOffset, dwBytes, ppvAudioPtr1, pdwAudioBytes1, ppvAudioPtr2, pdwAudioBytes2, dwFlags);
}

// Address: 0x001A0D2F
// Status: matching
HRESULT DirectSoundCreateInternal(CDirectSound **ppDirectSound)
{
    CDirectSound *pDirectSound = NULL;
    HRESULT hr = DS_OK;

    if(CDirectSound::m_pDirectSound)
    {
        *ppDirectSound = ADDREF(CDirectSound::m_pDirectSound);
    }
    else
    {
        hr = HRFROMP(pDirectSound = NEW(CDirectSound));

        if(SUCCEEDED(hr))
        {
            hr = pDirectSound->Initialize();
        }

        if(SUCCEEDED(hr))
        {
            *ppDirectSound = pDirectSound;
        }
        else
        {
            RELEASE(pDirectSound);
        }
    }

    return hr;
}

// Address: 0x001A0D9C
// Status: matching
extern "C" HRESULT __stdcall DirectSoundCreate(LPGUID pguidDeviceId, LPDIRECTSOUND *ppDirectSound, LPUNKNOWN pControllingUnknown)
{
    CDirectSound *pDirectSound;
    HRESULT hr;

    AutoLock();

    hr = DirectSoundCreateInternal(&pDirectSound);

    if(SUCCEEDED(hr))
    {
        *ppDirectSound = pDirectSound;
    }

    return hr;
}

// Address: 0x001A7788
const WAVEFORMATEX CDirectSoundBufferSettings::m_wfxMixDest = { WAVE_FORMAT_PCM, 1, 48000, 192000, 4, 24, 0 };

// Address: 0x0019F260
// Status: matching
extern "C" void __stdcall DirectSoundDoWork(void)
{
    AutoLock();

    if(CDirectSound::m_pDirectSound)
    {
        CDirectSound::m_pDirectSound->DoWork();
    }
}

// Address: 0x0019F289
// Status: matching
// DirectSound::CDirectSound::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0019E542
// Status: matching
extern "C" LONG __stdcall XAudioCalculatePitch(DWORD dwFrequency)
{
    LONG lPitch;

    AutoFpState();

    if(MCPX_BASEFREQ == dwFrequency)
    {
        lPitch = 0;
    }
    else
    {
        lPitch = Math::RatioToPitch((FLOAT)dwFrequency * MCPX_ONEOVERBASEFREQ);
    }

    return lPitch;
}

// Address: 0x001A0053
// Status: matching
CDirectSoundSettings::CDirectSoundSettings(void)
{
    DWORD i;

    m_3dParams.HrtfParams = DirectSoundDefault3DListener;
    m_3dParams.I3dl2Params = DirectSoundI3DL2ListenerPreset_Default;

    if(DSSPEAKER_IS_VALID(g_dwDirectSoundOverrideSpeakerConfig))
    {
        m_dwSpeakerConfig = g_dwDirectSoundOverrideSpeakerConfig;
    }
    else
    {
        m_dwSpeakerConfig = XGetAudioFlags();
    }

    for(i = 0; i < DSMIXBIN_SUBMIX; i++)
    {
        m_abMixBinHeadroom[i] = DSHEADROOM_DEFAULT;
    }

    m_abMixBinHeadroom[DSMIXBIN_SUBMIX] = 0;

    SetEffectImageLocations(NULL);
}

CDirectSoundSettings::~CDirectSoundSettings(void)
{
}

// Address: 0x0019E58D
// Status: matching
void CDirectSoundSettings::SetEffectImageLocations(LPCDSEFFECTIMAGELOC pImageLoc)
{
    if(pImageLoc)
    {
        m_EffectLocations = *pImageLoc;
    }
    else
    {
        FillMemory(&m_EffectLocations, sizeof(m_EffectLocations), 0xFF);
    }
}

// Address: 0x0019E5AF
// Status: matching
CDirectSound::CDirectSound(void)
    : CRefCount(2)
{
    m_pDirectSound = this;

    InitializeListHead(&m_lst3dVoices);
}

// Address: 0x0019E5CC
// Status: matching
DWORD CDirectSound::AddRef(void)
{
    ENTER_EXTERNAL_METHOD();

    return CRefCount::AddRef();
}

// Fold-of: 0x0019E5CC
DWORD CDirectSoundBuffer::AddRef(void)
{
    ENTER_EXTERNAL_METHOD();

    return CRefCount::AddRef();
}

// Address: 0x0019E613
// Status: matching
CDirectSound::~CDirectSound(void)
{
    m_pDirectSound = NULL;

    RELEASE(m_pDevice);
    RELEASE(m_pSettings);
}

// Address: 0x001A00C3
// Status: matching
DWORD CDirectSound::Release(void)
{
    DWORD dwRefCount;
    DWORD dwStatus;
    HRESULT hr;
    DWORD i;

    ENTER_EXTERNAL_METHOD();

    if((dwRefCount = CRefCount::Release()) == NUMELMS(m_apKeepAliveBuffers) + 1)
    {
        for(i = 0; i < NUMELMS(m_apKeepAliveBuffers); i++)
        {
            m_apKeepAliveBuffers[i]->Stop();
        }

        for(i = 0; i < NUMELMS(m_apKeepAliveBuffers); i++)
        {
            do
            {
                hr = m_apKeepAliveBuffers[i]->GetStatus(&dwStatus);
            }
            while(SUCCEEDED(hr) && (dwStatus & DSBSTATUS_PLAYING));

            RELEASE(m_apKeepAliveBuffers[i]);
        }

        dwRefCount = CRefCount::Release();
    }

    return dwRefCount;
}

// Address: 0x001A0C06
// Status: matching
HRESULT CDirectSound::Initialize(void)
{
    static const WAVEFORMATEX wfxSilence = { WAVE_FORMAT_PCM, 1, 48000, 96000, 2, 16, 0 };
    static const SHORT asSilence[MCPX_HW_FRAME_SIZE_SAMPLES] = { 0 };
    DSBUFFERDESC dsbd;
    DSMIXBINVOLUMEPAIR MixBinVolumePairs[DSMIXBIN_ASSIGNMENT_MAX];
    DSMIXBINS MixBins;
    DWORD i, z;
    HRESULT hr;

    hr = HRFROMP(m_pSettings = NEW(CDirectSoundSettings));

    if(SUCCEEDED(hr))
    {
        hr = HRFROMP(m_pDevice = NEW(CMcpxAPU(m_pSettings)));
    }

    if(SUCCEEDED(hr))
    {
        hr = m_pDevice->Initialize();
    }

    if(SUCCEEDED(hr))
    {
        ZeroMemory(&dsbd, sizeof(dsbd));
        ZeroMemory(&MixBinVolumePairs, sizeof(MixBinVolumePairs));

        dsbd.dwSize = sizeof(dsbd);
        dsbd.lpwfxFormat = (LPWAVEFORMATEX)&wfxSilence;
        dsbd.lpMixBins = &MixBins;

        MixBins.dwMixBinCount = DSMIXBIN_ASSIGNMENT_MAX;
        MixBins.lpMixBinVolumePairs = MixBinVolumePairs;

        for(i = 0; SUCCEEDED(hr) && (i < NUMELMS(m_apKeepAliveBuffers)); i++)
        {
            for(z = 0; z < DSMIXBIN_ASSIGNMENT_MAX; z++)
            {
                MixBinVolumePairs[z].dwMixBin = (i * DSMIXBIN_ASSIGNMENT_MAX) + z;
            }

            if(DSMIXBIN_SUBMIX == MixBinVolumePairs[DSMIXBIN_ASSIGNMENT_MAX - 1].dwMixBin)
            {
                MixBins.dwMixBinCount--;
            }

            hr = CreateSoundBuffer(&dsbd, &m_apKeepAliveBuffers[i], NULL);

            if(SUCCEEDED(hr))
            {
                hr = m_apKeepAliveBuffers[i]->SetBufferData((LPVOID)asSilence, sizeof(asSilence));
            }

            if(SUCCEEDED(hr))
            {
                hr = m_apKeepAliveBuffers[i]->Play(0, 0, DSBPLAY_LOOPING);
            }
        }
    }

    return hr;
}

// Address: 0x0019E64D
// Status: matching
HRESULT CDirectSound::GetCaps(DSCAPS *pdsc)
{
    HRESULT hr;

    ENTER_EXTERNAL_METHOD();

    hr = m_pDevice->GetCaps(&pdsc->dwFree2DBuffers, &pdsc->dwFree3DBuffers, &pdsc->dwFreeBufferSGEs);

    if(SUCCEEDED(hr))
    {
        pdsc->dwMemoryAllocated = g_dwDirectSoundPoolMemoryUsage + g_dwDirectSoundPhysicalMemoryUsage;
    }

    return hr;
}

// Address: 0x001A0B2B
// Status: matching
HRESULT CDirectSound::CreateSoundBuffer(LPCDSBUFFERDESC pdsbd, LPDIRECTSOUNDBUFFER *ppBuffer, LPUNKNOWN pControllingUnknown)
{
    CDirectSoundBuffer *pBuffer;
    HRESULT hr;

    ENTER_EXTERNAL_METHOD();

    hr = HRFROMP(pBuffer = NEW(CDirectSoundBuffer(this)));

    if(SUCCEEDED(hr))
    {
        hr = pBuffer->Initialize(pdsbd);
    }

    if(SUCCEEDED(hr))
    {
        *ppBuffer = pBuffer;
    }
    else
    {
        RELEASE(pBuffer);
    }

    return hr;
}

// Address: 0x001A0BC7
// Status: matching
// DirectSound::CDirectSoundBufferSettings::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0019E6BD
// Status: matching
HRESULT CDirectSound::GetSpeakerConfig(LPDWORD pdwSpeakerConfig)
{
    *pdwSpeakerConfig = m_pSettings->m_dwSpeakerConfig & ~DSSPEAKER_DISABLE_AC3;

    return DS_OK;
}

// Address: 0x0019E6D7
// Status: matching
HRESULT CDirectSound::DownloadEffectsImage(LPCVOID pvImageBuffer, DWORD dwImageSize, LPCDSEFFECTIMAGELOC pImageLoc, LPDSEFFECTIMAGEDESC *ppImageDesc)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->SetEffectImageLocations(pImageLoc);

    return m_pDevice->DownloadEffectsImage(pvImageBuffer, dwImageSize, ppImageDesc);
}

// Address: 0x0019E73B
// Status: matching
HRESULT CDirectSound::SetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPCVOID pvData, DWORD dwDataSize, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return m_pDevice->SetEffectData(dwEffectIndex, dwOffset, pvData, dwDataSize, dwFlags);
}

// Address: 0x0019E79D
// Status: matching
HRESULT CDirectSound::GetEffectData(DWORD dwEffectIndex, DWORD dwOffset, LPVOID pvData, DWORD dwDataSize)
{
    ENTER_EXTERNAL_METHOD();

    return m_pDevice->GetEffectData(dwEffectIndex, dwOffset, pvData, dwDataSize);
}

// Address: 0x001A016E
// Status: matching
HRESULT CDirectSound::SetAllParameters(LPCDS3DLISTENER pParams, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->m_3dParams.HrtfParams.vPosition.x = NormalizeFloat(pParams->vPosition.x);
    m_pSettings->m_3dParams.HrtfParams.vPosition.y = NormalizeFloat(pParams->vPosition.y);
    m_pSettings->m_3dParams.HrtfParams.vPosition.z = NormalizeFloat(pParams->vPosition.z);

    m_pSettings->m_3dParams.HrtfParams.vVelocity.x = NormalizeFloat(pParams->vVelocity.x);
    m_pSettings->m_3dParams.HrtfParams.vVelocity.y = NormalizeFloat(pParams->vVelocity.y);
    m_pSettings->m_3dParams.HrtfParams.vVelocity.z = NormalizeFloat(pParams->vVelocity.z);

    m_pSettings->m_3dParams.HrtfParams.vOrientFront.x = NormalizeFloat(pParams->vOrientFront.x);
    m_pSettings->m_3dParams.HrtfParams.vOrientFront.y = NormalizeFloat(pParams->vOrientFront.y);
    m_pSettings->m_3dParams.HrtfParams.vOrientFront.z = NormalizeFloat(pParams->vOrientFront.z);

    m_pSettings->m_3dParams.HrtfParams.vOrientTop.x = NormalizeFloat(pParams->vOrientTop.x);
    m_pSettings->m_3dParams.HrtfParams.vOrientTop.y = NormalizeFloat(pParams->vOrientTop.y);
    m_pSettings->m_3dParams.HrtfParams.vOrientTop.z = NormalizeFloat(pParams->vOrientTop.z);

    m_pSettings->m_3dParams.HrtfParams.flDistanceFactor = NormalizeFloat(pParams->flDistanceFactor);
    m_pSettings->m_3dParams.HrtfParams.flRolloffFactor = NormalizeFloat(pParams->flRolloffFactor);
    m_pSettings->m_3dParams.HrtfParams.flDopplerFactor = NormalizeFloat(pParams->flDopplerFactor);

    m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_MASK;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x001A0254
// Status: matching
HRESULT CDirectSound::SetDistanceFactor(FLOAT flDistanceFactor, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->m_3dParams.HrtfParams.flDistanceFactor = NormalizeFloat(flDistanceFactor);

    m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_DISTANCEFACTOR;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x001A02B6
// Status: matching
HRESULT CDirectSound::SetDopplerFactor(FLOAT flDopplerFactor, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->m_3dParams.HrtfParams.flDopplerFactor = NormalizeFloat(flDopplerFactor);

    m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_DOPPLERFACTOR;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x001A0318
// Status: matching
HRESULT CDirectSound::SetRolloffFactor(FLOAT flRolloffFactor, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->m_3dParams.HrtfParams.flRolloffFactor = NormalizeFloat(flRolloffFactor);

    m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_ROLLOFFFACTOR;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x001A037A
// Status: matching
HRESULT CDirectSound::SetOrientation(FLOAT xFront, FLOAT yFront, FLOAT zFront, FLOAT xTop, FLOAT yTop, FLOAT zTop, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->m_3dParams.HrtfParams.vOrientFront.x = NormalizeFloat(xFront);
    m_pSettings->m_3dParams.HrtfParams.vOrientFront.y = NormalizeFloat(yFront);
    m_pSettings->m_3dParams.HrtfParams.vOrientFront.z = NormalizeFloat(zFront);

    m_pSettings->m_3dParams.HrtfParams.vOrientTop.x = NormalizeFloat(xTop);
    m_pSettings->m_3dParams.HrtfParams.vOrientTop.y = NormalizeFloat(yTop);
    m_pSettings->m_3dParams.HrtfParams.vOrientTop.z = NormalizeFloat(zTop);

    m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_ORIENTATION;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x001A040A
// Status: matching
HRESULT CDirectSound::SetPosition(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->m_3dParams.HrtfParams.vPosition.x = NormalizeFloat(x);
    m_pSettings->m_3dParams.HrtfParams.vPosition.y = NormalizeFloat(y);
    m_pSettings->m_3dParams.HrtfParams.vPosition.z = NormalizeFloat(z);

    m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_POSITION;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x001A0480
// Status: matching
HRESULT CDirectSound::SetVelocity(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    m_pSettings->m_3dParams.HrtfParams.vVelocity.x = NormalizeFloat(x);
    m_pSettings->m_3dParams.HrtfParams.vVelocity.y = NormalizeFloat(y);
    m_pSettings->m_3dParams.HrtfParams.vVelocity.z = NormalizeFloat(z);

    m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_VELOCITY;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x001A04F6
// Status: matching
HRESULT CDirectSound::SetI3DL2Listener(LPCDSI3DL2LISTENER pParams, DWORD dwFlags)
{
    HRESULT hr = DS_OK;

    ENTER_EXTERNAL_METHOD();

    if(DSFX_IMAGELOC_UNUSED == m_pSettings->m_EffectLocations.dwI3DL2ReverbIndex)
    {
        hr = DSERR_INVALIDCALL;
    }

    if(SUCCEEDED(hr))
    {
        m_pSettings->m_3dParams.I3dl2Params.lRoom = pParams->lRoom;
        m_pSettings->m_3dParams.I3dl2Params.lRoomHF = pParams->lRoomHF;
        m_pSettings->m_3dParams.I3dl2Params.flRoomRolloffFactor = NormalizeFloat(pParams->flRoomRolloffFactor);
        m_pSettings->m_3dParams.I3dl2Params.flDecayTime = NormalizeFloat(pParams->flDecayTime);
        m_pSettings->m_3dParams.I3dl2Params.flDecayHFRatio = NormalizeFloat(pParams->flDecayHFRatio);
        m_pSettings->m_3dParams.I3dl2Params.lReflections = pParams->lReflections;
        m_pSettings->m_3dParams.I3dl2Params.flReflectionsDelay = NormalizeFloat(pParams->flReflectionsDelay);
        m_pSettings->m_3dParams.I3dl2Params.lReverb = pParams->lReverb;
        m_pSettings->m_3dParams.I3dl2Params.flReverbDelay = NormalizeFloat(pParams->flReverbDelay);
        m_pSettings->m_3dParams.I3dl2Params.flDiffusion = NormalizeFloat(pParams->flDiffusion);
        m_pSettings->m_3dParams.I3dl2Params.flDensity = NormalizeFloat(pParams->flDensity);
        m_pSettings->m_3dParams.I3dl2Params.flHFReference = NormalizeFloat(pParams->flHFReference);

        m_pSettings->m_3dParams.dwParameterMask |= DS3DPARAM_LISTENER_I3DL2;

        if(!(dwFlags & DS3D_DEFERRED))
        {
            CommitDeferredSettings();
        }
    }

    return hr;
}

// Address: 0x0019F2A4
// Status: matching
HRESULT CDirectSound::CommitDeferredSettings(void)
{
    DWORD dwParameterMask;
    LIST_ENTRY *pleVoice;

    ENTER_EXTERNAL_METHOD();

    dwParameterMask = m_pDevice->Commit3dSettings();

    for(pleVoice = m_lst3dVoices.Flink; pleVoice != &m_lst3dVoices; pleVoice = pleVoice->Flink)
    {
        CONTAINING_RECORD(pleVoice, CDirectSoundVoice, m_le3dVoice)->CommitDeferredSettings();
    }

    m_pSettings->m_3dParams.dwParameterMask &= ~dwParameterMask;

    return DS_OK;
}

// Address: 0x0019E7FC
// Status: matching
void CDirectSound::DoWork(void)
{
    ENTER_EXTERNAL_METHOD_VOID();

    m_pDevice->DoWork();
}

CDirectSoundVoiceSettings::CDirectSoundVoiceSettings(void)
{
}

// Address: 0x001A05F2
// Status: matching
CDirectSoundVoiceSettings::~CDirectSoundVoiceSettings(void)
{
    if(m_pMixinBuffer)
    {
        SetOutputBuffer(NULL);
    }

    MEMFREE(m_p3dParams);
}

// Address: 0x001A062A
// Status: matching
HRESULT CDirectSoundVoiceSettings::Initialize(DWORD dwFlags, LPCWAVEFORMATEX pwfxFormat, LPCDSMIXBINS pMixBins)
{
    HRESULT hr = DS_OK;
    BOOL fSetMixBins;

    m_dwFlags = dwFlags;

    if(m_dwFlags & DSBCAPS_SUBMIXMASK)
    {
        m_dwHeadroom = DSBHEADROOM_DEFAULT_SUBMIX;
    }
    else if(m_dwFlags & DSBCAPS_CTRL3D)
    {
        m_dwHeadroom = DSBHEADROOM_DEFAULT_3D;
    }
    else
    {
        m_dwHeadroom = DSBHEADROOM_DEFAULT_2D;
    }

    fSetMixBins = SetFormat(pwfxFormat, !pMixBins);

    if(!fSetMixBins)
    {
        SetMixBins(pMixBins);
    }

    SetVolume(DSBVOLUME_MAX);

    if(m_dwFlags & DSBCAPS_CTRL3D)
    {
        hr = HRFROMP(m_p3dParams = MEMALLOC_NOINIT(DS3DSOURCEPARAMS, 1));

        if(SUCCEEDED(hr))
        {
            m_p3dParams->HrtfParams = DirectSoundDefault3DBuffer;
            m_p3dParams->I3dl2Params = DirectSoundDefaultI3DL2Buffer;
            m_p3dParams->dwParameterMask = DS3DPARAM_BUFFER_MASK;
        }
    }

    return hr;
}

// Address: 0x0019F320
// Status: matching
BOOL CDirectSoundVoiceSettings::SetFormat(LPCWAVEFORMATEX pwfxFormat, BOOL fAllowMixBins)
{
    BOOL fSetMixBins = FALSE;
    DWORD dwChannelMask;
    DSMIXBINS MixBins;
    DSMIXBINVOLUMEPAIR MixBinVolumePairs[DSMIXBIN_ASSIGNMENT_MAX];

    if(dwChannelMask = WaveFormat::CreateInternalFormat(&m_fmt, pwfxFormat))
    {
        if(!(m_dwFlags & DSBCAPS_CTRL3D) && fAllowMixBins)
        {
            MixBins.dwMixBinCount = 0;
            MixBins.lpMixBinVolumePairs = MixBinVolumePairs;

            while(dwChannelMask && (MixBins.dwMixBinCount < DSMIXBIN_ASSIGNMENT_MAX))
            {
                MixBinVolumePairs[MixBins.dwMixBinCount].dwMixBin = Math::lsb(dwChannelMask);
                MixBinVolumePairs[MixBins.dwMixBinCount].lVolume = 0;

                MixBins.dwMixBinCount++;

                dwChannelMask &= ~(1UL << MixBinVolumePairs[MixBins.dwMixBinCount].dwMixBin);
            }

            SetMixBins(&MixBins);

            fSetMixBins = TRUE;
        }
    }

    m_lPitch = XAudioCalculatePitch(m_fmt.nSamplesPerSec);

    return fSetMixBins;
}

// Address: 0x0019E82D
// Status: matching
void CDirectSoundVoiceSettings::SetMixBins(LPCDSMIXBINS pMixBins)
{
    static const LPCDSMIXBINS apDefaultMixBins[] =
    {
        &DirectSoundDefaultMixBins_Mono,
        &DirectSoundDefaultMixBins_Stereo,
        &DirectSoundDefaultMixBins_4Channel,
        &DirectSoundDefaultMixBins_6Channel,
    };

    if(!pMixBins)
    {
        if(m_dwFlags & DSBCAPS_CTRL3D)
        {
            pMixBins = &DirectSoundDefaultMixBins_3D;
        }
        else
        {
            pMixBins = apDefaultMixBins[m_fmt.nChannels / 2];
        }
    }

    for(m_dwMixBinCount = 0; m_dwMixBinCount < (BYTE)pMixBins->dwMixBinCount; m_dwMixBinCount++)
    {
        m_abMixBins[m_dwMixBinCount] = (BYTE)pMixBins->lpMixBinVolumePairs[m_dwMixBinCount].dwMixBin;
        m_alMixBinVolumes[m_abMixBins[m_dwMixBinCount]] = pMixBins->lpMixBinVolumePairs[m_dwMixBinCount].lVolume;
    }

    if(m_pMixinBuffer)
    {
        m_abMixBins[m_dwMixBinCount] = (BYTE)m_pMixinBuffer->m_pSettings->m_dwInputMixBin;
        m_dwMixBinCount++;
    }
}

// Address: 0x0019F39C
// Status: matching
void CDirectSoundVoiceSettings::SetOutputBuffer(CDirectSoundBuffer *pMixinBuffer)
{
    DWORD dwMixBin;

    if(m_pMixinBuffer)
    {
        m_dwMixBinCount--;

        RELEASE(m_pMixinBuffer);
    }

    if(m_pMixinBuffer = ADDREF(pMixinBuffer))
    {
        dwMixBin = m_pMixinBuffer->m_pSettings->m_dwInputMixBin;

        m_dwMixBinCount = 1;
        m_abMixBins[0] = (BYTE)dwMixBin;
    }
}

// Address: 0x0019F3E3
// Status: matching
CDirectSoundVoice::CDirectSoundVoice(CDirectSound *pDirectSound)
{
    InitializeListHead(&m_le3dVoice);

    m_pDirectSound = ADDREF(pDirectSound);
}

// Address: 0x0019E8A7
// Status: matching
CDirectSoundVoice::~CDirectSoundVoice(void)
{
    RemoveEntryList(&m_le3dVoice);

    RELEASE(m_pVoice);
    RELEASE(m_pSettings);
    RELEASE(m_pDirectSound);
}

// Address: 0x0019F428
// Status: matching
void CDirectSoundVoice::Initialize(CMcpxVoiceClient *pVoice, CDirectSoundVoiceSettings *pSettings)
{
    m_pVoice = ADDREF(pVoice);
    m_pSettings = ADDREF(pSettings);

    if(m_pSettings->m_dwFlags & DSBCAPS_CTRL3D)
    {
        InsertTailList(&m_pDirectSound->m_lst3dVoices, &m_le3dVoice);
    }
}

// Address: 0x0019F467
// Status: matching
HRESULT CDirectSoundVoice::SetFrequency(DWORD dwFrequency)
{
    if(!dwFrequency)
    {
        dwFrequency = m_pSettings->m_fmt.nSamplesPerSec;
    }

    return SetPitch(XAudioCalculatePitch(dwFrequency));
}

// Address: 0x0019E8F4
// Status: matching
HRESULT CDirectSoundVoice::SetPitch(LONG lPitch)
{
    m_pSettings->m_lPitch = lPitch;

    return m_pVoice->SetPitch();
}

// Address: 0x0019E90D
// Status: matching
HRESULT CDirectSoundVoice::SetVolume(LONG lVolume)
{
    m_pSettings->m_lVolume = lVolume - m_pSettings->m_dwHeadroom;

    return m_pVoice->SetVolume();
}

// Address: 0x0019E929
// Status: matching
HRESULT CDirectSoundVoice::SetLFO(LPCDSLFODESC pLFODesc)
{
    return m_pVoice->SetLFO(pLFODesc);
}

// Address: 0x0019E93C
// Status: matching
HRESULT CDirectSoundVoice::SetEG(LPCDSENVELOPEDESC pEnvelopeDesc)
{
    return m_pVoice->SetEG(pEnvelopeDesc);
}

// Address: 0x0019E94F
// Status: matching
HRESULT CDirectSoundVoice::SetFilter(LPCDSFILTERDESC pFilterDesc)
{
    return m_pVoice->SetFilter(pFilterDesc);
}

// Address: 0x0019E962
// Status: matching
HRESULT CDirectSoundVoice::SetHeadroom(DWORD dwHeadroom)
{
    m_pSettings->SetHeadroom(dwHeadroom);

    return m_pVoice->SetVolume();
}

// Address: 0x0019E985
// Status: matching
HRESULT CDirectSoundVoice::SetMixBins(LPCDSMIXBINS pMixBins)
{
    m_pSettings->SetMixBins(pMixBins);

    return m_pVoice->SetMixBins();
}

// Address: 0x0019F48B
// Status: matching
HRESULT CDirectSoundVoice::SetAllParameters(LPCDS3DBUFFER pParams, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.vPosition.x = NormalizeFloat(pParams->vPosition.x);
    m_pSettings->m_p3dParams->HrtfParams.vPosition.y = NormalizeFloat(pParams->vPosition.y);
    m_pSettings->m_p3dParams->HrtfParams.vPosition.z = NormalizeFloat(pParams->vPosition.z);

    m_pSettings->m_p3dParams->HrtfParams.vVelocity.x = NormalizeFloat(pParams->vVelocity.x);
    m_pSettings->m_p3dParams->HrtfParams.vVelocity.y = NormalizeFloat(pParams->vVelocity.y);
    m_pSettings->m_p3dParams->HrtfParams.vVelocity.z = NormalizeFloat(pParams->vVelocity.z);

    m_pSettings->m_p3dParams->HrtfParams.dwInsideConeAngle = pParams->dwInsideConeAngle;
    m_pSettings->m_p3dParams->HrtfParams.dwOutsideConeAngle = pParams->dwOutsideConeAngle;

    m_pSettings->m_p3dParams->HrtfParams.vConeOrientation.x = NormalizeFloat(pParams->vConeOrientation.x);
    m_pSettings->m_p3dParams->HrtfParams.vConeOrientation.y = NormalizeFloat(pParams->vConeOrientation.y);
    m_pSettings->m_p3dParams->HrtfParams.vConeOrientation.z = NormalizeFloat(pParams->vConeOrientation.z);

    m_pSettings->m_p3dParams->HrtfParams.lConeOutsideVolume = pParams->lConeOutsideVolume;

    m_pSettings->m_p3dParams->HrtfParams.flMinDistance = NormalizeFloat(pParams->flMinDistance);
    m_pSettings->m_p3dParams->HrtfParams.flMaxDistance = NormalizeFloat(pParams->flMaxDistance);

    m_pSettings->m_p3dParams->HrtfParams.dwMode = pParams->dwMode;

    m_pSettings->m_p3dParams->HrtfParams.flDistanceFactor = NormalizeFloat(pParams->flDistanceFactor);
    m_pSettings->m_p3dParams->HrtfParams.flRolloffFactor = NormalizeFloat(pParams->flRolloffFactor);
    m_pSettings->m_p3dParams->HrtfParams.flDopplerFactor = NormalizeFloat(pParams->flDopplerFactor);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_MASK;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F5C2
// Status: matching
HRESULT CDirectSoundVoice::SetConeAngles(DWORD dwInside, DWORD dwOutside, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.dwInsideConeAngle = dwInside;
    m_pSettings->m_p3dParams->HrtfParams.dwOutsideConeAngle = dwOutside;

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_CONEANGLES;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F605
// Status: matching
HRESULT CDirectSoundVoice::SetConeOrientation(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.vConeOrientation.x = NormalizeFloat(x);
    m_pSettings->m_p3dParams->HrtfParams.vConeOrientation.y = NormalizeFloat(y);
    m_pSettings->m_p3dParams->HrtfParams.vConeOrientation.z = NormalizeFloat(z);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_CONEORIENTATION;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F657
// Status: matching
HRESULT CDirectSoundVoice::SetConeOutsideVolume(LONG lVolume, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.lConeOutsideVolume = lVolume;

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_CONEOUTSIDEVOLUME;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F68A
// Status: matching
HRESULT CDirectSoundVoice::SetMaxDistance(FLOAT flMaxDistance, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.flMaxDistance = NormalizeFloat(flMaxDistance);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_MAXDISTANCE;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F6BD
// Status: matching
HRESULT CDirectSoundVoice::SetMinDistance(FLOAT flMinDistance, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.flMinDistance = NormalizeFloat(flMinDistance);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_MINDISTANCE;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F6F0
// Status: matching
HRESULT CDirectSoundVoice::SetMode(DWORD dwMode, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.dwMode = dwMode;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F716
// Status: matching
HRESULT CDirectSoundVoice::SetPosition(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.vPosition.x = NormalizeFloat(x);
    m_pSettings->m_p3dParams->HrtfParams.vPosition.y = NormalizeFloat(y);
    m_pSettings->m_p3dParams->HrtfParams.vPosition.z = NormalizeFloat(z);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_POSITION;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F768
// Status: matching
HRESULT CDirectSoundVoice::SetVelocity(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.vVelocity.x = NormalizeFloat(x);
    m_pSettings->m_p3dParams->HrtfParams.vVelocity.y = NormalizeFloat(y);
    m_pSettings->m_p3dParams->HrtfParams.vVelocity.z = NormalizeFloat(z);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_VELOCITY;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F7BA
// Status: matching
HRESULT CDirectSoundVoice::SetDistanceFactor(FLOAT flDistanceFactor, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.flDistanceFactor = NormalizeFloat(flDistanceFactor);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_DISTANCEFACTOR;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F7ED
// Status: matching
HRESULT CDirectSoundVoice::SetDopplerFactor(FLOAT flDopplerFactor, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.flDopplerFactor = NormalizeFloat(flDopplerFactor);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_DOPPLERFACTOR;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F820
// Status: matching
HRESULT CDirectSoundVoice::SetRolloffFactor(FLOAT flRolloffFactor, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->HrtfParams.flRolloffFactor = NormalizeFloat(flRolloffFactor);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_ROLLOFFFACTOR;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019F853
// Status: matching
HRESULT CDirectSoundVoice::SetI3DL2Source(LPCDSI3DL2BUFFER pParams, DWORD dwFlags)
{
    m_pSettings->m_p3dParams->I3dl2Params.lDirect = pParams->lDirect;
    m_pSettings->m_p3dParams->I3dl2Params.lDirectHF = pParams->lDirectHF;
    m_pSettings->m_p3dParams->I3dl2Params.lRoom = pParams->lRoom;
    m_pSettings->m_p3dParams->I3dl2Params.lRoomHF = pParams->lRoomHF;
    m_pSettings->m_p3dParams->I3dl2Params.flRoomRolloffFactor = NormalizeFloat(pParams->flRoomRolloffFactor);

    m_pSettings->m_p3dParams->I3dl2Params.Obstruction.lHFLevel = pParams->Obstruction.lHFLevel;
    m_pSettings->m_p3dParams->I3dl2Params.Obstruction.flLFRatio = NormalizeFloat(pParams->Obstruction.flLFRatio);

    m_pSettings->m_p3dParams->I3dl2Params.Occlusion.lHFLevel = pParams->Occlusion.lHFLevel;
    m_pSettings->m_p3dParams->I3dl2Params.Occlusion.flLFRatio = NormalizeFloat(pParams->Occlusion.flLFRatio);

    m_pSettings->m_p3dParams->dwParameterMask |= DS3DPARAM_BUFFER_I3DL2;

    if(!(dwFlags & DS3D_DEFERRED))
    {
        CommitDeferredSettings();
    }

    return DS_OK;
}

// Address: 0x0019E9A2
// Status: matching
HRESULT CDirectSoundVoice::CommitDeferredSettings(void)
{
    DWORD dwParameterMask;

    m_pSettings->m_p3dParams->dwParameterMask |= m_pDirectSound->m_pSettings->m_3dParams.dwParameterMask;

    dwParameterMask = m_pVoice->Commit3dSettings();

    m_pSettings->m_p3dParams->dwParameterMask &= ~dwParameterMask;

    return DS_OK;
}

CDirectSoundBufferSettings::CDirectSoundBufferSettings(void)
{
}

// Address: 0x001A09B9
// Status: matching
CDirectSoundBufferSettings::~CDirectSoundBufferSettings(void)
{
    SetBufferData(NULL, 0);

    SetNotificationPositions(0, NULL);
}

// Address: 0x001A09DE
// Status: matching
HRESULT CDirectSoundBufferSettings::Initialize(LPCDSBUFFERDESC pdsbd)
{
    HRESULT hr;

    hr = CDirectSoundVoiceSettings::Initialize(pdsbd->dwFlags, (pdsbd->dwFlags & DSBCAPS_SUBMIXMASK) ? &m_wfxMixDest : pdsbd->lpwfxFormat, pdsbd->lpMixBins);

    if(SUCCEEDED(hr))
    {
        if(pdsbd->dwFlags & DSBCAPS_FXIN)
        {
            m_dwInputMixBin = pdsbd->dwInputMixBin;
        }
        else if(pdsbd->dwFlags & DSBCAPS_MIXIN)
        {
            m_dwInputMixBin = DSMIXBIN_SUBMIX;
        }
    }

    if(SUCCEEDED(hr))
    {
        if(pdsbd->dwBufferBytes)
        {
            hr = SetBufferData(NULL, pdsbd->dwBufferBytes);
        }
    }

    return hr;
}

// Address: 0x001A06E4
// Status: matching
HRESULT CDirectSoundBufferSettings::SetBufferData(LPVOID pvBufferData, DWORD dwBufferBytes)
{
    HRESULT hr = DS_OK;

    if(m_dwFlags & DSBCAPS_APPALLOCBUFFER)
    {
        m_pvBufferData = NULL;
    }
    else
    {
        MEMFREE(m_pvBufferData);
    }

    if(m_dwBufferSize = dwBufferBytes)
    {
        if(pvBufferData)
        {
            m_dwFlags |= DSBCAPS_APPALLOCBUFFER;

            m_pvBufferData = pvBufferData;
        }
        else
        {
            m_dwFlags &= ~DSBCAPS_APPALLOCBUFFER;

            hr = HRFROMP(m_pvBufferData = MEMALLOC_NOINIT(BYTE, m_dwBufferSize));
        }
    }

    SetPlayRegion(0, m_dwBufferSize);

    return hr;
}

// Address: 0x0019F902
// Status: matching
void CDirectSoundBufferSettings::SetPlayRegion(DWORD dwPlayStart, DWORD dwPlayLength)
{
    m_dwPlayStart = dwPlayStart;
    m_dwPlayLength = dwPlayLength;

    SetLoopRegion(0, dwPlayLength);
}

void CDirectSoundBufferSettings::SetLoopRegion(DWORD dwLoopStart, DWORD dwLoopLength)
{
    m_dwLoopStart = dwLoopStart;
    m_dwLoopLength = dwLoopLength;
}

// Address: 0x0019E9DB
// Status: matching
HRESULT CDirectSoundBufferSettings::SetNotificationPositions(DWORD dwNotifyCount, LPCDSBPOSITIONNOTIFY paNotifies)
{
    HRESULT hr = DS_OK;
    DWORD i = 0;
    DSBPOSITIONNOTIFY NotifyT;

    MEMFREE(m_paNotifies);

    m_dwNotifyCount = dwNotifyCount;

    if(dwNotifyCount)
    {
        hr = HRFROMP(m_paNotifies = MEMALLOC_NOINIT(DSBPOSITIONNOTIFY, dwNotifyCount));

        if(SUCCEEDED(hr))
        {
            CopyMemory(m_paNotifies, paNotifies, sizeof(*paNotifies) * dwNotifyCount);
        }

        if(SUCCEEDED(hr))
        {
            while(i < m_dwNotifyCount - 1)
            {
                if(m_paNotifies[i].dwOffset > m_paNotifies[i + 1].dwOffset)
                {
                    NotifyT = m_paNotifies[i];
                    m_paNotifies[i] = m_paNotifies[i + 1];
                    m_paNotifies[i + 1] = NotifyT;

                    i = 0;
                }
                else
                {
                    i++;
                }
            }
        }
    }

    return hr;
}

// Address: 0x0019F926
// Status: matching
CDirectSoundBuffer::CDirectSoundBuffer(CDirectSound *pDirectSound)
    : CDirectSoundVoice(pDirectSound)
{
}

// Address: 0x0019EAB0
// Status: matching
CDirectSoundBuffer::~CDirectSoundBuffer(void)
{
    RELEASE(m_pBuffer);
    RELEASE(m_pSettings);
}

// Address: 0x0019EAE3
// Status: matching
DWORD CDirectSoundBuffer::Release(void)
{
    ENTER_EXTERNAL_METHOD();

    return CRefCount::Release();
}

// Address: 0x0019F93E
// Status: matching
// DirectSound::CDirectSoundBuffer::`scalar_deleting_destructor', generated with the vtable.

// Address: 0x0019F959
// Status: matching
HRESULT CDirectSoundBuffer::SetFrequency(DWORD dwFrequency)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetFrequency(dwFrequency);
}

// Address: 0x0019F9A7
// Status: matching
HRESULT CDirectSoundBuffer::SetAllParameters(LPCDS3DBUFFER pds3db, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetAllParameters(pds3db, dwFlags);
}

// Address: 0x0019F9F9
// Status: matching
HRESULT CDirectSoundBuffer::SetConeAngles(DWORD dwInside, DWORD dwOutside, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetConeAngles(dwInside, dwOutside, dwFlags);
}

// Address: 0x0019FA4F
// Status: matching
HRESULT CDirectSoundBuffer::SetConeOrientation(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetConeOrientation(x, y, z, dwFlags);
}

// Address: 0x0019FAB6
// Status: matching
HRESULT CDirectSoundBuffer::SetConeOutsideVolume(LONG lVolume, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetConeOutsideVolume(lVolume, dwFlags);
}

// Address: 0x0019FB08
// Status: matching
HRESULT CDirectSoundBuffer::SetMaxDistance(FLOAT flMaxDistance, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetMaxDistance(flMaxDistance, dwFlags);
}

// Address: 0x0019FB5E
// Status: matching
HRESULT CDirectSoundBuffer::SetMinDistance(FLOAT flMinDistance, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetMinDistance(flMinDistance, dwFlags);
}

// Address: 0x0019FBB4
// Status: matching
HRESULT CDirectSoundBuffer::SetMode(DWORD dwMode, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetMode(dwMode, dwFlags);
}

// Address: 0x0019FC06
// Status: matching
HRESULT CDirectSoundBuffer::SetPosition(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetPosition(x, y, z, dwFlags);
}

// Address: 0x0019FC6D
// Status: matching
HRESULT CDirectSoundBuffer::SetVelocity(FLOAT x, FLOAT y, FLOAT z, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetVelocity(x, y, z, dwFlags);
}

// Address: 0x0019FCD4
// Status: matching
HRESULT CDirectSoundBuffer::SetDistanceFactor(FLOAT flDistanceFactor, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetDistanceFactor(flDistanceFactor, dwFlags);
}

// Address: 0x0019FD2A
// Status: matching
HRESULT CDirectSoundBuffer::SetDopplerFactor(FLOAT flDopplerFactor, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetDopplerFactor(flDopplerFactor, dwFlags);
}

// Address: 0x0019FD80
// Status: matching
HRESULT CDirectSoundBuffer::SetRolloffFactor(FLOAT flRolloffFactor, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetRolloffFactor(flRolloffFactor, dwFlags);
}

// Address: 0x0019FDD6
// Status: matching
HRESULT CDirectSoundBuffer::SetI3DL2Source(LPCDSI3DL2BUFFER pds3db, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return CDirectSoundVoice::SetI3DL2Source(pds3db, dwFlags);
}

// Address: 0x001A0A43
// Status: matching
HRESULT CDirectSoundBuffer::Initialize(LPCDSBUFFERDESC pdsbd)
{
    HRESULT hr;

    ENTER_EXTERNAL_METHOD();

    hr = HRFROMP(m_pSettings = NEW(CDirectSoundBufferSettings));

    if(SUCCEEDED(hr))
    {
        hr = m_pSettings->Initialize(pdsbd);
    }

    if(SUCCEEDED(hr))
    {
        hr = HRFROMP(m_pBuffer = NEW(CMcpxBuffer(m_pDirectSound->m_pDevice, m_pSettings)));
    }

    if(SUCCEEDED(hr))
    {
        hr = m_pBuffer->Initialize();
    }

    if(SUCCEEDED(hr))
    {
        CDirectSoundVoice::Initialize(m_pBuffer, m_pSettings);
    }

    return hr;
}

// Address: 0x001A0770
// Status: matching
HRESULT CDirectSoundBuffer::SetBufferData(LPVOID pvBufferData, DWORD dwBufferBytes)
{
    const BOOL fChanging = pvBufferData || dwBufferBytes;
    HRESULT hr = DS_OK;

    ENTER_EXTERNAL_METHOD();

    if((pvBufferData != m_pSettings->m_pvBufferData) || (dwBufferBytes != m_pSettings->m_dwBufferSize))
    {
        hr = m_pBuffer->ReleaseBufferData(fChanging);

        if(SUCCEEDED(hr))
        {
            hr = m_pSettings->SetBufferData(pvBufferData, dwBufferBytes);
        }

        if(SUCCEEDED(hr) && fChanging)
        {
            hr = m_pBuffer->SetBufferData();
        }
    }

    return hr;
}

// Address: 0x0019EB2D
// Status: matching
HRESULT CDirectSoundBuffer::Play(DWORD dwReserved1, DWORD dwReserved2, DWORD dwFlags)
{
    ENTER_EXTERNAL_METHOD();

    return m_pBuffer->Play(dwFlags);
}

// Address: 0x0019EB7E
// Status: matching
HRESULT CDirectSoundBuffer::Stop(void)
{
    ENTER_EXTERNAL_METHOD();

    return m_pBuffer->Stop(0);
}

// Address: 0x0019EBCD
// Status: matching
HRESULT CDirectSoundBuffer::GetStatus(LPDWORD pdwStatus)
{
    ENTER_EXTERNAL_METHOD();

    return m_pBuffer->GetStatus(pdwStatus);
}

// Address: 0x0019EC1E
// Status: matching
HRESULT CDirectSoundBuffer::SetLoopRegion(DWORD dwLoopStart, DWORD dwLoopLength)
{
    HRESULT hr = DS_OK;

    ENTER_EXTERNAL_METHOD();

    if(dwLoopLength)
    {
        if(dwLoopStart + dwLoopLength > m_pSettings->m_dwPlayLength)
        {
            hr = DSERR_INVALIDCALL;
        }
    }
    else
    {
        dwLoopLength = m_pSettings->m_dwPlayLength - dwLoopStart;
    }

    if(SUCCEEDED(hr))
    {
        m_pSettings->SetLoopRegion(dwLoopStart, dwLoopLength);
    }

    if(SUCCEEDED(hr))
    {
        hr = m_pBuffer->SetLoopRegion();
    }

    return hr;
}

// Address: 0x0019ECA3
// Status: matching
HRESULT CDirectSoundBuffer::GetCurrentPosition(LPDWORD pdwPlayCursor, LPDWORD pdwWriteCursor)
{
    ENTER_EXTERNAL_METHOD();

    return m_pBuffer->GetCurrentPosition(pdwPlayCursor, pdwWriteCursor);
}

// Address: 0x0019ECF8
// Status: matching
HRESULT CDirectSoundBuffer::Lock(DWORD dwOffset, DWORD dwBytes, LPVOID *ppvAudioPtr1, LPDWORD pdwAudioBytes1, LPVOID *ppvAudioPtr2, LPDWORD pdwAudioBytes2, DWORD dwFlags)
{
    HRESULT hr = DS_OK;

    ENTER_EXTERNAL_METHOD();

    if(dwFlags & DSBLOCK_FROMWRITECURSOR)
    {
        hr = GetCurrentPosition(NULL, &dwOffset);
    }

    if(SUCCEEDED(hr))
    {
        if(dwFlags & DSBLOCK_ENTIREBUFFER)
        {
            dwBytes = m_pSettings->m_dwBufferSize;
        }
    }

    if(SUCCEEDED(hr))
    {
        *ppvAudioPtr1 = (BYTE *)m_pSettings->m_pvBufferData + dwOffset;
        *pdwAudioBytes1 = min(dwBytes, m_pSettings->m_dwBufferSize - dwOffset);

        if(ppvAudioPtr2 && pdwAudioBytes2)
        {
            if(*pdwAudioBytes1 < dwBytes)
            {
                *ppvAudioPtr2 = m_pSettings->m_pvBufferData;
                *pdwAudioBytes2 = dwBytes - *pdwAudioBytes1;
            }
            else
            {
                *ppvAudioPtr2 = NULL;
                *pdwAudioBytes2 = 0;
            }
        }
    }

    return hr;
}

// Address: 0x0019EDCE
// Status: matching
HRESULT CDirectSoundBuffer::SetCurrentPosition(DWORD dwPlayCursor)
{
    ENTER_EXTERNAL_METHOD();

    return m_pBuffer->SetCurrentPosition(dwPlayCursor);
}

// The first COMDAT copy of the settings reference helper (dsapi.h); the other
// objects of the library call this one.
// Address: 0x0019EE1F
// Status: matching
// Symbol: ?__AddRef@DirectSound@@YGPAVCDirectSoundSettings@1@PAV21@@Z
template CDirectSoundSettings *DirectSound::__AddRef<CDirectSoundSettings>(CDirectSoundSettings *p);

// Address: 0x0019EE34
// Status: matching
// Symbol: ??_GCRefCount@DirectSound@@UAEPAXI@Z
// CRefCount::`scalar deleting destructor', generated with the vtable. Folded with
// the one of CDirectSoundSettings, whose destructor is empty.

