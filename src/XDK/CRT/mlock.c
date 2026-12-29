// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* _mtinitlocks, _mtdeletelocks, _unlock, _lockerr_exit, _mtinitlocknum and _lock.
   startup/mlock.c (_XBOX build); _mtdeletelocks and
   _lockerr_exit are not part of this program (unused functions of libcmt's mlock.obj). */
#include "oscalls.h"
#include <errno.h>
#include <malloc.h>
#include <stdlib.h>
#include "internal.h"
#include "mtdll.h"
#include "rterr.h"

#define NUM_PREALLOC_LOCKS 14

static CRITICAL_SECTION lclcritsects[NUM_PREALLOC_LOCKS];

static struct {
    PCRITICAL_SECTION lock;
    enum { lkNormal = 0, lkPrealloc, lkDeleted } kind;
} _locktable[_TOTAL_LOCKS] = {
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
    {NULL, lkNormal},
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
    {NULL, lkNormal},
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
    {NULL, lkNormal},
    {NULL, lkPrealloc},
    {NULL, lkNormal},
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
    {NULL, lkNormal},
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
    {NULL, lkPrealloc},
};

// Address: 0x0017f1d7
// Status: matching
int __cdecl _mtinitlocks(void) {
    int locknum;
    int idxPrealloc = 0;

    for (locknum = 0; locknum < _TOTAL_LOCKS; locknum++) {
        if (_locktable[locknum].kind == lkPrealloc) {
            _locktable[locknum].lock = &lclcritsects[idxPrealloc++];
            if (!__crtInitCritSecAndSpinCount(_locktable[locknum].lock, _CRT_SPINCOUNT))
                return FALSE;
        }
    }
    return TRUE;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's mlock.obj).
void __cdecl _mtdeletelocks(void) {
    int locknum;

    for (locknum = 0; locknum < _TOTAL_LOCKS; locknum++) {
        if (_locktable[locknum].lock != NULL && _locktable[locknum].kind != lkPrealloc) {
            PCRITICAL_SECTION pcs = _locktable[locknum].lock;

            DeleteCriticalSection(pcs);
            _free_crt(pcs);
            _locktable[locknum].lock = NULL;
        }
    }
    for (locknum = 0; locknum < _TOTAL_LOCKS; locknum++) {
        if (_locktable[locknum].lock != NULL && _locktable[locknum].kind == lkPrealloc) {
            PCRITICAL_SECTION pcs = _locktable[locknum].lock;

            DeleteCriticalSection(pcs);
        }
    }
}

// Address: 0x0017f215
// Status: matching
void __cdecl _unlock(int locknum) {
    LeaveCriticalSection(_locktable[locknum].lock);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's mlock.obj).
void __cdecl _lockerr_exit(char *msg) {
    OutputDebugStringA(msg);
    _exit(255);
}

// Address: 0x0017f227
// Status: matching
int __cdecl _mtinitlocknum(int locknum) {
    PCRITICAL_SECTION pcs;

    if (_locktable[locknum].lock != NULL)
        return TRUE;
    if ((pcs = (PCRITICAL_SECTION)_malloc_crt(sizeof(CRITICAL_SECTION))) == NULL) {
        errno = ENOMEM;
        return FALSE;
    }
    _mlock(_LOCKTAB_LOCK);
    if (_locktable[locknum].lock == NULL) {
        if (!__crtInitCritSecAndSpinCount(pcs, _CRT_SPINCOUNT)) {
            _free_crt(pcs);
            _munlock(_LOCKTAB_LOCK);
            errno = ENOMEM;
            return FALSE;
        }
        _locktable[locknum].lock = pcs;
    } else {
        _free_crt(pcs);
    }
    _munlock(_LOCKTAB_LOCK);
    return TRUE;
}

// Address: 0x0017f2a3
// Status: matching
// Symbol: __lock
void __cdecl _lock(int locknum) {
    if (_locktable[locknum].lock == NULL) {
        if (!_mtinitlocknum(locknum))
            _amsg_exit(_RT_LOCK);
    }
    EnterCriticalSection(_locktable[locknum].lock);
}
