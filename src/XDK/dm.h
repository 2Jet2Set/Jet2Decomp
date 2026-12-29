/* JSRF Decompilation: XDK/dm.h
What the debug monitor of a development console shares with the XDK's libraries: a block of pointers that hangs from
the processor's control block, null on a retail console. Laid out as the CodeView records of the XDK 4361's libraries
have it. Goes behind ntos.h.
*/

#ifndef _DM_
#define _DM_

// What Direct3D shows the monitor
typedef struct _DMGD {
    volatile DWORD *FrameCounter;
    DWORD * volatile FlipCounter;
    struct D3DSurface *Surface;
    PVOID *RegisterBase;
    PVOID PerfCounters;
    DWORD * volatile pdwOpcode;
    BYTE **ppSnapshotBuffer;
} DMGD, *PDMGD;

// What XAPI shows it
typedef struct _DMXAPI {
    BOOLEAN XapiStarted;
    ULONG LastErrorTlsOff;
    ULONG CurrentFiberTlsOff;
} DMXAPI, *PDMXAPI;

typedef struct _DMINIT {
    PVOID DebugRoutine;
    PLIST_ENTRY LoadedModuleList;
    ULONG Flags;
    PVOID *ClockIntRoutine;
    PVOID *ProfIntRoutine;
    ULONG (NTAPI *TellRoutine)(ULONG ulNotification, PVOID pvData);
    PVOID *CtxSwapNotifyRoutine;
    PVOID XProfpDataPtr;
    PDMGD D3DDriverData;
    PDMXAPI XapiData;
    PUCHAR DisallowXbdm;
    VOID (NTAPI *HalStartProfileRoutine)(ULONG);
    VOID (NTAPI *HalStopProfileRoutine)(ULONG);
    VOID (NTAPI *HalProfileIntervalRoutine)(ULONG);
    PVOID *DpcDispatchNotifyRoutine;
} DMINIT, *PDMINIT;

// Notifications of TellRoutine
#define DMTELL_REBOOT 2

#define DmGetCurrentDmi() ((PDMINIT)KeGetCurrentPrcb()->DebugMonitorData)

static __forceinline ULONG NTAPI DmTell(ULONG ulNotification, PVOID pvData)
{
    PDMINIT pdmi = DmGetCurrentDmi();
    if (pdmi)
        return pdmi->TellRoutine(ulNotification, pvData);
    else
        return 0;
}

static __forceinline PVOID NTAPI DmGetCurrentValue(ULONG ulOff)
{
    PVOID pdmi = KeGetCurrentPrcb()->DebugMonitorData;
    return pdmi ? *(PVOID *)((ULONG_PTR)pdmi + ulOff) : NULL;
}

#define DmGetCurrentDmgd() ((PDMGD)DmGetCurrentValue(FIELD_OFFSET(DMINIT, D3DDriverData)))
#define DmGetCurrentXapi() ((PDMXAPI)DmGetCurrentValue(FIELD_OFFSET(DMINIT, XapiData)))

#endif
