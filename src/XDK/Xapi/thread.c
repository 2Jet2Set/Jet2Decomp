// CompileFlags: /O1giy /Gz /Gy
/* XAPI thread.c: thread priority, suspend/resume, exceptions, thread creation and
   thread notification routines.
   thread.c. */
#include "fold_thread.h"
#include "xapip.h"

extern LPTOP_LEVEL_EXCEPTION_FILTER XapiCurrentTopLevelFilter;

// Address: 0x0022DFB0
// Symbol: _XapiProcessLock
INITIALIZED_CRITICAL_SECTION(XapiProcessLock);

LIST_ENTRY XapiThreadNotifyRoutineList = { &XapiThreadNotifyRoutineList, &XapiThreadNotifyRoutineList };

// Address: 0x00147C6B
// Status: matching
VOID XapiCallThreadNotifyRoutines(BOOL Create)
{
    PLIST_ENTRY NextListEntry;
    PXTHREAD_NOTIFICATION ThreadNotification;

    XapiAcquireProcessLock();

    NextListEntry = XapiThreadNotifyRoutineList.Flink;

    while (NextListEntry != &XapiThreadNotifyRoutineList) {
        ThreadNotification = CONTAINING_RECORD(NextListEntry,
            XTHREAD_NOTIFICATION, ListEntry);

        NextListEntry = ThreadNotification->ListEntry.Flink;

        ThreadNotification->pfnNotifyRoutine(Create);
    }

    XapiReleaseProcessLock();
}

// Address: 0x00147CA3
// Status: matching
LONG WINAPI UnhandledExceptionFilter(IN PEXCEPTION_POINTERS ExceptionPointers)
{
    if ( XapiCurrentTopLevelFilter )
    {
        LONG FilterReturn = (XapiCurrentTopLevelFilter)(ExceptionPointers);

        if ( FilterReturn == -1 )
        {
            return -1;
        }
    }

    return 0;
}

// Address: 0x00147CC0
// Symbol: _SetThreadPriority@8
// Status: matching
BOOL APIENTRY SetThreadPriority(
    HANDLE hThread,
    int nPriority)
{
    NTSTATUS Status;
    LONG BasePriority;
    PVOID Thread;

    Status = ObReferenceObjectByHandle(hThread,
                                       PsThreadObjectType,
                                       (PVOID *)&Thread);

    if (NT_SUCCESS(Status)) {
        BasePriority = (LONG)nPriority;

        if (BasePriority == THREAD_PRIORITY_TIME_CRITICAL) {
            BasePriority = ((HIGH_PRIORITY + 1) / 2);
        } else if (BasePriority == THREAD_PRIORITY_IDLE) {
            BasePriority = -((HIGH_PRIORITY + 1) / 2);
        }

        KeSetBasePriorityThread(Thread, BasePriority);

        ObDereferenceObject(Thread);

        return TRUE;
    } else {
        XapiSetLastNTError(Status);
        return FALSE;
    }
}

// Address: 0x00147D12
// Symbol: _GetThreadPriority@4
// Status: matching
int APIENTRY GetThreadPriority(HANDLE hThread)
{
    NTSTATUS Status;
    PVOID Thread;
    int returnvalue;

    Status = ObReferenceObjectByHandle(hThread,
                                       PsThreadObjectType,
                                       (PVOID *)&Thread);

    if (NT_SUCCESS(Status)) {
        returnvalue = (int)KeQueryBasePriorityThread(Thread);

        if (returnvalue == ((HIGH_PRIORITY + 1) / 2)) {
            returnvalue = THREAD_PRIORITY_TIME_CRITICAL;
        } else if (returnvalue == -((HIGH_PRIORITY + 1) / 2)) {
            returnvalue = THREAD_PRIORITY_IDLE;
        }

        ObDereferenceObject(Thread);

        return returnvalue;
    } else {
        XapiSetLastNTError(Status);
        return (int)THREAD_PRIORITY_ERROR_RETURN;
    }
}

// Address: 0x00147D66
// Status: matching
// The original materializes the normalized flag as a full dword before the
// push (xor eax,eax / setne al). The import is modelled with ULONG above to
// retain that caller width; the value passed is always 0 or 1.
BOOL WINAPI SetThreadPriorityBoost(
    HANDLE hThread,
    BOOL bDisablePriorityBoost)
{
    NTSTATUS Status;
    PVOID Thread;

    Status = ObReferenceObjectByHandle(hThread,
                                       PsThreadObjectType,
                                       (PVOID *)&Thread);

    if (NT_SUCCESS(Status)) {
        KeSetDisableBoostThread(Thread, bDisablePriorityBoost ? TRUE : FALSE);

        ObDereferenceObject(Thread);

        return TRUE;
    } else {
        XapiSetLastNTError(Status);
        return FALSE;
    }
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
BOOL WINAPI GetThreadPriorityBoost(
    HANDLE hThread,
    LPBOOL pDisablePriorityBoost)
{
    NTSTATUS Status;
    PKTHREAD Thread;

    Status = ObReferenceObjectByHandle(hThread,
                                       PsThreadObjectType,
                                       (PVOID *)&Thread);

    if (NT_SUCCESS(Status)) {
        *pDisablePriorityBoost = Thread->DisableBoost ? TRUE : FALSE;
        ObDereferenceObject(Thread);
        return TRUE;
    } else {
        XapiSetLastNTError(Status);
        return FALSE;
    }
}

// Address: 0x00147DAC
// Status: matching
DWORD APIENTRY SuspendThread(HANDLE hThread)
{
    NTSTATUS Status;
    DWORD PreviousSuspendCount;

    Status = NtSuspendThread(hThread,&PreviousSuspendCount);

    if ( !NT_SUCCESS(Status) ) {
        XapiSetLastNTError(Status);
        return (DWORD)-1;
        }
    else {
        return PreviousSuspendCount;
        }
}

// Address: 0x00147DD2
// Status: matching
DWORD APIENTRY ResumeThread(IN HANDLE hThread)
{
    NTSTATUS Status;
    DWORD PreviousSuspendCount;

    Status = NtResumeThread(hThread,&PreviousSuspendCount);

    if ( !NT_SUCCESS(Status) ) {
        XapiSetLastNTError(Status);
        return (DWORD)-1;
        }
    else {
        return PreviousSuspendCount;
        }
}

// Address: 0x00147DF8
// Status: matching
VOID APIENTRY RaiseException(
    DWORD dwExceptionCode,
    DWORD dwExceptionFlags,
    DWORD nNumberOfArguments,
    CONST ULONG_PTR *lpArguments)
{
    EXCEPTION_RECORD ExceptionRecord;
    ULONG n;
    ULONG_PTR *s,*d;

    ExceptionRecord.ExceptionCode = (DWORD)dwExceptionCode;
    ExceptionRecord.ExceptionFlags = dwExceptionFlags & EXCEPTION_NONCONTINUABLE;
    ExceptionRecord.ExceptionRecord = NULL;
    ExceptionRecord.ExceptionAddress = (PVOID)RaiseException;
    if ( ARGUMENT_PRESENT(lpArguments) ) {
        n =  nNumberOfArguments;
        if ( n > EXCEPTION_MAXIMUM_PARAMETERS ) {
            n = EXCEPTION_MAXIMUM_PARAMETERS;
            }
        ExceptionRecord.NumberParameters = n;
        s = (ULONG_PTR *)lpArguments;
        d = ExceptionRecord.ExceptionInformation;
        while(n--){
            *d++ = *s++;
            }
        }
    else {
        ExceptionRecord.NumberParameters = 0;
        }
    RtlRaiseException(&ExceptionRecord);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
VOID XapiDispatchAPC(
    LPVOID lpApcArgument1,
    LPVOID lpApcArgument2,
    LPVOID lpApcArgument3
    )
{
    PAPCFUNC pfnAPC;
    ULONG_PTR dwData;

    pfnAPC = (PAPCFUNC)lpApcArgument1;
    dwData = (ULONG_PTR)lpApcArgument2;

    (pfnAPC)(dwData);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
DWORD WINAPI QueueUserAPC(
    PAPCFUNC pfnAPC,
    HANDLE hThread,
    ULONG_PTR dwData
    )
{
    NTSTATUS Status;

    Status = NtQueueApcThread(
                hThread,
                (PPS_APC_ROUTINE)XapiDispatchAPC,
                (PVOID)pfnAPC,
                (PVOID)dwData,
                NULL
                );

    if ( !NT_SUCCESS(Status) ) {
        return 0;
        }

    return 1;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
BOOL WINAPI SwitchToThread(VOID)
{
    if ( NtYieldExecution() == STATUS_NO_YIELD_PERFORMED ) {
        return FALSE;
        }
    else {
        return TRUE;
        }
}

// Address: 0x00147E4E
// Status: matching
VOID APIENTRY ExitThread(DWORD dwExitCode)
{
    XapiCallThreadNotifyRoutines(FALSE);
    PsTerminateSystemThread(dwExitCode);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
BOOL APIENTRY GetExitCodeThread(
    HANDLE hThread,
    LPDWORD lpExitCode
    )
{
    NTSTATUS Status;
    PETHREAD Thread;

    Status = ObReferenceObjectByHandle(hThread,
                                       PsThreadObjectType,
                                       (PVOID *)&Thread);

    if (NT_SUCCESS(Status)) {
        *lpExitCode = KeReadStateThread(&Thread->Tcb) ? Thread->ExitStatus : STATUS_PENDING;
        ObDereferenceObject(Thread);
        return TRUE;
    } else {
        XapiSetLastNTError(Status);
        return FALSE;
    }
}

// Address: 0x00147E60
// Symbol: _SetUnhandledExceptionFilter@4
// Status: matching
LPTOP_LEVEL_EXCEPTION_FILTER WINAPI SetUnhandledExceptionFilter(
    LPTOP_LEVEL_EXCEPTION_FILTER lpTopLevelExceptionFilter)
{
    LPTOP_LEVEL_EXCEPTION_FILTER PreviousTopLevelFilter;

    PreviousTopLevelFilter = XapiCurrentTopLevelFilter;
    XapiCurrentTopLevelFilter = lpTopLevelExceptionFilter;

    return PreviousTopLevelFilter;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
BOOL WINAPI GetThreadTimes(
    HANDLE hThread,
    LPFILETIME lpCreationTime,
    LPFILETIME lpExitTime,
    LPFILETIME lpKernelTime,
    LPFILETIME lpUserTime
    )
{
    NTSTATUS Status;
    PETHREAD Thread;

    Status = ObReferenceObjectByHandle(hThread,
                                       PsThreadObjectType,
                                       (PVOID *)&Thread);

    if (NT_SUCCESS(Status)) {
        *((PLARGE_INTEGER)lpCreationTime) = Thread->CreateTime;

        if (KeReadStateThread(&Thread->Tcb)) {
            *((PLARGE_INTEGER)lpExitTime) = Thread->ExitTime;
        } else {
            ((PLARGE_INTEGER)lpExitTime)->QuadPart = 0;
        }

        ((PLARGE_INTEGER)lpKernelTime)->QuadPart = UInt32x32To64(Thread->Tcb.KernelTime,
            *KeTimeIncrement);
        ((PLARGE_INTEGER)lpUserTime)->QuadPart = 0;

        ObDereferenceObject(Thread);
        return TRUE;
    } else {
        XapiSetLastNTError(Status);
        return FALSE;
    }

    return TRUE;
}

// Address: 0x00147E72
// Status: matching
VOID WINAPI XRegisterThreadNotifyRoutine(
    PXTHREAD_NOTIFICATION pThreadNotification,
    BOOL fRegister)
{
    XapiAcquireProcessLock();

    if (fRegister) {
        InsertTailList(&XapiThreadNotifyRoutineList,
            &pThreadNotification->ListEntry);
    } else {
        RemoveEntryList(&pThreadNotification->ListEntry);
    }

    XapiReleaseProcessLock();
}

// routines around the user start routine and terminates the thread. Wrapped in
// __try/__except(UnhandledExceptionFilter(...)).
VOID WINAPI XapiThreadStartup(
    IN PVOID StartRoutine,
    IN PVOID StartContext)
{
    DWORD dwExitCode;

    __try
    {
        PULONG TlsData;
        DWORD RawDataSize;

        TlsData = (PULONG)KeGetCurrentThread()->TlsData + 1;
        TlsData[-1] = (ULONG_PTR)TlsData;

        RawDataSize = _tls_used.EndAddressOfRawData - _tls_used.StartAddressOfRawData;
        RtlCopyMemory(TlsData, (PVOID)_tls_used.StartAddressOfRawData,
            RawDataSize);

        if (_tls_used.SizeOfZeroFill != 0) {
            RtlZeroMemory((PBYTE)TlsData + RawDataSize, _tls_used.SizeOfZeroFill);
        }

        XapiCallThreadNotifyRoutines(TRUE);

        dwExitCode = (*(LPTHREAD_START_ROUTINE)StartRoutine)(StartContext);

        XapiCallThreadNotifyRoutines(FALSE);
    }
    __except (UnhandledExceptionFilter(GetExceptionInformation()))
    {
    }

    PsTerminateSystemThread(dwExitCode);
}

// Address: 0x00147F53
// Status: matching
HANDLE APIENTRY CreateThread(
    LPSECURITY_ATTRIBUTES lpThreadAttributes,
    DWORD dwStackSize,
    LPTHREAD_START_ROUTINE lpStartAddress,
    LPVOID lpParameter,
    DWORD dwCreationFlags,
    LPDWORD lpThreadId)
{
    NTSTATUS Status;
    HANDLE Handle;

    if (dwStackSize == 0) {
        dwStackSize = XeImageHeader()->SizeOfStackCommit;
    }

    Status = PsCreateSystemThreadEx(
                &Handle,
                0,
                dwStackSize,
                XapiTlsSize,
                (PHANDLE)lpThreadId,
                (PKSTART_ROUTINE)lpStartAddress,
                lpParameter,
                (BOOLEAN)((dwCreationFlags & CREATE_SUSPENDED) ? TRUE : FALSE),
                FALSE,
                (PKSYSTEM_ROUTINE)XapiThreadStartup
                );

    if (!NT_SUCCESS(Status)) {
        XapiSetLastNTError(Status);
        return NULL;
    }

    return Handle;
}

// Address: 0x00147FA7
// Status: matching
DWORD APIENTRY GetCurrentThreadId(VOID)
{
    return (DWORD)PsGetCurrentThread()->UniqueThread;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
// Retail: the RIP on an invalid dwMilliseconds compiles to nothing.
VOID WINAPI XSetProcessQuantumLength(
    IN DWORD dwMilliseconds
    )
{
    LONG ThreadQuantum;

    ThreadQuantum = dwMilliseconds * CLOCK_QUANTUM_DECREMENT;

    KeGetCurrentThread()->ApcState.Process->ThreadQuantum = ThreadQuantum;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's thread.obj).
DWORD WINAPI XGetProcessQuantumLength(VOID)
{
    LONG ThreadQuantum;

    ThreadQuantum = KeGetCurrentThread()->ApcState.Process->ThreadQuantum;

    return ThreadQuantum / CLOCK_QUANTUM_DECREMENT;
}
