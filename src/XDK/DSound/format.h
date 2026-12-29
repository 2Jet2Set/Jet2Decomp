/* Wave format conversion. */
#ifndef DSOUND_FORMAT_H
#define DSOUND_FORMAT_H

// One block of ADPCM, for each channel
#define XBOX_ADPCM_SAMPLES_PER_BLOCK 64

// The format as the library keeps it. The block alignment takes a DWORD.
typedef struct DSWAVEFORMAT
{
    WORD wFormatTag;
    BYTE nChannels;
    BYTE wBitsPerSample;
    DWORD nSamplesPerSec;
    DWORD nBlockAlign;
} DSWAVEFORMAT, *LPDSWAVEFORMAT;

namespace DirectSound
{
    namespace WaveFormat
    {
        void PcmToInternalFormat(LPDSWAVEFORMAT pDest, LPCWAVEFORMATEX pSource);
        void AdpcmToInternalFormat(LPDSWAVEFORMAT pDest, LPCXBOXADPCMWAVEFORMAT pSource);
        DWORD ExtensibleToInternalFormat(LPDSWAVEFORMAT pDest, LPCWAVEFORMATEXTENSIBLE pSource);
        DWORD CreateInternalFormat(LPDSWAVEFORMAT pDest, LPCWAVEFORMATEX pSource);
    }
}

#endif
