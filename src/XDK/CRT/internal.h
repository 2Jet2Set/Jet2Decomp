/* JSRF Decompilation: XDK/CRT/internal.h
The part of the CRT's internal.h that the _XBOX multithread build uses: the low-level file handle table, the startup
and exit tables, the stream and run-time error routines, and the allocation names of the release build.
*/

#ifndef _INC_INTERNAL
#define _INC_INTERNAL

#include "oscalls.h"
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the information of a low-level file handle */
typedef struct {
        intptr_t osfhnd;    /* underlying OS file HANDLE */
        char osfile;        /* attributes of file (e.g., open in text mode?) */
        char pipech;        /* one char buffer for handles opened on pipes */
#ifdef _MT
        int lockinitflag;
        CRITICAL_SECTION lock;
#endif
}   ioinfo;

/* the handle table is an array of arrays of 2^IOINFO_L2E entries */
#define IOINFO_L2E          5
#define IOINFO_ARRAY_ELTS   (1 << IOINFO_L2E)
#define IOINFO_ARRAYS       64

#define _NHANDLE_           (IOINFO_ARRAYS * IOINFO_ARRAY_ELTS)

extern ioinfo * __pioinfo[];
extern int _nhandle;
extern ioinfo __badioinfo;

#define _pioinfo(i) ( __pioinfo[(i) >> IOINFO_L2E] + ((i) & (IOINFO_ARRAY_ELTS - 1)) )
#define _osfhnd(i)  ( _pioinfo(i)->osfhnd )
#define _osfile(i)  ( _pioinfo(i)->osfile )
#define _pipech(i)  ( _pioinfo(i)->pipech )

#define _pioinfo_safe(i)    ( ((i) != -1) ? _pioinfo(i) : &__badioinfo )
#define _osfile_safe(i)     ( _pioinfo_safe(i)->osfile )

int __cdecl _alloc_osfhnd(void);
int __cdecl _free_osfhnd(int);
int __cdecl _set_osfhnd(int, intptr_t);

void __cdecl _dosmaperr(unsigned long);

#ifdef _MT
/* the routines of the multithread build that run with the handle or stream already locked */
int __cdecl _close_lk(int);
long __cdecl _lseek_lk(int, long, int);
__int64 __cdecl _lseeki64_lk(int, __int64, int);
int __cdecl _write_lk(int, const void *, unsigned);
int __cdecl _fclose_lk(FILE *);
int __cdecl _fflush_lk(FILE *);

/* the lock around the exit code and the onexit table */
void __cdecl _lockexit(void);
void __cdecl _unlockexit(void);
#endif

/* the startup and exit tables */
typedef void (__cdecl *_PVFV)(void);
typedef int  (__cdecl *_PIFV)(void);

extern _PVFV *__onexitbegin;
extern _PVFV *__onexitend;

extern int _C_Termination_Done;
extern char _exitflag;

int  __cdecl _ioinit(void);
int  __cdecl _mtinitlocks(void);
int  __cdecl __crtInitCritSecAndSpinCount(PCRITICAL_SECTION, DWORD);

/* the streams */
#ifdef _MT
/* a stream past _iob[] carries its own lock */
typedef struct {
        FILE f;
        CRITICAL_SECTION lock;
}   _FILEX;
#endif

extern void ** __piob;
extern int _nstream;
extern int _cflush;

int __cdecl _output(FILE *, const char *, va_list);
int __cdecl _woutput(FILE *, const wchar_t *, va_list);
int __cdecl _flush(FILE *);
int __cdecl _flswbuf(int, FILE *);
void __cdecl _getbuf(FILE *);
void __cdecl _freebuf(FILE *);

#define _INTERNAL_BUFSIZ    4096

/* the run-time errors */
void __cdecl _amsg_exit(int);
void __cdecl _fptrap(void);
void __cdecl _FF_MSGBANNER(void);
void __cdecl _NMSG_WRITE(int);

/* the floating point package's start and end of a thread, and of the program (fpinit.c) */
extern _PVFV _FPinit;
extern _PVFV _FPmtinit;
extern _PVFV _FPmtterm;

extern int __mbctype_initialized;

/* what the runtime does with an exception that is a signal (winxfltr.c) */
typedef void (__cdecl * _PHNDLR)(int);

typedef struct _XCPT_ACTION {
        unsigned long XcptNum;
        int SigNum;
        _PHNDLR XcptAction;
} XCPT_ACTION;

extern XCPT_ACTION _XcptActTab[];
extern int _First_FPE_Indx;
extern int _Num_FPE;
extern int _XcptActTabSize;
extern int _XcptActTabCount;

int __cdecl _XcptFilter(unsigned long, PEXCEPTION_POINTERS);

/* the new handler */
extern int _newmode;
int __cdecl _callnewh(size_t);

/* the runtime's own allocations, which go to the plain heap routines in the release build */
#define _malloc_crt     malloc
#define _calloc_crt     calloc
#define _realloc_crt    realloc
#define _free_crt       free
#define _msize_crt      _msize

#ifdef __cplusplus
}
#endif

#endif
