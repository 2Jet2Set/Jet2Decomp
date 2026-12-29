// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* _onexit and atexit. misc/onexit.c
   (multithread build). The table starts with 32 entries in this build. The
   unlock after the __finally in _onexit is the _unlockexit function of
   crt0dat.c. */
#include "fold_onexit.h"
#include <malloc.h>
#include <stdlib.h>
#include "internal.h"
#include "mtdll.h"
#include "rterr.h"

#define MININCR 4
#define MAXINCR 512

int __cdecl __onexitinit(void);

#pragma data_seg(".CRT$XIC")
static _PIFV pinit = __onexitinit;
#pragma data_seg()

// Address: 0x0017c45d
// Status: matching
static _onexit_t __cdecl _onexit_lk(_onexit_t func) {
    _PVFV *p;
    size_t oldsize;

    if ((oldsize = _msize_crt(__onexitbegin)) < ((size_t)((char *)__onexitend - (char *)__onexitbegin) + sizeof(_PVFV))) {
        if ((p = (_PVFV *)_realloc_crt(__onexitbegin, oldsize + __min(oldsize, (MAXINCR * sizeof(_PVFV))))) == NULL) {
            if ((p = (_PVFV *)_realloc_crt(__onexitbegin, oldsize + MININCR * sizeof(_PVFV))) == NULL)
                return NULL;
        }
        __onexitend = p + (__onexitend - __onexitbegin);
        __onexitbegin = p;
    }
    *(__onexitend++) = (_PVFV)func;
    return func;
}

// Address: 0x0017c4dd
// Status: matching
int __cdecl __onexitinit(void) {
    if ((__onexitbegin = (_PVFV *)_malloc_crt(32 * sizeof(_PVFV))) == NULL)
        return _RT_ONEXIT;
    *(__onexitbegin) = (_PVFV)NULL;
    __onexitend = __onexitbegin;
    return 0;
}

// Address: 0x0017c505
// Symbol: __onexit
// Status: matching
_onexit_t __cdecl _onexit(_onexit_t func) {
    _onexit_t retval;

    _lockexit();
    __try {
        retval = _onexit_lk(func);
    } __finally {
        _unlockexit();
    }
    return retval;
}

// Address: 0x0017c53d
// Status: matching
int __cdecl atexit(_PVFV func) {
    return (_onexit((_onexit_t)func) == NULL) ? -1 : 0;
}
