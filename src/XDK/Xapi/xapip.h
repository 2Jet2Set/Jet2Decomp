/* JSRF Decompilation: XDK/Xapi/xapip.h
What XAPI's own files share: the kernel's header, the public ones, and the library's internal functions and data.
*/

#ifndef XAPIP_H
#define XAPIP_H

#include "../ntos.h"
#include <winbase.h>
#include <winerror.h>
#include <xbox.h>

// FILE_DISPOSITION_INFORMATION has a member of the name
#undef DeleteFile

#ifdef __cplusplus
extern "C" {
#endif

#define ARRAYSIZE(a) (sizeof(a) / sizeof((a)[0]))

// The functions for an object's name, which is ANSI
#define ocslen    strlen
#define ocscpy    strcpy
#define lstrcpynO lstrcpynA

// The checks and reports of the debug library
#define RIP(msg)
#define RIP_ON_NOT_TRUE(ApiName, Expression)

//
// The Rtl heap, which the library holds itself
//
typedef NTSTATUS (NTAPI *PRTL_HEAP_COMMIT_ROUTINE)(PVOID Base, PVOID *CommitAddress, PSIZE_T CommitSize);

typedef struct _RTL_HEAP_PARAMETERS {
    ULONG Length;
    SIZE_T SegmentReserve;
    SIZE_T SegmentCommit;
    SIZE_T DeCommitFreeBlockThreshold;
    SIZE_T DeCommitTotalFreeThreshold;
    SIZE_T MaximumAllocationSize;
    SIZE_T VirtualMemoryThreshold;
    SIZE_T InitialCommit;
    SIZE_T InitialReserve;
    PRTL_HEAP_COMMIT_ROUTINE CommitRoutine;
    ULONG Reserved[2];
} RTL_HEAP_PARAMETERS, *PRTL_HEAP_PARAMETERS;

#define HEAP_CLASS_1 0x00001000

PVOID NTAPI RtlCreateHeap(ULONG Flags, PVOID HeapBase, SIZE_T ReserveSize, SIZE_T CommitSize, PVOID Lock, PRTL_HEAP_PARAMETERS Parameters);
PVOID NTAPI RtlDestroyHeap(PVOID HeapHandle);
BOOLEAN NTAPI RtlFreeHeap(PVOID HeapHandle, ULONG Flags, PVOID BaseAddress);

extern HANDLE XapiProcessHeap;

CCHAR FASTCALL RtlFindFirstSetRightMember(ULONG Set);

//
// Threads
//
extern ULONG _tls_index;
extern const IMAGE_TLS_DIRECTORY _tls_used;
extern DWORD XapiTlsSize;
extern RTL_CRITICAL_SECTION XapiProcessLock;

#define XapiAcquireProcessLock() RtlEnterCriticalSection(&XapiProcessLock)
#define XapiReleaseProcessLock() RtlLeaveCriticalSection(&XapiProcessLock)

static __forceinline BOOL WINAPI XapiIsXapiThread(VOID)
{
    return (KeGetCurrentIrql() < DISPATCH_LEVEL &&
        KeGetCurrentThread()->TlsData != NULL);
}

//
// Errors, names and times
//
ULONG NTAPI XapiSetLastNTError(NTSTATUS Status);
POBJECT_ATTRIBUTES NTAPI XapiFormatObjectAttributes(POBJECT_ATTRIBUTES ObjectAttributes, POBJECT_STRING ObjectName, PCOSTR Name);
PLARGE_INTEGER NTAPI XapiFormatTimeOut(PLARGE_INTEGER TimeOut, DWORD Milliseconds);

//
// Drives
//
#define HD_TDATA_DRIVE      'T'
#define HD_ALT_TDATA_DRIVE  'W'
#define HD_ALT_UDATA_DRIVE  'X'
#define MU_FIRST_DRIVE      'F'

#define MU_DRIVE_FROM_PORT_SLOT(p, s) ((OCHAR)(MU_FIRST_DRIVE + (p) * 2 + (s)))
#define MU_IS_MOUNTED(d)    (g_XapiMountedMUs & (1 << ((d) - MU_FIRST_DRIVE)))
#define MU_SET_MOUNTED(d)   (g_XapiMountedMUs |= (1 << ((d) - MU_FIRST_DRIVE)))
#define MU_CLEAR_MOUNTED(d) (g_XapiMountedMUs &= ~(1 << ((d) - MU_FIRST_DRIVE)))

extern ULONG g_XapiMountedMUs;
extern OCHAR g_XapiAltLett_MU;
extern const OBJECT_STRING XapiHardDisk;

BOOL WINAPI XapiFormatFATVolume(POBJECT_STRING VolumePath);
NTSTATUS NTAPI XapiValidateDiskPartition(POBJECT_STRING PartitionName);
NTSTATUS NTAPI XapiMapLetterToDirectory(PCOBJECT_STRING DriveString, PCOBJECT_STRING PathString, PCOSTR pcszDirectory, BOOL fCreateDirectory, LPCWSTR pcszTitleName, BOOL fUpdateTimeStamp);
NTSTATUS NTAPI XapiNukeDirectory(POSTR pszPath);

//
// The USB stack behind the peripheral ports
//
VOID WINAPI USBD_Init(DWORD NumDeviceTypes, PXDEVICE_PREALLOC_TYPE DeviceTypes);
NTSTATUS NTAPI MU_CreateDeviceObject(ULONG Port, ULONG Slot, POBJECT_STRING DeviceName);
VOID NTAPI MU_CloseDeviceObject(ULONG Port, ULONG Slot);

//
// Start and end of a title
//
#define XINIT_NO_SETUP_HARD_DISK 0x00000008

// The dashboard's launch data: no title's
#define LDT_LAUNCH_DASHBOARD 1
#define LDT_NONE             0xFFFFFFFF

#define DASHBOARD_TITLE_ID   0xFFFE0000

// Between a launch path's directory for D: and the image in it
#define TITLE_PATH_DELIMITER ';'

#define MAX_LAUNCH_PATH      520

typedef struct _LAUNCH_DATA_HEADER {
    DWORD dwLaunchDataType;
    DWORD dwTitleId;
    CHAR szLaunchPath[MAX_LAUNCH_PATH];
    DWORD dwFlags;
} LAUNCH_DATA_HEADER, *PLAUNCH_DATA_HEADER;

// The page that stays in memory from one title to the next. The kernel's variable holds its address.
typedef struct _LAUNCH_DATA_PAGE {
    LAUNCH_DATA_HEADER Header;
    BYTE Pad[PAGE_SIZE - sizeof(LAUNCH_DATA_HEADER) - sizeof(LAUNCH_DATA)];
    LAUNCH_DATA LaunchData;
} LAUNCH_DATA_PAGE, *PLAUNCH_DATA_PAGE;

extern PLAUNCH_DATA_PAGE *LaunchDataPage;

VOID WINAPI XapiInitProcess(VOID);
VOID WINAPI XapiBootToDash(DWORD dwReason, DWORD dwParameter1, DWORD dwParameter2);
VOID WINAPI XapiInitAutoPowerDown(VOID);
DWORD WINAPI XQueryValue(ULONG ulValueIndex, PULONG pulType, PVOID pValue, ULONG cbValueLength, PULONG pcbResultLength);

//
// CompareString, which the console has only inside lstrcmp
//
#define NORM_IGNORECASE    0x00000001
#define NORM_IGNORESYMBOLS 0x00000004
#define SORT_STRINGSORT    0x00001000

#define CSTR_LESS_THAN     1
#define CSTR_EQUAL         2
#define CSTR_GREATER_THAN  3

int WINAPI xCompareStringA(DWORD dwCmpFlags, LPCSTR psz1, int cch1, LPCSTR psz2, int cch2);
int WINAPI xCompareStringW(DWORD dwCmpFlags, LPCWSTR psz1, int cch1, LPCWSTR psz2, int cch2);

#ifdef __cplusplus
}
#endif

#endif
