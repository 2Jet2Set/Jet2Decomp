// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* Copyright (c) 1993-2001 Microsoft Corporation. All rights reserved.
   Unhandled exception filter that turns an unhandled C++ exception into terminate(),
   checked against the 4134 XBE. */
#include "fold_unhandld.h"
#include "oscalls.h"
#include "internal.h"
#include "ehhooks.h"

int __cdecl __CxxSetUnhandledExceptionFilter(void);
void __cdecl __CxxRestoreUnhandledExceptionFilter(void);

#pragma data_seg(".CRT$XIY")
static _PIFV pinit = &__CxxSetUnhandledExceptionFilter;

#pragma data_seg(".CRT$XTB")
static _PVFV pterm = &__CxxRestoreUnhandledExceptionFilter;

#pragma data_seg()

static LPTOP_LEVEL_EXCEPTION_FILTER pOldExceptFilter;

// If the exception is ours, call terminate(); otherwise chain to the previous
// filter (or continue the search when there was none).
// Address: 0x0018071a
// Status: matching
long WINAPI __CxxUnhandledExceptionFilter(struct _EXCEPTION_POINTERS *pPtrs) {
    if (PER_IS_MSVC_EH((EHExceptionRecord *)(pPtrs->ExceptionRecord))) {
        terminate();
    } else {
        if (pOldExceptFilter != NULL && _ValidateExecute((FARPROC)pOldExceptFilter)) {
            return pOldExceptFilter(pPtrs);
        } else {
            return EXCEPTION_CONTINUE_SEARCH;
        }
    }
}

// Address: 0x00180760
// Status: matching
int __cdecl __CxxSetUnhandledExceptionFilter(void) {
    pOldExceptFilter = SetUnhandledExceptionFilter(&__CxxUnhandledExceptionFilter);
    return 0;
}

// Address: 0x00180772
// Status: matching
void __cdecl __CxxRestoreUnhandledExceptionFilter(void) {
    SetUnhandledExceptionFilter(pOldExceptFilter);
}
