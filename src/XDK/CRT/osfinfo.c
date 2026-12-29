// CompileFlags: /O1giy /Ob2 /GF /Gy /D_MT
/* Low-level file handle table access. lowio/osfinfo.c (Xbox, multithread build). _alloc_osfhnd, _set_osfhnd and
   _open_osfhandle are not in the 4134 XBE; they are libcmt's osfinfo.obj's
   unused functions. */
#include "oscalls.h"
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <malloc.h>
#include <stdlib.h>
#include "internal.h"
#include "msdos.h"
#include "mtdll.h"

// Not in the image: unused, dropped by /OPT:REF (in libcmt's osfinfo.obj).
int __cdecl _alloc_osfhnd(void) {
    int fh = -1; /* file handle */
    int i;
    ioinfo *pio;

    if (!_mtinitlocknum(_OSFHND_LOCK))
        return -1;

    _mlock(_OSFHND_LOCK); /* lock the __pioinfo[] array */

    /* Search the arrays of ioinfo structs, in order, looking for the first
       free entry. The compound index of this free entry is the return value. */
    for (i = 0; i < IOINFO_ARRAYS; i++) {
        /* If __pioinfo[i] is non-empty array, search it looking for the first
           free entry. Otherwise, allocate a new array and use its first entry. */
        if (__pioinfo[i] != NULL) {
            /* Search for an available entry. */
            for (pio = __pioinfo[i]; pio < __pioinfo[i] + IOINFO_ARRAY_ELTS; pio++) {
                if ((pio->osfile & FOPEN) == 0) {
                    /* Make sure the lock is initialized. */
                    if (pio->lockinitflag == 0) {
                        _mlock(_LOCKTAB_LOCK);
                        if (pio->lockinitflag == 0) {
                            if (!__crtInitCritSecAndSpinCount(&(pio->lock), _CRT_SPINCOUNT)) {
                                /* Lock initialization failed. Release held
                                   locks and return failure. */
                                _munlock(_LOCKTAB_LOCK);
                                _munlock(_OSFHND_LOCK);
                                return -1;
                            }
                            pio->lockinitflag++;
                        }
                        _munlock(_LOCKTAB_LOCK);
                    }

                    EnterCriticalSection(&(pio->lock));

                    /* Check for the case where another thread has managed to
                       grab the handle out from under us. */
                    if ((pio->osfile & FOPEN) != 0) {
                        LeaveCriticalSection(&(pio->lock));
                        continue;
                    }

                    pio->osfhnd = (intptr_t)INVALID_HANDLE_VALUE;
                    fh = i * IOINFO_ARRAY_ELTS + (int)(pio - __pioinfo[i]);
                    break;
                }
            }

            /* Check if a free entry has been found. */
            if (fh != -1)
                break;
        } else {
            /* Allocate and initialize another array of ioinfo structs. */
            if ((pio = _malloc_crt(IOINFO_ARRAY_ELTS * sizeof(ioinfo))) != NULL) {
                /* Update __pioinfo[] and _nhandle */
                __pioinfo[i] = pio;
                _nhandle += IOINFO_ARRAY_ELTS;
                for (; pio < __pioinfo[i] + IOINFO_ARRAY_ELTS; pio++) {
                    pio->osfile = 0;
                    pio->osfhnd = (intptr_t)INVALID_HANDLE_VALUE;
                    pio->pipech = 10;
                    pio->lockinitflag = 0;
                }

                /* The first element of the newly allocated array of ioinfo
                   structs, *(__pioinfo[i]), is our first free entry. */
                fh = i * IOINFO_ARRAY_ELTS;
                if (!_lock_fhandle(fh)) {
                    /* The lock initialization failed, return the failure */
                    fh = -1;
                }
            }
            break;
        }
    }

    _munlock(_OSFHND_LOCK); /* unlock the __pioinfo[] table */

    /* return the index of the previously free table entry, if one was found.
       return -1 otherwise. */
    return (fh);
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's osfinfo.obj).
int __cdecl _set_osfhnd(int fh, intptr_t value) {
    if (((unsigned)fh < (unsigned)_nhandle) && (_osfhnd(fh) == (intptr_t)INVALID_HANDLE_VALUE)) {
        _osfhnd(fh) = value;
        return (0);
    } else {
        errno = EBADF;  /* bad handle */
        _doserrno = 0L; /* not an OS error */
        return -1;
    }
}

// Address: 0x001820d7
// Status: matching
int __cdecl _free_osfhnd(int fh) {
    if (((unsigned)fh < (unsigned)_nhandle) && (_osfile(fh) & FOPEN) &&
        (_osfhnd(fh) != (int)INVALID_HANDLE_VALUE)) {
        _osfhnd(fh) = (int)INVALID_HANDLE_VALUE;
        return 0;
    } else {
        errno = EBADF;
        _doserrno = 0L;
        return -1;
    }
}

// Address: 0x00182120
// Status: matching
int __cdecl _get_osfhandle(int fh) {
    if (((unsigned)fh < (unsigned)_nhandle) && (_osfile(fh) & FOPEN))
        return _osfhnd(fh);
    else {
        errno = EBADF;
        _doserrno = 0L;
        return -1;
    }
}

// Not in the image: unused, dropped by /OPT:REF (in libcmt's osfinfo.obj).
int __cdecl _open_osfhandle(intptr_t osfhandle, int flags) {
    int fh;
    char fileflags; /* _osfile flags */

    /* copy relevant flags from second parameter */
    fileflags = 0;

    if (flags & _O_APPEND)
        fileflags |= FAPPEND;

    if (flags & _O_TEXT)
        fileflags |= FTEXT;

    if (flags & _O_NOINHERIT)
        fileflags |= FNOINHERIT;

    /* attempt to allocate a C Runtime file handle */
    if ((fh = _alloc_osfhnd()) == -1) {
        errno = EMFILE; /* too many open files */
        _doserrno = 0L; /* not an OS error */
        return -1;      /* return error to caller */
    }

    /* the file is open. now, set the info in _osfhnd array */
    _set_osfhnd(fh, osfhandle);

    fileflags |= FOPEN;      /* mark as open */
    _osfile(fh) = fileflags; /* set osfile entry */
    _unlock_fh(fh);          /* unlock handle */

    return fh; /* return handle */
}

// Address: 0x00182161
// Status: matching
int __cdecl _lock_fhandle(int fh) {
    ioinfo *pio = _pioinfo(fh);

    if (pio->lockinitflag == 0) {
        _lock(_LOCKTAB_LOCK);
        if (pio->lockinitflag == 0) {
            if (!__crtInitCritSecAndSpinCount(&(pio->lock), _CRT_SPINCOUNT)) {
                _unlock(_LOCKTAB_LOCK);
                return 0;
            }
            pio->lockinitflag++;
        }
        _unlock(_LOCKTAB_LOCK);
    }
    EnterCriticalSection(&(_pioinfo(fh)->lock));
    return 1;
}

// Address: 0x001821d4
// Status: matching
void __cdecl _unlock_fhandle(int fh) {
    LeaveCriticalSection(&(_pioinfo(fh)->lock));
}
