// CompileFlags: /O1giy /Ob0 /GF /GX /Gy /D_MT
/* Copyright (c) 1993-2001 Microsoft Corporation. All rights reserved.
   Pointer validation for the C++ exception-handling data structures, checked against the
   4134 XBE (the dprintf diagnostics are debug-only). */
#include "ehhooks.h"

// Address: 0x00180cec
// Status: matching
int __cdecl _ValidateRead(const void *data, unsigned size) {
    int bValid = 1;
    if (IsBadReadPtr(data, size)) bValid = 0;
    return bValid;
}

// Address: 0x00180d07
// Status: matching
int __cdecl _ValidateWrite(void *data, unsigned size) {
    int bValid = 1;
    if (IsBadWritePtr(data, size)) bValid = 0;
    return bValid;
}

// Address: 0x00180d22
// Status: matching
int __cdecl _ValidateExecute(FARPROC pfn) {
    int bValid = 1;
    if (IsBadCodePtr(pfn)) bValid = 0;
    return bValid;
}
