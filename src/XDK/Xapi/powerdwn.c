// CompileFlags: /O1giy /Gz /Gy
/* XAPI powerdwn.c: auto power down timer (the !XAPILIBP part).
   powerdwn.c.
   Release build: the timeout is the hard-coded six hours. */
#include "xapip.h"

// Six hours, in 100 ns
#define AUTOPOWERDOWNTIMEOUT (-6 * 60 * 60 * 10000000i64)

typedef struct _XAPI_AUTOPOWERDOWN_GLOBAL
{
    KDPC    AutoPowerDownDpc;
    KTIMER  AutoPowerDownTimer;
    BOOL    fAutoPowerDown;
    BOOL    fReadWriteFailure;
} XAPI_AUTOPOWERDOWN_GLOBAL;

extern XAPI_AUTOPOWERDOWN_GLOBAL XapiAutoPowerDownGlobals;

VOID NTAPI XapiAutoPowerDownTimeout(PKDPC bogus1, PVOID bogus2, PVOID bogus3, PVOID bogus4);

// Address: 0x0014B41E
// Status: matching
void XAutoPowerDownResetTimer()
{
    LARGE_INTEGER liDueTime;
    liDueTime.QuadPart = AUTOPOWERDOWNTIMEOUT;
    KeSetTimer(&XapiAutoPowerDownGlobals.AutoPowerDownTimer, liDueTime, &XapiAutoPowerDownGlobals.AutoPowerDownDpc);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's powerdwn.obj).
ULONG XAutoPowerDownTimeRemaining()
{
    KIRQL  oldIrql;
    ULARGE_INTEGER uliTimeRemaining;
    ULONGLONG ullCurrentTime;
    if(!XapiAutoPowerDownGlobals.fAutoPowerDown)
    {
        return 0xFFFFFFFF;
    }

    oldIrql = KeRaiseIrqlToDpcLevel();

    ullCurrentTime = KeQueryInterruptTime();

    if((ULONGLONG)XapiAutoPowerDownGlobals.AutoPowerDownTimer.DueTime.QuadPart >= ullCurrentTime)
    {
        uliTimeRemaining.QuadPart = XapiAutoPowerDownGlobals.AutoPowerDownTimer.DueTime.QuadPart - ullCurrentTime;
    } else
    {
        uliTimeRemaining.QuadPart = 0;
    }

    KfLowerIrql(oldIrql);

    uliTimeRemaining.QuadPart /= 10000;

    return uliTimeRemaining.u.LowPart;
}

// Address: 0x0014B439
// Status: matching
VOID NTAPI XapiAutoPowerDownTimeout(PKDPC bogus1, PVOID bogus2, PVOID bogus3, PVOID bogus4)
{
    if(XapiAutoPowerDownGlobals.fAutoPowerDown)
    {
        HalInitiateShutdown();
    }
}

// Address: 0x0014B44B
// Status: matching
void XapiInitAutoPowerDown()
{
    ULONG ulSize, ulType;
    DWORD dwError, dwMiscFlags;

    KeInitializeDpc(&XapiAutoPowerDownGlobals.AutoPowerDownDpc, XapiAutoPowerDownTimeout, NULL);
    KeInitializeTimer(&XapiAutoPowerDownGlobals.AutoPowerDownTimer);

    XapiAutoPowerDownGlobals.fAutoPowerDown = FALSE;
    XapiAutoPowerDownGlobals.fReadWriteFailure = FALSE;

    dwError = XQueryValue(XC_MISC_FLAGS, &ulType, &dwMiscFlags, sizeof(dwMiscFlags), &ulSize);
    if(!dwError)
    {
        XapiAutoPowerDownGlobals.fAutoPowerDown = (dwMiscFlags&XC_MISC_FLAG_AUTOPOWERDOWN) ? TRUE : FALSE;
    } else
    {
        XapiAutoPowerDownGlobals.fReadWriteFailure = TRUE;
    }

    XAutoPowerDownResetTimer();
}
