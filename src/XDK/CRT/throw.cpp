// CompileFlags: /O1giy /Ob1 /GF /GX /Gy /D_MT
/* Copyright (c) 1993-2001 Microsoft Corporation. All rights reserved.
   Implementation of the C++ throw, checked against the 4134 XBE. */
#include "oscalls.h"
#include "ehhooks.h"

struct _s__ThrowInfo;
typedef const struct _s__ThrowInfo _ThrowInfo;

// Makes sure the terminate wrapper is dragged in.
// Address: 0x0022ED50
void * __pMyUnhandledExceptionFilter = &__CxxUnhandledExceptionFilter;

// Builds the NT exception record and hands it to RaiseException. Never returns
// (resumable exceptions are not implemented).
// Address: 0x0017d5f9
// Status: matching
extern "C" void __stdcall _CxxThrowException(void *pExceptionObject, _ThrowInfo *pThrowInfo) {
    static const EHExceptionRecord ExceptionTemplate = {
        EH_EXCEPTION_NUMBER,
        EXCEPTION_NONCONTINUABLE,
        NULL,
        NULL,
        EH_EXCEPTION_PARAMETERS,
        {EH_MAGIC_NUMBER1, NULL, NULL}
    };
    EHExceptionRecord ThisException = ExceptionTemplate;

    ThisException.params.pExceptionObject = pExceptionObject;
    ThisException.params.pThrowInfo = (ThrowInfo *)pThrowInfo;
    RaiseException(ThisException.ExceptionCode, ThisException.ExceptionFlags,
                   ThisException.NumberParameters, (const ULONG_PTR *)&ThisException.params);
}
