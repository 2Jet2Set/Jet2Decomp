// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _commit: flush a file's OS buffers. lowio/commit.c (multithread build). */
#include "oscalls.h"
#include <io.h>
#include <errno.h>
#include <stdlib.h>
#include "msdos.h"
#include "internal.h"
#include "mtdll.h"

// Address: 0x001828c1
// Status: matching
int __cdecl _commit(int filedes) {
    int retval;

    if (((unsigned)filedes >= (unsigned)_nhandle) || !(_osfile(filedes) & FOPEN)) {
        errno = EBADF;
        return -1;
    }
    _lock_fhandle(filedes);
    __try {
        if (_osfile(filedes) & FOPEN) {
            if (!FlushFileBuffers((void *)_get_osfhandle(filedes))) {
                retval = GetLastError();
            } else {
                retval = 0;
            }
            if (retval == 0)
                goto good;
            _doserrno = retval;
        }
        errno = EBADF;
        retval = -1;
    good:;
    } __finally {
        _unlock_fhandle(filedes);
    }
    return retval;
}
