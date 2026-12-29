// CompileFlags: /O1giy /Ob2 /GF /Gz /Gy
/* Copyright (C) 2001 Microsoft Corporation. All Rights Reserved.
   Externally exposed DirectSound constants, with the
   values of the 4134 XBE. They are selectany, so the linker keeps only what is
   referenced and each is a section of its own, which the compiler writes in reverse.
   The writable globals are in dsapi.cpp. */
#include "segments.h"

#include <xtl.h>

#define NUMELMS(a) (sizeof(a) / sizeof((a)[0]))
#define DSGLOBAL const __declspec(selectany)

// Address: 0x001B9EBC
DSGLOBAL DSMIXBINVOLUMEPAIR DirectSoundDefaultMixBinVolumePairs_Mono[] = { DSMIXBINVOLUMEPAIRS_DEFAULT_MONO };
// Address: 0x001B9EAC
DSGLOBAL DSMIXBINVOLUMEPAIR DirectSoundDefaultMixBinVolumePairs_Stereo[] = { DSMIXBINVOLUMEPAIRS_DEFAULT_STEREO };
// Address: 0x001B9E8C
DSGLOBAL DSMIXBINVOLUMEPAIR DirectSoundDefaultMixBinVolumePairs_4Channel[] = { DSMIXBINVOLUMEPAIRS_DEFAULT_4CHANNEL };
// Address: 0x001B9E5C
DSGLOBAL DSMIXBINVOLUMEPAIR DirectSoundDefaultMixBinVolumePairs_6Channel[] = { DSMIXBINVOLUMEPAIRS_DEFAULT_6CHANNEL };
// Address: 0x001B9E3C
DSGLOBAL DSMIXBINVOLUMEPAIR DirectSoundRequiredMixBinVolumePairs_3D[] = { DSMIXBINVOLUMEPAIRS_REQUIRED_3D };
// Address: 0x001B9E14
DSGLOBAL DSMIXBINVOLUMEPAIR DirectSoundDefaultMixBinVolumePairs_3D[] = { DSMIXBINVOLUMEPAIRS_DEFAULT_3D };

// Address: 0x001B9E0C
DSGLOBAL DSMIXBINS DirectSoundDefaultMixBins_Mono = { NUMELMS(DirectSoundDefaultMixBinVolumePairs_Mono), DirectSoundDefaultMixBinVolumePairs_Mono };
// Address: 0x001B9E04
DSGLOBAL DSMIXBINS DirectSoundDefaultMixBins_Stereo = { NUMELMS(DirectSoundDefaultMixBinVolumePairs_Stereo), DirectSoundDefaultMixBinVolumePairs_Stereo };
// Address: 0x001B9DFC
DSGLOBAL DSMIXBINS DirectSoundDefaultMixBins_4Channel = { NUMELMS(DirectSoundDefaultMixBinVolumePairs_4Channel), DirectSoundDefaultMixBinVolumePairs_4Channel };
// Address: 0x001B9DF4
DSGLOBAL DSMIXBINS DirectSoundDefaultMixBins_6Channel = { NUMELMS(DirectSoundDefaultMixBinVolumePairs_6Channel), DirectSoundDefaultMixBinVolumePairs_6Channel };
// Address: 0x001B9DEC
DSGLOBAL DSMIXBINS DirectSoundRequiredMixBins_3D = { NUMELMS(DirectSoundRequiredMixBinVolumePairs_3D), DirectSoundRequiredMixBinVolumePairs_3D };
// Address: 0x001B9DE4
DSGLOBAL DSMIXBINS DirectSoundDefaultMixBins_3D = { NUMELMS(DirectSoundDefaultMixBinVolumePairs_3D), DirectSoundDefaultMixBinVolumePairs_3D };

// Address: 0x001B9D98
DSGLOBAL DS3DBUFFER DirectSoundDefault3DBuffer =
{
    sizeof(DS3DBUFFER),
    { DS3D_DEFAULTPOSITION_X, DS3D_DEFAULTPOSITION_Y, DS3D_DEFAULTPOSITION_Z },
    { DS3D_DEFAULTVELOCITY_X, DS3D_DEFAULTVELOCITY_Y, DS3D_DEFAULTVELOCITY_Z },
    DS3D_DEFAULTCONEANGLE,
    DS3D_DEFAULTCONEANGLE,
    { DS3D_DEFAULTCONEORIENT_X, DS3D_DEFAULTCONEORIENT_Y, DS3D_DEFAULTCONEORIENT_Z },
    DS3D_DEFAULTCONEOUTSIDEVOLUME,
    DS3D_DEFAULTMINDISTANCE,
    DS3D_DEFAULTMAXDISTANCE,
    DS3DMODE_NORMAL,
    DS3D_DEFAULTDISTANCEFACTOR,
    DS3D_DEFAULTROLLOFFFACTOR,
    DS3D_DEFAULTDOPPLERFACTOR
};

// Address: 0x001B9D70
DSGLOBAL DSI3DL2BUFFER DirectSoundDefaultI3DL2Buffer = { 0, 0, 0, 0, 0.0f, { 0, 0.0f }, { 0, 0.25f } };

// Address: 0x001B9D30
DSGLOBAL DS3DLISTENER DirectSoundDefault3DListener =
{
    sizeof(DS3DLISTENER),
    { DS3D_DEFAULTPOSITION_X, DS3D_DEFAULTPOSITION_Y, DS3D_DEFAULTPOSITION_Z },
    { DS3D_DEFAULTVELOCITY_X, DS3D_DEFAULTVELOCITY_Y, DS3D_DEFAULTVELOCITY_Z },
    { DS3D_DEFAULTORIENTFRONT_X, DS3D_DEFAULTORIENTFRONT_Y, DS3D_DEFAULTORIENTFRONT_Z },
    { DS3D_DEFAULTORIENTTOP_X, DS3D_DEFAULTORIENTTOP_Y, DS3D_DEFAULTORIENTTOP_Z },
    DS3D_DEFAULTDISTANCEFACTOR,
    DS3D_DEFAULTROLLOFFFACTOR,
    DS3D_DEFAULTDOPPLERFACTOR
};

// Address: 0x001B9D00
DSGLOBAL DSI3DL2LISTENER DirectSoundI3DL2ListenerPreset_Default = { DSI3DL2_ENVIRONMENT_PRESET_DEFAULT };

// Address: 0x001B9CF0
DSGLOBAL GUID KSDATAFORMAT_SUBTYPE_PCM = { WAVE_FORMAT_PCM, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71 } };
// Address: 0x001B9CE0
DSGLOBAL GUID KSDATAFORMAT_SUBTYPE_XBOX_ADPCM = { WAVE_FORMAT_XBOX_ADPCM, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71 } };
