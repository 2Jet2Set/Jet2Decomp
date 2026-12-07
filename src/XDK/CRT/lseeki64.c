// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _lseeki64, _lseeki64_lk. lowio/lseeki64.c
   (Xbox, multithread build); _lseeki64 is not linked, only the non-locking seek is. */
#include "oscalls.h"
#include <io.h>
#include <errno.h>
#include <stdlib.h>
#include "msdos.h"
#include "internal.h"
#include "mtdll.h"

/* the halves of a 64-bit position */
typedef union doubleint {
    __int64 bigint;
    struct {
        unsigned long lowerhalf;
        long upperhalf;
    } twoints;
} DINT;

// Address: 0x001821f6
// Status: matching
__int64 __cdecl _lseeki64_lk(int fh, __int64 pos, int mthd) {
    DINT newpos;
    unsigned long errcode;
    void *osHandle;

    newpos.bigint = pos;

    if ((osHandle = (void *)_get_osfhandle(fh)) == (void *)-1) {
        errno = EBADF;
        return -1i64;
    }

    if (((newpos.twoints.lowerhalf =
              SetFilePointer(osHandle, newpos.twoints.lowerhalf, &(newpos.twoints.upperhalf), mthd)) == -1L) &&
        ((errcode = GetLastError()) != NO_ERROR)) {
        _dosmaperr(errcode);
        return -1i64;
    }

    _osfile(fh) &= ~FEOFLAG;
    return newpos.bigint;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's lseeki64.obj).
__int64 __cdecl _lseeki64(int fh, __int64 pos, int mthd) {
    __int64 r;

    /* validate fh */
    if (((unsigned)fh >= (unsigned)_nhandle) || !(_osfile(fh) & FOPEN)) {
        /* bad file handle */
        errno = EBADF;
        _doserrno = 0; /* not OS error */
        return (-1i64);
    }

    _lock_fhandle(fh); /* lock file handle */
    __try {
        if (_osfile(fh) & FOPEN)
            r = _lseeki64_lk(fh, pos, mthd); /* seek */
        else {
            errno = EBADF;
            _doserrno = 0; /* not OS error */
            r = -1i64;
        }
    } __finally {
        _unlock_fhandle(fh); /* unlock file handle */
    }

    return (r);
}
