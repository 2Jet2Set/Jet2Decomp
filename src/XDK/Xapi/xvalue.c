// CompileFlags: /O1giy /Gz /Gy
/* XAPI xvalue.c: non-volatile (EEPROM) settings queries and the hard disk device name.
   xvalue.c. */
#include "fold_xvalue.h"
#include "xapip.h"

// Address: 0x001E0B38
const OBJECT_STRING XapiHardDisk = CONSTANT_OBJECT_STRING( "\\Device\\Harddisk0\\partition0" );

// Address: 0x001472D9
// Status: matching
DWORD WINAPI XQueryValue(
    IN ULONG ulValueIndex,
    OUT PULONG pulType,
    OUT PVOID pValue,
    IN ULONG cbValueLength,
    IN OUT PULONG pcbResultLength)
{
    NTSTATUS status;

    status = ExQueryNonVolatileSetting(
                ulValueIndex,
                pulType,
                pValue,
                cbValueLength,
                pcbResultLength);

    return RtlNtStatusToDosError(status);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's xvalue.obj).
DWORD WINAPI XGetLanguage(VOID)
{
    ULONG ulType;
    DWORD dwValue;

    return NT_SUCCESS(ExQueryNonVolatileSetting(
                         XC_LANGUAGE,
                         &ulType,
                         &dwValue,
                         sizeof(dwValue),
                         NULL)) ? dwValue : XC_LANGUAGE_UNKNOWN;
}

// Address: 0x001472FB
// Status: matching
DWORD XGetAVPack(VOID)
{
    return *HalBootSMCVideoMode;
}

// Address: 0x00147303
// Status: matching
DWORD WINAPI XGetVideoStandard(VOID)
{
    ULONG ulType;
    DWORD dwValue;

    return NT_SUCCESS(ExQueryNonVolatileSetting(
                         XC_FACTORY_AV_REGION,
                         &ulType,
                         &dwValue,
                         sizeof(dwValue),
                         NULL)) ?
                          ((dwValue & AV_STANDARD_MASK) >> AV_STANDARD_BIT_SHIFT) :
                          0;
}

// Address: 0x0014732C
// Status: matching
DWORD WINAPI XGetVideoFlags(VOID)
{
    ULONG ulType;
    DWORD dwValue = NT_SUCCESS(ExQueryNonVolatileSetting(
                               XC_VIDEO_FLAGS,
                               &ulType,
                               &dwValue,
                               sizeof(dwValue),
                               NULL)) ?
                                 ((dwValue & AV_USER_FLAGS_MASK) >> AV_USER_FLAGS_BIT_SHIFT) :
                                 0;

    switch (XGetAVPack())
    {
        case XC_AV_PACK_SCART:
        case XC_AV_PACK_VGA:
        case XC_AV_PACK_RFU:
        case XC_AV_PACK_SVIDEO:
        case XC_AV_PACK_STANDARD:
            dwValue &= ~(XC_VIDEO_FLAGS_HDTV_720p |
                         XC_VIDEO_FLAGS_HDTV_1080i |
                         XC_VIDEO_FLAGS_HDTV_480p);
            break;

        case XC_AV_PACK_HDTV:
        default:
             break;
    }

    return dwValue;
}

// Address: 0x00147378
// Status: matching
DWORD WINAPI XGetAudioFlags(VOID)
{
    ULONG ulType;
    DWORD dwValue = NT_SUCCESS(ExQueryNonVolatileSetting(
                               XC_AUDIO_FLAGS,
                               &ulType,
                               &dwValue,
                               sizeof(dwValue),
                               NULL)) ? dwValue : 0;

    switch (XGetAVPack())
    {
        case XC_AV_PACK_RFU:
            dwValue = XC_AUDIO_FLAGS_MONO;
            break;

        case XC_AV_PACK_STANDARD:
            dwValue = XC_AUDIO_FLAGS_BASIC(dwValue);
            break;
    }

    return dwValue;
}

// Address: 0x001473BC
// Status: matching
DWORD WINAPI XGetParentalControlSetting(VOID)
{
    ULONG ulType;
    DWORD dwValue;

    return NT_SUCCESS(ExQueryNonVolatileSetting(
                         XC_PARENTAL_CONTROL_GAMES,
                         &ulType,
                         &dwValue,
                         sizeof(dwValue),
                         NULL)) ? dwValue : 0;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's xvalue.obj).
DWORD WINAPI XGetGameRegion(VOID)
{
    ULONG ulType;
    DWORD dwValue;

    return NT_SUCCESS(ExQueryNonVolatileSetting(
                         XC_FACTORY_GAME_REGION,
                         &ulType,
                         &dwValue,
                         sizeof(dwValue),
                         NULL)) ? dwValue : 0;
}
