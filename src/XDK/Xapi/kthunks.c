// CompileFlags: /O1giy /Gz /Gy
/* XAPI kthunks.c: wsprintf/wvsprintf wrappers over the CRT vsprintf.
   kthunks.c.
   The ANSI pair is the part linked into the title; the other thunks of the member (DebugBreak,
   GetSystemTimeAsFileTime, the wide pair, DebugPrint) are unused and dropped by /OPT:REF. wvsprintfA
   needs a wrapper (rather than a forwarder to the kernel) because the calling convention differs from
   vsprintf. */
#include "xapip.h"
#include <stdio.h>

// Not in the image: unused, dropped by /OPT:REF (in xapilib's kthunks.obj).
VOID WINAPI DebugBreak()
{
    DbgBreakPoint();
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's kthunks.obj).
VOID WINAPI GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime)
{
    KeQuerySystemTime((PLARGE_INTEGER) lpSystemTimeAsFileTime);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's kthunks.obj).
int WINAPI wvsprintfW(
    OUT LPWSTR lpOut,
    IN LPCWSTR lpFmt,
    IN va_list arglist)
{
    return vswprintf(lpOut, lpFmt, arglist);
}

// Address: 0x00145CB4
// Status: matching
int WINAPI wvsprintfA(
    OUT LPSTR lpOut,
    IN LPCSTR lpFmt,
    IN va_list arglist)
{
    return vsprintf(lpOut, lpFmt, arglist);
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's kthunks.obj).
ULONG WINAPIV DebugPrint(PCHAR Format, ...)
{
    va_list arglist;
    CHAR string[MAX_PATH];
    ULONG ret;

    va_start(arglist, Format);
    ret = _vsnprintf(string, sizeof(string), Format, arglist);
    OutputDebugStringA(string);

    va_end(arglist);
    return ret;
}

// Not in the image: unused, dropped by /OPT:REF (in xapilib's kthunks.obj).
int WINAPIV wsprintfW(LPWSTR lpOut, LPCWSTR lpFmt, ...)
{
    va_list arglist;
    int ret;

    va_start(arglist, lpFmt);
    ret = wvsprintfW(lpOut, lpFmt, arglist);

    va_end(arglist);
    return ret;
}

// Address: 0x00145CCB
// Status: matching
int WINAPIV wsprintfA(LPSTR lpOut, LPCSTR lpFmt, ...)
{
    va_list arglist;
    int ret;

    va_start(arglist, lpFmt);
    ret = wvsprintfA(lpOut, lpFmt, arglist);

    va_end(arglist);
    return ret;
}
