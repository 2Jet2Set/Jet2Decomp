// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _close and _close_lk. lowio/close.c
   (multithread build). */
#include "oscalls.h"
#include <io.h>
#include <errno.h>
#include <stdlib.h>
#include "msdos.h"
#include "internal.h"
#include "mtdll.h"

// Address: 0x0018297b
// Status: matching
int __cdecl _close_lk(int fh) {
    unsigned long dosretval;

    if ((_get_osfhandle(fh) == (int)INVALID_HANDLE_VALUE) ||
        (((fh == 1) || (fh == 2)) && (_get_osfhandle(1) == _get_osfhandle(2))) ||
        CloseHandle((void *)_get_osfhandle(fh))) {
        dosretval = 0L;
    } else
        dosretval = GetLastError();
    _free_osfhnd(fh);
    _osfile(fh) = 0;
    if (dosretval) {
        _dosmaperr(dosretval);
        return -1;
    }
    return 0;
}

// Address: 0x001829fc
// Symbol: __close
// Status: matching
int __cdecl _close(int fh) {
    int r;

    if (((unsigned)fh >= (unsigned)_nhandle) || !(_osfile(fh) & FOPEN)) {
        errno = EBADF;
        _doserrno = 0;
        return -1;
    }
    _lock_fhandle(fh);
    __try {
        if (_osfile(fh) & FOPEN)
            r = _close_lk(fh);
        else {
            errno = EBADF;
            r = -1;
        }
    } __finally {
        _unlock_fhandle(fh);
    }
    return r;
}
