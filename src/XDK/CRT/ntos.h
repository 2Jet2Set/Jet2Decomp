/* JSRF Decompilation: XDK/CRT/ntos.h
What the runtime takes from the kernel's own headers: the bugcheck and the current processor's and thread's state.
*/

#ifndef _INC_NTOS
#define _INC_NTOS

#include "oscalls.h"

#ifdef __cplusplus
extern "C" {
#endif

DECLSPEC_NORETURN __declspec(dllimport) VOID NTAPI KeBugCheck(ULONG BugCheckCode);

VOID NTAPI RtlUnwind(PVOID TargetFrame, PVOID TargetIp, PEXCEPTION_RECORD ExceptionRecord, PVOID ReturnValue);

#define IRQL_NOT_LESS_OR_EQUAL          ((ULONG)0x0000000AL)
#define STATUS_UNHANDLED_EXCEPTION      ((DWORD)0xC0000144L)

typedef UCHAR KIRQL;

#define DISPATCH_LEVEL  2

/* the head of a thread's kernel object, down to its thread-local storage */
typedef struct _KTHREAD {
    BYTE Header[0x10];          /* DISPATCHER_HEADER */
    LIST_ENTRY MutantListHead;
    ULONG KernelTime;
    PVOID StackBase;
    PVOID StackLimit;
    PVOID KernelStack;
    PVOID TlsData;
} KTHREAD, *PKTHREAD;

/* the processor's control region, which fs addresses */
typedef struct _KPCR {
    NT_TIB NtTib;
    struct _KPCR *SelfPcr;
    struct _KPRCB *Prcb;
    KIRQL Irql;
    PKTHREAD CurrentThread;     /* the first member of the processor's control block */
} KPCR, *PKPCR;

static __inline KIRQL KeGetCurrentIrql(VOID)
{
    __asm movzx eax, byte ptr fs:[KPCR.Irql]
}

static __inline PKTHREAD KeGetCurrentThread(VOID)
{
    __asm mov eax, fs:[KPCR.CurrentThread]
}

#ifdef __cplusplus
}
#endif

#endif
