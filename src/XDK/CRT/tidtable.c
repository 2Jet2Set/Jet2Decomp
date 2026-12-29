// CompileFlags: /O1giy /Ob2 /GF /GX /Gy /D_MT
/* _mtinit, _getptd and _freeptd. startup/tidtable.c (_XBOX build): the per-thread data pointer lives in a
   __declspec(thread) variable, or in a global before the thread has a TLS block.
   The ordering of the original object is _getptd, _freeptd, _mtinit. */
#include "../ntos.h"
#include "oscalls.h"
#include <xbox.h>
#include <malloc.h>
#include "internal.h"
#include "mtdll.h"
#include "rterr.h"

void WINAPI _mtxthreadnotification(BOOL fCreate);

__declspec(thread) _ptiddata __ptd_cur;
_ptiddata __ptd_glob;
static XTHREAD_NOTIFICATION g_XThreadNotification;

// Not in the image: unused, dropped by /OPT:REF (in libcmt's tidtable.obj).
void __cdecl _mtterm(void) {
    _mtdeletelocks();
}

// Not in the image: inlined into its callers, and dropped by /OPT:REF (in libcmt's tidtable.obj).
void __cdecl _initptd(_ptiddata ptd) {
    ptd->_pxcptacttab = (void *)_XcptActTab;
    ptd->_holdrand = 1L;
}

// Address: 0x0017e3f8
// Status: matching
_ptiddata __cdecl _getptd(void) {
    _ptiddata ptd;
    _ptiddata *pptd;

    if (KeGetCurrentIrql() >= DISPATCH_LEVEL)
        KeBugCheck(IRQL_NOT_LESS_OR_EQUAL);
    pptd = KeGetCurrentThread()->TlsData ? &__ptd_cur : &__ptd_glob;
    if ((ptd = *pptd) == NULL) {
        if ((ptd = (_ptiddata)_calloc_crt(1, sizeof(struct _tiddata))) != NULL) {
            *pptd = ptd;
            _initptd(ptd);
            ptd->_tid = GetCurrentThreadId();
            ptd->_thandle = (unsigned long)(-1);
        } else
            _amsg_exit(_RT_THREAD);
    }
    return ptd;
}

// Address: 0x0017e47a
// Status: matching
void __cdecl _freeptd(_ptiddata ptd) {
    pthreadmbcinfo ptmbci;
    _ptiddata *pptd;

    if (KeGetCurrentIrql() >= DISPATCH_LEVEL)
        KeBugCheck(IRQL_NOT_LESS_OR_EQUAL);
    pptd = KeGetCurrentThread()->TlsData ? &__ptd_cur : &__ptd_glob;
    if (!ptd)
        ptd = *pptd;
    if (ptd) {
        if (ptd->_errmsg)
            _free_crt((void *)ptd->_errmsg);
        if (ptd->_namebuf0)
            _free_crt((void *)ptd->_namebuf0);
        if (ptd->_namebuf1)
            _free_crt((void *)ptd->_namebuf1);
        if (ptd->_asctimebuf)
            _free_crt((void *)ptd->_asctimebuf);
        if (ptd->_gmtimebuf)
            _free_crt((void *)ptd->_gmtimebuf);
        if (ptd->_cvtbuf)
            _free_crt((void *)ptd->_cvtbuf);
        if (ptd->_pxcptacttab != _XcptActTab)
            _free_crt((void *)ptd->_pxcptacttab);
        _mlock(_MB_CP_LOCK);
        __try {
            if (((ptmbci = ptd->ptmbcinfo) != NULL) && (--(ptmbci->refcount) == 0) && (ptmbci != __ptmbcinfo))
                _free_crt(ptmbci);
        } __finally {
            _munlock(_MB_CP_LOCK);
        }
        _free_crt((void *)ptd);
    }
    *pptd = NULL;
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's tidtable.obj).
unsigned long __cdecl __threadid(void) {
    return GetCurrentThreadId();
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's tidtable.obj).
uintptr_t __cdecl __threadhandle(void) {
    return (uintptr_t)GetCurrentThread();
}

// Address: 0x0017e58f
// Status: matching
int __cdecl _mtinit(void) {
    _ptiddata ptd;

    if (!_mtinitlocks())
        return 0;
    if (((__ptd_cur = ptd = (_ptiddata)_calloc_crt(1, sizeof(struct _tiddata))) == NULL))
        return 0;
    _initptd(ptd);
    ptd->_tid = GetCurrentThreadId();
    ptd->_thandle = (unsigned long)(-1);
    g_XThreadNotification.pfnNotifyRoutine = _mtxthreadnotification;
    XRegisterThreadNotifyRoutine(&g_XThreadNotification, TRUE);
    return 0;
}

#pragma data_seg(".CRT$RII10")
_PIFV __pmtinit = _mtinit;
#pragma data_seg()
