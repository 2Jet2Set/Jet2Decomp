// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2000 Microsoft Corporation. All Rights Reserved.
   DirectSound wave format conversion, checked against the 4134 XBE. */
#include "dsoundi.h"

using namespace DirectSound;

// The shapes of an ADPCM block for one channel. The compiler reads the table itself, so no code refers to it.
struct ADPCMBLOCKSHAPE
{
    DWORD dwSamplesPerBlock;
    DWORD dwBitsPerSample;
    WORD wBytesPerBlock;
    WORD unused_0x0A;
};

// Address: 0x001B9F18
static const ADPCMBLOCKSHAPE g_aAdpcmBlockShapes[2] =
{
    { 64, 4, 36, 4 },
    { 64, 4, 36, 0 },
};

// Address: 0x001A4B2B
// Status: matching
void WaveFormat::PcmToInternalFormat(LPDSWAVEFORMAT pDest, LPCWAVEFORMATEX pSource)
{
    pDest->wFormatTag = WAVE_FORMAT_PCM;
    pDest->nChannels = (BYTE)pSource->nChannels;
    pDest->wBitsPerSample = (BYTE)pSource->wBitsPerSample;
    pDest->nSamplesPerSec = pSource->nSamplesPerSec;
    pDest->nBlockAlign = (BYTE)pSource->nBlockAlign;
}

// Address: 0x001A4B54
// Status: matching
void WaveFormat::AdpcmToInternalFormat(LPDSWAVEFORMAT pDest, LPCXBOXADPCMWAVEFORMAT pSource)
{
    pDest->wFormatTag = WAVE_FORMAT_XBOX_ADPCM;
    pDest->nChannels = (BYTE)pSource->wfx.nChannels;
    pDest->wBitsPerSample = (BYTE)g_aAdpcmBlockShapes[0].dwBitsPerSample;
    pDest->nSamplesPerSec = pSource->wfx.nSamplesPerSec;
    pDest->nBlockAlign = (BYTE)pSource->wfx.nBlockAlign;
}

// Address: 0x001A4B7B
// Status: matching
DWORD WaveFormat::ExtensibleToInternalFormat(LPDSWAVEFORMAT pDest, LPCWAVEFORMATEXTENSIBLE pSource)
{
    if(IsEqualGUID(pSource->SubFormat, KSDATAFORMAT_SUBTYPE_PCM))
    {
        PcmToInternalFormat(pDest, &pSource->Format);
    }
    else if(IsEqualGUID(pSource->SubFormat, KSDATAFORMAT_SUBTYPE_XBOX_ADPCM))
    {
        AdpcmToInternalFormat(pDest, (LPCXBOXADPCMWAVEFORMAT)&pSource->Format);
    }

    return pSource->dwChannelMask;
}

// Address: 0x001A4BC4
// Status: matching
DWORD WaveFormat::CreateInternalFormat(LPDSWAVEFORMAT pDest, LPCWAVEFORMATEX pSource)
{
    DWORD dwChannelMask = 0;

    switch(pSource->wFormatTag)
    {
        case WAVE_FORMAT_PCM:
            PcmToInternalFormat(pDest, pSource);
            break;

        case WAVE_FORMAT_XBOX_ADPCM:
            AdpcmToInternalFormat(pDest, (LPCXBOXADPCMWAVEFORMAT)pSource);
            break;

        case WAVE_FORMAT_EXTENSIBLE:
            dwChannelMask = ExtensibleToInternalFormat(pDest, (LPCWAVEFORMATEXTENSIBLE)pSource);
            break;

        default:
            break;
    }

    return dwChannelMask;
}
