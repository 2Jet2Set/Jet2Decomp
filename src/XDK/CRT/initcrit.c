// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* __crtInitCritSecAndSpinCount: initialize a critical section, tolerating
   out-of-memory. misc/initcrit.c
   (Xbox: the kernel has no spin-count variant, so the no-spin-count wrapper is
   always used). */
#include "oscalls.h"
#include "internal.h"

typedef BOOL (WINAPI *PFN_INIT_CRITSEC_AND_SPIN_COUNT)(PCRITICAL_SECTION, DWORD);

// Address: 0x00181036
// Status: matching
static BOOL WINAPI __crtInitCritSecNoSpinCount(PCRITICAL_SECTION lpCriticalSection, DWORD dwSpinCount) {
    InitializeCriticalSection(lpCriticalSection);
    return TRUE;
}

// Address: 0x00181046
// Status: matching
int __cdecl __crtInitCritSecAndSpinCount(PCRITICAL_SECTION lpCriticalSection, DWORD dwSpinCount) {
    static PFN_INIT_CRITSEC_AND_SPIN_COUNT __crtInitCritSecAndSpinCount = NULL;
    int ret;

    if (__crtInitCritSecAndSpinCount == NULL) {
        __crtInitCritSecAndSpinCount = __crtInitCritSecNoSpinCount;
    }
    __try {
        ret = __crtInitCritSecAndSpinCount(lpCriticalSection, dwSpinCount);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        if (GetExceptionCode() == STATUS_NO_MEMORY) {
            SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        }
        ret = FALSE;
    }
    return ret;
}
