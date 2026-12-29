// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* _beginthread, _threadstart, _endthread, _mtxthreadnotification. startup/thread.c (_XBOX build). The Xapi thread
   notification routine: initialize the floating point state of a new thread or
   release the thread's _tiddata. */
#include "fold_xthread.h"
#include "oscalls.h"
#include <errno.h>
#include <malloc.h>
#include <process.h>
#include "internal.h"
#include "mtdll.h"
#include "rterr.h"

extern __declspec(thread) _ptiddata __ptd_cur;

static unsigned long WINAPI _threadstart(void *);

// Not in the image: unused, dropped by /OPT:REF (in libcmt's thread.obj).
uintptr_t __cdecl _beginthread(void(__cdecl *initialcode)(void *), unsigned stacksize, void *argument) {
    _ptiddata ptd;              /* pointer to per-thread data */
    uintptr_t thdl;             /* thread handle */
    unsigned long errcode = 0L; /* Return from GetLastError() */

    if (initialcode == NULL) {
        errno = EINVAL;
        return ((uintptr_t)(-1));
    }

    /* Allocate and initialize a per-thread data structure for the to-be-created thread. */
    if ((ptd = _calloc_crt(1, sizeof(struct _tiddata))) == NULL)
        goto error_return;

    _initptd(ptd);

    ptd->_initaddr = (void *)initialcode;
    ptd->_initarg = argument;

    /* Create the new thread using the parameters supplied by the caller. */
    if ((ptd->_thandle = thdl = (uintptr_t)CreateThread(NULL, stacksize, _threadstart, (LPVOID)ptd,
                                                        CREATE_SUSPENDED, (LPDWORD) & (ptd->_tid))) == (uintptr_t)0) {
        errcode = GetLastError();
        goto error_return;
    }

    /* Start the new thread executing. */
    if (ResumeThread((HANDLE)thdl) == (DWORD)(-1)) {
        errcode = GetLastError();
        goto error_return;
    }

    /* Good return. */
    return (thdl);

    /* Error return. */
error_return:
    /* Either ptd is NULL, or it points to the no-longer-necessary block
       calloc-ed for the _tiddata struct, which should now be freed up. */
    _free_crt(ptd);

    /* Map the error, if necessary. */
    if (errcode != 0L)
        _dosmaperr(errcode);

    return ((uintptr_t)(-1));
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's thread.obj).
static unsigned long WINAPI _threadstart(void *ptd) {
    _ptiddata _ptd; /* pointer to per-thread data */

    /* Check if a _tiddata block has already been allocated for this thread. */
    if ((_ptd = __ptd_cur) == NULL)
        __ptd_cur = ptd;
    else {
        _ptd->_initaddr = ((_ptiddata)ptd)->_initaddr;
        _ptd->_initarg = ((_ptiddata)ptd)->_initarg;
        _ptd->_thandle = ((_ptiddata)ptd)->_thandle;
        _free_crt(ptd);
        ptd = _ptd;
    }

    /* Wrap the call to the thread routine in a __try - __except statement to
       support runtime errors and signal. */
    __try {
        ((void(__cdecl *)(void *))(((_ptiddata)ptd)->_initaddr))(((_ptiddata)ptd)->_initarg);

        _endthread();
    } __except (_XcptFilter(GetExceptionCode(), GetExceptionInformation())) {
        /* Should never reach here. */
        _exit(GetExceptionCode());
    }

    /* Never executed! */
    return (0L);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's thread.obj).
void __cdecl _endthread(void) {
    _ptiddata ptd; /* pointer to thread's _tiddata struct */

    if ((ptd = _getptd()) == NULL)
        _amsg_exit(_RT_THREAD);

    /* Close the thread handle (if there was one). */
    if (ptd->_thandle != (uintptr_t)(-1))
        (void)CloseHandle((HANDLE)(ptd->_thandle));

    /* Terminate the thread. */
    ExitThread(0);
}

// Address: 0x00181009
// Status: matching
void WINAPI _mtxthreadnotification(BOOL fCreate) {
    if (fCreate) {
        /* Call fp initialization, if necessary. */
        if (_FPmtinit != NULL)
            (*_FPmtinit)();
    } else {
        /* Call fp termination, if necessary. */
        if (_FPmtterm != NULL)
            (*_FPmtterm)();

        /* Free the _tiddata structure and its buffers; this also clears the
           thread's TLS slot. */
        _freeptd(NULL);
    }
}
