/* The part of the Xbox kernel's interface that the libraries call: its types, its routines, imported from
   xboxkrnl.exe, and the inline functions that read the processor's control region. */
#ifndef KERNEL_H
#define KERNEL_H

// winbase.h leaves the interlocked functions to the kernel's header.
#define _NTOS_

#ifndef _X86_
#define _X86_
#endif

#include <excpt.h>
#include <stdarg.h>
#include <windef.h>

#define FASTCALL __fastcall

#ifdef __cplusplus
extern "C" {
#endif

// Pages
#define PAGE_SIZE 0x1000
#define PAGE_SHIFT 12
#define BYTE_OFFSET(Va) ((ULONG)(Va) & (PAGE_SIZE - 1))
#define COMPUTE_PAGES_SPANNED(Va, Size) \
    ((((ULONG)(Va) & (PAGE_SIZE - 1)) + (Size) + (PAGE_SIZE - 1)) >> PAGE_SHIFT)

// Interrupt request levels
typedef UCHAR KIRQL, *PKIRQL;

#define PASSIVE_LEVEL 0
#define DISPATCH_LEVEL 2

// Doubly linked lists
#define InitializeListHead(ListHead) \
    ((ListHead)->Flink = (ListHead)->Blink = (ListHead))
#define IsListEmpty(ListHead) \
    ((ListHead)->Flink == (ListHead))

// Kernel objects
typedef struct _DISPATCHER_HEADER
{
    UCHAR Type;
    UCHAR Absolute;
    UCHAR Size;
    UCHAR Inserted;
    LONG SignalState;
    LIST_ENTRY WaitListHead;
} DISPATCHER_HEADER;

typedef enum _KOBJECTS
{
    DpcObject = 19
} KOBJECTS;

struct _KDPC;

typedef VOID (NTAPI *PKDEFERRED_ROUTINE)(struct _KDPC *Dpc, PVOID DeferredContext, PVOID SystemArgument1, PVOID SystemArgument2);

typedef struct _KDPC
{
    SHORT Type;
    BOOLEAN Inserted;
    UCHAR Padding;
    LIST_ENTRY DpcListEntry;
    PKDEFERRED_ROUTINE DeferredRoutine;
    PVOID DeferredContext;
    PVOID SystemArgument1;
    PVOID SystemArgument2;
} KDPC, *PKDPC;

typedef enum _TIMER_TYPE
{
    NotificationTimer,
    SynchronizationTimer
} TIMER_TYPE;

typedef struct _KTIMER
{
    DISPATCHER_HEADER Header;
    ULARGE_INTEGER DueTime;
    LIST_ENTRY TimerListEntry;
    PKDPC Dpc;
    LONG Period;
} KTIMER, *PKTIMER;

typedef enum _KINTERRUPT_MODE
{
    LevelSensitive,
    Latched
} KINTERRUPT_MODE;

struct _KINTERRUPT;

typedef BOOLEAN (NTAPI *PKSERVICE_ROUTINE)(struct _KINTERRUPT *Interrupt, PVOID ServiceContext);
typedef BOOLEAN (NTAPI *PKSYNCHRONIZE_ROUTINE)(PVOID SynchronizeContext);

typedef struct _KINTERRUPT
{
    PKSERVICE_ROUTINE ServiceRoutine;
    PVOID ServiceContext;
    ULONG BusInterruptLevel;
    ULONG Irql;
    BOOLEAN Connected;
    BOOLEAN ShareVector;
    CHAR Mode;
    ULONG ServiceCount;
    ULONG DispatchCode[22];
} KINTERRUPT, *PKINTERRUPT;

typedef struct _KFLOATING_SAVE
{
    ULONG ControlWord;
    ULONG StatusWord;
    ULONG ErrorOffset;
    ULONG ErrorSelector;
    ULONG DataOffset;
    ULONG DataSelector;
    ULONG Cr0NpxState;
    ULONG Spare1;
} KFLOATING_SAVE, *PKFLOATING_SAVE;

struct _HAL_SHUTDOWN_REGISTRATION;

typedef VOID (NTAPI *PHAL_SHUTDOWN_NOTIFICATION)(struct _HAL_SHUTDOWN_REGISTRATION *ShutdownRegistration);

typedef struct _HAL_SHUTDOWN_REGISTRATION
{
    PHAL_SHUTDOWN_NOTIFICATION NotificationRoutine;
    LONG Priority;
    LIST_ENTRY ListEntry;
} HAL_SHUTDOWN_REGISTRATION, *PHAL_SHUTDOWN_REGISTRATION;

// Devices' interrupt lines
#define XPCICFG_APU_IRQ 5
#define XPCICFG_ACI_IRQ 6

// Processor and synchronization
NTSYSAPI KIRQL FASTCALL KfRaiseIrql(KIRQL NewIrql);
NTSYSAPI VOID FASTCALL KfLowerIrql(KIRQL NewIrql);
NTSYSAPI VOID NTAPI KeStallExecutionProcessor(ULONG MicroSeconds);
NTSYSAPI VOID NTAPI KeQuerySystemTime(PLARGE_INTEGER CurrentTime);
NTSYSAPI LONG NTAPI KeSaveFloatingPointState(PKFLOATING_SAVE FloatSave);
NTSYSAPI LONG NTAPI KeRestoreFloatingPointState(PKFLOATING_SAVE FloatSave);

NTSYSAPI VOID NTAPI KeInitializeDpc(PKDPC Dpc, PKDEFERRED_ROUTINE DeferredRoutine, PVOID DeferredContext);
NTSYSAPI BOOLEAN NTAPI KeInsertQueueDpc(PKDPC Dpc, PVOID SystemArgument1, PVOID SystemArgument2);
NTSYSAPI BOOLEAN NTAPI KeRemoveQueueDpc(PKDPC Dpc);

NTSYSAPI VOID NTAPI KeInitializeTimerEx(PKTIMER Timer, TIMER_TYPE Type);
NTSYSAPI BOOLEAN NTAPI KeSetTimer(PKTIMER Timer, LARGE_INTEGER DueTime, PKDPC Dpc);
NTSYSAPI BOOLEAN NTAPI KeCancelTimer(PKTIMER Timer);

NTSYSAPI VOID NTAPI KeInitializeInterrupt(PKINTERRUPT Interrupt, PKSERVICE_ROUTINE ServiceRoutine, PVOID ServiceContext, ULONG Vector, KIRQL Irql, KINTERRUPT_MODE InterruptMode, BOOLEAN ShareVector);
NTSYSAPI BOOLEAN NTAPI KeConnectInterrupt(PKINTERRUPT Interrupt);
NTSYSAPI VOID NTAPI KeDisconnectInterrupt(PKINTERRUPT Interrupt);
NTSYSAPI BOOLEAN NTAPI KeSynchronizeExecution(PKINTERRUPT Interrupt, PKSYNCHRONIZE_ROUTINE SynchronizeRoutine, PVOID SynchronizeContext);

NTSYSAPI ULONG NTAPI HalGetInterruptVector(ULONG BusInterruptLevel, PKIRQL Irql);
NTSYSAPI VOID NTAPI HalRegisterShutdownNotification(PHAL_SHUTDOWN_REGISTRATION ShutdownRegistration, BOOLEAN Register);

NTSYSAPI LONG NTAPI NtSetEvent(HANDLE EventHandle, PLONG PreviousState);

// Memory
NTSYSAPI PVOID NTAPI MmAllocateContiguousMemoryEx(SIZE_T NumberOfBytes, ULONG_PTR LowestAcceptableAddress, ULONG_PTR HighestAcceptableAddress, ULONG_PTR Alignment, ULONG Protect);
NTSYSAPI VOID NTAPI MmFreeContiguousMemory(PVOID BaseAddress);
NTSYSAPI SIZE_T NTAPI MmQueryAllocationSize(PVOID BaseAddress);
NTSYSAPI ULONG_PTR NTAPI MmGetPhysicalAddress(PVOID BaseAddress);
NTSYSAPI VOID NTAPI MmLockUnlockBufferPages(PVOID BaseAddress, SIZE_T NumberOfBytes, BOOLEAN UnlockPages);

NTSYSAPI PVOID NTAPI ExAllocatePoolWithTag(SIZE_T NumberOfBytes, ULONG Tag);
NTSYSAPI VOID NTAPI ExFreePool(PVOID P);
NTSYSAPI SIZE_T NTAPI ExQueryPoolBlockSize(PVOID PoolBlock);

static __forceinline LONG FASTCALL InterlockedExchange(PLONG Target, LONG Value)
{
    __asm
    {
        mov edx, Value
        mov ecx, Target
        mov eax, [ecx]
    retry:
        cmpxchg [ecx], edx
        jne retry
    }
}

// The current level, from the control region.
static __inline KIRQL NTAPI KeGetCurrentIrql(VOID)
{
    __asm movzx eax, byte ptr fs:[24h]
}

// Whether a DPC is running, from the control block's DpcRoutineActive.
static __inline ULONG NTAPI KeIsExecutingDpc(VOID)
{
    __asm mov eax, fs:[58h]
}

#ifdef __cplusplus
}
#endif

#endif
