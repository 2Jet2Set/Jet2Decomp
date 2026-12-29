// CompileFlags: /O1giy /Ob2 /GF /GX /Gy
/* terminate, unexpected and _inconsistency. eh/hooks.cpp (_XBOX build): terminate calls the per-thread terminate handler under
   a catch-all, then bugchecks with STATUS_UNHANDLED_EXCEPTION. */
#include "fold_hooks.h"
#include "../ntos.h"
#include "oscalls.h"
#include "ehhooks.h"

_inconsistency_function __pInconsistency = &terminate;

// Address: 0x0017e38f
// Status: matching
void __cdecl terminate(void) {
    if (__pTerminate) {
        __try {
            __pTerminate();
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    }
    KeBugCheck((ULONG)STATUS_UNHANDLED_EXCEPTION);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's hooks.obj).
void __cdecl unexpected(void) {
    if (__pUnexpected)
        __pUnexpected();
    terminate();
}

// Address: 0x0017e3cb
// Status: matching
void __cdecl _inconsistency(void) {
    if (__pInconsistency)
        __try {
            __pInconsistency();
        } __except (EXCEPTION_EXECUTE_HANDLER) {
        }
    terminate();
}
