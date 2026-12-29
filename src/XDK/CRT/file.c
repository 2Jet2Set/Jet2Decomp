// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* Standard streams and stream locking, stdio/_file.c (Xbox build: no static stdin buffer, lock indexes instead of
   per-FILE critical sections for the first _IOB_ENTRIES streams). */
#include "fold_file.h"
#include <malloc.h>
#include "internal.h"
#include "file2.h"
#include "mtdll.h"
#include "rterr.h"

// Address: 0x0022F410
FILE _iob[_IOB_ENTRIES] = {
    { NULL, 0, NULL, _IOREAD, 0, 0, 0 },
    { NULL, 0, NULL, _IOWRT, 1, 0, 0 },
    { NULL, 0, NULL, _IOWRT, 2, 0, 0 },
};

// Not in the image: unused, dropped by /OPT:REF (in libcmt's _file.obj).
FILE *__cdecl __iob_func(void) {
    return _iob;
}

void **__piob;
int _nstream;
// Address: 0x002653C0
int _cflush = 0;

int __cdecl __initstdio(void);
void __cdecl __endstdio(void);

#pragma data_seg(".CRT$XIC")
static _PIFV pinit = __initstdio;

#pragma data_seg(".CRT$XPX")
static _PVFV pterm = __endstdio;

#pragma data_seg()

// Address: 0x0018151b
// Status: matching
int __cdecl __initstdio(void) {
    int i;
    if (_nstream == 0)
        _nstream = _NSTREAM_;
    else if (_nstream < _IOB_ENTRIES)
        _nstream = _IOB_ENTRIES;
    if ((__piob = (void **)calloc(_nstream, sizeof(void *))) == NULL) {
        _nstream = _IOB_ENTRIES;
        if ((__piob = (void **)calloc(_nstream, sizeof(void *))) == NULL)
            return _RT_STDIOINIT;
    }
    for (i = 0; i < _IOB_ENTRIES; i++)
        __piob[i] = (void *)&_iob[i];
    for (i = 0; i < 3; i++) {
        if ((_osfhnd(i) == (intptr_t)INVALID_HANDLE_VALUE) || (_osfhnd(i) == 0)) {
            _iob[i]._file = -1;
        }
    }
    return 0;
}

// Address: 0x001815c4
// Status: matching
void __cdecl __endstdio(void) {
    _flushall();
    if (_exitflag)
        _fcloseall();
}

// Address: 0x001815d8
// Symbol: __lock_file
// Status: matching
void __cdecl _lock_file(FILE *pf) {
    if ((pf >= _iob) && (pf <= &_iob[_IOB_ENTRIES - 1]))
        _lock(_STREAM_LOCKS + (int)(pf - _iob));
    else
        EnterCriticalSection(&(((_FILEX *)pf)->lock));
}

// Address: 0x00181607
// Status: matching
void __cdecl _lock_file2(int i, void *s) {
    if (i < _IOB_ENTRIES)
        _lock(_STREAM_LOCKS + i);
    else
        EnterCriticalSection(&(((_FILEX *)s)->lock));
}

// Address: 0x0018162a
// Symbol: __unlock_file
// Status: matching
void __cdecl _unlock_file(FILE *pf) {
    if ((pf >= _iob) && (pf <= &_iob[_IOB_ENTRIES - 1]))
        _unlock(_STREAM_LOCKS + (int)(pf - _iob));
    else
        LeaveCriticalSection(&(((_FILEX *)pf)->lock));
}

// Address: 0x00181659
// Status: matching
void __cdecl _unlock_file2(int i, void *s) {
    if (i < _IOB_ENTRIES)
        _unlock(_STREAM_LOCKS + i);
    else
        LeaveCriticalSection(&(((_FILEX *)s)->lock));
}
