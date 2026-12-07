// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _lseek and _lseek_lk. lowio/lseek.c
   (Xbox, multithread build). */
#include "fold_lseek.h"
#include "oscalls.h"
#include <io.h>
#include <errno.h>
#include <stdlib.h>
#include "msdos.h"
#include "internal.h"
#include "mtdll.h"

// Address: 0x001810f5
// Status: matching
long __cdecl _lseek_lk(int fh, long pos, int mthd) {
    unsigned long newpos;
    unsigned long dosretval;
    void *osHandle;

    if ((osHandle = (void *)_get_osfhandle(fh)) == (void *)-1) {
        errno = EBADF;
        return -1;
    }
    if ((newpos = SetFilePointer(osHandle, pos, 0, mthd)) == -1)
        dosretval = GetLastError();
    else
        dosretval = 0;
    if (dosretval) {
        _dosmaperr(dosretval);
        return -1;
    }
    _osfile(fh) &= ~FEOFLAG;
    return newpos;
}

// Address: 0x00181167
// Symbol: __lseek
// Status: matching
long __cdecl _lseek(int fh, long pos, int mthd) {
    int r;

    if (((unsigned)fh >= (unsigned)_nhandle) || !(_osfile(fh) & FOPEN)) {
        errno = EBADF;
        _doserrno = 0;
        return -1;
    }
    _lock_fhandle(fh);
    __try {
        if (_osfile(fh) & FOPEN)
            r = _lseek_lk(fh, pos, mthd);
        else {
            errno = EBADF;
            _doserrno = 0;
            r = -1;
        }
    } __finally {
        _unlock_fhandle(fh);
    }
    return r;
}

